#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/ChangeUnitOperationAvailable.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/ChangeUnitOperationAvailable.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d97e0
const char * ChangeUnitOperationAvailable::GetTypeName() { return "EFFECT_CHANGE_UNIT_OPERATION_AVAILABILITY"; }

// Linux XP2 RVA 0x23d97f0
void ChangeUnitOperationAvailable::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d9800
bool ChangeUnitOperationAvailable::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eOperationType = GameCore::UnitOperationTypes(
        args.GetDefinitionIndex("OperationType", GameCore::Definitions::GetUnitOperationDefinitions(), UINT32_MAX));
    m_bAvailable = args.GetBooleanValue("Available", false);
    return true;
}

// Linux XP2 RVA 0x23d98a0
bool ChangeUnitOperationAvailable::Apply(GameEffects::UnitReference object) {
    object->SetOperationDisabled(m_eOperationType, !m_bAvailable);
    return true;
}

// Linux XP2 RVA 0x23d98c0
bool ChangeUnitOperationAvailable::Remove(GameEffects::UnitReference object) {
    object->SetOperationDisabled(m_eOperationType, m_bAvailable);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/ChangeUnitOperationAvailable.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>> autoregChangeUnitOperationAvailable;
}
