#include <thread>
#include "common.hpp"

int main()
{
    log_line("main", "start");

    std::thread my_thread([]{
        do_something();
        do_something_else();
    });

    my_thread.join();
    log_line("main", "done");
}
