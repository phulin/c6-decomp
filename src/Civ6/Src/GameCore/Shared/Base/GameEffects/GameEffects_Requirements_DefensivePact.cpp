#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_DefensivePact.h"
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
#include "au/GameEffects/Requirements/DefensivePact.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2378740
void DefensivePact::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2378860
// Linux XP2 RVA 0x23788e0
DefensivePact::~DefensivePact() {
    m_OnEstablishedEventHandle.Unsubscribe();
    m_OnEndedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2378730
const char* DefensivePact::GetTypeName() {
    return "REQUIREMENT_DEFENSIVE_PACT";
}

// Linux XP2 RVA 0x2378990
void DefensivePact::OnDefensivePactEstablished(
    const GameEffects::PlayerReference & sender,
    const GameEffects::PlayerReference & sendee) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context && context->GetID() == sender->GetID() &&
        subject && subject->GetID() == sendee->GetID())
        Invalidate();
}

// Linux XP2 RVA 0x2378900
RequirementState DefensivePact::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        const auto* owner = context->GetPlayer();
        const auto* player = subject->GetPlayer();
        GameCore::Context::Globals::GetMap();
        owner->GetID();
        if (player->GetDiplomacy().HasDefensivePact(owner->GetID()))
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2378750
bool DefensivePact::OnInitialize(const RequirementParameters& parameters) {
    // Linux XP2 RVA 0x23ff090
    const auto changed = [this](const GameCore::Player::Instance* sender, const GameCore::Player::Instance* sendee) {
        OnDefensivePactEstablished(const_cast<GameCore::Player::Instance*>(sender),
                const_cast<GameCore::Player::Instance*>(sendee));
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnEstablishedEventHandle = signals.OnDefensivePactDeclared.Subscribe(changed);
#ifdef _MSC_VER
    auto& endSignals = parameters.GameEffects.GetSignals();
#else
    auto& endSignals = signals;
#endif
    m_OnEndedEventHandle = endSignals.OnDefensivePactEnded.Subscribe(changed);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_DefensivePact.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DefensivePact>> autoregDefensivePact;
}
