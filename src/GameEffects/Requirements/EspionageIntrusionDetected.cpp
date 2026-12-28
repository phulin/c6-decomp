#include "GameEffects/Requirements/EspionageIntrusionDetected.hpp"
#include "c6elems.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/Requirements/EspionageIntrusionDetected.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23799e0
void EspionageIntrusionDetected::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2379b20
GameEffects::RequirementState EspionageIntrusionDetected::Test() {
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x2379aa0
// Linux XP2 RVA 0x2379b00
EspionageIntrusionDetected::~EspionageIntrusionDetected() {
    m_OnEspionageDetectedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23799d0
const char* EspionageIntrusionDetected::GetTypeName() {
    return "REQUIREMENT_ESPIONAGE_DETECTED";
}

// Linux XP2 RVA 0x23799f0
bool EspionageIntrusionDetected::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnEspionageDetectedHandle = signals.OnSpyDetected.Subscribe(
        // Linux XP2 RVA 0x23ff830
        [this](const GameCore::Player::Instance* pkDetectingPlayer, const GameCore::Player::Instance* pkSpyingPlayer) {
            OnEspionageDetected(pkDetectingPlayer, pkSpyingPlayer);
        });
    return true;
}

// Linux XP2 RVA 0x2379b30
void EspionageIntrusionDetected::OnEspionageDetected(
    const GameCore::Player::Instance* pkDetectingPlayer,
    const GameCore::Player::Instance* pkSpyingPlayer) {
    const auto* contextPlayer = GetContext()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    const auto* subjectPlayer = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();

    if (!contextPlayer) return;
    if (contextPlayer->GetID() != pkDetectingPlayer->GetID()) return;
    if (!subjectPlayer) return;
    if (subjectPlayer->GetID() != pkSpyingPlayer->GetID()) return;

    GetContext()->QueryInterface<GameEffects::IPlayerInterface>()->EditPlayer()->EditDiplomacy().UpdatePromise(
        subjectPlayer->GetID(), GameCore::PromiseTypes::PROMISE_DONT_SPY_ON_ME);
    Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/EspionageIntrusionDetected.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::EspionageIntrusionDetected>> autoregEspionageIntrusionDetected;
}
