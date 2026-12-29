#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_DemandReceived.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DemandReceived>> autoregDemandReceived;
}
