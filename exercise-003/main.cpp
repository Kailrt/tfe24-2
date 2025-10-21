#include <fmt/chrono.h>
#include <fmt/format.h>

#include "CLI/CLI.hpp"
#include "config.h"
#include <vector>
#include <random>
#include <algorithm>
#include <chrono>

auto main(int argc, char **argv) -> int
{
    /**
     * CLI11 is a command line parser to add command line options
     * More info at https://github.com/CLIUtils/CLI11#usage
     */
    CLI::App app{PROJECT_NAME};
    app.set_version_flag("-V,--version", fmt::format("{} {}", PROJECT_VER, PROJECT_BUILD_DATE));

    /**
     * The {fmt} lib is a cross platform library for printing and formatting text
     * it is much more convenient than std::cout and printf
     * More info at https://fmt.dev/latest/api.html
     */
    fmt::print("Hello, {}!\n", app.get_name());

    int count = 20;
    app.add_option("-c,--count", count, "Number of random elements")->check(CLI::PositiveNumber);

    try
    {
        app.parse(argc, argv);
    }
    catch (const CLI::ParseError &e)
    {
        return app.exit(e);
    }

    std::vector<int> v(static_cast<std::size_t>(count));

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 100);

    for (auto &val : v)
    {
        val = dist(gen);
    }

    auto print_vector = [](const std::vector<int> &vec) {
        fmt::print("[");
        bool first = true;
        for (const auto &e : vec)
        {
            if (!first)
                fmt::print(", ");
            else
                first = false;
            fmt::print("{}", e);
        }
        fmt::print("]\n");
    };

    fmt::print("Unsortierter Vektor (count={}):\n", count);
    print_vector(v);

    auto start = std::chrono::system_clock::now();
    std::sort(v.begin(), v.end());
    auto end = std::chrono::system_clock::now();

    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    fmt::print("Sortierter Vektor:\n");
    print_vector(v);
    fmt::print("Elapsed time: {} ms\n", elapsed.count());

    return 0; /* exit gracefudlly*/
}
