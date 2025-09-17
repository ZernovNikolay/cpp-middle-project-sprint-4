#include "metric_accumulator_impl/categorical_accumulator.hpp"

#include <gtest/gtest.h>

#include <stdexcept>

namespace analyser::metric_accumulator::metric_accumulator_impl::test {

class CategoricalAccumulatorTest : public ::testing::Test {
public:
    CategoricalAccumulator accumulator;
};

// Тест начального состояния
TEST_F(CategoricalAccumulatorTest, InitialState_) {
    const auto &result = accumulator.Get();
    EXPECT_TRUE(result.empty());
}

// Тест добавления одной категории
TEST_F(CategoricalAccumulatorTest, AccumulateSingleCategory) {
    metric::MetricResult result{"category_a", 5};
    accumulator.Accumulate(result);

    const auto &categories = accumulator.Get();
    EXPECT_EQ(1, categories.size());
    EXPECT_EQ(5, categories.at("category_a"));
}

// Тест добавления нескольких разных категорий
TEST_F(CategoricalAccumulatorTest, AccumulateMultipleDifferentCategories) {
    metric::MetricResult results[] = {{"cat_a", 3}, {"cat_b", 7}, {"cat_c", 1}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }

    const auto &categories = accumulator.Get();
    EXPECT_EQ(3, categories.size());
    EXPECT_EQ(3, categories.at("cat_a"));
    EXPECT_EQ(7, categories.at("cat_b"));
    EXPECT_EQ(1, categories.at("cat_c"));
}

// Тест накопления значений для одной категории
TEST_F(CategoricalAccumulatorTest, AccumulateSameCategoryMultipleTimes) {
    metric::MetricResult results[] = {{"same_cat", 2}, {"same_cat", 5}, {"same_cat", 3}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }

    const auto &categories = accumulator.Get();
    EXPECT_EQ(1, categories.size());
    EXPECT_EQ(10, categories.at("same_cat"));  // 2 + 5 + 3 = 10
}

// Тест смешанного накопления (одинаковые и разные категории)
TEST_F(CategoricalAccumulatorTest, MixedAccumulation) {
    metric::MetricResult results[] = {{"cat_a", 1}, {"cat_b", 2}, {"cat_a", 3}, {"cat_c", 4}, {"cat_b", 5}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }

    const auto &categories = accumulator.Get();
    EXPECT_EQ(3, categories.size());
    EXPECT_EQ(4, categories.at("cat_a"));  // 1 + 3
    EXPECT_EQ(7, categories.at("cat_b"));  // 2 + 5
    EXPECT_EQ(4, categories.at("cat_c"));  // 4
}

// Тест сброса аккумулятора
TEST_F(CategoricalAccumulatorTest, ResetClearsAllData) {
    metric::MetricResult results[] = {{"cat1", 10}, {"cat2", 20}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }

    // Проверяем, что данные есть
    EXPECT_EQ(2, accumulator.Get().size());

    // Сбрасываем
    accumulator.Reset();

    // Проверяем, что данные очищены
    const auto &categories = accumulator.Get();
    EXPECT_TRUE(categories.empty());
}

// Тест добавления категории с нулевым значением
TEST_F(CategoricalAccumulatorTest, AccumulateZeroValue) {
    metric::MetricResult result{"zero_cat", 0};
    accumulator.Accumulate(result);

    const auto &categories = accumulator.Get();
    EXPECT_EQ(1, categories.size());
    EXPECT_EQ(0, categories.at("zero_cat"));
}

// Тест добавления отрицательных значений
TEST_F(CategoricalAccumulatorTest, AccumulateNegativeValues) {
    metric::MetricResult results[] = {{"negative_cat", -5}, {"negative_cat", 10}, {"negative_cat", -3}};

    for (const auto &result : results) {
        accumulator.Accumulate(result);
    }

    const auto &categories = accumulator.Get();
    EXPECT_EQ(1, categories.size());
    EXPECT_EQ(2, categories.at("negative_cat"));  // -5 + 10 - 3 = 2
}

// Тест с пустыми именами категорий
TEST_F(CategoricalAccumulatorTest, AccumulateEmptyCategoryName) {
    metric::MetricResult result{"", 42};
    accumulator.Accumulate(result);

    const auto &categories = accumulator.Get();
    EXPECT_EQ(1, categories.size());
    EXPECT_EQ(42, categories.at(""));
}

// Тест Finalize (должен быть no-op)
TEST_F(CategoricalAccumulatorTest, FinalizeDoesNothing) {
    metric::MetricResult result{"test", 100};
    accumulator.Accumulate(result);

    // Сохраняем состояние до Finalize
    const auto before_finalize = accumulator.Get();

    // Вызываем Finalize
    accumulator.Finalize();

    // Проверяем, что ничего не изменилось
    const auto after_finalize = accumulator.Get();
    EXPECT_EQ(before_finalize, after_finalize);
}

// Тест на отсутствие категории (должен бросить исключение при обращении)
TEST_F(CategoricalAccumulatorTest, AccessNonExistentCategoryThrows) {
    metric::MetricResult result{"existing", 1};
    accumulator.Accumulate(result);

    const auto &categories = accumulator.Get();
    EXPECT_THROW(categories.at("non_existent"), std::out_of_range);
}

// Тест проверки неизменяемости возвращаемой ссылки
TEST_F(CategoricalAccumulatorTest, GetReturnsConstReference) {
    metric::MetricResult result{"test", 1};
    accumulator.Accumulate(result);

    const auto &categories1 = accumulator.Get();
    const auto &categories2 = accumulator.Get();

    // Проверяем, что возвращается ссылка на один и тот же объект
    EXPECT_EQ(&categories1, &categories2);
}

}  // namespace analyser::metric_accumulator::metric_accumulator_impl::test
