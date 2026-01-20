#include <cassert>
#include <thread>
#include "common.hpp"

int main()
{
    log_line("main", "start");

    std::thread t(do_background_work);
    t.detach();

    assert(!t.joinable());
    log_line("main", "detached; main continues");

    // Just for the demo so you can see background logs.
    short_sleep_ms(800);
    log_line("main", "done");
}
