#include "GameEffects/Requirements/DefensivePact.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/DefensivePact.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DefensivePact>> autoregDefensivePact;
}
