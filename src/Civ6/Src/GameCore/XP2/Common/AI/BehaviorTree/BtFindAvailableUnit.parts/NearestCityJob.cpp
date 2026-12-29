#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.parts/NearestCityJob.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.parts/GreatPerson.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "au/GameCore/AI/BehaviorTree/NearestCityJob.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d7700
void NearestCityJob::Execute(const uint32) {
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    const GameCore::Player::Instance & owner = GameCore::Context::Globals::GetPlayer(m_ownerId);
    GameCore::Unit::Instance * const & unit = owner.GetUnits().Find(m_unitId);
    if (!unit || unit->IsDelayedDeath() || !unit->GetLocation().IsValid()) return;

    GameCore::DistrictTypes goalDistrict = m_goalDistrict;
    GameCore::BuildingTypes extraBuilding = GameCore::BuildingTypes(-1);
    bool isGreatPerson = false;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > possiblePlots;
    if (unit->GetGreatPerson().GetClass() != GameCore::GreatPersonClassTypes(-1)) {
        isGreatPerson = true;
        const GameCore::Definition::GreatPersonIndividual * const & gpIndividual =
            unit->GetGreatPerson().GetIndividualDefinition();
        GameCore::Unit::GreatPerson::GetActivationPlots(
            GameCore::GreatPersonIndividualTypes(gpIndividual->GetCollectionIndex()),
            m_ownerId, possiblePlots);
    }

    GameCore::PlotCoord unitLoc = unit->GetLocation();
    uint unitIndex = unit->GetPlot()->GetIndex();
    int bestDistance = 0;
    bool bestSpotHasThreat = false;
    bool foundCity = false;
    if (isGreatPerson) {
        for (const unsigned int & plotIndex : possiblePlots) {
            int dist = map->GetPlotDistance(unitIndex, plotIndex);
            if (!foundCity || dist < bestDistance || bestSpotHasThreat) {
                int influence = owner.GetInfluenceMap().GetInfluence(plotIndex);
                if (m_bestLocation.IsValid() && !bestSpotHasThreat && influence > 0) continue;

                GameCore::Requirements::Results res;
                GameCore::PlotCoord curLocation = map->GetPlot(plotIndex)->GetLocation();
                if (!unit->GetGreatPerson().CanActivate(curLocation, res)) {
                    m_neededDistrict = res.NeededDistrict == GameCore::DistrictTypes(-1)
                        ? m_neededDistrict : res.NeededDistrict;
                    m_needsGreatWorkBuilding |= res.NeedsGreatWorkBuilding;
                } else {
                    bestSpotHasThreat = influence > 0;
                    m_bestLocation = curLocation;
                    foundCity = true;
                    bestDistance = dist;
                }
            }
        }

        for (const GameCore::District::Instance & district : owner.GetDistricts()) {
            int dist = map->GetPlotDistance(unitLoc, district.GetLocation());
            if (!foundCity || dist < bestDistance || bestSpotHasThreat) {
                int influence = owner.GetInfluenceMap().GetInfluence(district.GetLocation());
                if (m_bestLocation.IsValid() && !bestSpotHasThreat && influence > 0) continue;

                GameCore::Requirements::Results res;
                if (!unit->GetGreatPerson().CanActivate(district.GetLocation(), res)) {
                    m_neededDistrict = res.NeededDistrict == GameCore::DistrictTypes(-1)
                        ? m_neededDistrict : res.NeededDistrict;
                    m_needsGreatWorkBuilding |= res.NeedsGreatWorkBuilding;
                } else {
                    bestSpotHasThreat = influence > 0;
                    m_bestLocation = district.GetLocation();
                    foundCity = true;
                    bestDistance = dist;
                }
            }
        }
    } else {
        for (const GameCore::City::Instance & city : owner.GetCities().GetList()) {
            bool isSeaUnit = unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA;
            const GameCore::UnitTypes upgradeUnit = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeUnitType(unit);
            GameCore::ResourceTypes requiredResource = GameCore::ResourceTypes(-1);
            if (upgradeUnit != GameCore::UnitTypes(-1)) {
                const GameCore::Definition::Resource * const & neededResourceDef =
                    GameCore::Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(upgradeUnit))
                        ->GetStrategicResourceReference();
                if (neededResourceDef) {
                    requiredResource = static_cast<GameCore::ResourceTypes>(
                        neededResourceDef->GetCollectionIndex());
                }
            }
            if (requiredResource != GameCore::ResourceTypes(-1) &&
                !GameCore::Map::Resource::Manager::CanAccessResourceForUnitUpgrade(
                    owner.GetID(), unit->GetDomain(), requiredResource)) continue;

            GameCore::PlotCoord cityLocation = city.GetLocation();
            if (isSeaUnit && !city.GetPlot()->IsCoastalLand(-1)) {
                if (GameCore::Definitions::GetDistrictDefinitions().Find(0xcbecc739u)) {
                    goalDistrict = GameCore::DistrictTypes(
                        GameCore::Definitions::GetDistrictDefinitions().Find(0xcbecc739u)->GetCollectionIndex());
                }
            }
            const GameCore::District::Instance * const & district =
                city.GetDistricts().GetDistrict(goalDistrict, false);
            if (district) {
                cityLocation = district->GetLocation();
            }
            const int dist = map->GetPlotDistance(unitLoc, cityLocation);
            if ((!foundCity || dist < bestDistance) &&
                (!isSeaUnit || map->GetPlot(cityLocation)->IsWater() ||
                 map->GetPlot(cityLocation)->IsCoastalLand(-1))) {
                m_bestLocation = cityLocation;
                foundCity = true;
                bestDistance = dist;
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
