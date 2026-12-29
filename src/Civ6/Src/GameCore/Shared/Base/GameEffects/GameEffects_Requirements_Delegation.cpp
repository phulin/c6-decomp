#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Delegation.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Delegation.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Delegation>> autoregDelegation;
}
