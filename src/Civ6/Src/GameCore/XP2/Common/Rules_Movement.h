#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Movement {

enum InstanceKind { MOVEMENT = -854460860, };

} // namespace GameCore::Rules::Movement

namespace GameCore::Formation { class Instance; }
namespace GameCore::Formation::MovementCost { class Values; }
namespace GameCore { struct LayeredPlotCoord; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Movement_Shared.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Movement {

class Instance : public GameCore::Rules::Movement::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2becea0
    Instance();
    // XP2 declaration 0x2bece70
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bece90
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bef000
    virtual uint GetID() const;
    // XP2 declaration 0x2becef0
    virtual void Initialize();
    // XP2 declaration 0x2becf00
    virtual void InitializePostLoad();
    // XP2 declaration 0x2becf10
    virtual void Uninitialize();
    // XP2 declaration 0x2beced0
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2becee0
    virtual void Write(::Serialization::OStream & stream);
    // XP2 declaration 0x2becf40
    bool IsInEnemyZOC(GameCore::PlayerTypes ePlayer, GameCore::DomainTypes eDomain, GameCore::ReligionTypes eReligion, GameCore::LayeredPlotCoord kLocation, const GameCore::Map::Plot::Instance * pkFinalDestPlot, bool bWillBeStacked);
    // XP2 declaration 0x2bed340
    bool IsInEnemyZOC(GameCore::PlayerTypes ePlayer, GameCore::DomainTypes eDomain, GameCore::ReligionTypes eReligion, GameCore::LayeredPlotCoord kLocation, GameCore::PlotCoord kFinalDestinationLocation, bool bWillBeStacked);
    // XP2 declaration 0x2bed3b0
    bool IsRiverCrossing(const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot);
    // XP2 declaration 0x2bed460
    bool IsBridgeBetweenPlots(const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot);
    // XP2 declaration 0x2bed4f0
    GameCore::TerritoryTypes GetDiplomaticTerritory(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2bed5a0
    void ToPlotCity(GameCore::Formation::MovementCost::Values & kValues);
    // XP2 declaration 0x2bed5f0
    void ToPlotTerrain(GameCore::Formation::MovementCost::Values & kValues);
    // XP2 declaration 0x2bed680
    void ToPlotFeature(GameCore::Formation::MovementCost::Values & kValues);
    // XP2 declaration 0x2bed700
    void ToPlotImprovement(GameCore::Formation::MovementCost::Values & kValues);
    // XP2 declaration 0x2bed760
    void AlongRoute(GameCore::Formation::MovementCost::Values & kValues);
    // XP2 declaration 0x2bed890
    void CrossingRiver(GameCore::Formation::MovementCost::Values & kValues);
    // XP2 declaration 0x2bed8f0
    void CrossingPortal(GameCore::Formation::MovementCost::Values & kValues);
    // XP2 declaration 0x2bed9f0
    void Embarking(GameCore::Formation::MovementCost::Values & kValues);
    // XP2 declaration 0x2bedbb0
    void Disembarking(GameCore::Formation::MovementCost::Values & kValues);
    // XP2 declaration 0x2bedd70
    bool CanEmbarkTo(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, bool bOverrideEmbarkedCheck);
    // XP2 declaration 0x2bedeb0
    bool CanDisembarkTo(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, bool bOverrideEmbarkedCheck, bool breakMixedFormation);
    // XP2 declaration 0x2bee850
    bool IsOccupiedByEnemy(GameCore::PlayerTypes ePlayer, int iPlotID, bool bIsMajor);
    // XP2 declaration 0x2bedff0
    GameCore::PlotCoord GetBestRetreatLocation(const GameCore::Unit::Instance * pkUnit, GameCore::Player::CityID kOfflimitsCity);
    // XP2 declaration 0x2bee230
    bool GetReBaseLocations(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkCurrentBasePlot, eastl::vector<unsigned int, eastl::allocator> & aTargetPlots);
    // XP2 declaration 0x2bee9c0
    bool CanDropOnLocation(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord kLocation);
};

inline uint Instance::GetID() const { return 0xcd11f644; }
}

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Movement { class Instance; }

namespace GameCore::Rules::Movement {

// XP2 declaration 0x2becde0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bece60
GameCore::Rules::Movement::Instance & Get();

} // namespace GameCore::Rules::Movement
