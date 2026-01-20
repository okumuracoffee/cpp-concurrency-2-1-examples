#include <thread>
#include "common.hpp"

void do_some_work()
{
    log_line("worker", "do_some_work() begin");
    short_sleep_ms(150);
    log_line("worker", "do_some_work() end");
}

int main()
{
    log_line("main", "start");
    // 引数なし・戻り値なしの関数を別スレッドで動かします。
    std::thread my_thread(do_some_work);
    my_thread.join();
    log_line("main", "joined");
}
