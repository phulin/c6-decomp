#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerBanCityProduction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerBanCityProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>> autoregAdjustPlayerBanCityProduction;
}
