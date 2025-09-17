#include "metric_impl/code_lines_count.hpp"
#include "metric.hpp"

#include <gtest/gtest.h>

namespace analyser::metric::metric_impl {

// здесь ваш код

class CodeLinesMetricTest : public ::testing::Test {

public:
    using Metrics = std::vector<analyser::metric::MetricResult>;
    using MetricsValue = std::vector<analyser::metric::MetricResult::ValueType>;

    void CheckMetrics(const std::string &file_name,
                      const std::vector<analyser::metric::MetricResult::ValueType> &right_result) {

        std::ranges::for_each(std::views::enumerate(std::views::zip(Calculate(file_name), right_result)),
                              [](const auto &indexed_pair) {
                                  const auto &[index, pair] = indexed_pair;
                                  const auto &[metric, metric_lib] = pair;

                                  EXPECT_EQ(metric.metric_name, "Count strings of code without comments")
                                      << "Wrong name: have to be \"Count strings of "
                                         "code without comments\"";
                                  EXPECT_EQ(metric.value, metric_lib) << "Mismatch at index " << index;
                              });
    }

    Metrics Calculate(const std::string &file_name) {

        return extractor.Get(analyser::file::File(file_name)) |
               rv::transform([&](const analyser::function::Function &func) { return tested_metric.Calculate(func); }) |
               rs::to<Metrics>();
    }

    CodeLinesCountMetric tested_metric;
    analyser::function::FunctionExtractor extractor;
};

TEST_F(CodeLinesMetricTest, TEST_comments_py) {

    std::string file_name = "../src/metric_impl/tests/files/comments.py";
    MetricsValue right_result = {4};

    CheckMetrics(file_name, right_result);
}

TEST_F(CodeLinesMetricTest, TEST_exceptions_py) {

    std::string file_name = "../src/metric_impl/tests/files/exceptions.py";
    MetricsValue right_result = {8};

    CheckMetrics(file_name, right_result);
}

TEST_F(CodeLinesMetricTest, TEST_if_py) {

    std::string file_name = "../src/metric_impl/tests/files/if.py";
    MetricsValue right_result = {4};

    CheckMetrics(file_name, right_result);
}

TEST_F(CodeLinesMetricTest, TEST_loops_py) {

    std::string file_name = "../src/metric_impl/tests/files/loops.py";
    MetricsValue right_result = {7};

    CheckMetrics(file_name, right_result);
}

TEST_F(CodeLinesMetricTest, TEST_many_lines_py) {

    std::string file_name = "../src/metric_impl/tests/files/many_lines.py";
    MetricsValue right_result = {12};

    CheckMetrics(file_name, right_result);
}

TEST_F(CodeLinesMetricTest, TEST_many_parameters_py) {

    std::string file_name = "../src/metric_impl/tests/files/many_parameters.py";
    MetricsValue right_result = {2};

    CheckMetrics(file_name, right_result);
}

TEST_F(CodeLinesMetricTest, TEST_match_case_py) {

    std::string file_name = "../src/metric_impl/tests/files/match_case.py";
    MetricsValue right_result = {8};

    CheckMetrics(file_name, right_result);
}

TEST_F(CodeLinesMetricTest, TEST_nested_if_py) {

    std::string file_name = "../src/metric_impl/tests/files/nested_if.py";
    MetricsValue right_result = {9};

    CheckMetrics(file_name, right_result);
}

TEST_F(CodeLinesMetricTest, TEST_simple_py) {

    std::string file_name = "../src/metric_impl/tests/files/simple.py";
    MetricsValue right_result = {6};

    CheckMetrics(file_name, right_result);
}

TEST_F(CodeLinesMetricTest, TEST_ternary_py) {

    std::string file_name = "../src/metric_impl/tests/files/ternary.py";
    MetricsValue right_result = {2};

    CheckMetrics(file_name, right_result);
}

}  // namespace analyser::metric::metric_impl
