#include "GameCore/Player/Districts/Production.hpp"
#include "GameEffects/Effects/Culture.hpp"
#include "CivicsFixture.hpp"
#include "GameCore/City/BuildQueue.hpp"

#include <array>
#include <stdexcept>

namespace {

using namespace Simulation::Civics;

void Check(bool value, const char* message) {
    if (!value) {
        throw std::runtime_error(message);
    }
}

void CheckCultureBombEffects() {
    GameCore::Player::Culture player{Example()};
    GameEffects::Effects::AddCultureBombTrigger effect;
    Check(effect.Initialize({4, 3, 2, false}) && effect.Apply(player) &&
          player.culture_bomb_triggers == std::vector<CultureBombTrigger>{{4,-1,-1,false}},
          "building wins over both other types");
    Check(!effect.SupportsRemove() && !effect.Remove(player) && player.IsBuildingCultureBombTrigger(4),
          "single triggers cannot be removed by the effect");
    Check(effect.Initialize({-1, 3, 2, false}) && effect.Apply(player) &&
          player.culture_bomb_triggers.back() == CultureBombTrigger{-1,3,-1,false},
          "district before improvement");
    Check(effect.Initialize({-1, -1, 2}) && effect.Apply(player) &&
          player.culture_bomb_triggers.back() == CultureBombTrigger{-1,-1,2,true},
          "improvement defaults to capture");
    Check(effect.Initialize() && effect.trigger == CultureBombTrigger{} &&
          effect.Apply(player) && player.culture_bomb_triggers.size() == 3,
          "absent definitions reset the effect and succeed without adding a row");

    std::array<Simulation::ZoningDefinition,5> rows{};
    rows[0].city_center = true;
    rows[2].internal = true;
    rows[4].present = false;
    GameEffects::Effects::AllDistrictsCultureBomb all;
    Check(all.Initialize() && all.Apply(player, {}) && all.Apply(player, rows) && all.Apply(player, rows),
          "apply all districts twice in collection order");
    const auto before = player.culture_bomb_triggers;
    Check(before.size() == 7 && before[3] == CultureBombTrigger{-1,1,-1,true} &&
          before[4] == CultureBombTrigger{-1,3,-1,true} && before[3] == before[5] && before[4] == before[6],
          "skip city center, internal and absent rows without filtering replacements");
    Check(all.Remove(player, rows) && player.culture_bomb_triggers ==
          std::vector<CultureBombTrigger>(before.begin(), before.begin() + 5),
          "one removal per eligible type leaves false capture and duplicates");
    rows[1].internal = true;
    Check(all.Remove(player, rows) && all.Remove(player, rows) && player.culture_bomb_triggers.size() == 4 &&
          player.culture_bomb_triggers.back() == before[3], "removal consults current definition flags");
}

} // namespace

int main() {
    CheckCultureBombEffects();
}

// XP2 test 0x2468ff0 AddCultureBombTrigger::AddCultureBombTrigger
// XP2 test 0x2616910 AllDistrictsCultureBomb::AllDistrictsCultureBomb
