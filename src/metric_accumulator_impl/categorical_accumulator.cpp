#include "metric_accumulator_impl/categorical_accumulator.hpp"

#include <unistd.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <ranges>
#include <sstream>
#include <string>
#include <variant>
#include <vector>

namespace analyser::metric_accumulator::metric_accumulator_impl {

// здесь ваш код

CategoricalAccumulator::~CategoricalAccumulator() = default;

void CategoricalAccumulator::Accumulate(const metric::MetricResult &metric_result) {

    auto [it, inserted] = categories_freq.try_emplace(metric_result.metric_name, metric_result.value);

    if (!inserted) {
        categories_freq.at(metric_result.metric_name) += metric_result.value;
    }
}

void CategoricalAccumulator::Finalize() {}

void CategoricalAccumulator::Reset() { categories_freq.clear(); };

const std::unordered_map<std::string, metric::MetricResult::ValueType> &CategoricalAccumulator::Get() const {
    return categories_freq;
};

}  // namespace analyser::metric_accumulator::metric_accumulator_impl
