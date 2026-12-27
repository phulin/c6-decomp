#include "FixedPointT.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/PlayerSendOutGoldToEmergenciesOfType.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Emergency/Instance.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Types/Vector.inl"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerSendOutGoldToEmergenciesOfType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>> autoregPlayerSendOutGoldToEmergenciesOfType;
}
