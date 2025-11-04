#include <catch2/catch_test_macros.hpp>
#include "point.hpp"
#include <cmath>

TEST_CASE("Point: Konstruktoren") {
    SECTION("Init mit Werten") {
        Point p{2, 3};
        REQUIRE(p.x == 2);
        REQUIRE(p.y == 3);
    }
    SECTION("Default-Konstruktor") {
        Point p;
        REQUIRE(p.x == 0);
        REQUIRE(p.y == 0);
    }
}

TEST_CASE("Point: move verschiebt relativ und ist assoziativ") {
    SECTION("Einfache Verschiebung") {
        Point p{1, 1};
        p.move(2, -3);
        REQUIRE(p.x == 3);
        REQUIRE(p.y == -2);
    }
    SECTION("Mehrere Moves addieren sich") {
        Point p{0, 0};
        p.move(1, 2);
        p.move(3, -1);
        REQUIRE(p.x == 4);
        REQUIRE(p.y == 1);
    }
}

TEST_CASE("Point: distance_to – euklidisch & robust") {
    Point a{0, 0};
    Point b{3, 4};
    REQUIRE( std::fabs(a.distance_to(b) - 5.0) <= 1e-12 );
    REQUIRE( std::fabs(b.distance_to(a) - 5.0) <= 1e-12 );
    REQUIRE( std::fabs(a.distance_to(a) - 0.0) <= 1e-12 );
}

TEST_CASE("Point: Edge cases and properties") {
    SECTION("Large coordinates don't overflow in distance") {
        Point p1{1000000, -1000000};
        Point p2{-1000000, 1000000};
        double d = p1.distance_to(p2);
        // distance should be positive and finite
        REQUIRE(d > 0.0);
        REQUIRE(std::isfinite(d));
    }

    SECTION("Dreiecksungleichung") {
        Point a{0,0};
        Point b{3,4};
        Point c{6,8};
        double ac = a.distance_to(c);
        double ab = a.distance_to(b);
        double bc = b.distance_to(c);
        REQUIRE( ac <= ab + bc + 1e-12 );
    }

    SECTION("Stabilität bei vielen aufeinanderfolgenden moves") {
        Point p{0,0};
        for (int i = 0; i < 1000; ++i) p.move(1, -1);
        REQUIRE(p.x == 1000);
        REQUIRE(p.y == -1000);
    }
}
