#include <coroutine>
#include <iostream>
#include <chrono>
#include <thread>
#include <string>
#include <iomanip>
#include <clocale>

// Установка русской локали
void setRussianLocale() {
    setlocale(LC_ALL, "Russian");
    std::setlocale(LC_ALL, "Russian");
}

// ========== ПУНКТ 1: Простая корутина с выводом числа ==========

struct promise_simple;

struct coroutine_simple : std::coroutine_handle<promise_simple>
{
    using promise_type = ::promise_simple;
};

struct promise_simple
{
    coroutine_simple get_return_object() {
        return { coroutine_simple::from_promise(*this) };
    }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}
};

void run_punkt1() {
    std::cout << "=== ПУНКТ 1: Простая корутина с выводом числа ===" << std::endl;

    coroutine_simple h = [](int i) -> coroutine_simple
        {
            std::cout << "Мое специальное число: " << i << std::endl;
            co_return;
        }(1337); // Ваше число 1337

    h.resume();
    h.destroy();

    std::cout << std::endl;
}

// ========== ПУНКТ 2: Корутина с прогрессбаром ==========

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
    ~task() { if (handle) handle.destroy(); }

    void resume() { if (handle && !handle.done()) handle.resume(); }
    bool done() const { return handle.done(); }
    int get_value() const { return handle.promise().current_value; }
};

namespace std
{
    template<>
    struct coroutine_traits<task, int>
    {
        using promise_type = ::promise_type;
    };
}

task long_computation(int steps)
{
    for (int i = 1; i <= steps; ++i)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        co_yield i; // отдаём прогресс
    }
    co_return;
}

void print_progress_with_name(int current, int total)
{
    float percent = static_cast<float>(current) / total * 100.f;
    int bar_width = 50;

    // Создаем строку для прогрессбара
    std::string bar;
    std::string name = "ЮЛЯ";

    size_t filled = static_cast<size_t>(percent / 100.f * bar_width);

    // Заполняем прогрессбар именем "ЮЛЯ"
    for (int i = 0; i < bar_width; ++i) {
        if (i < filled) {
            // Циклически используем символы имени "ЮЛЯ"
            bar += name[i % name.length()];
        }
        else {
            bar += ' ';
        }
    }

    std::cout << "\r[" << bar << "] " << std::fixed << std::setprecision(1) << percent << "%";
    std::cout.flush();
}

void run_punkt2() {
    std::cout << "=== ПУНКТ 2: Корутина с прогрессбаром ===" << std::endl;
    std::cout << "Запуск длительной операции..." << std::endl;
    std::cout << "Прогрессбар заполняется именем: ЮЛЯ" << std::endl;
    std::cout << "Выполнение операции:" << std::endl;

    constexpr int TOTAL_STEPS = 100;
    auto coro = long_computation(TOTAL_STEPS);

    while (!coro.done())
    {
        coro.resume();
        int progress = coro.get_value();
        print_progress_with_name(progress, TOTAL_STEPS);
        std::this_thread::yield();
    }

    std::cout << "\n\nОперация успешно завершена!" << std::endl;
    std::cout << "Все шаги выполнены." << std::endl;
}

// ========== Главная функция ==========

int main()
{
    // Установка русской локали
    setRussianLocale();

    std::cout << "Лабораторная работа №6: КОРУТИНЫ" << std::endl;
    std::cout << "==================================" << std::endl;

    // Запуск Пункта 1
    run_punkt1();

    // Небольшая пауза между демонстрациями
    std::cout << "Переход ко второму пункту через 2 секунды..." << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // Запуск Пункта 2
    run_punkt2();

    std::cout << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << "Лабораторная работа завершена!" << std::endl;

    return 0;
}