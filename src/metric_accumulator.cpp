#include "metric_accumulator.hpp"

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

namespace analyser::metric_accumulator {

void MetricsAccumulator::AccumulateNextFunctionResults(const std::vector<metric::MetricResult> &metric_results) const {

    for (const auto &acc : accumulators) {
        for (const auto &metric : metric_results) {
            acc.second->Accumulate(metric);
        }
    }
}

void MetricsAccumulator::ResetAccumulators() const {
    for (const auto &acc : accumulators) {
        acc.second->Reset();
    }
}

}  // namespace analyser::metric_accumulator
