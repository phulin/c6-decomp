#include "GameEffects/Requirements/PlayerIncomeLead.hpp"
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
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "FixedPointT.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385970
const char * PlayerIncomeLead::GetTypeName() { return "REQUIREMENT_PLAYER_INCOME_LEAD"; }

// Linux XP2 RVA 0x2385980
void PlayerIncomeLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2385990
bool PlayerIncomeLead::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(
        args.GetNumericValue("MinimumDelta", GameEffects::ArgumentNumeric(5)).AsInt());
    m_YieldRatio = args.GetNumericValue("YieldRatio", GameEffects::ArgumentNumeric(0)).AsFloat();
    m_OnTurnStartHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24040a0
        [this](GameCore::Player::Instance * player) {
            if (player) OnTurnStarted(player);
        });
    return true;
}

// Linux XP2 RVA 0x2385b20
// Linux XP2 RVA 0x2385b80
PlayerIncomeLead::~PlayerIncomeLead() {
    m_OnTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2385da0
void PlayerIncomeLead::OnTurnStarted(const GameCore::Player::Instance * player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2385ba0
RequirementState PlayerIncomeLead::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto a = context->GetTreasury().GetLastIncome();
    const auto b = subject->GetTreasury().GetLastIncome();
    if (b > GameCore::FixedPoint(0) && std::abs((a - b).AsInt()) >= m_MinimumDelta &&
        m_YieldRatio > 0) {
        if (a < GameCore::FixedPoint(0) || b >= a * GameCore::FixedPoint(m_YieldRatio))
            return RequirementState::Met;
    }
    if (a > GameCore::FixedPoint(0) && std::abs((a - b).AsInt()) >= m_MinimumDelta &&
        m_YieldRatio < 0) {
        if (b < GameCore::FixedPoint(0)) return RequirementState::Met;
        if (a >= b * GameCore::FixedPoint(-m_YieldRatio)) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
