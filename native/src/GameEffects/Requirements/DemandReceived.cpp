#include "GameEffects/Requirements/DemandReceived.hpp"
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

// Linux XP2 RVA 0x2378d60
void DemandReceived::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2378e20
// Linux XP2 RVA 0x2378e80
DemandReceived::~DemandReceived() {
    m_OnDemandHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2378d50
const char* DemandReceived::GetTypeName() {
    return "REQUIREMENT_DEMAND_RECEIVED";
}

// Linux XP2 RVA 0x2378f70
void DemandReceived::OnDemandReceived(
    const GameEffects::PlayerReference & sender,
    const GameEffects::PlayerReference & sendee) {
    const auto* context = SimpleRequirement::GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context && context->GetID() == sendee->GetID() &&
        subject && subject->GetID() == sender->GetID())
        Invalidate();
}

// Linux XP2 RVA 0x2378d70
bool DemandReceived::OnInitialize(const RequirementParameters& parameters) {
    m_OnDemandHandle = parameters.GameEffects.GetSignals().OnDemandReceived.Subscribe(
        // Linux XP2 RVA 0x23ff390
        [this](const GameCore::Player::Instance* sender, const GameCore::Player::Instance* sendee) {
            OnDemandReceived(const_cast<GameCore::Player::Instance*>(sender),
                const_cast<GameCore::Player::Instance*>(sendee));
        });
    return true;
}

} // namespace GameEffects::Requirements
