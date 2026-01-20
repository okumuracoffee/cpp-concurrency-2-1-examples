#include <thread>
#include <memory>
#include "common.hpp"

// Original pattern (dangerous): detached thread keeps reference to a local.
struct func_ref {
    int& i;
    explicit func_ref(int& i_) : i(i_) {}

    void operator()()
    {
        // Tight loop just to mimic the book's intent.
        for (unsigned j = 0; j < 500000; ++j) {
            do_something(i);
        }
        log_line("worker", "func_ref finished (this may never print in the dangerous scenario)");
    }
};

// Safer pattern: make the thread self-contained by owning the state.
struct func_shared {
    std::shared_ptr<int> pi;
    explicit func_shared(std::shared_ptr<int> pi_) : pi(std::move(pi_)) {}

    void operator()()
    {
        for (unsigned j = 0; j < 500000; ++j) {
            do_something(*pi);
        }
        log_line("worker", "func_shared finished; i=" + std::to_string(*pi));
    }
};

static void oops_dangerous_do_not_run()
{
    int some_local_state = 0;
    func_ref my_func(some_local_state);
    std::thread t(my_func);
    t.detach();

    // Returning here would destroy some_local_state while the detached thread may still use it.
    // => Undefined Behavior (UB) / 未定義動作 ※
}

static void safer_detach()
{
    auto state = std::make_shared<int>(0);
    // Avoid C++'s most vexing parse: use braces.
    std::thread t{func_shared(state)};
    t.detach();

    // The state stays alive as long as the detached thread holds the shared_ptr.
    // Wait a little so you can see background logs in this demo.
    short_sleep_ms(300);
    log_line("main", "safer_detach() returning (thread may still be running)");
}

int main()
{
    log_line("main", "start");

    // We do NOT call oops_dangerous_do_not_run() to avoid UB.
    safer_detach();

    // Give detached thread time to finish for demo purposes.
    short_sleep_ms(600);
    log_line("main", "done");
}
