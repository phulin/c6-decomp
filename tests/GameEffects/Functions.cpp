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

struct TestEventHandler : GameEffects::GameEventHandler {
    using GameEventHandler::GameEventHandler;
    GameCore::City::Instance* lastCity = nullptr;
    GameCore::District::Instance* lastDistrict = nullptr;
    GameEffects::ImprovementReference lastImprovement{};
    std::tuple<GameCore::BeliefTypes, std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes>> lastBelief{};
    std::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> lastAlliance{};

    void OnCity(GameCore::City::Instance* const& c) { lastCity = c; }
    void OnDistrict(GameCore::District::Instance* const& d) { lastDistrict = d; }
    void OnImprovement(const GameEffects::ImprovementReference& ref) { lastImprovement = ref; }
    void OnBelief(const std::tuple<GameCore::BeliefTypes, std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes>>& b) {
        lastBelief = b;
    }
    void OnAlliance(const std::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes>& a) {
        lastAlliance = a;
    }
};

GameCore::City::Instance* identity_city(GameCore::City::Instance* c) { return c; }
GameCore::District::Instance* identity_district(GameCore::District::Instance* d) { return d; }

GameEffects::ImprovementReference make_improvement(
    GameCore::Map::Plot::Instance*, const GameCore::ImprovementInitializationParameters& params) {
    GameEffects::ImprovementReference ref;
    ref.type = params.type;
    ref.owner = 1;
    return ref;
}

std::tuple<GameCore::BeliefTypes, std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes>>
make_belief_tuple(GameCore::PlayerTypes p, GameCore::ReligionTypes r, GameCore::BeliefTypes b) {
    return {b, {p, r}};
}

std::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes>
make_alliance_tuple(const GameCore::Player::Instance*, const GameCore::Player::Instance*, GameCore::AllianceTypes a) {
    return {GameCore::PlayerTypes{1}, GameCore::PlayerTypes{2}, a};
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
    GameEffects::ModifierSystem system;
    TestEventHandler handler{fixture.objects, system};

    auto* cityPtr = reinterpret_cast<GameCore::City::Instance*>(0x1000);
    auto citySlot = GameEffects::Slot(
        static_cast<GameEffects::GameEventHandler*>(&handler),
        reinterpret_cast<void (GameEffects::GameEventHandler::*)(GameCore::City::Instance* const&)>(&TestEventHandler::OnCity),
        &identity_city, "OnCity");
    citySlot(cityPtr);
    check(handler.lastCity == cityPtr, "1-arg City Slot");

    auto* districtPtr = reinterpret_cast<GameCore::District::Instance*>(0x2000);
    auto districtSlot = GameEffects::Slot(
        static_cast<GameEffects::GameEventHandler*>(&handler),
        reinterpret_cast<void (GameEffects::GameEventHandler::*)(GameCore::District::Instance* const&)>(&TestEventHandler::OnDistrict),
        &identity_district, "OnDistrict");
    districtSlot(districtPtr);
    check(handler.lastDistrict == districtPtr, "1-arg District Slot");

    auto* plotPtr = reinterpret_cast<GameCore::Map::Plot::Instance*>(0x3000);
    GameCore::ImprovementInitializationParameters impParams{7};
    auto impSlot = GameEffects::Slot(
        static_cast<GameEffects::GameEventHandler*>(&handler),
        reinterpret_cast<void (GameEffects::GameEventHandler::*)(const GameEffects::ImprovementReference&)>(&TestEventHandler::OnImprovement),
        &make_improvement, "OnImprovement");
    impSlot(plotPtr, impParams);
    check(handler.lastImprovement.type == 7 && handler.lastImprovement.owner == 1,
          "2-arg Improvement Slot");

    auto beliefSlot = GameEffects::Slot(
        static_cast<GameEffects::GameEventHandler*>(&handler),
        reinterpret_cast<void (GameEffects::GameEventHandler::*)(
            const std::tuple<GameCore::BeliefTypes, std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes>>&)>(
            &TestEventHandler::OnBelief),
        &make_belief_tuple, "OnBelief");
    beliefSlot(GameCore::PlayerTypes{2}, GameCore::ReligionTypes{4}, GameCore::BeliefTypes{6});
    check(handler.lastBelief == make_belief_tuple(GameCore::PlayerTypes{2}, GameCore::ReligionTypes{4}, GameCore::BeliefTypes{6}),
          "3-arg Belief Slot");

    auto allianceSlot = GameEffects::Slot(
        static_cast<GameEffects::GameEventHandler*>(&handler),
        reinterpret_cast<void (GameEffects::GameEventHandler::*)(
            const std::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes>&)>(
            &TestEventHandler::OnAlliance),
        &make_alliance_tuple, "OnAlliance");
    allianceSlot(nullptr, nullptr, GameCore::AllianceTypes{3});
    check(handler.lastAlliance == std::make_tuple(GameCore::PlayerTypes{1}, GameCore::PlayerTypes{2}, GameCore::AllianceTypes{3}),
          "3-arg Alliance Slot");
}
