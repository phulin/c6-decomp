#include "FAutoVariableAccess.inl"
#include "GameCore/AI/UnitInfluenceJob.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/AI/PlotCoordVector.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "Platform/CriticalSection.hpp"

#include <algorithm>

extern "C" int _InterlockedCompareExchange(volatile int * destination, int exchange, int comparand);

namespace GameCore::AI {

// Linux XP2 RVA 0x2142af0
UnitInfluenceJob::UnitInfluenceJob() {
    m_pkInfluenceLock = nullptr;
    m_paUnits = nullptr;
    m_paAvailableUnits = nullptr;
    m_paInfluence = nullptr;
}

// Linux XP2 RVA 0x2142b20
void UnitInfluenceJob::Intialize(GameCore::PlayerTypes eForPlayer, UnitVector * paUnits,
                                 AvailableUnitsVector * paAvailableUnits, InfluenceVector * paInfluence,
                                 InfluenceVector * paReligiousInfluence,
                                 Platform::CriticalSection * pkInfluenceLock) {
    m_eForPlayer = eForPlayer;
    m_paUnits = paUnits;
    m_paAvailableUnits = paAvailableUnits;
    m_paInfluence = paInfluence;
    m_paReligiousInfluence = paReligiousInfluence;
    m_pkInfluenceLock = pkInfluenceLock;
}

// Linux XP2 RVA 0x21434c0
void UnitInfluenceJob::Execute(const uint32) {
    const uint uiCount = m_paAvailableUnits->size();
    for (uint uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
        if (_InterlockedCompareExchange(
                reinterpret_cast<volatile int *>(&m_paAvailableUnits->at(uiIndex)), 1, 0) == 0)
            ExecuteIndex(uiIndex);
    }
}

// Linux XP2 RVA 0x2142b40
void UnitInfluenceJob::ExecuteIndex(uint uiIndex) {
    const Unit::Instance * pkEnemyUnit = m_paUnits->at(uiIndex);
    int movesRemaining;
    bool isReligiousCombat;
    short combatValue;
    const int range = pkEnemyUnit->GetRange();
    movesRemaining = pkEnemyUnit->GetMaxMoves();
    (void)movesRemaining;

    const int bombardCombat = pkEnemyUnit->GetBombardCombat();
    const int combat = pkEnemyUnit->GetCombat(false);
    if (bombardCombat > 0) {
        const int adjustedBombardCombat = pkEnemyUnit->GetBombardCombat() -
            Context::Globals::GetParameters()->COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER();
        if (combat > adjustedBombardCombat)
            combatValue = pkEnemyUnit->GetCombat(false);
        else
            combatValue = pkEnemyUnit->GetBombardCombat() -
                Context::Globals::GetParameters()->COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER();
    } else if (combat > pkEnemyUnit->GetRangedCombat()) {
        combatValue = pkEnemyUnit->GetCombat(false);
    } else {
        combatValue = pkEnemyUnit->GetRangedCombat();
    }
    isReligiousCombat = pkEnemyUnit->GetReligion().GetSpreadCharges() > 0;
    if (isReligiousCombat)
        combatValue = pkEnemyUnit->GetReligion().GetReligiousStrength();

    const int combatRange = pkEnemyUnit->GetRange();
    const PlotCoord unitLocation = pkEnemyUnit->GetLocation();
    Planning::PlotsOnly movablePlots;
    const Map::Instance & map = Map::GetInstance();
    const DomainTypes eDomain = pkEnemyUnit->GetDomain();
    if (eDomain == static_cast<DomainTypes>(1)) {
        if (m_pkInfluenceLock)
            m_pkInfluenceLock->Enter();
        for (int dX = -combatRange; dX <= combatRange; ++dX) {
            for (int dY = -combatRange; dY <= combatRange; ++dY) {
                const int iPlotIndex = map.GetPlotIndexFromDeltaWithRangeCheck(
                    unitLocation, dX, dY, combatRange);
                if (iPlotIndex >= 0)
                    m_paInfluence->at(iPlotIndex) += combatValue;
            }
        }
        if (m_pkInfluenceLock)
            m_pkInfluenceLock->Leave();
        return;
    }

    movablePlots.Initialize(pkEnemyUnit, range > 0, 1);
    Formation::Movement::BreadthFirstSearch(pkEnemyUnit->GetFormation(), movablePlots,
                                             true, 1, 0x311);
    PlotCoordVector shootablePlots;
    shootablePlots.reserve(36);
    for (PlotCoord & plotCoord : movablePlots) {
        const int curDistance = map.GetPlotDistance(unitLocation, plotCoord);
        (void)curDistance;
        for (int dX = -combatRange; dX <= combatRange; ++dX) {
            for (int dY = -combatRange; dY <= combatRange; ++dY) {
                const Map::Plot::Instance * rangedPlot = map.GetPlotFromDeltaWithRangeCheck(
                    plotCoord, dX, dY, combatRange);
                if (rangedPlot &&
                    std::find(movablePlots.begin(), movablePlots.end(), rangedPlot->GetLocation()) ==
                        movablePlots.end() &&
                    std::find(shootablePlots.begin(), shootablePlots.end(), rangedPlot->GetLocation()) ==
                        shootablePlots.end()) {
                    shootablePlots.push_back(rangedPlot->GetLocation());
                }
            }
        }
    }

    if (pkEnemyUnit->GetCombatModifiers().CanConductRaid()) {
        // Linux XP2 RVA 0x21437b0
        const auto checkForCoast = [&shootablePlots](const Map::Plot::Instance * pkPlot) {
            if (!pkPlot->IsWater() &&
                std::find(shootablePlots.begin(), shootablePlots.end(), pkPlot->GetLocation()) ==
                    shootablePlots.end()) {
                shootablePlots.push_back(pkPlot->GetLocation());
            }
        };
        for (PlotCoord & plotCoord : movablePlots)
            map.IterateRing(plotCoord, 1, checkForCoast);
    }

    if (m_pkInfluenceLock)
        m_pkInfluenceLock->Enter();
    for (PlotCoord & plotCoord : movablePlots) {
        if (isReligiousCombat)
            m_paReligiousInfluence->at(map.GetPlotIndex(plotCoord)) += combatValue;
        else
            m_paInfluence->at(map.GetPlotIndex(plotCoord)) += combatValue;
    }
    for (PlotCoord & plotCoord : shootablePlots)
        m_paInfluence->at(map.GetPlotIndex(plotCoord)) += static_cast<short>(combatValue);
    if (m_pkInfluenceLock)
        m_pkInfluenceLock->Leave();
}

} // namespace GameCore::AI
