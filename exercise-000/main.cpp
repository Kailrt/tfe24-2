#include <fmt/format.h>

void changeValueByParameter(int value) {
    value = 99;
    fmt::print("Wert in changeValueByParameter: {}\n", value);
}

void changeValueByPointer(int* ptr) {
    *ptr = 77;
    fmt::print("Wert in changeValueByPointer: {}\n", *ptr);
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


    int x = 10;

    int* p = &x;
    
    fmt::print("Wert von x: {}\n", x);
    fmt::print("Adresse von x: {}\n", fmt::ptr(&x));
   
    fmt::print("Wert, auf den p zeigt: {}\n", *p);
    fmt::print("Adresse, die in p gespeichert ist: {}\n", fmt::ptr(p));
   
    *p = 42;
   
    fmt::print("Neuer Wert von x: {}\n", x);
    fmt::print("Neuer Wert, auf den p zeigt: {}\n", *p);

    double* d = new double{3.1415};
    fmt::print("Wert von *d: {}\n", *d);
    fmt::print("Adresse von d: {}\n", fmt::ptr(d));
    delete d;

    
    int y = 5;
    fmt::print("Vor changeValueByParameter: {}\n", y);
    changeValueByParameter(y);
    fmt::print("Nach changeValueByParameter: {}\n", y);
    fmt::print("Vor changeValueByPointer: {}\n", y);
    changeValueByPointer(&y);
    fmt::print("Nach changeValueByPointer: {}\n", y);
    return 0; /* exit gracefully*/
}
