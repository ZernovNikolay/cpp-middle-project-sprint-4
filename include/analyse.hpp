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

#include "file.hpp"
#include "function.hpp"
#include "metric.hpp"
#include "metric_accumulator.hpp"

namespace analyser {

namespace rv = std::ranges::views;
namespace rs = std::ranges;

auto AnalyseFunctions(const std::vector<std::string> &files,
                      const analyser::metric::MetricExtractor &metric_extractor) {

    // 1. Создаем File объекты из имен файлов
    auto file_objects =
        files | rv::transform([](const std::string &filename) { return analyser::file::File(filename); });

    // 2. Для каждого файла извлекаем функции и объединяем в один список
    analyser::function::FunctionExtractor func_extractor;
    auto all_functions =
        file_objects |
        rv::transform([&func_extractor](const analyser::file::File &file) { return func_extractor.Get(file); }) |
        rv::join;  // "Разворачиваем" vector<vector<Function>> в последовательность
                   // Function

    // 3. Для каждой функции вычисляем метрики и создаем пары
    auto result = all_functions | rv::transform([&metric_extractor](const analyser::function::Function &func) {
                      auto metrics = metric_extractor.Get(func);
                      return std::make_pair(func, std::move(metrics));
                  }) |
                  rs::to<std::vector>();

    return result;
}

// результат вычисления предыдущей функции
// vector(pair(func, MetricsResults))
std::vector<std::vector<std::pair<function::Function, metric::MetricResults>>> SplitByClasses(const auto &analysis) {

    return analysis | std::views::filter([](const auto &pair) { return pair.first.class_name.has_value(); }) |
           std::views::transform([](const auto &pair) { return pair; }) |
           std::views::chunk_by([](const auto &a, const auto &b) { return a.first.class_name == b.first.class_name; }) |
           std::views::transform([](auto chunk) { return chunk | std::ranges::to<std::vector>(); }) |
           std::ranges::to<std::vector>();
}

// результат вычисления предыдущей функции
// vector(pair(func, MetricsResults))
auto SplitByFiles(const auto &analysis) {
    // здесь ваш код

    return analysis | std::views::transform([](const auto &pair) { return pair; }) |
           std::views::chunk_by([](const auto &a, const auto &b) { return a.first.filename == b.first.filename; }) |
           std::views::transform([](auto chunk) { return chunk | std::ranges::to<std::vector>(); }) |
           std::ranges::to<std::vector>();
}

void AccumulateFunctionAnalysis(
    const std::vector<std::pair<analyser::function::Function, analyser::metric::MetricResults>> &analysis,
    analyser::metric_accumulator::MetricsAccumulator &accumulator) {
    // здесь ваш код

    accumulator.ResetAccumulators();

    std::ranges::for_each(analysis,
                          [&accumulator](const auto &p) { accumulator.AccumulateNextFunctionResults(p.second); });
}

}  // namespace analyser
