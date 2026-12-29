#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Interfaces { class ICore; }
namespace GameCore::Map::Plot { class CityAttributes; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class DistrictID; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Core/Common/City_PInstance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City {

class CManager : public GameCore::City::IManager {
public:
    // XP2 declaration 0x286dc00
    static const GameCore::City::Instance * GetCity(const GameCore::Player::ComponentID & kCityID);
    // XP2 declaration 0x286dc40
    static const GameCore::City::Instance * GetCity(GameCore::PlayerTypes ePlayer, uint uiCityID);
    // XP2 declaration 0x286dc80
    static const GameCore::City::Instance * GetCityAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x286dd00
    static const GameCore::City::Instance * GetCityAt(uint uiPlotIndex);
    // XP2 declaration 0x286df80
    static GameCore::City::Instance * EditCity(const GameCore::Player::ComponentID & kCityID);
    // XP2 declaration 0x286df40
    static GameCore::City::Instance * EditCity(GameCore::PlayerTypes ePlayer, uint uiCityID);
    // XP2 declaration 0x286dfc0
    static GameCore::City::Instance * EditCityAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x286e040
    static GameCore::City::Instance * EditCityAt(uint uiPlotIndex);
    // XP2 declaration 0x286dd70
    static GameCore::City::IInstancePtr GetCity(const GameCore::Interfaces::ICore & kParent, const GameCore::Player::ComponentID & kCityID);
    // XP2 declaration 0x286de80
    static GameCore::City::IInstancePtr GetCityAt(const GameCore::Interfaces::ICore & kParent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x286dee0
    static GameCore::City::IInstancePtr GetCityAt(const GameCore::Interfaces::ICore & kParent, uint uiPlotIndex);
    // XP2 declaration 0x286e0b0
    static const GameCore::District::Instance * GetDistrict(const GameCore::Player::ComponentID & kDistrictID);
    // XP2 declaration 0x286e110
    static const GameCore::District::Instance * GetDistrict(GameCore::PlayerTypes ePlayer, uint uiDistrictID);
    // XP2 declaration 0x286e150
    static const GameCore::District::Instance * GetDistrictAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x286e1d0
    static const GameCore::District::Instance * GetDistrictAt(uint uiPlotIndex);
    // XP2 declaration 0x286e240
    static GameCore::District::Instance * EditDistrict(const GameCore::Player::ComponentID & kDistrictID);
    // XP2 declaration 0x286e280
    static GameCore::District::Instance * EditDistrict(GameCore::PlayerTypes ePlayer, uint uiDistrictID);
    // XP2 declaration 0x286e2c0
    static GameCore::District::Instance * EditDistrictAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x286e340
    static GameCore::District::Instance * EditDistrictAt(uint uiPlotIndex);
    // XP2 declaration 0x286e3b0
    static const GameCore::Map::Plot::CityAttributes & GetAttributes(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x286e3d0
    static const GameCore::Map::Plot::CityAttributes & GetAttributes(int iPlotIndex);
    // XP2 declaration 0x286e400
    static const GameCore::Map::Plot::CityAttributes & GetAttributes(int x, int y);
    // XP2 declaration 0x286e430
    static const GameCore::Map::Plot::CityAttributes & GetAttributes(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x286e450
    static GameCore::Map::Plot::CityAttributes & EditAttributes(GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x286e460
    static GameCore::Map::Plot::CityAttributes & EditAttributes(int iPlotIndex);
    // XP2 declaration 0x286e480
    static GameCore::Map::Plot::CityAttributes & EditAttributes(int x, int y);
    // XP2 declaration 0x286e4b0
    static GameCore::Map::Plot::CityAttributes & EditAttributes(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x286e710
    static GameCore::PlotCoord GetLocation(const GameCore::City::Instance * pkInstance);
    // XP2 declaration 0x286e740
    static GameCore::PlotCoord GetLocation(const GameCore::District::Instance * pkInstance);
    // XP2 declaration 0x286e770
    static GameCore::Player::CityID GetComponentID(const GameCore::City::Instance * pkInstance);
    // XP2 declaration 0x286e790
    static GameCore::Player::DistrictID GetComponentID(const GameCore::District::Instance * pkInstance);
    // XP2 declaration 0x286e4d0
    static const char * GetTypeName(const GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x286e520
    static const char * GetTypeName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e550
    static const char * GetOwnerName(const GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x286e620
    static const char * GetName(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x286e650
    static const char * GetName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e680
    static const char * GetOwnerName(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x286e6c0
    static const char * GetOwnerName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e590
    static const char * GetOwnerCivilizationAdjective(const GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x286e5d0
    static const char * GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID);
};

} // namespace GameCore::City

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
namespace GameCore::City {
inline GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(int iPlotIndex) {
    return Map::Edit().EditPlot(iPlotIndex)->EditCityAttributes();
}
}
