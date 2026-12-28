#include "GameEffects/Requirements/DemandReceived.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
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
#include "au/GameEffects/Requirements/DemandReceived.cpp.h"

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
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context && context->GetID() == sendee->GetID() &&
        subject && subject->GetID() == sender->GetID())
        Invalidate();
}

// Linux XP2 RVA 0x2378ea0
RequirementState DemandReceived::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return RequirementState::NotMet;

    const auto& deals = GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(
        context->GetPlayerId());
    auto it = deals.begin();
    const auto end = deals.end();
    for (; it != end; ++it) {
        if ((*it)->GetOtherPlayer(context->GetPlayerId()) ==
                subject->GetPlayerId() &&
            (*it)->IsDemand())
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2378d70
bool DemandReceived::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDemandHandle = signals.OnDemandReceived.Subscribe(
        // Linux XP2 RVA 0x23ff390
        [this](const GameCore::Player::Instance* sender, const GameCore::Player::Instance* sendee) {
            OnDemandReceived(const_cast<GameCore::Player::Instance*>(sender),
                const_cast<GameCore::Player::Instance*>(sendee));
        });
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/DemandReceived.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DemandReceived>> autoregDemandReceived;
}
