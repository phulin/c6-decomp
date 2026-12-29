#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_EspionageIntrusionDetected.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::EspionageIntrusionDetected>> autoregEspionageIntrusionDetected;
}
