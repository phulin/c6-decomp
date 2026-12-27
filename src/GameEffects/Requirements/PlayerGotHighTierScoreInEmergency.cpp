#include "GameEffects/Requirements/PlayerGotHighTierScoreInEmergency.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "au/GameEffects/Requirements/PlayerGotHighTierScoreInEmergency.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2f10
const char * PlayerGotHighTierScoreInEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_GOT_HIGH_TIER_SCORE_IN_EMERGENCY"; }

// Linux XP2 RVA 0x23f2f20
void PlayerGotHighTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f2f30
bool PlayerGotHighTierScoreInEmergency::OnInitialize(const RequirementParameters&) {
    auto& manager = GameCore::Emergency::Manager::Edit();
    const auto* context = GetContext()->QueryInterface<IEmergencyInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    bool met = false;
    if (context && subject) {
        const auto* event = manager.EditEmergency(context->GetEmergency());
        const auto player = subject->GetPlayerId();
        met = event && event->IsPlayerInTopScoreBracket(player);
    }
    SetState(met ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerGotHighTierScoreInEmergency.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency>> autoregPlayerGotHighTierScoreInEmergency;
}
