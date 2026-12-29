#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_PlayerSendGoldToEmergenciesOfType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameEffects/Effects/PlayerSendOutGoldToEmergenciesOfType.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dd6a0
const char * PlayerSendOutGoldToEmergenciesOfType::GetTypeName() { return "EFFECT_PLAYER_SEND_GOLD_TO_EMERGENCIES_OF_TYPE"; }

// Linux XP2 RVA 0x23dd6b0
void PlayerSendOutGoldToEmergenciesOfType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dd6c0
bool PlayerSendOutGoldToEmergenciesOfType::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_xAmount = args.GetNumericValue("Amount", 0);
    m_eEmergency = GameCore::EmergencyTypes(args.GetDefinitionHash(
        "EmergencyType", GameCore::Definitions::GetEmergencyAllianceDefinitions(), UINT64_MAX));
    return true;
}

// Linux XP2 RVA 0x23dd780
bool PlayerSendOutGoldToEmergenciesOfType::Apply(GameEffects::PlayerReference object) {
    ::Types::Vector<const GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> > emergencies;
    GameCore::Emergency::Manager::Get().GetCurrentEmergencies(emergencies);

    for (const auto* current : emergencies) {
        if (current->GetTarget() != GameCore::PlayerTypes::NO_PLAYER &&
            current->ContainsPlayerID(object->GetID()) && current->GetTarget() != object->GetID() &&
            static_cast<int>(current->GetType()) == GameCore::Definitions::GetEmergencyAllianceDefinitions().FindIndex(
                static_cast<unsigned int>(m_eEmergency))) {
            auto& target = GameCore::Player::Manager::GetInstance().GetPlayer(current->GetTarget());
            target.EditTreasury().ChangeGoldBalance(m_xAmount);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23dd8f0
bool PlayerSendOutGoldToEmergenciesOfType::Remove(GameEffects::PlayerReference object) { return true; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>> autoregPlayerSendOutGoldToEmergenciesOfType;
}
