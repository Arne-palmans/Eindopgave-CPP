#include <doctest/doctest.h>

#include <cstdint>
#include <sstream>
#include <string>

#include "MathUtils.h"
#include "RingBuffer.h"
#include "Weapon.h"

using namespace dragonlair;

TEST_CASE("RingBuffer overschrijft het oudste element") {
    RingBuffer<int> buffer(3);
    for (int i = 1; i <= 5; ++i)
        buffer.push(i);

    CHECK(buffer.size() == 3);
    CHECK(buffer.totalPushed() == 5);
    CHECK(buffer.at(0) == 3);
    CHECK(buffer.at(2) == 5);
    CHECK_THROWS_AS(buffer.at(3), std::out_of_range);
    CHECK_THROWS_AS(RingBuffer<int>(0), std::invalid_argument);
}

TEST_CASE("Een gekopieerde RingBuffer staat los van het origineel") {
    RingBuffer<std::string> original(2);
    original.push("a");

    RingBuffer<std::string> copy(original);
    copy.push("b");
    CHECK(original.size() == 1);
    CHECK(copy.size() == 2);

    original = copy;
    RingBuffer<std::string>& same = original;
    original = same;
    CHECK(original.at(1) == "b");
}

TEST_CASE("Hulpfuncties begrenzen hun resultaat") {
    CHECK(saturate<std::uint8_t>(300) == 255);
    CHECK(saturate<std::uint8_t>(-5) == 0);
    CHECK(percentage(30, 120) == 25);
    CHECK(percentage(5, 0) == 0);
}

TEST_CASE("Een wapen toont zijn schade als getal") {
    std::ostringstream output;
    output << Weapon("Longsword", 12, 40);
    CHECK(output.str() == "Longsword (12 damage) - 40 GP");
}
