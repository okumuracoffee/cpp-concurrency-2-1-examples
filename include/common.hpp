#pragma once

#include <chrono>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

// Simple logging helper
inline void log_line(const std::string& tag, const std::string& msg)
{
    static std::mutex m;
    std::lock_guard<std::mutex> lk(m);
    std::cout << "[" << tag << "] " << msg << "\n";
}

inline void short_sleep_ms(int ms)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

// Stubs used by the examples
inline void do_something()
{
    log_line("worker", "do_something()");
    short_sleep_ms(80);
}

inline void do_something_else()
{
    log_line("worker", "do_something_else()");
    short_sleep_ms(80);
}

inline void do_something(int& i)
{
    // NOTE: This function intentionally mutates i so you can see the effect.
    ++i;
    if (i % 200000 == 0) {
        log_line("worker", "do_something(i) => i=" + std::to_string(i));
    }
}

inline void do_something_in_current_thread()
{
    log_line("main", "do_something_in_current_thread() begin");
    short_sleep_ms(120);
    log_line("main", "do_something_in_current_thread() end");
}

inline void do_background_work()
{
    for (int k = 0; k < 5; ++k) {
        log_line("bg", "background tick " + std::to_string(k));
        short_sleep_ms(120);
    }
    log_line("bg", "background done");
}
