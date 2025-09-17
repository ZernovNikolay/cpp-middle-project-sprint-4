#include "metric_accumulator_impl/average_accumulator.hpp"

#include <gtest/gtest.h>

#include <cmath>

namespace analyser::metric_accumulator::metric_accumulator_impl::test {

class AverageAccumulatorTest : public ::testing::Test {
protected:
    AverageAccumulator accumulator;
};

// Тест конструктора и начального состояния
TEST_F(AverageAccumulatorTest, InitialState) { EXPECT_EQ(0, accumulator.Get()); }

// Тест накопления одного значения
TEST_F(AverageAccumulatorTest, AccumulateSingleValue) {
    metric::MetricResult result;
    result.value = 10;

    accumulator.Accumulate(result);
    accumulator.Finalize();

    EXPECT_DOUBLE_EQ(10.0, accumulator.Get());
}

// Тест накопления нескольких значений
TEST_F(AverageAccumulatorTest, AccumulateMultipleValues) {
    metric::MetricResult results[] = {{"Metric", 5}, {"Metric", 10}, {"Metric", 15}, {"Metric", 20}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    EXPECT_DOUBLE_EQ(12.5, accumulator.Get());  // (5+10+15+20)/4 = 12.5
}

// Тест накопления нулевых значений
TEST_F(AverageAccumulatorTest, AccumulateZeroValues) {
    metric::MetricResult results[] = {{"Metric", 0}, {"Metric", 0}, {"Metric", 0}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    EXPECT_DOUBLE_EQ(0.0, accumulator.Get());
}

// Тест накопления отрицательных значений
TEST_F(AverageAccumulatorTest, AccumulateNegativeValues) {
    metric::MetricResult results[] = {{"Metric", -5}, {"Metric", 10}, {"Metric", -3}, {"Metric", 8}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    EXPECT_DOUBLE_EQ(2.5, accumulator.Get());  // (-5+10-3+8)/4 = 2.5
}

// Тест сброса аккумулятора
TEST_F(AverageAccumulatorTest, Reset) {
    metric::MetricResult result;
    result.value = 42;

    accumulator.Accumulate(result);
    accumulator.Finalize();

    // Проверяем, что значение установилось
    EXPECT_DOUBLE_EQ(42.0, accumulator.Get());

    // Сбрасываем и проверяем
    accumulator.Reset();
    EXPECT_DOUBLE_EQ(0.0, accumulator.Get());

    // Проверяем, что после сброса можно снова накапливать
    result.value = 100;
    accumulator.Accumulate(result);
    accumulator.Finalize();

    EXPECT_DOUBLE_EQ(100.0, accumulator.Get());
}

// Тест деления на ноль (без Finalize)
TEST_F(AverageAccumulatorTest, GetWithoutFinalize) {
    // Не вызываем Accumulate, сразу Get
    EXPECT_DOUBLE_EQ(0.0, accumulator.Get());
}

// Тест последовательных накоплений и финализаций
TEST_F(AverageAccumulatorTest, MultipleAccumulateFinalizeCycles) {
    // Первый цикл
    metric::MetricResult result1{"Metric", 5};
    metric::MetricResult result2{"Metric", 15};

    accumulator.Accumulate(result1);
    accumulator.Accumulate(result2);
    accumulator.Finalize();

    EXPECT_DOUBLE_EQ(10.0, accumulator.Get());  // (5+15)/2 = 10

    // Второй цикл (без Reset)
    metric::MetricResult result3{"Metric", 20};
    accumulator.Accumulate(result3);
    accumulator.Finalize();

    // Ожидаем среднее всех трёх значений, так как Reset не вызывался
    EXPECT_DOUBLE_EQ((5.0 + 15.0 + 20.0) / 3, accumulator.Get());
}

// Тест с большими числами
TEST_F(AverageAccumulatorTest, LargeNumbers) {
    const int large_number = 1000000;
    metric::MetricResult results[] = {{"Metric", large_number}, {"Metric", large_number}, {"Metric", large_number}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    EXPECT_DOUBLE_EQ(static_cast<double>(large_number), accumulator.Get());
}

// Тест точности вычислений с плавающей точкой
TEST_F(AverageAccumulatorTest, FloatingPointPrecision) {
    metric::MetricResult results[] = {{"Metric", 1}, {"Metric", 2}, {"Metric", 3}, {"Metric", 4}, {"Metric", 5}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    EXPECT_DOUBLE_EQ(3.0, accumulator.Get());  // (1+2+3+4+5)/5 = 3.0
}

}  // namespace analyser::metric_accumulator::metric_accumulator_impl::test
