#include "GameEffects/Requirements/HadFriendlyMeeting.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/Requirements/HadFriendlyMeeting.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237aad0
void HadFriendlyMeeting::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237ab90
// Linux XP2 RVA 0x237abf0
HadFriendlyMeeting::~HadFriendlyMeeting() {
    m_OnPlayersMetHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237aac0
const char* HadFriendlyMeeting::GetTypeName() {
    return "REQUIREMENT_HAD_FRIENDLY_MEETING";
}

// Linux XP2 RVA 0x237ac10
RequirementState HadFriendlyMeeting::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        const auto* owner = context->GetPlayer();
        const auto* player = subject->GetPlayer();
        GameCore::Context::Globals::GetMap();
        owner->GetID();
        if (owner->GetDiplomacy().HadFriendlyMeeting(player->GetID()))
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x237aae0
bool HadFriendlyMeeting::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayersMetHandle = signals.OnPlayersMet.Subscribe(
        // Linux XP2 RVA 0x23ffd70
        [this](GameCore::Player::Instance* playerA, GameCore::Player::Instance* playerB) {
            OnPlayersMet(playerA, playerB);
        });
    return true;
}

// Linux XP2 RVA 0x237aca0
void HadFriendlyMeeting::OnPlayersMet(const PlayerReference& playerA, const PlayerReference& playerB) {
    const auto* owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (owner && (owner->GetID() == playerA->GetID() || owner->GetID() == playerB->GetID()))
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/HadFriendlyMeeting.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::HadFriendlyMeeting>> autoregHadFriendlyMeeting;
}
