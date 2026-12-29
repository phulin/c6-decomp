#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_HadFriendlyMeeting.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::HadFriendlyMeeting>> autoregHadFriendlyMeeting;
}
