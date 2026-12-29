#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Cities {

enum InstanceKind { CITIES = -698709742, };

} // namespace GameCore::Rules::Cities

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Cities {

class Instance : public GameCore::Rules::Cities::Shared::Instance, public GameCore::Rules::IInstance {
    uint m_uiLastReadVersion;
    GameCore::Message::Handle m_plotCityOwnershipChanged;
    GameCore::Message::Handle m_plotSubmergedStateChanged;
public:
    // XP2 declaration 0x2bd4110
    Instance();
    // XP2 declaration 0x2bd40e0
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bd4100
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bd7c30
    virtual uint GetID() const;
    // XP2 declaration 0x2bd41a0
    virtual void Initialize();
    // XP2 declaration 0x2bd4320
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bd4330
    virtual void Uninitialize();
    // XP2 declaration 0x2bd5680
    virtual void EnumerateCityMinimumDistancePlots(const GameCore::City::Instance * pkCity, std::function<void (const GameCore::City::Instance *, const GameCore::Map::Plot::Instance *)> FUNC);
    // XP2 declaration 0x2bd57d0
    virtual GameCore::Player::CityID FindCityWithinMinimumDistanceToCity(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2bd5920
    virtual bool CanHaveDistrict(const GameCore::Map::Plot::Instance * pkPlot, GameCore::DistrictTypes eType, GameCore::PlayerTypes ePlayer, GameCore::IDType cityID);
    // XP2 declaration 0x2bd5a70
    virtual bool CanHaveWonder(const GameCore::Map::Plot::Instance * pkPlot, GameCore::BuildingTypes eWonder, GameCore::PlayerTypes ePlayer, GameCore::IDType cityID);
    // XP2 declaration 0x2bd5bc0
    virtual bool CanHaveCanal(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Map::Plot::Instance * pkAssumedWater, bool bIgnoreDistrictCheck);
    // XP2 declaration 0x2bd5f10
    virtual GameCore::DirectionTypes GetCanalWonderDirection(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2bd64d0
    virtual GameCore::DistrictTypes GetCanalDistrict();
    // XP2 declaration 0x2bd6560
    virtual void MarkAdjacentCitiesNavigable(GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2bd6610
    virtual bool IsAdjacentToCanalWonder(GameCore::PlotCoord kLocation, bool bWonderComplete);
    // XP2 declaration 0x2bd4380
    virtual void OnConstructionChanged(GameCore::BuildingTypes eBuilding, GameCore::PlotCoord kBuildingLocation, GameCore::City::Instance * pkCity, int iProgress, bool bFirstAdd);
    // XP2 declaration 0x2bd4580
    virtual void OnConstructionComplete(GameCore::BuildingTypes eBuilding, GameCore::PlotCoord kBuildingLocation, GameCore::City::Instance * pkCity, bool bFromTransfer);
    // XP2 declaration 0x2bd49e0
    virtual void OnPostConstructionComplete(GameCore::BuildingTypes eBuilding, GameCore::PlotCoord kBuildingLocation, GameCore::City::Instance * pkCity, bool bFromTransfer);
    // XP2 declaration 0x2bd51a0
    virtual void OnBuildingRemoved(GameCore::BuildingTypes eBuilding, GameCore::PlotCoord kBuildingLocation, GameCore::City::Instance * pkCity, bool bWasCompleted);
    // XP2 declaration 0x2bd5360
    virtual void OnPlotCityOwnershipChanged(const GameCore::PlotCoord & kLocation, const GameCore::Player::CityID kNewOwner, const GameCore::Player::CityID kPrevOwner);
    // XP2 declaration 0x2bd6740
    virtual bool OnPreCreateWonder(GameCore::BuildingTypes eWonderType, const GameCore::Map::Plot::Instance * pkWonderPlot, GameCore::City::Instance & kCity);
    // XP2 declaration 0x2bd68e0
    virtual void OnPlotSubmergedStateChanged(const GameCore::PlotCoord & kLocation, bool bState);
    // XP2 declaration 0x2bd4180
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bd4190
    virtual void Write(::Serialization::OStream & stream);
private:
    // XP2 declaration 0x2bd4de0
    virtual void WonderConstructionComplete(GameCore::BuildingTypes eBuilding, GameCore::PlotCoord kLocation, GameCore::City::Instance * pkCity, bool bFromTransfer);
    // XP2 declaration 0x2bd5110
    virtual void PostWonderConstructionComplete(GameCore::BuildingTypes eBuilding, GameCore::PlotCoord kLocation, GameCore::City::Instance * pkCity, bool bFromTransfer);
    // XP2 declaration 0x2bd6b30
    virtual void RemoveWonderFromCities(GameCore::BuildingTypes eWonderBuilding, const GameCore::Player::CityID & kWonderCompleteCity);
    // XP2 declaration 0x2bd41b0
    void SubscribeToSignals();
    // XP2 declaration 0x2bd4360
    void UnsubscribeFromSignals();
};

inline uint Instance::GetID() const { return 0xd65a8912; }
}

namespace GameCore::Definition { class Building; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Rules::Cities { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Cities {

// XP2 declaration 0x2bd4050
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd40d0
GameCore::Rules::Cities::Instance & Get();
// XP2 declaration 0x2bd4a70
void SendWonderCompletedByMetPlayerNotification(const GameCore::Player::Instance & kToPlayer, const GameCore::Player::Instance & kWonderPlayer, const GameCore::Definition::Building & kWonderDefinition, const GameCore::PlotCoord & kWonderLocation);
// XP2 declaration 0x2bd4c70
void SendWonderCompletedByUnmetPlayerNotification(const GameCore::Player::Instance & kToPlayer, const GameCore::Definition::Building & kWonderDefinition);

} // namespace GameCore::Rules::Cities
