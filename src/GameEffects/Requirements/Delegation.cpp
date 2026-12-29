#include "GameEffects/Requirements/Delegation.hpp"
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
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/Requirements/Delegation.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2378a40
void Delegation::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2378b80
// Linux XP2 RVA 0x2378c00
Delegation::~Delegation() {
    m_OnEstablishedEventHandle.Unsubscribe();
    m_OnEndedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2378a30
const char* Delegation::GetTypeName() {
    return "REQUIREMENT_DELEGATION";
}

// Linux XP2 RVA 0x2378cb0
void Delegation::OnDelegationEstablished(
    const GameEffects::PlayerReference & sender,
    const GameEffects::PlayerReference & sendee) {
    const auto* context = GetContext()
        ->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()
        ->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context && context->GetID() == sendee->GetID() &&
        subject && subject->GetID() == sender->GetID())
        Invalidate();
}

// Linux XP2 RVA 0x2378c20
RequirementState Delegation::Test() {
    const auto* context = GetContext()
        ->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()
        ->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        const auto* owner = context->GetPlayer();
        const auto* player = subject->GetPlayer();
        GameCore::Context::Globals::GetMap();
        owner->GetID();
        if (player->GetDiplomacy().HasDelegationAt(owner->GetID()))
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2378a50
bool Delegation::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnEstablishedEventHandle = signals.OnDelegationEstablished.Subscribe(
        // Linux XP2 RVA 0x23ff190
        [this](const GameCore::Player::Instance* sender, const GameCore::Player::Instance* sendee) {
            OnDelegationEstablished(const_cast<GameCore::Player::Instance*>(sender),
                const_cast<GameCore::Player::Instance*>(sendee));
        });
#ifdef _MSC_VER
    auto& endSignals = parameters.GameEffects.GetSignals();
#else
    auto& endSignals = signals;
#endif
    m_OnEndedEventHandle = endSignals.OnDelegationEnded.Subscribe(
        // Linux XP2 RVA 0x23ff290
        [this](const GameCore::Player::Instance* sender, const GameCore::Player::Instance* sendee) {
            OnDelegationEstablished(const_cast<GameCore::Player::Instance*>(sender),
                const_cast<GameCore::Player::Instance*>(sendee));
        });
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/Delegation.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Delegation>> autoregDelegation;
}
