#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantCityYieldBuildingCreated.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Effects/CityModifiers.cpp.h"

#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantCityYieldBuildingCreated.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369de0
const char * GrantCityYieldBuildingCreated::GetTypeName() { return "EFFECT_GRANT_CITY_YIELD_PERCENT_BUILDING_CREATED_COST"; }

// Linux XP2 RVA 0x2369df0
void GrantCityYieldBuildingCreated::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2369e00
bool GrantCityYieldBuildingCreated::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bIncludeWonder = args.GetBooleanValue("IncludeWonder", true);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_BuildingProductionPercent = args.GetNumericValue("BuildingProductionPercent", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>> autoregGrantCityYieldBuildingCreated;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369ef0
bool GrantCityYieldBuildingCreated::Apply(GameEffects::CityReference object) {
    object->ChangeYieldPerBuildingComplete(m_Yield, m_BuildingProductionPercent);
    if (m_bIncludeWonder) object->ChangeYieldPerWonderComplete(m_Yield, m_BuildingProductionPercent);
    return true;
}

// Linux XP2 RVA 0x2369f30
bool GrantCityYieldBuildingCreated::Remove(GameEffects::CityReference object) {
    object->ChangeYieldPerBuildingComplete(m_Yield, -m_BuildingProductionPercent);
    if (m_bIncludeWonder) object->ChangeYieldPerWonderComplete(m_Yield, -m_BuildingProductionPercent);
    return true;
}

} // namespace GameEffects::Effects
