#include "GameEffects/Requirements/DenouncedFriend.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2379340
void DenouncedFriend::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2379400
// Linux XP2 RVA 0x2379460
DenouncedFriend::~DenouncedFriend() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2379330
const char* DenouncedFriend::GetTypeName() {
    return "REQUIREMENT_DENOUNCED_FRIEND";
}

// Linux XP2 RVA 0x23795a0
void DenouncedFriend::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject && subject->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2379350
bool DenouncedFriend::OnInitialize(const RequirementParameters& parameters) {
    m_OnPlayerTurnStartHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x23ff670
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

} // namespace GameEffects::Requirements
