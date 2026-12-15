#include "GrowthProductFixture.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Player/CultureRows.hpp"
#include "GameEffects/Effects/Culture.hpp"

#include <stdexcept>

namespace {
using Simulation::Test::CultureRows::Trigger;

void Check(bool value, const char* message) {
    if (!value) {
        throw std::runtime_error(message);
    }
}

void CheckCultureBombEffects() {
    using namespace GameCore::Definition;
    using namespace GameCore::Definitions;
    using Simulation::Test::AddGrowthDefinition;
    Simulation::Test::PlayerAmountFixture live;
    auto& player = *live.game.players[0].EditCulture();
    AddGrowthDefinition(GetBuildingDefinitions(), 4, &Building::SetBuildingType, "B");
    AddGrowthDefinition(GetImprovementDefinitions(), 2, &Improvement::SetImprovementType, "I");
    auto all = Simulation::Test::CreateGrowthProduct<GameEffects::Effects::AllDistrictsCultureBomb>(live, {});
    Check(all->Apply(live.recipient, 0) && player.culture_bomb_triggers.empty(), "empty district collection");
    auto add = [&](int index, const char* type) -> District& {
        return AddGrowthDefinition(GetDistrictDefinitions(), index, &District::SetDistrictType, type);
    };
    add(0, "CENTER").SetIsCityCenter(true);
    auto& eligible = add(1, "A");
    add(2, "INTERNAL").SetIsInternalOnly(true);
    add(3, "D");
    auto effect = Simulation::Test::CreateGrowthProduct<GameEffects::Effects::AddCultureBombTrigger>(
        live, {{"BuildingType", "B"}, {"DistrictType", "D"}, {"ImprovementType", "I"}, {"CaptureOwnedTerritory", "false"}});
    Check(effect->Apply(live.recipient, 0) &&
          player.culture_bomb_triggers == eastl::vector<GameCore::Player::CultureBombTrigger>{Trigger(4, -1, -1, false)},
          "building wins over both other types");
    Check(!effect->SupportsRemove() && !effect->Remove(live.recipient, 0) && player.IsBuildingCultureBombTrigger(4),
          "single triggers cannot be removed by the effect");
    live.definition->arguments = {{"DistrictType", "D"}, {"ImprovementType", "I"}, {"CaptureOwnedTerritory", "false"}};
    Check(effect->Initialize(live.params) && effect->Apply(live.recipient, 0) &&
          player.culture_bomb_triggers.back() == Trigger(-1, 3, -1, false),
          "district before improvement");
    live.definition->arguments = {{"ImprovementType", "I"}};
    Check(effect->Initialize(live.params) && effect->Apply(live.recipient, 0) &&
          player.culture_bomb_triggers.back() == Trigger(-1, -1, 2, true),
          "improvement defaults to capture");
    live.definition->arguments = {{"BuildingType", "UNKNOWN"}};
    Check(effect->Initialize(live.params) && effect->Apply(live.recipient, 0) && player.culture_bomb_triggers.size() == 3,
          "absent definitions reset the effect and succeed without adding a row");

    Check(all->Apply(live.recipient, 0) && all->Apply(live.recipient, 0),
          "apply all districts twice in collection order");
    const auto before = player.culture_bomb_triggers;
    Check(before.size() == 7 && before[3] == Trigger(-1, 1, -1, true) &&
          before[4] == Trigger(-1, 3, -1, true) && before[3] == before[5] && before[4] == before[6],
          "skip city center and internal rows without filtering replacements");
    Check(all->Remove(live.recipient, 0) && player.culture_bomb_triggers ==
          eastl::vector<GameCore::Player::CultureBombTrigger>(before.begin(), before.begin() + 5),
          "one removal per eligible type leaves false capture and duplicates");
    eligible.SetIsInternalOnly(true);
    Check(all->Remove(live.recipient, 0) && all->Remove(live.recipient, 0) && player.culture_bomb_triggers.size() == 4 &&
          player.culture_bomb_triggers.back() == before[3], "removal consults current definition flags");
}

} // namespace

int main() {
    CheckCultureBombEffects();
}
