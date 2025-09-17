#include "metric_impl/cyclomatic_complexity.hpp"

#include <gtest/gtest.h>

namespace analyser::metric::metric_impl {

// здесь ваш код

class CyclomaticComplexityMetricTest : public ::testing::Test {

public:
    using Metrics = std::vector<analyser::metric::MetricResult>;
    using MetricsValue = std::vector<analyser::metric::MetricResult::ValueType>;

    void CheckMetrics(const std::string &file_name,
                      const std::vector<analyser::metric::MetricResult::ValueType> &right_result) {

        std::ranges::for_each(std::views::enumerate(std::views::zip(Calculate(file_name), right_result)),
                              [](const auto &indexed_pair) {
                                  const auto &[index, pair] = indexed_pair;
                                  const auto &[metric, metric_lib] = pair;

                                  EXPECT_EQ(metric.metric_name, "Cyclomatic complexity of code")
                                      << "Wrong name: have to be \"Cyclomatic complexity of code\"";
                                  EXPECT_EQ(metric.value, metric_lib) << "Mismatch at index " << index;
                              });
    }

    Metrics Calculate(const std::string &file_name) {

        return extractor.Get(analyser::file::File(file_name)) |
               rv::transform([&](const analyser::function::Function &func) { return tested_metric.Calculate(func); }) |
               rs::to<Metrics>();
    }

    CyclomaticComplexityMetric tested_metric;
    analyser::function::FunctionExtractor extractor;
};

TEST_F(CyclomaticComplexityMetricTest, TEST_comments_py) {

    std::string file_name = "../src/metric_impl/tests/files/comments.py";
    MetricsValue right_result = {1};

    CheckMetrics(file_name, right_result);
}

TEST_F(CyclomaticComplexityMetricTest, TEST_exceptions_py) {

    std::string file_name = "../src/metric_impl/tests/files/exceptions.py";
    MetricsValue right_result = {5};

    CheckMetrics(file_name, right_result);
}

TEST_F(CyclomaticComplexityMetricTest, TEST_if_py) {

    std::string file_name = "../src/metric_impl/tests/files/if.py";
    MetricsValue right_result = {2};

    CheckMetrics(file_name, right_result);
}

TEST_F(CyclomaticComplexityMetricTest, TEST_loops_py) {

    std::string file_name = "../src/metric_impl/tests/files/loops.py";
    MetricsValue right_result = {4};

    CheckMetrics(file_name, right_result);
}

TEST_F(CyclomaticComplexityMetricTest, TEST_many_lines_py) {

    std::string file_name = "../src/metric_impl/tests/files/many_lines.py";
    MetricsValue right_result = {2};

    CheckMetrics(file_name, right_result);
}

TEST_F(CyclomaticComplexityMetricTest, TEST_many_parameters_py) {

    std::string file_name = "../src/metric_impl/tests/files/many_parameters.py";
    MetricsValue right_result = {2};

    CheckMetrics(file_name, right_result);
}

TEST_F(CyclomaticComplexityMetricTest, TEST_match_case_py) {

    std::string file_name = "../src/metric_impl/tests/files/match_case.py";
    MetricsValue right_result = {5};

    CheckMetrics(file_name, right_result);
}

TEST_F(CyclomaticComplexityMetricTest, TEST_nested_if_py) {

    std::string file_name = "../src/metric_impl/tests/files/nested_if.py";
    MetricsValue right_result = {6};

    CheckMetrics(file_name, right_result);
}

TEST_F(CyclomaticComplexityMetricTest, TEST_simple_py) {

    std::string file_name = "../src/metric_impl/tests/files/simple.py";
    MetricsValue right_result = {2};

    CheckMetrics(file_name, right_result);
}

TEST_F(CyclomaticComplexityMetricTest, TEST_ternary_py) {

    std::string file_name = "../src/metric_impl/tests/files/ternary.py";
    MetricsValue right_result = {3};

    CheckMetrics(file_name, right_result);
}

}  // namespace analyser::metric::metric_impl
