#include "GameCore/AI/BehaviorTree/NearestCityJob.hpp"
#include "FAutoVariableAccess.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

// Linux XP2 RVA 0x26d7510
bool GameCore::AI::BehaviorTree::NearestCityJob::GetNeedsGreatWorkBuilding() const {
    return m_needsGreatWorkBuilding;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d7500
GameCore::DistrictTypes NearestCityJob::GetNeededDistrict() const { return m_neededDistrict; }

// Linux XP2 RVA 0x26d74c0
GameCore::IDType NearestCityJob::GetUnit() const { return m_unitId; }

// Linux XP2 RVA 0x26d74d0
GameCore::PlotCoord NearestCityJob::GetPlot() const { return m_bestLocation; }

// Linux XP2 RVA 0x26d7400
void NearestCityJob::Initialize(
    const GameCore::Player::Instance & owner, GameCore::IDType unitId,
    GameCore::DistrictTypes goal) {
    m_ownerId = owner.GetID();
    m_unitId = unitId;
    m_goalDistrict = goal;
}

// Linux XP2 RVA 0x26d8130
NearestCityJob::NearestCityJob()
    : m_bestLocation(), m_needsGreatWorkBuilding(false),
      m_neededDistrict(GameCore::DistrictTypes(-1)) {}

// Linux XP2 RVA 0x26d7700
void NearestCityJob::Execute(const uint32) {
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    const GameCore::Player::Instance & owner = GameCore::Context::Globals::GetPlayer(m_ownerId);
    GameCore::Unit::Instance * const & unit = owner.GetUnits().Find(m_unitId);
    if (!unit || unit->IsDelayedDeath() || !unit->GetLocation().IsValid()) return;

    GameCore::DistrictTypes goalDistrict = m_goalDistrict;
    GameCore::BuildingTypes extraBuilding = GameCore::BuildingTypes(-1);
    bool isGreatPerson;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > possiblePlots;
    if (unit->GetGreatPerson().GetClass() != GameCore::GreatPersonClassTypes(-1)) {
        isGreatPerson = true;
        const GameCore::Definition::GreatPersonIndividual * const & gpIndividual =
            unit->GetGreatPerson().GetIndividualDefinition();
        GameCore::Unit::GreatPerson::GetActivationPlots(
            GameCore::GreatPersonIndividualTypes(gpIndividual->GetCollectionIndex()),
            m_ownerId, possiblePlots);
    } else {
        isGreatPerson = false;
    }

    GameCore::PlotCoord unitLoc = unit->GetLocation();
    uint unitIndex = unit->GetPlot()->GetIndex();
    bool foundCity = false;
    bool bestSpotHasThreat = false;
    int bestDistance = 0;
    if (isGreatPerson) {
        for (const unsigned int & plotIndex : possiblePlots) {
            int dist = map->GetPlotDistance(unitIndex, plotIndex);
            if (!bestSpotHasThreat && foundCity && dist >= bestDistance) continue;

            int influence = owner.GetInfluenceMap().GetInfluence(plotIndex);
            if (!bestSpotHasThreat && influence > 0 && m_bestLocation.IsValid()) continue;

            GameCore::Requirements::Results res;
            GameCore::PlotCoord curLocation = map->GetPlot(plotIndex)->GetLocation();
            if (unit->GetGreatPerson().CanActivate(curLocation, res)) {
                m_bestLocation = curLocation;
                foundCity = true;
                bestSpotHasThreat = influence > 0;
                bestDistance = dist;
            } else {
                GameCore::DistrictTypes neededDistrict = res.NeededDistrict;
                if (neededDistrict == GameCore::DistrictTypes(-1)) neededDistrict = m_neededDistrict;
                m_neededDistrict = neededDistrict;
                m_needsGreatWorkBuilding |= res.NeedsGreatWorkBuilding;
            }
        }

        for (const GameCore::District::Instance & district : owner.GetDistricts()) {
            int dist = map->GetPlotDistance(unitLoc, district.GetLocation());
            if (!bestSpotHasThreat && foundCity && dist >= bestDistance) continue;

            int influence = owner.GetInfluenceMap().GetInfluence(district.GetLocation());
            if (!bestSpotHasThreat && influence > 0 && m_bestLocation.IsValid()) continue;

            GameCore::Requirements::Results res;
            GameCore::PlotCoord curLocation = district.GetLocation();
            if (unit->GetGreatPerson().CanActivate(curLocation, res)) {
                m_bestLocation = district.GetLocation();
                foundCity = true;
                bestSpotHasThreat = influence > 0;
                bestDistance = dist;
            } else {
                GameCore::DistrictTypes neededDistrict = res.NeededDistrict;
                if (neededDistrict == GameCore::DistrictTypes(-1)) neededDistrict = m_neededDistrict;
                m_neededDistrict = neededDistrict;
                m_needsGreatWorkBuilding |= res.NeedsGreatWorkBuilding;
            }
        }
        return;
    }

    foundCity = false;
    bestDistance = 0;
    for (const GameCore::City::Instance & city : owner.GetCities().GetList()) {
        bool isSeaUnit = unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA;
        const GameCore::UnitTypes upgradeUnit = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeUnitType(unit);
        GameCore::ResourceTypes requiredResource = GameCore::ResourceTypes(-1);
        if (upgradeUnit != GameCore::UnitTypes(-1)) {
            const GameCore::Definition::Unit * const & upgradeUnitDef =
                GameCore::Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(upgradeUnit));
            const GameCore::Definition::Resource * const & neededResourceDef =
                upgradeUnitDef->GetStrategicResourceReference();
            if (neededResourceDef) {
                requiredResource = static_cast<GameCore::ResourceTypes>(
                    neededResourceDef->GetCollectionIndex());
                if (requiredResource != GameCore::ResourceTypes(-1) &&
                    !GameCore::Map::Resource::Manager::CanAccessResourceForUnitUpgrade(
                        owner.GetID(), unit->GetDomain(), requiredResource)) continue;
            }
        }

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
        if (foundCity && dist >= bestDistance) continue;
        if (isSeaUnit) {
            const GameCore::Map::Plot::Instance * const plot = map->GetPlot(cityLocation);
            if (!plot->IsWater() && !plot->IsCoastalLand(-1)) continue;
        }
        m_bestLocation = cityLocation;
        foundCity = true;
        bestDistance = dist;
    }
}

} // namespace GameCore::AI::BehaviorTree
