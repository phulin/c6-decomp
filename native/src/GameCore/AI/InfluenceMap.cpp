#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "Types/Vector.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitInfluenceJob.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "Platform/CriticalSection.hpp"
#include "Platform/JobSet.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2140fe0
InfluenceMap::~InfluenceMap() {
    Uninitialize();
}

// Linux XP2 RVA 0x21411b0
void InfluenceMap::Allocate() {
    if (Context::Globals::GetMap()) {
        const int numPlots = Context::Globals::GetMap()->GetPlotCount();
        if (numPlots > 0) {
            m_influence.edit().assign(static_cast<unsigned>(numPlots), 0);
            m_religiousInfluence.edit().assign(static_cast<unsigned>(numPlots), 0);
        }
    }
}

// Linux XP2 RVA 0x2141bf0
bool InfluenceMap::ShouldIgnorePlayer(const GameCore::Player::Instance & player) const {
    return !player.IsAtWarWith(m_player->GetID());
}

// Linux XP2 RVA 0x2141c10
bool InfluenceMap::ShouldIgnoreUnit(const GameCore::Unit::Instance & unit) const {
    const auto& visibility = Context::Globals::GetPlayerVisibility(m_player->GetID());
    return unit.IsDelayedDeath() || !unit.IsCombat() || !unit.GetLocation().IsValid() ||
        !visibility.IsVisible(&unit);
}

// Linux XP2 RVA 0x2141c80
bool InfluenceMap::ShouldIgnoreDistrict(const GameCore::District::Instance & district) const {
    const auto& visibility = Context::Globals::GetPlayerVisibility(m_player->GetID());
    return !visibility.IsVisible(district.GetPlot()->GetIndex());
}

// Linux XP2 RVA 0x2141d60
int InfluenceMap::GetInfluence(int index) const {
    const unsigned size = m_influence.get().size();
    if (index >= 0 && size > 0 && index < m_influence.get().size())
        return m_influence.get()[index];
    return 0;
}

// Linux XP2 RVA 0x2141db0
int InfluenceMap::GetInfluence(const GameCore::PlotCoord & plot) const {
    return GetInfluence(Context::Globals::GetMap()->GetPlotIndex(plot));
}

// Linux XP2 RVA 0x2141de0
int InfluenceMap::GetReligiousInfluence(int index) const {
    const unsigned size = m_religiousInfluence.get().size();
    if (index >= 0 && size > 0 && index < m_religiousInfluence.get().size())
        return m_religiousInfluence.get()[index];
    return 0;
}

// Linux XP2 RVA 0x2141e30
const Map::Plot::Instance* InfluenceMap::GetSafestMovePlotFor(Unit::Instance* unit, FixedPointT<8>,
    const LocationVector* excludedPlots, bool canSwap, PlotCoord goal, int needMovesLeft) const {
    FixedPointT<8> movesRemaining(0);
    const auto* map = Context::Globals::GetMap();
    const auto* movePlots = unit->GetAiPlanner();
    if (!movePlots) return nullptr;
    const PlotCoord unitLocation = unit->GetLocation();
    const auto& falloutManager = Game::Fallout::Manager::Get();
    const bool useReligiousInfluence = unit->GetReligion().GetSpreadCharges() > 0;

    auto moveInfo = movePlots->begin();
    const auto end = movePlots->end();
    if (moveInfo == end) return nullptr;

    const Map::Plot::Instance* bestPlot = nullptr;
    int resultDistFromStart = 0;
    bool resultInWater = false;
    bool resultInCity;
    bool resultInTerritory = false;
    bool resultHasZeroDangerMove = false;
    int lowestDanger = 0;
    int distToGoal = -1;

    for (; moveInfo != end; ++moveInfo) {
        const auto& loc = *moveInfo;
        if (loc.NumTurns > 1) continue;
        if (excludedPlots && std::find(excludedPlots->begin(), excludedPlots->end(), loc.ReachablePosition) != excludedPlots->end())
            continue;
        FixedPointT<8> minimum(needMovesLeft);
        if (loc.MovesRemaining < minimum) continue;
        const auto* evalPlot = map->GetPlot(loc.ReachablePosition);
        if (falloutManager.HasFallout(evalPlot->GetIndex())) continue;

        const auto cityOwner = evalPlot->GetCityAttributes().GetWorkingCity().GetPlayer();
        const auto plotDistrict = evalPlot->GetCityAttributes().GetDistrictType();
        const auto& plotUnits = map->GetUnits().GetUnits(loc.ReachablePosition, unit->GetLocationLayer());
        bool hasEnemyCombatUnit = false;
        if (!canSwap && Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), plotUnits, false))
            continue;
        if (Unit::Placement::HasVisibleEnemyUnit(unit->GetFormation(), plotUnits, &hasEnemyCombatUnit) &&
            hasEnemyCombatUnit)
            continue;

        int danger = GetInfluence(evalPlot->GetIndex());
        if (useReligiousInfluence)
            danger += GetReligiousInfluence(evalPlot->GetIndex());
        const bool isZeroDanger = danger <= 0;
        bool isInCity = false;
        if (plotDistrict != static_cast<DistrictTypes>(-1) && cityOwner == unit->GetOwner())
            isInCity = Definitions::GetDistrictDefinitions().At(static_cast<uint>(plotDistrict))->GetHitPoints().IsValid();
        const auto plotOwner = evalPlot->GetOwner();
        const bool isInTerritory = plotOwner == unit->GetOwner();
        const bool isInWater = evalPlot->IsWater();
        const int distFromStart = map->GetPlotDistance(unit->GetLocation(), loc.ReachablePosition);
        bool updateBestValue = bestPlot == nullptr;

        if (!updateBestValue) {
            if (!resultInWater) {
                const int combat = unit->GetCombat(true);
                if (combat == 0) {
                    if (danger > 0 && isInWater && unit->GetFormation()->GetUnitCount() == 1)
                        continue;
                }
            }

            if (isInCity) {
                updateBestValue = !isZeroDanger || danger < lowestDanger;
            } else if (!isZeroDanger || danger > 0) {
                if (isInTerritory) {
                    if (!(resultInCity || isZeroDanger)) {
                        if (!resultInTerritory) {
                            updateBestValue = true;
                        } else if (danger < lowestDanger) {
                            updateBestValue = true;
                        } else if (danger == lowestDanger && loc.MovesRemaining < movesRemaining) {
                            updateBestValue = true;
                        }
                    }
                } else {
                    if (goal.IsValid() && (distToGoal < 0 || map->GetPlotDistance(loc.ReachablePosition, goal) < distToGoal)) {
                        if (unit->GetCombat(false) > 0 || map->GetPlotDistance(loc.ReachablePosition, goal) > 0)
                            updateBestValue = true;
                    }
                    if (!updateBestValue)
                        updateBestValue = danger < lowestDanger ||
                            (danger == lowestDanger && distFromStart > resultDistFromStart);
                }
            } else if (!resultInCity) {
                updateBestValue = true;
            } else if (resultHasZeroDangerMove || !isInTerritory) {
                updateBestValue = loc.MovesRemaining < movesRemaining;
            } else {
                updateBestValue = true;
            }
        }

        if (!updateBestValue) continue;
        movesRemaining = loc.MovesRemaining;
        if (goal.IsValid()) distToGoal = map->GetPlotDistance(loc.ReachablePosition, goal);
        bestPlot = evalPlot;
        resultDistFromStart = distFromStart;
        resultInWater = isInWater;
        resultInCity = isInCity;
        resultInTerritory = isInTerritory;
        resultHasZeroDangerMove = isZeroDanger;
        lowestDanger = danger;
    }
    return bestPlot;
}

} // namespace GameCore::AI
