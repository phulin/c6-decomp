#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_PlayerInJointEmergency.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2Scores.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2.auto.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3730
bool PlayerInJointEmergency::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    m_localEmergencyInstance = nullptr;
    GameEffects::ArgumentProcessor arguments(parameters);
    m_bHostileOnly = arguments.GetBooleanValue("HostileOnly", false);

    const auto onEmergencyStartOrEnd =
        // Linux XP2 RVA 0x241a8a0
        [this](GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency,
               int extra) {
            OnEmergencyStartOrEnd(target, emergency, extra);
        };
    auto& signals = parameters.GameEffects.GetSignals();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerInJointEmergency>> autoregPlayerInJointEmergency;
}
