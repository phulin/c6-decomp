#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustSettledForeignContinentUnitClass.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustSettledForeignContinentUnitClass.cpp.h"

// Linux XP2 RVA 0x23d6c10
bool GameEffects::Effects::AdjustSettledForeignContinentUnitClass::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6b40
const char * AdjustSettledForeignContinentUnitClass::GetTypeName() { return "EFFECT_SETTLED_FOREIGN_CONTINENT_UNIT_CLASS"; }

// Linux XP2 RVA 0x23d6b50
void AdjustSettledForeignContinentUnitClass::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6b60
bool AdjustSettledForeignContinentUnitClass::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eClass = GameCore::UnitPromotionClassTypes(
        args.GetDefinitionIndex("UnitPromotionClassType", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d6bd0
bool AdjustSettledForeignContinentUnitClass::Apply(GameEffects::PlayerReference object) {
    object->SetFoundForeignContinentCityAddUnitClasses(m_eClass);
    return true;
}

// Linux XP2 RVA 0x23d6bf0
bool AdjustSettledForeignContinentUnitClass::Remove(GameEffects::PlayerReference object) {
    object->RemoveFoundForeignContinentCityAddUnitClasses(m_eClass);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustSettledForeignContinentUnitClass.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>> autoregAdjustSettledForeignContinentUnitClass;
}
