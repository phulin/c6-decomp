#include "GameEffects/Requirements/PlayerYieldLead.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2389a30
const char * PlayerYieldLead::GetTypeName() { return "REQUIREMENT_PLAYER_YIELD_LEAD"; }

// Linux XP2 RVA 0x2389a40
void PlayerYieldLead::GetTypeInfo(GameEffects::TypeInfo &) {}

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
