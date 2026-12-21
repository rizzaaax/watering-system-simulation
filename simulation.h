/***********************************************************************
 *                        КАФЕДРА № 304, 1 КУРС                        *
 *---------------------------------------------------------------------*
 * Project Type : Console Application (C++17)                          *
 * Project Name : WateringSystemSimulation                             *
 * File Name    : src/simulation.h                                     *
 * Language     : C++                                                  *
 * Variant      : № 5 — Исследование расхода воды при автоматическом   *
 *                поливе растений                                      *
 ***********************************************************************/

#ifndef SIMULATION_H
#define SIMULATION_H

#include <random>
#include <vector>

// Неизменяемые параметры модели
constexpr int DAYS_IN_YEAR = 365;
constexpr int INITIAL_HUMIDITY = 50;
constexpr int RAIN_GAIN = 20;
constexpr int EVAPORATION_LOSS = 8;
constexpr int WATERING_GAIN = 30;
constexpr int WATER_PER_IRRIGATION = 10; // литров за один полив
constexpr int DRY_THRESHOLD = 25;        // порог сухого дня (%)
constexpr int MIN_HUMIDITY = 0;
constexpr int MAX_HUMIDITY = 100;
constexpr int SENSOR_ERROR_MIN = -5;
constexpr int SENSOR_ERROR_MAX = 5;
constexpr int NUM_EXPERIMENTS = 1000;

// Результат одного годового эксперимента (365 дней)
struct YearResult {
    int waterings;      // число поливов за год
    int waterLiters;    // расход воды за год (л)
    int dryDays;        // число дней с влажностью в конце дня < 25%
    int minHumidity;    // минимальная влажность в конце дня за год (%)
    int nearDryDays;    // число дней с влажностью в конце дня < 30%
};

// Усреднённые результаты серии из 1000 экспериментов
struct SeriesResult {
    int threshold;              // порог включения полива (%)
    double rainProb;            // вероятность дождя (0.0 .. 1.0)
    double avgWaterLiters;      // средний расход воды за год (л)
    double avgWaterings;        // среднее число поливов за год
    double avgDryDays;          // среднее число сухих дней (< 25%)
    double avgMinHumidity;      // средняя минимальная влажность (%)
    double avgNearDryDays;      // среднее число дней с влажностью < 30%
    double stdWaterLiters;      // стандартное отклонение расхода воды (л)
};

// Ограничение значения влажности диапазоном [0, 100]
int clampHumidity(int value);

// Моделирование одного дня; возвращает true, если день сухой (влажность < 25%)
bool simulateDay(int& humidity, int threshold, bool isRain, int sensorError, bool& watered);

// Моделирование одного года (365 дней)
YearResult runYearExperiment(int threshold, double rainProb, std::mt19937& rng);

// Проведение серии из numExperiments годовых экспериментов
SeriesResult runMonteCarloSeries(int threshold, double rainProb, int numExperiments, unsigned int seed);

// Контрольный пример: пошаговый расчёт 7 дней при заданной погоде и нулевой погрешности
void runVerificationExample();

#endif // SIMULATION_H
