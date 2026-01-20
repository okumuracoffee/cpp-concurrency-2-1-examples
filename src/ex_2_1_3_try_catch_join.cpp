#include <stdexcept>
#include <thread>
#include "common.hpp"

struct func {
    int& i;
    explicit func(int& i_) : i(i_) {}

    void operator()()
    {
        for (unsigned j = 0; j < 200000; ++j) {
            do_something(i);
        }
        log_line("worker", "func finished; i=" + std::to_string(i));
    }
};

static void do_something_in_current_thread_maybe_throw(bool should_throw)
{
    do_something_in_current_thread();
    if (should_throw) {
        throw std::runtime_error("simulated failure");
    }
}

int main()
{
    log_line("main", "start");

    int some_local_state = 0;
    func my_func(some_local_state);
    std::thread t(my_func);

    try {
        do_something_in_current_thread_maybe_throw(true);
    } catch (const std::exception& e) {
        log_line("main", std::string("caught: ") + e.what());
        t.join();
        log_line("main", "joined in catch");
        return 0;
    }

    t.join();
    log_line("main", "joined normally");
}
