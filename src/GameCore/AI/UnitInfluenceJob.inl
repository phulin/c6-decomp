#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/AI/UnitInfluenceJob.hpp"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/AI/PlotCoordVector.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/PlotIndex.inl"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/ConductRaid.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "Platform/CriticalSection.hpp"
#include "Types/Vector.inl"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x2142b20
inline void UnitInfluenceJob::Intialize(GameCore::PlayerTypes eForPlayer, UnitVector * paUnits,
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

// Linux XP2 RVA 0x2142b40
inline void UnitInfluenceJob::ExecuteIndex(uint uiIndex) {
    const Unit::Instance * pkEnemyUnit = m_paUnits->at(uiIndex);
    int movesRemaining = pkEnemyUnit->GetRange();
    [[maybe_unused]] int range = pkEnemyUnit->GetMaxMoves();
    bool isReligiousCombat = false;
    short combatValue;
    if (pkEnemyUnit->GetBombardCombat() > 0) {
        combatValue = pkEnemyUnit->GetCombat(false) > pkEnemyUnit->GetBombardCombat() -
            Context::Globals::GetParameters()->COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER()
            ? pkEnemyUnit->GetCombat(false)
            : pkEnemyUnit->GetBombardCombat() -
                Context::Globals::GetParameters()->COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER();
    } else {
        combatValue = pkEnemyUnit->GetCombat(false) > pkEnemyUnit->GetRangedCombat()
            ? pkEnemyUnit->GetCombat(false) : pkEnemyUnit->GetRangedCombat();
    }
    if (pkEnemyUnit->GetReligion().GetSpreadCharges() > 0) {
        combatValue = pkEnemyUnit->GetReligion().GetReligiousStrength();
        isReligiousCombat = true;
    }

    int combatRange = pkEnemyUnit->GetRange();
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
    } else {
        movablePlots.Initialize(pkEnemyUnit, movesRemaining > 0, 1);
        Formation::Movement::BreadthFirstSearch(pkEnemyUnit->GetFormation(), movablePlots,
                                                 true, 1, 0x311);
        PlotCoordVector shootablePlots;
        shootablePlots.reserve(36);
        for (PlotCoord & plotCoord : movablePlots) {
            const int curDistance = map.GetPlotDistance(plotCoord, unitLocation);
            (void)curDistance;
            for (int dX = -combatRange; dX <= combatRange; ++dX) {
                for (int dY = -combatRange; dY <= combatRange; ++dY) {
                    const Map::Plot::Instance * rangedPlot = map.GetPlotFromDeltaWithRangeCheck(
                        plotCoord, dX, dY, combatRange);
                    if (!rangedPlot)
                        continue;
                    if (std::find(movablePlots.begin(), movablePlots.end(), rangedPlot->GetLocation()) !=
                        movablePlots.end())
                        continue;
                    if (std::find(shootablePlots.begin(), shootablePlots.end(), rangedPlot->GetLocation()) ==
                        shootablePlots.end())
                        shootablePlots.push_back(rangedPlot->GetLocation());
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
            for (const PlotCoord & plotCoord : movablePlots)
                map.IterateRing(plotCoord, 1, checkForCoast);
        }

        if (m_pkInfluenceLock)
            m_pkInfluenceLock->Enter();
        for (PlotCoord & plotCoord : movablePlots) {
            if (!isReligiousCombat)
                m_paInfluence->at(map.GetPlotIndex(plotCoord)) += combatValue;
            else
                m_paReligiousInfluence->at(map.GetPlotIndex(plotCoord)) += combatValue;
        }
        for (PlotCoord & plotCoord : shootablePlots)
            m_paInfluence->at(map.GetPlotIndex(plotCoord)) += static_cast<short>(combatValue);
        if (m_pkInfluenceLock)
            m_pkInfluenceLock->Leave();
    }
}

} // namespace GameCore::AI
