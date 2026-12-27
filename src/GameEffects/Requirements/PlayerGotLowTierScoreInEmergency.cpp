#include "GameEffects/Requirements/PlayerGotLowTierScoreInEmergency.hpp"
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
#include "au/GameEffects/Requirements/PlayerGotLowTierScoreInEmergency.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2fd0
const char * PlayerGotLowTierScoreInEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_GOT_LOW_TIER_SCORE_IN_EMERGENCY"; }

// Linux XP2 RVA 0x23f2fe0
void PlayerGotLowTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f2ff0
bool PlayerGotLowTierScoreInEmergency::OnInitialize(const RequirementParameters&) {
    auto& manager = GameCore::Emergency::Manager::Edit();
    const auto* context = GetContext()->QueryInterface<IEmergencyInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    bool met = false;
    if (context && subject) {
        const auto* event = manager.EditEmergency(context->GetEmergency());
        const auto player = subject->GetPlayerId();
        met = event && event->IsPlayerInBottomScoreBracket(player);
    }
    SetState(met ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerGotLowTierScoreInEmergency.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency>> autoregPlayerGotLowTierScoreInEmergency;
}
