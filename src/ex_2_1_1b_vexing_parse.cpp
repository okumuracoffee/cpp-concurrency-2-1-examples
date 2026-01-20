#include <thread>
#include "common.hpp"

class background_task {
public:
    void operator()() const
    {
        do_something();
        do_something_else();
    }
};

// NOTE:
// This file demonstrates "C++'s most vexing parse".
// The following line (if uncommented) is parsed as a *function declaration*, not an object:
//   std::thread my_thread(background_task());
// It declares a function named my_thread that returns std::thread.

int main()
{
    log_line("main", "most vexing parse demo");

    // Workarounds:
    std::thread t1((background_task()));
    std::thread t2{background_task()};

    t1.join();
    t2.join();

    log_line("main", "done");
}
