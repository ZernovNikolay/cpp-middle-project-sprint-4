#pragma once
#include <unistd.h>

#include <algorithm>
#include <any>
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

#include "function.hpp"

namespace fs = std::filesystem;
namespace rv = std::ranges::views;
namespace rs = std::ranges;

namespace analyser::metric {

struct MetricResult {
    using ValueType = int;
    // using ValueType = std::variant<int, std::string>; // если захотите
    // реализовывать метрику naming style
    std::string metric_name;  // Название метрики
    ValueType value;          // Значение метрики

    bool operator==(const MetricResult &other) const {
        return metric_name == other.metric_name && value == other.value;
    }
};

struct IMetric {

    virtual ~IMetric() = default;
    MetricResult Calculate(const function::Function &f) const {
        return MetricResult{.metric_name = Name(), .value = CalculateImpl(f)};
    }

protected:
    virtual MetricResult::ValueType CalculateImpl(const function::Function &f) const = 0;
    virtual std::string Name() const = 0;
};

using IMetric_ptr = std::unique_ptr<IMetric>;
using MetricResults = std::vector<MetricResult>;

struct MetricExtractor {
    void RegisterMetric(IMetric_ptr metric);

    MetricResults Get(const function::Function &func) const;
    std::vector<IMetric_ptr> metrics;
};

}  // namespace analyser::metric
