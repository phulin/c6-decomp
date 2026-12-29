#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Denounced.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Denounced.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Denounced>> autoregDenounced;
}
