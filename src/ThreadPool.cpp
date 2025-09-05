#include "ThreadPool.hpp"

void Worker::worker_run() {
    while (true) {
        auto u_lock = std::unique_lock<std::mutex>(*lock);
        has_task_cv->wait(u_lock, [this] {
            int sem_val = 1;
            sem_getvalue(is_available, &sem_val);
            return sem_val == 0 || *_stop;
        });
        // check if stop
        if (*_stop)
            break;

        // read and run task
        (*task_buffer)();

        // release sem
        *task_buffer = nullptr;
        sem_post(is_available);
        // lock will release automatically via RAII
    }
}

void Worker::start() {
    thread = std::thread(&Worker::worker_run, this);
}

void Worker::stop() {
    thread.join();
}
