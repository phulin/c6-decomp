#include "GameCore/Game/Climate/ResourceConsumed.hpp"
#include "GameCore/Unit/Activation.hpp"

#include <stdexcept>
#include <utility>

namespace {
using namespace Simulation;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void resource_records() {
    GameCore::Game::Climate::ResourceConsumed blank;
    check(blank.weighted_q8 == 0 && blank.turn_weighted_q8 == 0 &&
          blank.amount_q8 == 0 && blank.turn_amount_q8 == 0, "default resource zeroes all four Q8 counters");

    const GameCore::Game::Climate::ResourceConsumed row{2, 3, -1, 512, 401, -259};
    GameCore::Game::Climate::ResourceConsumed copy{row};
    check(copy == row, "resource copy retains both identifiers and all four Q8 counters");
    copy.turn_amount_q8 = 17;
    GameCore::Game::Climate::ResourceConsumed moved{std::move(copy)};
    check(moved == GameCore::Game::Climate::ResourceConsumed{2, 3, -1, 512, 401, 17} && moved == copy &&
          row.turn_amount_q8 == -259, "resource move copies fixed point values and leaves source intact");

    check(&(blank = row) == &blank && blank == row && &(blank = std::move(copy)) == &blank &&
          blank == moved && copy == moved, "both assignments copy signed Q8 values without rounding");

    ResourceClimate fuel;
    fuel.consumed.push_back(row);
    fuel.consumed.push_back(std::move(moved));
    fuel.ResetPlayerTurnResourceConsumption(2);
    check(fuel.consumed[0] == GameCore::Game::Climate::ResourceConsumed{2, 3, -1, 0, 401, 0} &&
          fuel.consumed[1] == fuel.consumed[0] && row.turn_amount_q8 == -259,
          "per-turn reset updates stored records only");
}
} // namespace

int main() {
    resource_records();
}

// XP2 test 0x2974fe0 ResourceConsumed::toString
