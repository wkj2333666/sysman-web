#pragma once
#include <array>
#include <condition_variable>
#include <cstddef>
#include <format>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <queue>
#include <semaphore.h>
#include <stdexcept>
#include <thread>
#include <tuple>
#include <vector>

#ifdef DEBUG
#include <iostream>
#endif // DEBUG

class Worker {
    using Task = std::function<void()>;

    sem_t *is_available;
    std::mutex *lock;
    Task *task_buffer;
    std::condition_variable *has_task_cv;
    bool *_stop;

    std::thread thread;

    void worker_run();

  public:
    Worker(sem_t *_is_available, std::mutex *_lock, Task *_task,
           std::condition_variable *_cv, bool *_stop)
        : is_available(_is_available), lock(_lock), task_buffer(_task),
          has_task_cv(_cv), _stop(_stop), thread() {}
    ~Worker() {}
    void start();
    void stop();
};

template <unsigned CPU_CORE_NUM> class ThreadPool {
    using Task = std::function<void()>;
    using Load = std::tuple<size_t, unsigned>;
    using ModuleTable = std::map<std::string, void *>;

    ModuleTable *module_table;
    std::array<std::optional<Worker>, CPU_CORE_NUM> workers;
    std::priority_queue<Load, std::vector<Load>,
                        std::function<bool(const Load &, const Load &)>>
        loads;

    sem_t *is_available; // sem_t[CPU_CORE_NUM]

    // lock is for tasks
    std::mutex *locks;  // locks[CPU_CORE_NUM]
    Task *tasks_buffer; // tasks[CPU_CORE_NUM]

    std::condition_variable *has_task_cvs;
    bool *_stop;

  public:
    ThreadPool()
        : module_table(nullptr), workers(),
          loads([](const Load &t1, const Load &t2) {
              return std::get<1>(t1) > std::get<1>(t2);
          }),
          is_available(nullptr), locks(nullptr), tasks_buffer(nullptr),
          has_task_cvs(nullptr), _stop(nullptr) {
        is_available = new sem_t[CPU_CORE_NUM];
        locks = new std::mutex[CPU_CORE_NUM];
        tasks_buffer = new Task[CPU_CORE_NUM];
        has_task_cvs = new std::condition_variable[CPU_CORE_NUM];
        _stop = new bool(false);

        for (size_t i = 0; i < CPU_CORE_NUM; i++) {
            workers[i].emplace(&is_available[i], &locks[i], &tasks_buffer[i],
                               &has_task_cvs[i], _stop);
            loads.push(std::make_tuple(i, 0));
            sem_init(&is_available[i], 0, 1);
        }
    }
    ~ThreadPool() {
        for (size_t i = 0; i < CPU_CORE_NUM; i++) {
            sem_destroy(&is_available[i]);
        }
        delete[] is_available;
        delete[] locks;
        delete[] tasks_buffer;
        delete[] has_task_cvs;
        delete _stop;
    }

    void set_module_table(ModuleTable* table);
    void submit(Task task);
    void start();
    void stop();
};

template <unsigned CPU_CORE_NUM>
void ThreadPool<CPU_CORE_NUM>::submit(Task task) {
    size_t target_worker_idx;
    // first, get the target worker
    std::vector<Load> iter_buffer;
    while (true) {
        // exception: the queue is empty
        // handle: release the buffer to the queue and throw an error
        if (loads.empty()) {
            for (Load &load : iter_buffer)
                loads.push(load);
            throw std::runtime_error("No worker in thread pool is available!");
        }

        Load min_load = loads.top();
        loads.pop();
        int wait_ret = sem_trywait(&is_available[std::get<0>(min_load)]);
        if (wait_ret == 0) {
            target_worker_idx = std::get<0>(min_load);
            std::get<1>(min_load) += 1;
            loads.push(min_load);
            break;
        }
        iter_buffer.push_back(min_load);
    }
    for (Load &load : iter_buffer)
        loads.push(load);

#ifdef DEBUG
    std::cout << std::format("Worker {} began to work.", target_worker_idx)
              << std::endl;
#endif // DEBUG

    // second, send the task to worker
    locks[target_worker_idx].lock();
    tasks_buffer[target_worker_idx] = task;
    locks[target_worker_idx].unlock();

    // third, notify the worker
    has_task_cvs[target_worker_idx].notify_one();
}

template <unsigned CPU_CORE_NUM> void ThreadPool<CPU_CORE_NUM>::start() {
    for (auto &worker : workers)
        worker->start();
}

template <unsigned CPU_CORE_NUM> void ThreadPool<CPU_CORE_NUM>::stop() {
    *_stop = true;
    for (size_t i = 0; i < CPU_CORE_NUM; i++) {
        has_task_cvs[i].notify_all();
    }
    for (auto &worker : workers) {
        worker->stop();
    }
}

template <unsigned CPU_CORE_NUM>
void ThreadPool<CPU_CORE_NUM>::set_module_table(ModuleTable* table) {
    module_table = table;
}
