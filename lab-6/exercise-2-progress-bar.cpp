#include <coroutine>
#include <cstddef>
#include <format>
#include <iostream>
#include <chrono>
#include <string>
#include <string_view>
#include <thread>

struct promise_type
{
    int current_value = 0;
    auto get_return_object()
    {
        return std::coroutine_handle<promise_type>::from_promise(*this);
    }
    std::suspend_always initial_suspend() { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}

    std::suspend_always yield_value(int value)
    {
        current_value = value;
        return {};
    }
};

struct task
{
    std::coroutine_handle<promise_type> handle;

    task(std::coroutine_handle<promise_type> h) : handle(h) {}
    ~task()
    {
        if (handle)
            handle.destroy();
    }

    void resume() { handle.resume(); }
    bool done() const { return handle.done(); }
    int get_value() const { return handle.promise().current_value; }
};

namespace std
{
    template <>
    struct coroutine_traits<task, int>
    {
        using promise_type = ::promise_type;
    };
}

task long_computatuin(int steps)
{
    for (int i = 1; i <= steps; ++i)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        co_yield i; // отдаём прогресс
    }
    co_return;
}

void print_progress(int current, int total, std::string_view text)
{
    float percent = static_cast<float>(current) / total * 100.f;
    constexpr std::size_t bar_width = 50;
    std::string bar(bar_width, ' ');
    const auto pos = static_cast<std::size_t>(current) * bar_width / total;
    if (!text.empty())
    {
        for (std::size_t i = 0; i < pos; ++i)
        {
            bar[i] = text[i % text.size()];
        }
    }
    if (pos > 0 && pos < bar.size())
    {
        bar[pos] = '>';
    }

    std::cout << std::format("\r[{}] {:.1f}%", bar, percent) << std::flush;
}

int main()
{
    constexpr int TOTAL_STEPS = 100;
    constexpr std::string_view PROGRESS_TEXT = "Stanislav Shatalov ";
    auto coro = long_computatuin(TOTAL_STEPS);

    while (!coro.done())
    {
        coro.resume();
        if (coro.done())
        {
            break;
        }
        int progress = coro.get_value();
        print_progress(progress, TOTAL_STEPS, PROGRESS_TEXT);
        std::this_thread::yield();
    }

    std::cout << "\nDONE" << std::endl;
    return 0;
}
