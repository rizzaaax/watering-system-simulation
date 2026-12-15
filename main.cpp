/***********************************************************************
 *                        КАФЕДРА № 304, 1 КУРС                        *
 *---------------------------------------------------------------------*
 * Project Type : Console Application (C++17)                          *
 * Project Name : WateringSystemSimulation                             *
 * File Name    : src/main.cpp                                         *
 * Language     : C++                                                  *
 * Variant      : № 5 — Исследование расхода воды при автоматическом   *
 *                поливе растений                                      *
 ***********************************************************************/

#include "simulation.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    // 1. Контрольный пример на заранее заданной погоде и нулевой погрешности
    runVerificationExample();

    // 2. Основные эксперименты: 3 порога x 3 вероятности дождя, по 1000 лет
    const std::vector<int> thresholds = {30, 40, 50};
    const std::vector<double> rainProbs = {0.0, 0.2, 0.4};
    const unsigned int baseSeed = 20260501u;

    std::vector<SeriesResult> results;
    results.reserve(thresholds.size() * rainProbs.size());

    unsigned int comboIndex = 0;
    for (int threshold : thresholds) {
        for (double rainProb : rainProbs) {
            SeriesResult sr = runMonteCarloSeries(
                threshold, rainProb, NUM_EXPERIMENTS, baseSeed + comboIndex * 1009u);
            results.push_back(sr);
            ++comboIndex;
        }
    }

    // 3. Вывод итоговой таблицы в консоль
    std::cout << "=== РЕЗУЛЬТАТЫ МОДЕЛИРОВАНИЯ (365 дней x 1000 экспериментов) ===\n";
    std::cout << "Порог(%) | Дождь(%) | Расход(л) | Поливов | Сухих(<25%) | Мин.вл.(%) | Дней <30%\n";
    std::cout << std::string(82, '-') << "\n";

    std::cout << std::fixed << std::setprecision(2);
    for (const auto& r : results) {
        std::cout << std::right
                  << std::setw(8) << r.threshold << " | "
                  << std::setw(8) << static_cast<int>(r.rainProb * 100.0 + 0.5) << " | "
                  << std::setw(9) << r.avgWaterLiters << " | "
                  << std::setw(7) << r.avgWaterings << " | "
                  << std::setw(11) << r.avgDryDays << " | "
                  << std::setw(10) << r.avgMinHumidity << " | "
                  << std::setw(9) << r.avgNearDryDays << "\n";
    }
    std::cout << std::string(82, '-') << "\n";

    // 4. Сохранение результатов в CSV-файл
    std::ofstream csv("results.csv");
    if (csv.is_open()) {
        csv << "threshold_pct,rain_prob_pct,avg_water_liters,std_water_liters,"
            << "avg_waterings,avg_dry_days,avg_min_humidity,avg_near_dry_days\n";
        csv << std::fixed << std::setprecision(4);
        for (const auto& r : results) {
            csv << r.threshold << ","
                << static_cast<int>(r.rainProb * 100.0 + 0.5) << ","
                << r.avgWaterLiters << ","
                << r.stdWaterLiters << ","
                << r.avgWaterings << ","
                << r.avgDryDays << ","
                << r.avgMinHumidity << ","
                << r.avgNearDryDays << "\n";
        }
        csv.close();
        std::cout << "\nРезультаты сохранены в файл results.csv\n";
    } else {
        std::cerr << "Ошибка: не удалось открыть файл results.csv для записи.\n";
        return 1;
    }

    return 0;
}
