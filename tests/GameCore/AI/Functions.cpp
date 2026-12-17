#include "GameCore/AI/Functions.hpp"
#include "GameCore/Congress/ResolutionBuildingTarget.hpp"
#include "GameCore/Congress/ResolutionDistrictTarget.hpp"
#include "GameCore/Congress/ResolutionFeatureTarget.hpp"
#include "GameCore/Congress/ResolutionGovernmentTarget.hpp"
#include "GameCore/Congress/ResolutionGovernorTarget.hpp"
#include "GameCore/Congress/ResolutionGreatPersonClassTarget.hpp"
#include "GameCore/Congress/ResolutionGreatWorkObjectTarget.hpp"
#include "GameCore/Congress/ResolutionMinorCivBonusTarget.hpp"
#include "GameCore/Congress/ResolutionPlayerTarget.hpp"
#include "GameCore/Congress/ResolutionPolicyTarget.hpp"
#include "GameCore/Congress/ResolutionProjectTarget.hpp"
#include "GameCore/Congress/ResolutionReligionTarget.hpp"
#include "GameCore/Congress/ResolutionResourceTarget.hpp"
#include "GameCore/Congress/ResolutionUnitOperationTarget.hpp"
#include "GameCore/Congress/ResolutionUnitPromotionTarget.hpp"
#include "GameCore/Congress/ResolutionYieldTarget.hpp"
#include "GameCore/Context/Globals.hpp"

#include <array>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

template<class Choice>
void check_choice_type(Simulation::Congress::TargetKind kind, Choice preferred, Choice fallback, Choice missing) {
    using Simulation::Congress::Hash;
    using Simulation::Congress::Int;
    using GameCore::PlayerTypes;
    using GameCore::ResolutionTypes;

    GameCore::Game::Instance game;
    game.gameplay.Initialize(12345u);
    auto* prevGame = std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &game);

    struct RestoreGame {
        GameCore::Game::Instance* prev;
        ~RestoreGame() { GameCore::Context::Globals::ms_pkCurrentGame = prev; }
    } restore{prevGame};

    GameCore::Congress::Manager congress;
    congress.alive_majors = {0, 1, 2};
    for (Int id : congress.alive_majors) congress.players[id].id = id;
    congress.definitions = {{5, 0x81234567u}};
    congress.definitions[0].kind = kind;
    congress.religions = {0, 1, 2};
    congress.target_definitions[kind] = {{100u, "A"}, {101u, "B"}, {102u, "C"}};
    congress.resolutions.emplace_back(5, kind);

    auto& resolution = congress.resolutions[0];
    const std::array<Hash, 2> allowed{
        static_cast<Hash>(preferred),
        static_cast<Hash>(fallback),
    };
    std::vector<Hash> hashes;
    if (kind == Simulation::Congress::TargetKind::player) {
        hashes = {allowed[0], allowed[1]};
    } else {
        const auto& defs = congress.target_definitions[kind];
        hashes = {defs[static_cast<std::size_t>(preferred)].hash,
                  defs[static_cast<std::size_t>(fallback)].hash};
    }
    resolution.target->SetPossibleResolutionTargetsByHashFor(congress, PlayerTypes{1}, hashes);

    // Preferred choice present: submits directly with zero RNG draws.
    const auto callsBeforeDirect = game.gameplay.GetCallCount();
    const bool direct = GameCore::AI::TryToSubmitChoiceAndOption(
        congress, PlayerTypes{1}, ResolutionTypes{5}, 1, preferred);
    GameCore::Congress::ResolutionTarget::Indices chosen{};
    resolution.target->GetChosenTargetIndices(chosen, &congress);
    check(direct && game.gameplay.GetCallCount() == callsBeforeDirect &&
          chosen[1] == static_cast<Hash>(preferred) && resolution.options[1] == 1,
          "preferred choice submits directly without RNG draw");

    // Preferred choice absent: draws from sync RNG and submits from UI options.
    GameCore::Random expectedRng = game.gameplay;
    const auto expectedIdx = expectedRng.Get(2);
    const auto callsBeforeUi = game.gameplay.GetCallCount();
    const bool uiFallback = GameCore::AI::TryToSubmitChoiceAndOption(
        congress, PlayerTypes{1}, ResolutionTypes{5}, 2, missing);
    resolution.target->GetChosenTargetIndices(chosen, &congress);
    check(!uiFallback && game.gameplay.GetCallCount() == callsBeforeUi + 1 &&
          chosen[1] == allowed[expectedIdx] && resolution.options[1] == 2,
          "missing choice falls back to RNG UI selection");

    // Empty options: still consumes one RNG draw(0) and leaves previous choice untouched.
    resolution.target->SetPossibleResolutionTargetsByHashFor(congress, PlayerTypes{2}, {});
    const auto callsBeforeEmpty = game.gameplay.GetCallCount();
    const bool emptyResult = GameCore::AI::TryToSubmitChoiceAndOption(
        congress, PlayerTypes{2}, ResolutionTypes{5}, 1, preferred);
    check(!emptyResult && game.gameplay.GetCallCount() == callsBeforeEmpty + 1 &&
          resolution.options[2] == -1,
          "empty target list consumes RNG draw and rejects UI submission");
}

} // namespace

void test_ai_congress_choices() {
    using Simulation::Congress::TargetKind;
    check_choice_type(TargetKind::district, GameCore::DistrictTypes{0}, GameCore::DistrictTypes{1}, GameCore::DistrictTypes{2});
    check_choice_type(TargetKind::feature, GameCore::FeatureTypes{0}, GameCore::FeatureTypes{1}, GameCore::FeatureTypes{2});
    check_choice_type(TargetKind::government, GameCore::GovernmentTypes{0}, GameCore::GovernmentTypes{1}, GameCore::GovernmentTypes{2});
    check_choice_type(TargetKind::great_person_class, GameCore::GreatPersonClassTypes{0}, GameCore::GreatPersonClassTypes{1}, GameCore::GreatPersonClassTypes{2});
    check_choice_type(TargetKind::great_work_object, GameCore::GreatWorkObjectTypes{0}, GameCore::GreatWorkObjectTypes{1}, GameCore::GreatWorkObjectTypes{2});
    check_choice_type(TargetKind::minor_civ_bonus, GameCore::MinorCivBonusTypes{0}, GameCore::MinorCivBonusTypes{1}, GameCore::MinorCivBonusTypes{2});
    check_choice_type(TargetKind::player, GameCore::PlayerTypes{0}, GameCore::PlayerTypes{1}, GameCore::PlayerTypes{2});
    check_choice_type(TargetKind::policy, GameCore::PolicyTypes{0}, GameCore::PolicyTypes{1}, GameCore::PolicyTypes{2});
    check_choice_type(TargetKind::project, GameCore::ProjectTypes{0}, GameCore::ProjectTypes{1}, GameCore::ProjectTypes{2});
    check_choice_type(TargetKind::religion, GameCore::ReligionTypes{0}, GameCore::ReligionTypes{1}, GameCore::ReligionTypes{2});
    check_choice_type(TargetKind::resource, GameCore::ResourceTypes{0}, GameCore::ResourceTypes{1}, GameCore::ResourceTypes{2});
    check_choice_type(TargetKind::yield, GameCore::YieldTypes{0}, GameCore::YieldTypes{1}, GameCore::YieldTypes{2});
    check_choice_type(TargetKind::promotion_class, GameCore::UnitPromotionClassTypes{0}, GameCore::UnitPromotionClassTypes{1}, GameCore::UnitPromotionClassTypes{2});
    check_choice_type(TargetKind::building, GameCore::BuildingTypes{0}, GameCore::BuildingTypes{1}, GameCore::BuildingTypes{2});
    check_choice_type(TargetKind::governor, GameCore::GovernorTypes{0}, GameCore::GovernorTypes{1}, GameCore::GovernorTypes{2});
    check_choice_type(TargetKind::unit_operation, GameCore::UnitOperationTypes{0}, GameCore::UnitOperationTypes{1}, GameCore::UnitOperationTypes{2});
}

// XP2 test 0x20601d0 LogIt
