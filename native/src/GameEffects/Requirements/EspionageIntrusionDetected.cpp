#include "GameEffects/Requirements/EspionageIntrusionDetected.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"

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
    m_OnEspionageDetectedHandle = parameters.GameEffects.GetSignals().OnSpyDetected.Subscribe(
        // Linux XP2 RVA 0x23ff830
        [this](const GameCore::Player::Instance* pkDetectingPlayer, const GameCore::Player::Instance* pkSpyingPlayer) {
            OnEspionageDetected(pkDetectingPlayer, pkSpyingPlayer);
        });
    return true;
}

} // namespace GameEffects::Requirements
