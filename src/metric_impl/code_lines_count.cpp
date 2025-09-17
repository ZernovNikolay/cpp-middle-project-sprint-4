#include "metric_impl/code_lines_count.hpp"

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

#include <regex>
#include <set>
#include <unordered_set>

namespace analyser::metric::metric_impl {

int CodeLinesCountMetric::count_code_lines_from_ast(const std::string &ast_output) const {

    std::unordered_set<int> code_lines;
    std::istringstream ast_stream(ast_output);
    std::string line;

    std::regex range_regex(R"(\[(\d+),\s*\d+\])");  // Только отдельные позиции
    std::smatch matches;

    while (std::getline(ast_stream, line)) {
        if (line.find("comment") != std::string::npos)
            continue;

        std::string::const_iterator search_start(line.cbegin());
        while (std::regex_search(search_start, line.cend(), matches, range_regex)) {
            if (matches.size() >= 2) {
                try {
                    int line_num = std::stoi(matches[1].str());
                    code_lines.insert(line_num);
                } catch (const std::exception &) {
                }
            }
            search_start = matches.suffix().first;
        }
    }

    return code_lines.size();
}

MetricResult::ValueType CodeLinesCountMetric::CalculateImpl(const function::Function &function) const {
    return count_code_lines_from_ast(function.ast);
}

}  // namespace analyser::metric::metric_impl
