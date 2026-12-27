#include "GameEffects/Requirements/PlayerYieldLead.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "FixedPointT.inl"
#include "au/GameEffects/Requirements/PlayerYieldLead.cpp.h"

#include <cstdlib>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2389a30
const char * PlayerYieldLead::GetTypeName() { return "REQUIREMENT_PLAYER_YIELD_LEAD"; }

// Linux XP2 RVA 0x2389a40
void PlayerYieldLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2389a50
bool PlayerYieldLead::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(
        args.GetNumericValue("MinimumDelta", GameEffects::ArgumentNumeric(5)).AsInt());
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex(
        "YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_YieldRatio = args.GetNumericValue(
        "YieldRatio", GameEffects::ArgumentNumeric(0)).AsFloat();
    m_OnPlayerTurnStartHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24054e0
        [this](GameCore::Player::Instance * player) {
            if (player) OnTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x2389c10
// Linux XP2 RVA 0x2389c70
PlayerYieldLead::~PlayerYieldLead() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2389e10
void PlayerYieldLead::OnTurnStart(const GameCore::Player::Instance * player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2389c90
RequirementState PlayerYieldLead::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto a = context->GetStats().GetYield(m_YieldType, true);
    const auto b = subject->GetStats().GetYield(m_YieldType, true);
    if ((a > GameCore::FixedPoint(0) || b > GameCore::FixedPoint(0)) &&
        std::abs((a - b).AsInt()) >= m_MinimumDelta) {
        if (m_YieldRatio > 0) {
            if (b >= a * GameCore::FixedPoint(m_YieldRatio))
                return RequirementState::Met;
        } else if (a >= b * GameCore::FixedPoint(-m_YieldRatio)) {
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerYieldLead.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerYieldLead>> autoregPlayerYieldLead;
}
