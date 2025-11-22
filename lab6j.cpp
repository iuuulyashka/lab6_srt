#include <iostream>
#include <chrono>
#include <thread>
#include <string>
#include <locale.h>

// Функция для отрисовки прогрессбара с именем
void draw_name_progress_bar(int progress, int total, const std::string& name) {
    const int bar_width = 50;
    float percentage = static_cast<float>(progress) / total;
    int pos = static_cast<int>(bar_width * percentage);

    std::cout << "[";
    for (int i = 0; i < bar_width; ++i) {
        if (i < pos) {
            // Используем буквы имени "ЮЛЯ" для заполнения прогрессбара
            std::cout << name[i % name.length()];
        }
        else if (i == pos) {
            std::cout << ">";
        }
        else {
            std::cout << " ";
        }
    }
    std::cout << "] " << int(percentage * 100.0) << "%";
    std::cout << " (" << progress << "/" << total << ")\r";
    std::cout.flush();
}

int main() {
    // Устанавливаем русскую локаль
    setlocale(LC_ALL, "Russian");

    std::cout << "=== ЛАБОРАТОРНАЯ РАБОТА №6 ===" << std::endl;
    std::cout << "=== ПРОГРЕССБАР С ИМЕНЕМ ===" << std::endl << std::endl;

    // ПУНКТ 1
    std::cout << "=== ПУНКТ 1 - Пример с числом ===" << std::endl;
    std::cout << "Имитация корутины начата" << std::endl;
    std::cout << "Мое специальное число: 42" << std::endl;
    std::cout << "Имитация корутины завершена" << std::endl;
    std::cout << "=== Конец ПУНКТА 1 ===" << std::endl;

    // ПУНКТ 2
    std::cout << std::endl << "=== ПУНКТ 2 - Прогрессбар с именем ===" << std::endl;

    // Прогрессбар с именем "ЮЛЯ"
    std::string my_name = "ЮЛЯ";
    int total_steps = 25;

    std::cout << "Запуск задачи: " << my_name << std::endl;
    std::cout << "Прогрессбар заполняется буквами имени: " << my_name << std::endl << std::endl;

    for (int current_step = 0; current_step <= total_steps; ++current_step) {
        draw_name_progress_bar(current_step, total_steps, my_name);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    std::cout << std::endl << std::endl << "Задача '" << my_name << "' завершена!" << std::endl;
    std::cout << std::endl << "=== Лабораторная работа завершена успешно! ===" << std::endl;

    return 0;
}