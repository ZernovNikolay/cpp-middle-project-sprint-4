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

#include "metric.hpp"

namespace rv = std::ranges::views;
namespace rs = std::ranges;

namespace analyser::metric_accumulator {

struct IAccumulator {
    virtual void Accumulate(const metric::MetricResult &metric_result) = 0;
    virtual void Finalize() = 0;
    virtual void Reset() = 0;
    virtual ~IAccumulator() = default;

protected:
    bool is_finalized = false;
};

struct MetricsAccumulator {
    template <typename Accumulator>
    void RegisterAccumulator(const std::string &metric_name, std::unique_ptr<Accumulator> acc) {

        auto it = std::find_if(accumulators.begin(), accumulators.end(),
                               [&metric_name](const auto &pair) { return pair.first == metric_name; });

        if (it == accumulators.end()) {
            accumulators.push_back({metric_name, std::move(acc)});
        }
    }

    template <typename Accumulator>
    const Accumulator &GetFinalizedAccumulator(const std::string &metric_name) const {

        auto it = std::find_if(accumulators.begin(), accumulators.end(),
                               [&metric_name](const auto &pair) { return pair.first == metric_name; });

        if (it == accumulators.end()) {
            throw std::runtime_error("Accumulator not found: " + metric_name);
        }

        it->second->Finalize();

        Accumulator *derived_ptr = dynamic_cast<Accumulator *>(it->second.get());
        if (!derived_ptr) {
            throw std::runtime_error("Invalid accumulator type for: " + metric_name);
        }

        /*
        // Убеждаемся, что данные финализированы
        if (!it->second->is_finalized) {
            throw std::runtime_error("Accumulator not finalized: " + metric_name);
        }*/

        return *derived_ptr;
    }

    void AccumulateNextFunctionResults(const std::vector<metric::MetricResult> &metric_results) const;

    void ResetAccumulators() const;

private:
    // аккумуляторов мало, поэтому вектор
    std::vector<std::pair<std::string, std::unique_ptr<IAccumulator>>> accumulators;
};

}  // namespace analyser::metric_accumulator
