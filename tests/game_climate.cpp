#include "c6/game_climate.hpp"
#include "c6/unit_activation.hpp"

#include <stdexcept>
#include <utility>

namespace {
using namespace c6;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void resource_records() {
    const ResourceConsumed row{2, 3, -1, 512, 401, -259};
    ResourceConsumed copy{row};
    check(copy == row, "resource copy retains both identifiers and all four Q8 counters");
    copy.turn_amount_q8 = 17;
    ResourceConsumed moved{std::move(copy)};
    check(moved == ResourceConsumed{2, 3, -1, 512, 401, 17} && moved == copy &&
          row.turn_amount_q8 == -259, "resource move copies fixed point values and leaves source intact");

    ResourceClimate fuel;
    fuel.consumed.push_back(row);
    fuel.consumed.push_back(std::move(moved));
    fuel.ResetPlayerTurnResourceConsumption(2);
    check(fuel.consumed[0] == ResourceConsumed{2, 3, -1, 0, 401, 0} &&
          fuel.consumed[1] == fuel.consumed[0] && row.turn_amount_q8 == -259,
          "per-turn reset updates stored records only");
}
} // namespace

int main() {
    resource_records();
}

#if 0 // XP2 scaffold
// GameCore::Game::Climate::CarbonSequestered
// XP2 test 0x2975050
void test_0x2975050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2975050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::NotificationData
// XP2 test 0x2974d30
void test_0x2974d30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2974d30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::OneOffModel
// XP2 test 0x2730d90
void test_0x2730d90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2730d90";
}
// XP2 test 0x2cb74f0
void test_0x2cb74f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2cb74f0";
}
// XP2 test 0x2cb7520
void test_0x2cb7520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2cb7520";
}
// XP2 test 0x2730d20
void test_0x2730d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2730d20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ResourceConsumed
// XP2 test 0x2730940
void test_0x2730940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2730940";
}
// XP2 test 0x273a1a0
void test_0x273a1a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x273a1a0";
}
// XP2 test 0x273a300
void test_0x273a300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x273a300";
}
// XP2 test 0x2974fe0
void test_0x2974fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2974fe0";
}
#endif // XP2 scaffold
