#include "GameCore/Rules/Functions.hpp"

#include <array>
#include <iostream>
#include <stdexcept>

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

} // namespace

int main() {
    try {
        using GameCore::FixedPoint;
        using GameCore::FixedPointBufferVector;

        std::array<FixedPoint, 4> buf1{FixedPoint(1.5f), FixedPoint(-2), FixedPoint::FromRaw(128), FixedPoint(9)};
        std::array<FixedPoint, 2> buf2{FixedPoint(2.25f), FixedPoint(5)};
        std::array<FixedPoint, 4> out_buf{FixedPoint(10), FixedPoint(20), FixedPoint(30), FixedPoint(40)};

        FixedPointBufferVector a(buf1, 4);
        FixedPointBufferVector b(buf2, 2);
        FixedPointBufferVector empty;

        GameCore::Rules::Add(nullptr, empty, b);
        GameCore::Rules::Add(nullptr, a, empty);

        FixedPointBufferVector out_small(out_buf, 1);
        GameCore::Rules::Add(&out_small, a, b);
        check(out_small.size() == 2 && out_small[0] == FixedPoint(3.75f) && out_small[1] == FixedPoint(3),
              "grows paOut to min(a.size(), b.size()) and sums fixed-point elements");

        FixedPointBufferVector out_large(out_buf, 4);
        out_large[2] = FixedPoint(77);
        out_large[3] = FixedPoint(88);
        GameCore::Rules::Add(&out_large, b, a);
        check(out_large.size() == 4 && out_large[0] == FixedPoint(3.75f) &&
                  out_large[1] == FixedPoint(3) && out_large[2] == FixedPoint(77) &&
                  out_large[3] == FixedPoint(88),
              "preserves trailing elements when paOut is already larger");

        GameCore::Rules::Add(&a, a, b);
        check(a.size() == 4 && a[0] == FixedPoint(3.75f) && a[1] == FixedPoint(3) &&
                  a[2] == FixedPoint::FromRaw(128) && a[3] == FixedPoint(9),
              "in-place aliased add");

        std::array<FixedPoint, 1> tiny_buf{};
        FixedPointBufferVector tiny(tiny_buf, 0);
        bool threw = false;
        try {
            GameCore::Rules::Add(&tiny, a, b);
        } catch (const std::length_error&) {
            threw = true;
        }
        check(threw, "rejects output buffer smaller than required count");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
