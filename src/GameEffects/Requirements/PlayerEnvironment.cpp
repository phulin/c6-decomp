#include "GameEffects/Requirements/PlayerEnvironment.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlayerEnvironment.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237db30
void PlayerEnvironment::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237ddb0
// Linux XP2 RVA 0x237de10
PlayerEnvironment::~PlayerEnvironment() {
    m_OnTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237db20
const char* PlayerEnvironment::GetTypeName() {
    return "REQUIREMENT_PLAYER_ENVIRONMENT";
}

// Linux XP2 RVA 0x237db40
bool PlayerEnvironment::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iPlotFeatureRemovedValue = args.GetNumericValue(
        "PlotFeaturesRemovedValue", FixedPointT<8>(5)).AsInt();
    m_iNationalParkConstructedValue = args.GetNumericValue(
        "NationalParksConstructedValue", FixedPointT<8>(5)).AsInt();
    m_iForestPlacedValue = args.GetNumericValue(
        "ForestPlacedValue", FixedPointT<8>(5)).AsInt();
    m_iOveralExploitationScoreThreshold = args.GetNumericValue(
        "TotalScoreThreshold", FixedPointT<8>(50)).AsInt();
    m_bBelowThreshold = args.GetBooleanValue("BelowThreshold", false);
    m_OnTurnStartedHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24007b0
        [this](GameCore::Player::Instance* player) {
            OnTurnStarted(player);
        });
    return true;
}

// Linux XP2 RVA 0x237df40
void PlayerEnvironment::OnTurnStarted(const GameEffects::PlayerReference player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x237de30
RequirementState PlayerEnvironment::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto observer = context->GetID();
    if (observer == subject->GetID()) return RequirementState::NotMet;
    unsigned total = 0;
    total -= static_cast<unsigned>(context->GetStats().GetMetOtherPlayerPlotFeatureRemovedCount(subject->GetID()))
        * m_iPlotFeatureRemovedValue;
    total += static_cast<unsigned>(context->GetStats().GetMetOtherPlayerParkConstructedCount(subject->GetID()))
        * m_iNationalParkConstructedValue;
    total += static_cast<unsigned>(context->GetStats().GetMetOtherPlayerPlacedForestCount(subject->GetID()))
        * m_iForestPlacedValue;
    const int score = static_cast<int>(total);
    if (m_bBelowThreshold) {
        if (score < m_iOveralExploitationScoreThreshold) return RequirementState::Met;
    } else {
        if (score > m_iOveralExploitationScoreThreshold) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerEnvironment.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerEnvironment>> autoregPlayerEnvironment;
}
