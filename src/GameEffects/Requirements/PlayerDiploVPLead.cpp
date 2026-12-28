#include "GameEffects/Requirements/PlayerDiploVPLead.hpp"
#include "GameCore/Game/Signals.hpp"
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
#include "au/GameEffects/Requirements/PlayerDiploVPLead.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2760
const char * PlayerDiploVPLead::GetTypeName() { return "REQUIREMENT_PLAYER_DIPLO_VP_LEAD"; }

// Linux XP2 RVA 0x23f2770
void PlayerDiploVPLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f2780
bool PlayerDiploVPLead::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(args.GetNumericValue("MinimumDelta", 1).AsInt());
    m_Ratio = args.GetNumericValue("Ratio", 1.5f).AsFloat();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        [this](GameCore::Player::Instance * const & player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x23f2910
// Linux XP2 RVA 0x23f2970
PlayerDiploVPLead::~PlayerDiploVPLead() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f2aa0
void PlayerDiploVPLead::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23f2990
RequirementState PlayerDiploVPLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->EditPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->EditPlayer();
    const auto a = context->GetStats().GetDiplomaticVictoryPoints().Value().AsInt();
    const auto b = subject->GetStats().GetDiplomaticVictoryPoints().Value().AsInt();
    const auto delta = static_cast<std::int64_t>(a) - static_cast<std::int64_t>(b);
    if ((a > 0 || b > 0) &&
        (delta < 0 ? -delta : delta) >= m_MinimumDelta) {
        if (m_Ratio > 0) {
            if (b >= a * m_Ratio) return RequirementState::Met;
        } else if (a >= -(b * m_Ratio)) {
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerDiploVPLead.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDiploVPLead>> autoregPlayerDiploVPLead;
}
