#include <fmt/format.h>

void changeValueByParameter(int value) {
    value = 99;
    fmt::print("Wert in changeValueByParameter: {}\n", value);
}

void changeValueByReference(int& ref) {
    ref = 77;
    fmt::print("Wert in changeValueByReference: {}\n", ref);
}
#include <fmt/chrono.h>
#include <fmt/format.h>

#include "config.h"

auto main(int argc, char **argv) -> int
{

    /**
     * The {fmt} lib is a cross platform library for printing and formatting text
     * it is much more convenient than std::cout and printf
     * More info at https://fmt.dev/latest/api.html
     */
    fmt::print("Hello, {}!\n", tfe24::PROJECT_NAME);

    int y = 5;
    fmt::print("Vor changeValueByParameter: {}\n", y);
    changeValueByParameter(y);
    fmt::print("Nach changeValueByParameter: {}\n", y);
    fmt::print("Vor changeValueByReference: {}\n", y);
    changeValueByReference(y);
    fmt::print("Nach changeValueByReference: {}\n", y);


    return 0; /* exit gracefully*/
}
