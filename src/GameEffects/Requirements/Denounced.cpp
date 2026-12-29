#include "GameEffects/Requirements/Denounced.hpp"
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
#include "au/GameEffects/Requirements/Denounced.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2379020
void Denounced::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2379160
// Linux XP2 RVA 0x23791e0
Denounced::~Denounced() {
    m_OnPlayerDenouncedHandle.Unsubscribe();
    m_OnPlayerDenounceEndedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2379010
const char* Denounced::GetTypeName() {
    return "REQUIREMENT_DENOUNCED";
}

// Linux XP2 RVA 0x2379200
RequirementState Denounced::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        const auto* owner = context->GetPlayer();
        const auto* player = subject->GetPlayer();
        GameCore::Context::Globals::GetMap();
        owner->GetID();
        if (player->GetDiplomacy().HasDenounced(owner->GetID()))
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2379030
bool Denounced::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerDenouncedHandle = signals.OnPlayerDenounced.Subscribe(
        // Linux XP2 RVA 0x23ff490
        [this](const GameCore::Player::Instance* denouncer, const GameCore::Player::Instance* denouncee) {
            OnPlayerDenounced(const_cast<GameCore::Player::Instance*>(denouncer),
                const_cast<GameCore::Player::Instance*>(denouncee));
        });
#ifdef _MSC_VER
    auto& endSignals = parameters.GameEffects.GetSignals();
#else
    auto& endSignals = signals;
#endif
    m_OnPlayerDenounceEndedHandle = endSignals.OnDenounceEnded.Subscribe(
        // Linux XP2 RVA 0x23ff580
        [this](const GameCore::Player::Instance* denouncer, const GameCore::Player::Instance* denouncee) {
            OnPlayerDenounceEnded(const_cast<GameCore::Player::Instance*>(denouncer),
                const_cast<GameCore::Player::Instance*>(denouncee));
        });
    return true;
}

// Linux XP2 RVA 0x2379290
void Denounced::OnPlayerDenounced(const GameEffects::PlayerReference&,
                                  const GameEffects::PlayerReference& denouncee) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context && context->GetID() == denouncee->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23792e0
void Denounced::OnPlayerDenounceEnded(const GameEffects::PlayerReference&,
                                      const GameEffects::PlayerReference& denouncee) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context && context->GetID() == denouncee->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/Denounced.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Denounced>> autoregDenounced;
}
