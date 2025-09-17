#include <memory>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <print>
#include <ranges>
#include <sstream>
#include <string>
#include <variant>
#include <vector>

#include "analyse.hpp"
#include "cmd_options.hpp"
#include "file.hpp"
#include "function.hpp"
#include "metric.hpp"
#include "metric_accumulator.hpp"
#include "metric_accumulator_impl/accumulators.hpp"
#include "metric_accumulator_impl/average_accumulator.hpp"
#include "metric_impl/cyclomatic_complexity.hpp"
#include "metric_impl/metrics.hpp"

void PrintAnalysisResults(const auto &results) {
  std::ranges::for_each(results, [](const auto &pair) {
    const auto &[func, metrics] = pair;
    std::cout << func.filename;

    if (func.class_name.has_value() && !func.class_name->empty()) {
      std::cout << "::" << func.class_name.value();
    }

    std::cout << "::" << func.name << ": \n";

    std::ranges::for_each(metrics, [](const auto &metric) {
      std::cout << "    " << metric.metric_name << ": " << metric.value << "\n";
    });

    std::cout << "\n";
  });
}

int main(int argc, char *argv[]) {
  analyser::cmd::ProgramOptions options;
  options.Parse(argc, argv);
  auto &files = options.GetFiles();
  // распарсите входные параметры

  analyser::metric::MetricExtractor metric_extractor;

  metric_extractor.RegisterMetric(
      std::make_unique<analyser::metric::metric_impl::CodeLinesCountMetric>());
  metric_extractor.RegisterMetric(
      std::make_unique<
          analyser::metric::metric_impl::CyclomaticComplexityMetric>());
  metric_extractor.RegisterMetric(
      std::make_unique<analyser::metric::metric_impl::CountParametersMetric>());
  // зарегистрируйте метрики в metric_extractor

  auto analyser_result = analyser::AnalyseFunctions(files, metric_extractor);
  PrintAnalysisResults(analyser_result);

  // выведете результаты анализа на консоль

  //////////////////////////////////////////////
  // Абсолютно непонятны дальнейшие шаги. Файл имеет несколько классов, у
  // который несколько функцих, у которых несколько метрик Что является
  // подмножеством для AccumulateFunctionAnalysis? Мне необходимо после
  // SplitBy... подавать в несколько аккумуляторов? Сначала в Categoricl ->
  // затем получить из него результаты и каждый результат в SumAverage Или
  // как-то иначе? Поясните пожалуйста суть работы с MetricAccumulator

  //////////////////////////////////////////////

  analyser::metric_accumulator::MetricsAccumulator accumulator;
  accumulator.RegisterAccumulator<analyser::metric_accumulator::IAccumulator>(
      "Average value",
      std::make_unique<analyser::metric_accumulator::metric_accumulator_impl::
                           AverageAccumulator>());
  accumulator.RegisterAccumulator<analyser::metric_accumulator::IAccumulator>(
      "Categorical value",
      std::make_unique<analyser::metric_accumulator::metric_accumulator_impl::
                           CategoricalAccumulator>());
  accumulator.RegisterAccumulator<analyser::metric_accumulator::IAccumulator>(
      "Sum & Average value",
      std::make_unique<analyser::metric_accumulator::metric_accumulator_impl::
                           SumAverageAccumulator>());

  auto t1 = analyser::SplitByFiles(analyser_result);

  // analyser::AccumulateFunctionAnalysis(t1, accumulator);

  // запустите analyser::AccumulateFunctionAnalysis для каждого подмножества
  // результатов метрик выведете результаты на консоль

  std::vector<std::vector<
      std::pair<analyser::function::Function, analyser::metric::MetricResults>>>
      t2 = analyser::SplitByClasses(analyser_result);
  accumulator.ResetAccumulators();

  std::ranges::for_each(
      t2,
      [&](const std::vector<std::pair<analyser::function::Function,
                                      analyser::metric::MetricResults>> &vec) {
        analyser::AccumulateFunctionAnalysis(vec, accumulator);
        auto y = accumulator.GetFinalizedAccumulator<
            analyser::metric_accumulator::metric_accumulator_impl::
                AverageAccumulator>("Average value");
        std::cout << y.Get() << std::endl;
        accumulator.ResetAccumulators();
      });

  // analyser::AccumulateFunctionAnalysis(t2, accumulator);

  // accumulator.GetFinalizedAccumulator<std::unique_ptr<analyser::metric_accumulator::IAccumulator>>("Average
  // value");

  // запустите analyser::AccumulateFunctionAnalysis для каждого подмножества
  // результатов метрик выведете результаты на консоль

  std::cout << "Hello, world!" << std::endl;

  return 0;
}
