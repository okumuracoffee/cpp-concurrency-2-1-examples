#include <thread>
#include "common.hpp"

struct func {
    int& i;
    explicit func(int& i_) : i(i_) {}

    void operator()()
    {
        for (unsigned j = 0; j < 500000; ++j) {
            do_something(i);
        }
        log_line("worker", "func finished; i=" + std::to_string(i));
    }
};

int main()
{
    log_line("main", "start");

    int some_local_state = 0;
    func my_func(some_local_state);
    std::thread t(my_func);

    // JOIN ensures the thread finishes before main ends (and before local dies).
    t.join();

    log_line("main", "joined; i=" + std::to_string(some_local_state));
}
