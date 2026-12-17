#pragma once

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "XP2/Types.hpp"

#include <algorithm>
#include <cstdint>
#include <type_traits>
#include <vector>

namespace GameCore::AI {

void InitializeIndices();
bool IsActive();

namespace detail {

template<class Choice>
constexpr Simulation::Congress::TargetKind ResolutionTargetKind() {
    using Simulation::Congress::TargetKind;
    if constexpr (std::is_same_v<Choice, GameCore::DistrictTypes>) return TargetKind::district;
    else if constexpr (std::is_same_v<Choice, GameCore::FeatureTypes>) return TargetKind::feature;
    else if constexpr (std::is_same_v<Choice, GameCore::GovernmentTypes>) return TargetKind::government;
    else if constexpr (std::is_same_v<Choice, GameCore::GreatPersonClassTypes>) return TargetKind::great_person_class;
    else if constexpr (std::is_same_v<Choice, GameCore::GreatWorkObjectTypes>) return TargetKind::great_work_object;
    else if constexpr (std::is_same_v<Choice, GameCore::MinorCivBonusTypes>) return TargetKind::minor_civ_bonus;
    else if constexpr (std::is_same_v<Choice, GameCore::PlayerTypes>) return TargetKind::player;
    else if constexpr (std::is_same_v<Choice, GameCore::PolicyTypes>) return TargetKind::policy;
    else if constexpr (std::is_same_v<Choice, GameCore::ProjectTypes>) return TargetKind::project;
    else if constexpr (std::is_same_v<Choice, GameCore::ReligionTypes>) return TargetKind::religion;
    else if constexpr (std::is_same_v<Choice, GameCore::ResourceTypes>) return TargetKind::resource;
    else if constexpr (std::is_same_v<Choice, GameCore::YieldTypes>) return TargetKind::yield;
    else if constexpr (std::is_same_v<Choice, GameCore::UnitPromotionClassTypes>) return TargetKind::promotion_class;
    else if constexpr (std::is_same_v<Choice, GameCore::BuildingTypes>) return TargetKind::building;
    else if constexpr (std::is_same_v<Choice, GameCore::GovernorTypes>) return TargetKind::governor;
    else if constexpr (std::is_same_v<Choice, GameCore::UnitOperationTypes>) return TargetKind::unit_operation;
    else static_assert(!sizeof(Choice), "Unsupported resolution target type");
}

} // namespace detail

// Linux XP2 RVA 0x2037b10 0x2037c20 0x2037d30 0x2037e40 0x2037f50 0x2038060 0x2038170 0x2038280 0x2038390 0x20384a0 0x20385b0 0x20386c0 0x20387d0 0x2038960 0x2038a70 0x2038b80
template<class Choice>
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager& congress, GameCore::PlayerTypes player,
                                GameCore::ResolutionTypes res, int option, Choice preferredChoice) {
    const auto kind = detail::ResolutionTargetKind<Choice>();
    const auto playerId = static_cast<Simulation::Congress::Int>(player);
    const auto resId = static_cast<Simulation::Congress::Int>(res);
    std::vector<Simulation::Congress::Int> choices;
    congress.GetPossibleResolutionTargets(playerId, resId, kind, choices);
    const auto preferred = static_cast<Simulation::Congress::Int>(preferredChoice);
    if (std::ranges::find(choices, preferred) != choices.end()) {
        congress.SubmitResolutionDecision(playerId, resId, kind, preferred, option);
        return true;
    }
    const auto selection = static_cast<Simulation::Congress::Int>(
        GameCore::Game::GetInstance().EditSyncRandom().Get(static_cast<std::uint16_t>(choices.size())));
    congress.SubmitResolutionDecisionFromUi(playerId, resId, kind, selection, option);
    return false;
}

// XP2 declaration 0x20601d0
void LogIt(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes ePlayer, const char * pszMsg);
GameCore::FixedPoint PeaceDealValue(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
} // namespace GameCore::AI
