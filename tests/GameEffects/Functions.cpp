#include "GameEffects/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

namespace Modifiers = Simulation::Modifiers;
#include "EffectOwnerFixture.hpp"

#include <cstdint>
#include <functional>
#include <stdexcept>
#include <string>
#include <tuple>

namespace {

template<class T>
std::uint64_t expected_combine(std::uint64_t seed, const T& v) {
    return seed ^ (std::hash<T>{}(v) + 0x9e3779b9u + (seed << 6) + (seed >> 2));
}

} // namespace

void test_game_effects_functions() {
    using GameEffects::SubRequirementState;
    check(std::string(GameEffects::SubRequirementStateIcon(SubRequirementState{0})) == "[ICON_Bolt]" &&
          std::string(GameEffects::SubRequirementStateIcon(SubRequirementState{1})) == "[ICON_Checkmark]" &&
          std::string(GameEffects::SubRequirementStateIcon(SubRequirementState{2})) == "[ICON_CheckSuccess]" &&
          std::string(GameEffects::SubRequirementStateIcon(SubRequirementState{3})) == "[ICON_CheckFail]" &&
          GameEffects::SubRequirementStateIcon(SubRequirementState{-1}) == nullptr &&
          GameEffects::SubRequirementStateIcon(SubRequirementState{4}) == nullptr,
          "SubRequirementStateIcon maps 0..3 and returns null out of range");

    const auto beliefRef = GameEffects::MakeBeliefReference(
        GameCore::PlayerTypes{3}, GameCore::ReligionTypes{5}, GameCore::BeliefTypes{9});
    check(std::get<0>(beliefRef) == GameCore::BeliefTypes{9} &&
          std::get<0>(std::get<1>(beliefRef)) == GameCore::PlayerTypes{3} &&
          std::get<1>(std::get<1>(beliefRef)) == GameCore::ReligionTypes{5},
          "MakeBeliefReference packs belief, player, religion");

    std::uint64_t seedSingle = 0x123456789abcdef0ULL;
    const unsigned int u = 42u;
    GameEffects::MakeHash(seedSingle, u);
    check(seedSingle == expected_combine(0x123456789abcdef0ULL, u), "single-arg MakeHash");

    std::uint64_t seedMulti = 0;
    const int i = -17;
    GameEffects::MakeHash(seedMulti, i, u);
    const auto expectedMulti = expected_combine(expected_combine(0, i), u);
    check(seedMulti == expectedMulti, "variadic MakeHash matches sequential mixing");

    OwnerFixture fixture;
    auto* city = &fixture.city;
    auto* district = fixture.district.native;
    check(GameEffects::MakeCityReference(city) == city && GameEffects::MakeDistrictReference(district) == district,
          "pointer converters retain native identity");
    fixture.game.players[1].id = 1;
    const auto alliance = GameEffects::MakeAllianceReference(&fixture.game.players[1], &fixture.game.players[0],
                                                             GameCore::AllianceTypes{3});
    check(alliance == GameEffects::AllianceReference{GameCore::PlayerTypes{1}, GameCore::PlayerTypes{0},
                                                     GameCore::AllianceTypes{3}}, "alliance keeps participant order");
}
