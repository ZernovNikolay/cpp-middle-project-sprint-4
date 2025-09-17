#include "metric_impl/cyclomatic_complexity.hpp"

#include <unistd.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <functional>
#include <iostream>
#include <ranges>
#include <sstream>
#include <string>
#include <variant>
#include <vector>

namespace analyser::metric::metric_impl {

// здесь ваш код

MetricResult::ValueType CyclomaticComplexityMetric::CalculateImpl(const function::Function &function) const {
    int complexity = 1;
    std::istringstream ast_stream(function.ast);
    std::string line;

    // Ищем конкретные AST-ноды, а не подстроки
    const std::vector<std::string> complexity_nodes = {
        "(if_statement",  "(elif_clause",      "(else_clause",           "(while_statement", "(for_statement",
        "(try_statement", "(except_clause",    "(catch_clause",          "(finally_clause",  "(match_statement",
        "(case_clause",   "(assert_statement", "(conditional_expression"};

    while (std::getline(ast_stream, line)) {
        if (std::ranges::any_of(complexity_nodes, [&line](const auto &node) {
                // Ищем именно начало ноды в скобках
                return line.find(node) == 0 || line.find(" " + node) != std::string::npos;
            })) {
            complexity++;
        }
    }

    return complexity;
}

}  // namespace analyser::metric::metric_impl
