#include "metric_impl/parameters_count.hpp"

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

#include <regex>

namespace analyser::metric::metric_impl {

MetricResult::ValueType CountParametersMetric::CalculateImpl(const function::Function &f) const {

    std::istringstream ast_stream(f.ast);
    std::string line;

    while (std::getline(ast_stream, line)) {
        if (line.find("parameters: (parameters") != std::string::npos) {
            int count = 0;
            int base_indent = line.find_first_not_of(" ");

            while (std::getline(ast_stream, line)) {
                int current_indent = line.find_first_not_of(" ");
                if (current_indent <= base_indent)
                    break;

                // Считаем любые конструкции параметров на уровне +2
                if (current_indent == base_indent + 2) {
                    count++;
                }
            }
            return count;
        }
    }
    return 0;
};

}  // namespace analyser::metric::metric_impl
