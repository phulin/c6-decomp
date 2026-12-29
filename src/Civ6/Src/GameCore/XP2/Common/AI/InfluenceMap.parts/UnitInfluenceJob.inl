#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.parts/UnitInfluenceJob.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "CivTech/Libs/Platform/Windows/Platform_CriticalSection.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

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
