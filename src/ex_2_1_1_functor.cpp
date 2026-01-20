#include <thread>
#include "common.hpp"

class background_task {
public:
    // これにより background_task のインスタンスが「関数みたいに呼べる」ようになります。
    void operator()() const
    {
        do_something();
        do_something_else();
    }
};

int main()
{
    log_line("main", "start");

    background_task f;
    // 関数オブジェクト（functor）を別スレッドで動かします。
    std::thread my_thread(f); // copies f into the new thread's storage
    my_thread.join();

    log_line("main", "done");
}
