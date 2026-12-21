#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Game/Climate/StormModel.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/StormID.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2969450
uint ClimateData::GetStormPlots(const GameCore::Game::Climate::Storm & kStorm, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const {
    aReturnValue.clear();
    const auto & kRandomEventDefinitions = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pMap = GameCore::Context::Globals::GetMap();
    if (kStorm.m_bActive) {
        const int iCurrentPlot = kStorm.m_iCurrentPlot;
        if (iCurrentPlot >= 0) {
            const auto * pCurrentPlot = pMap->GetPlot(iCurrentPlot);
            const GameCore::PlotCoord kLocation = pCurrentPlot->GetLocation();
            aReturnValue.push_back(iCurrentPlot);

            const auto * pRandomEvent = kRandomEventDefinitions.Find(static_cast<uint32>(kStorm.m_eStormType));
            if (pRandomEvent) {
                const int iHexes = pRandomEvent->GetHexes();
                if (iHexes >= 2) {
                    if (iHexes == 3) {
                        const auto * pPlot = pMap->GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(0));
                        if (pPlot) aReturnValue.push_back(pPlot->GetIndex());

                        pPlot = pMap->GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(5));
                        if (pPlot) aReturnValue.push_back(pPlot->GetIndex());
                    } else if (iHexes == 7) {
                        for (int iDirection = 0; iDirection < 6; ++iDirection) {
                            const auto * pPlot = pMap->GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(iDirection));
                            if (pPlot) aReturnValue.push_back(pPlot->GetIndex());
                        }
                    } else if (iHexes == 19) {
                        for (int iDX = -2; iDX < 3; ++iDX) {
                            for (int iDY = -2; iDY < 3; ++iDY) {
                                const auto * pPlot = pMap->GetPlotFromDeltaWithRangeCheck(kLocation, iDX, iDY, 2);
                                if (pPlot) aReturnValue.push_back(pPlot->GetIndex());
                            }
                        }
                    }
                }
            }
        }
    }
    return aReturnValue.size();
}

// Linux XP2 RVA 0x2969b20
bool ClimateData::IsStormRevealed(const GameCore::Game::Climate::Storm & kStorm, GameCore::PlayerTypes ePlayer) const {
    const auto & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    GameCore::Game::Climate::PlotIndexVector aPlots;
    GetStormPlots(kStorm, aPlots);
    bool bRevealed = false;
    auto it = aPlots.begin();
    const auto end = aPlots.end();
    if (it != end) {
        do {
            const int iPlot = *it;
            bRevealed = kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlot));
            ++it;
        } while (it != end && !bRevealed);
    }
    return bRevealed;
}

// Linux XP2 RVA 0x2974f10
bool StormModel::HaveActiveStorm() const {
    return ClimateData::HaveActiveStorm();
}

// Linux XP2 RVA 0x2a135e0
GameCore::StormID StormModel::GetFirstActiveStorm() const {
    return ClimateData::GetFirstActiveStorm();
}

// Linux XP2 RVA 0x2c87cf0
GameCore::StormID StormModel::GetNextActiveStorm(const GameCore::StormID kID) const {
    return ClimateData::GetNextActiveStorm(kID);
}

// Linux XP2 RVA 0x2c87c70
int StormModel::GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    return ClimateData::GetNumStorms(eEvent, eSeverity);
}

// Linux XP2 RVA 0x2c87c90
int StormModel::GetNumStorms() const {
    return ClimateData::GetNumStorms();
}

// Linux XP2 RVA 0x2c87ca0
int StormModel::GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    return ClimateData::GetNumActiveStorms(eEvent, eSeverity);
}

// Linux XP2 RVA 0x2c87cb0
int StormModel::GetNumActiveStorms() const {
    return ClimateData::GetNumActiveStorms();
}

// Linux XP2 RVA 0x2cb74e0
const GameCore::Game::Climate::Storm * StormModel::GetStormByIndex(int iStormIndex) const {
    return ClimateData::GetStormByIndex(iStormIndex);
}

// Linux XP2 RVA 0x2cb7480
const GameCore::Game::Climate::Storm * StormModel::GetActiveStormByIndex(int iStormIndex) const {
    return ClimateData::GetActiveStormByIndex(iStormIndex);
}

// Linux XP2 RVA 0x2974330
const GameCore::Game::Climate::Storm * StormModel::GetStormByID(const GameCore::StormID kID) const {
    return ClimateData::GetStormByID(kID);
}

// Linux XP2 RVA 0x2c87cc0
GameCore::RandomEventTypes StormModel::GetActiveStormTypeAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveStormTypeAtPlot(iPlotIndex);
}

// Linux XP2 RVA 0x213d1e0
const GameCore::Game::Climate::Storm * StormModel::GetActiveStormAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveStormAtPlot(iPlotIndex);
}

// Linux XP2 RVA 0x2c87cd0
GameCore::StormID StormModel::GetActiveStormIDAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveStormIDAtPlot(iPlotIndex);
}

// Linux XP2 RVA 0x2a13600
uint StormModel::GetStormPlots(const GameCore::StormID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetStormPlots(kID, kPlots);
}

// Linux XP2 RVA 0x29749f0
uint StormModel::GetStormPlots(const GameCore::Game::Climate::Storm & kStorm, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetStormPlots(kStorm, kPlots);
}

// Linux XP2 RVA 0x2974950
int StormModel::GetPreviousStormDistanceFromPlot(int iPlotIndex) const {
    return ClimateData::GetPreviousStormDistanceFromPlot(iPlotIndex);
}

// Linux XP2 RVA 0x2974b60
bool StormModel::IsStormRevealed(const GameCore::Game::Climate::Storm & kStorm, GameCore::PlayerTypes ePlayer) const {
    return ClimateData::IsStormRevealed(kStorm, ePlayer);
}

// Linux XP2 RVA 0x2c87d40
bool StormModel::IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const {
    return ClimateData::IsStormRevealed(kID, ePlayer);
}

// Linux XP2 RVA 0x2974c40
bool StormModel::HasHexSufferedStorm(int iPlotIndex) const {
    return ClimateData::HasHexSufferedStorm(iPlotIndex);
}

} // namespace GameCore::Game::Climate

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730d00
StormModel::StormModel() = default;

} // namespace GameCore::Game::Climate
