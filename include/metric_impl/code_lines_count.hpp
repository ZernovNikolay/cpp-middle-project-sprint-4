#pragma once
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

#include "metric.hpp"

namespace analyser::metric::metric_impl {

struct CodeLinesCountMetric final : IMetric {
    // здесь ваш код

protected:
    virtual MetricResult::ValueType CalculateImpl(const function::Function &f) const override;
    virtual std::string Name() const override { return std::string("Count strings of code without comments"); }

private:
    int count_code_lines_from_ast(const std::string &ast_output) const;
};

}  // namespace analyser::metric::metric_impl
