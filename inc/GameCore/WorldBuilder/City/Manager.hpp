#pragma once

#include "Libraries.hpp"
#include "MSVC2012.hpp"

namespace Data { class TypedVariant; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class DistrictID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Requirements { struct Results; }
namespace GameCore::WorldBuilder { class ValueChangeHandler; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/ChangedObjects.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::City {

class Manager {
    using ValueHandlerMap = std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::WorldBuilder::ValueChangeHandler *> > >;
    GameCore::WorldBuilder::City::Manager::ValueHandlerMap m_kCityValueHandlers;
    GameCore::WorldBuilder::City::Manager::ValueHandlerMap m_kDistrictValueHandlers;
    GameCore::WorldBuilder::ChangedObjects m_kChangedObjects;
public:
    // XP2 declaration 0x2d59590
    Manager() = default;
    // XP2 declaration 0x2d595e0
    ~Manager();
    // XP2 declaration 0x2d59660
    void Initialize();
    // XP2 declaration 0x2d59640
    void Uninitialize();
    // XP2 declaration 0x2d59870
    GameCore::Player::CityID Create(GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d599c0
    void Remove(const GameCore::Player::CityID & kCity);
    // XP2 declaration 0x2d59a70
    void RemoveAll(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d59ba0
    void SetCityValue(const GameCore::Player::CityID & kCity, uint uiType, const char * pszName, ::Data::TypedVariant && kValue);
    // XP2 declaration 0x2d59c20
    void SetCityValue(const GameCore::Player::CityID & kCity, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d59cd0
    const GameCore::WorldBuilder::ValueEntry & GetCityValue(const GameCore::Player::CityID & kCity, uint uiType);
    // XP2 declaration 0x2d59d10
    const GameCore::WorldBuilder::ValueEntry & GetCityValue(const GameCore::Player::CityID & kCity, uint uiType, const char * pszName);
    // XP2 declaration 0x2d59ed0
    void SetPlotOwner(const GameCore::PlotCoord & kLocation, const GameCore::Player::CityID & kCity);
    // XP2 declaration 0x2d5a010
    bool CreateBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation, GameCore::Requirements::Results * pkResult);
    // XP2 declaration 0x2d5a130
    bool RemoveBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2d5a220
    bool RemoveAllBuildings(const GameCore::Player::CityID & kOwningCity);
    // XP2 declaration 0x2d5a230
    bool CreateDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation, GameCore::Requirements::Results * pkResult);
    // XP2 declaration 0x2d5a350
    bool RemoveDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2d5a440
    bool RemoveAllDistricts(const GameCore::Player::CityID & kOwningCity);
    // XP2 declaration 0x2d59d60
    void SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, const char * pszName, ::Data::TypedVariant && kValue);
    // XP2 declaration 0x2d59de0
    void SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d59e40
    const GameCore::WorldBuilder::ValueEntry & GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType);
    // XP2 declaration 0x2d59e80
    const GameCore::WorldBuilder::ValueEntry & GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, const char * pszName);
    // XP2 declaration 0x2d5cbe0
    const GameCore::WorldBuilder::ChangedObjects & GetChangedObjects() const;
    GameCore::WorldBuilder::ChangedObjects & EditChangedObjects();
    // XP2 declaration 0x2d5a470
    static GameCore::WorldBuilder::City::Manager & GetInstance();
private:
    // XP2 declaration 0x2d59c80
    GameCore::WorldBuilder::ValueChangeHandler * FindValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType);
    // XP2 declaration 0x2d597f0
    void RegisterValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType, GameCore::WorldBuilder::ValueChangeHandler * pkHandler);
    // XP2 declaration 0x2d59750
    void ClearValueHandlers();
    // XP2 declaration 0x2d5a450
    GameCore::WorldBuilder::City::Manager::ValueHandlerMap * GetValueHandlerMap(GameCore::Player::ComponentID::Type eComponentType);
    Manager(const GameCore::WorldBuilder::City::Manager &);
    GameCore::WorldBuilder::City::Manager & operator=(const GameCore::WorldBuilder::City::Manager &);
};

} // namespace GameCore::WorldBuilder::City
