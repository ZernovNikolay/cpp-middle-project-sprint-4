#include "metric_accumulator_impl/sum_average_accumulator.hpp"

#include <gtest/gtest.h>

#include <cmath>

namespace analyser::metric_accumulator::metric_accumulator_impl::test {

// здесь ваш код

class SumAverageAccumulatorTest : public ::testing::Test {
public:
    SumAverageAccumulator accumulator;
};

// Тест начального состояния
TEST_F(SumAverageAccumulatorTest, InitialState) {
    auto result = accumulator.Get();
    EXPECT_EQ(0, result.sum);
    EXPECT_DOUBLE_EQ(0.0, result.average);
}

// Тест накопления одного значения
TEST_F(SumAverageAccumulatorTest, AccumulateSingleValue) {
    metric::MetricResult result{"test_metric", 10};

    accumulator.Accumulate(result);
    accumulator.Finalize();

    auto sum_avg = accumulator.Get();
    EXPECT_EQ(10, sum_avg.sum);
    EXPECT_DOUBLE_EQ(10.0, sum_avg.average);
}

// Тест накопления нескольких значений
TEST_F(SumAverageAccumulatorTest, AccumulateMultipleValues) {
    metric::MetricResult results[] = {{"metric1", 5}, {"metric2", 10}, {"metric3", 15}, {"metric4", 20}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    auto sum_avg = accumulator.Get();
    EXPECT_EQ(50, sum_avg.sum);               // 5+10+15+20 = 50
    EXPECT_DOUBLE_EQ(12.5, sum_avg.average);  // 50/4 = 12.5
}

// Тест накопления без вызова Finalize
TEST_F(SumAverageAccumulatorTest, AccumulateWithoutFinalize) {
    metric::MetricResult results[] = {{"m1", 2}, {"m2", 4}, {"m3", 6}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    // Не вызываем Finalize()

    auto sum_avg = accumulator.Get();
    EXPECT_EQ(12, sum_avg.sum);              // 2+4+6 = 12
    EXPECT_DOUBLE_EQ(0.0, sum_avg.average);  // average не вычислен
}

// Тест сброса аккумулятора
TEST_F(SumAverageAccumulatorTest, Reset) {
    metric::MetricResult results[] = {{"metric_a", 10}, {"metric_b", 20}, {"metric_c", 30}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    // Проверяем до сброса
    auto before_reset = accumulator.Get();
    EXPECT_EQ(60, before_reset.sum);
    EXPECT_DOUBLE_EQ(20.0, before_reset.average);

    // Сбрасываем
    accumulator.Reset();

    // Проверяем после сброса
    auto after_reset = accumulator.Get();
    EXPECT_EQ(0, after_reset.sum);
    EXPECT_DOUBLE_EQ(0.0, after_reset.average);

    // Проверяем, что можно снова накапливать
    metric::MetricResult new_result{"new_metric", 42};
    accumulator.Accumulate(new_result);
    accumulator.Finalize();

    auto final_result = accumulator.Get();
    EXPECT_EQ(42, final_result.sum);
    EXPECT_DOUBLE_EQ(42.0, final_result.average);
}

// Тест с нулевыми значениями
TEST_F(SumAverageAccumulatorTest, AccumulateZeroValues) {
    metric::MetricResult results[] = {{"zero1", 0}, {"zero2", 0}, {"zero3", 0}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    auto sum_avg = accumulator.Get();
    EXPECT_EQ(0, sum_avg.sum);
    EXPECT_DOUBLE_EQ(0.0, sum_avg.average);
}

// Тест с отрицательными значениями
TEST_F(SumAverageAccumulatorTest, AccumulateNegativeValues) {
    metric::MetricResult results[] = {{"neg1", -5}, {"pos1", 10}, {"neg2", -3}, {"pos2", 8}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    auto sum_avg = accumulator.Get();
    EXPECT_EQ(10, sum_avg.sum);              // -5+10-3+8 = 10
    EXPECT_DOUBLE_EQ(2.5, sum_avg.average);  // 10/4 = 2.5
}

// Тест с большими числами
TEST_F(SumAverageAccumulatorTest, AccumulateLargeNumbers) {
    const int large_number = 1000000;
    metric::MetricResult results[] = {{"large1", large_number}, {"large2", large_number}, {"large3", large_number}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    auto sum_avg = accumulator.Get();
    EXPECT_EQ(3 * large_number, sum_avg.sum);
    EXPECT_DOUBLE_EQ(static_cast<double>(large_number), sum_avg.average);
}

// Тест точности вычислений с плавающей точкой
TEST_F(SumAverageAccumulatorTest, FloatingPointPrecision) {
    metric::MetricResult results[] = {{"num1", 1}, {"num2", 2}, {"num3", 3}, {"num4", 4}, {"num5", 5}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    auto sum_avg = accumulator.Get();
    EXPECT_EQ(15, sum_avg.sum);              // 1+2+3+4+5 = 15
    EXPECT_DOUBLE_EQ(3.0, sum_avg.average);  // 15/5 = 3.0
}

// Тест оператора сравнения структуры SumAverage
TEST_F(SumAverageAccumulatorTest, SumAverageComparisonOperator) {
    SumAverageAccumulator::SumAverage sa1{10, 2.5};
    SumAverageAccumulator::SumAverage sa2{10, 2.5};
    SumAverageAccumulator::SumAverage sa3{20, 2.5};
    SumAverageAccumulator::SumAverage sa4{10, 5.0};

    // Проверяем равенство
    EXPECT_TRUE(sa1 == sa2);
    EXPECT_FALSE(sa1 == sa3);
    EXPECT_FALSE(sa1 == sa4);

    // Проверяем неравенство
    EXPECT_TRUE(sa1 != sa3);
    EXPECT_TRUE(sa1 != sa4);

    // Проверяем сравнение (<=>)
    EXPECT_TRUE(sa1 <= sa2);
    EXPECT_TRUE(sa1 <= sa3);
    EXPECT_TRUE(sa1 <= sa4);
}

// Тест последовательных вызовов Finalize
TEST_F(SumAverageAccumulatorTest, MultipleFinalizeCalls) {
    metric::MetricResult results[] = {{"a", 5}, {"b", 10}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }

    // Первый вызов Finalize
    accumulator.Finalize();
    auto first_call = accumulator.Get();
    EXPECT_DOUBLE_EQ(7.5, first_call.average);

    // Второй вызов Finalize (не должен менять результат)
    accumulator.Finalize();
    auto second_call = accumulator.Get();
    EXPECT_DOUBLE_EQ(7.5, second_call.average);
    EXPECT_EQ(first_call.sum, second_call.sum);
    EXPECT_DOUBLE_EQ(first_call.average, second_call.average);
}

// Тест с одинаковыми именами метрик (должен игнорировать имена)
TEST_F(SumAverageAccumulatorTest, SameMetricNames) {
    metric::MetricResult results[] = {{"same_name", 5}, {"same_name", 10}, {"same_name", 15}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    auto sum_avg = accumulator.Get();
    EXPECT_EQ(30, sum_avg.sum);               // 5+10+15 = 30
    EXPECT_DOUBLE_EQ(10.0, sum_avg.average);  // 30/3 = 10.0
}

// Тест с разными именами метрик (должен игнорировать имена)
TEST_F(SumAverageAccumulatorTest, DifferentMetricNames) {
    metric::MetricResult results[] = {{"cpu_usage", 25}, {"memory_usage", 50}, {"disk_io", 75}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }
    accumulator.Finalize();

    auto sum_avg = accumulator.Get();
    EXPECT_EQ(150, sum_avg.sum);              // 25+50+75 = 150
    EXPECT_DOUBLE_EQ(50.0, sum_avg.average);  // 150/3 = 50.0
}

}  // namespace analyser::metric_accumulator::metric_accumulator_impl::test
