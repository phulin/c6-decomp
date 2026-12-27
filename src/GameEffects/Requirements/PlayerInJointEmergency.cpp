#include "GameEffects/Requirements/PlayerInJointEmergency.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "au/GameEffects/Requirements/PlayerInJointEmergency.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3730
bool PlayerInJointEmergency::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    m_localEmergencyInstance = nullptr;
    GameEffects::ArgumentProcessor arguments(parameters);
    m_bHostileOnly = arguments.GetBooleanValue("HostileOnly", false);

    auto & signals = parameters.GameEffects.GetSignals();
    const auto onEmergencyStartOrEnd =
        // Linux XP2 RVA 0x241a8a0
        [this](GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency,
               int extra) {
            OnEmergencyStartOrEnd(target, emergency, extra);
        };
    m_OnEmergencyStartHandle = signals.OnEmergencyStarted.Subscribe(onEmergencyStartOrEnd);
    m_OnEmergencyEndHandle = signals.OnEmergencyEnded.Subscribe(onEmergencyStartOrEnd);
    return true;
}

// Linux XP2 RVA 0x23f3710
const char * PlayerInJointEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_IN_JOINT_EMERGENCY"; }

// Linux XP2 RVA 0x23f3720
void PlayerInJointEmergency::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f38a0
// Linux XP2 RVA 0x23f3920
PlayerInJointEmergency::~PlayerInJointEmergency() {
    m_OnEmergencyStartHandle.Unsubscribe();
    m_OnEmergencyEndHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f3940
RequirementState PlayerInJointEmergency::Test() {
    const auto* owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    auto result = RequirementState::NotMet;
    if (m_localEmergencyInstance && m_localEmergencyInstance->GetTarget() != owner->GetID() &&
        m_localEmergencyInstance->GetTarget() != player->GetID() &&
        m_localEmergencyInstance->ContainsPlayerID(owner->GetID()) &&
        m_localEmergencyInstance->ContainsPlayerID(player->GetID())) {
        if (!m_bHostileOnly) {
            result = RequirementState::Met;
        } else {
            const auto* alliance = GameCore::Definitions::GetEmergencyAllianceDefinitions().Find(
                static_cast<unsigned>(m_localEmergencyInstance->GetType()));
            if (alliance) {
                const auto* expansion = GameCore::Definitions::GetEmergencyAlliance_XP2Definitions().Find(
                    alliance->GetEmergencyTypeHash());
                result = expansion
                    ? (expansion->IsHostile() ? RequirementState::Met : RequirementState::NotMet)
                    : RequirementState::Met;
            }
        }
    }
    m_localEmergencyInstance = nullptr;
    return result;
}

// Linux XP2 RVA 0x23f3a90
void PlayerInJointEmergency::OnEmergencyStartOrEnd(
    GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int) {
    const auto * owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto * player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (owner->GetID() != target && player->GetID() != target &&
        owner->GetID() != player->GetID()) {
        m_localEmergencyInstance = GameCore::Emergency::Manager::Get().GetEmergency(target, emergency);
        Invalidate();
    }
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerInJointEmergency.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerInJointEmergency>> autoregPlayerInJointEmergency;
}
