#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerBanCityProduction.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerBanCityProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2800
const char * AdjustPlayerBanCityProduction::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_CITY_PRODUCTION"; }

// Linux XP2 RVA 0x23d2810
void AdjustPlayerBanCityProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2820
bool AdjustPlayerBanCityProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eBuilding = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    m_eDistrict = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_eProject = GameCore::ProjectTypes(
        args.GetDefinitionIndex("ProjectType", GameCore::Definitions::GetProjectDefinitions(), -1));
    m_bDistrictBuildings = args.GetBooleanValue("BanDistrictBuildings", false);
    return true;
}

// Linux XP2 RVA 0x23d2920
bool AdjustPlayerBanCityProduction::Apply(GameEffects::PlayerReference object) {
    if (m_eBuilding != GameCore::BuildingTypes(-1)) {
        object->EditCities().SetCityProductionBanned(m_eBuilding, true);
    } else if (m_eDistrict != GameCore::DistrictTypes(-1)) {
        const bool districtBuildings = m_bDistrictBuildings;
        GameCore::Player::Cities & cities = object->EditCities();
        if (districtBuildings) {
            cities.SetDistrictBuildingBanned(m_eDistrict, true);
        } else {
            cities.SetCityProductionBanned(m_eDistrict, true);
        }
    } else if (m_eProject != GameCore::ProjectTypes(-1)) {
        object->EditCities().SetCityProductionBanned(m_eProject, true);
    }
    return true;
}

// Linux XP2 RVA 0x23d29a0
bool AdjustPlayerBanCityProduction::Remove(GameEffects::PlayerReference object) {
    if (m_eBuilding != GameCore::BuildingTypes(-1)) {
        object->EditCities().SetCityProductionBanned(m_eBuilding, false);
    } else if (m_eDistrict != GameCore::DistrictTypes(-1)) {
        const bool districtBuildings = m_bDistrictBuildings;
        GameCore::Player::Cities & cities = object->EditCities();
        if (districtBuildings) {
            cities.SetDistrictBuildingBanned(m_eDistrict, false);
        } else {
            cities.SetCityProductionBanned(m_eDistrict, false);
        }
    } else if (m_eProject != GameCore::ProjectTypes(-1)) {
        object->EditCities().SetCityProductionBanned(m_eProject, false);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>> autoregAdjustPlayerBanCityProduction;
}
