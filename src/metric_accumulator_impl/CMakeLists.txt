set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Сначала создаем библиотеку с реализацией аккумуляторов
add_library(metric_accumulator_impl
    average_accumulator.cpp      # файл реализации AverageAccumulator
    categorical_accumulator.cpp  # файл реализации CategoricalAccumulator
    sum_average_accumulator.cpp  # файл реализации SumAverageAccumulator
)

# Затем создаем тесты
set(target metric_accumulator_test)

add_executable(${target}
    tests/average_accumulator.cpp
    tests/categorical_accumulator.cpp
    tests/sum_average_accumulator.cpp
)

# Линкуем тесты с библиотекой реализации
target_link_libraries(${target}
    PRIVATE
        GTest::GTest
        GTest::Main
        metric_accumulator_impl  # ← ваша библиотека с реализацией
        metric_accumulator       # ← если это интерфейсы
        function
        file
)

add_test(NAME ${target} COMMAND ${target})