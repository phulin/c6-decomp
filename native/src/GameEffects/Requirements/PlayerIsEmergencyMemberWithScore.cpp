#include "GameEffects/Requirements/PlayerIsEmergencyMemberWithScore.hpp"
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
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/Memory/Allocator.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3b40
const char * PlayerIsEmergencyMemberWithScore::GetTypeName() { return "REQUIREMENT_PLAYER_IS_EMERGENCY_MEMBER_WITH_SCORE"; }

// Linux XP2 RVA 0x23f3b50
void PlayerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f3b60
bool PlayerIsEmergencyMemberWithScore::OnInitialize(const RequirementParameters&) {
    auto& manager = GameCore::Emergency::Manager::Edit();
    ModifierObjectReferenceList objects;
    const auto* context = GetContext()->QueryInterface<IEmergencyInterface>();
    const auto* event = context ? manager.EditEmergency(context->GetEmergency()) : nullptr;
    const auto* subject = event ? GetSubject()->QueryInterface<IPlayerInterface>() : nullptr;
    bool met = false;
    if (subject) {
        const auto player = subject->GetPlayerId();
        met = event->ContainsPlayerID(player) && event->GetPlayerScore(player) != 0;
    }
    SetState(met ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
