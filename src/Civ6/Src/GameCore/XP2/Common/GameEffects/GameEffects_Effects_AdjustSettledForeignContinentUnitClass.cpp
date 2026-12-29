#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustSettledForeignContinentUnitClass.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>> autoregAdjustSettledForeignContinentUnitClass;
}
