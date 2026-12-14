#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::City {

class Manager {
public:
    // XP2 declaration 0x2d59590
    Manager();
    // XP2 declaration 0x2d595e0
    ~Manager();
    // XP2 declaration 0x2d59640
    void Uninitialize();
    // XP2 declaration 0x2d59660
    void Initialize();
private:
    // XP2 declaration 0x2d59750
    void ClearValueHandlers();
    // XP2 declaration 0x2d597f0
    // DWARF: void RegisterValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType, GameCore::WorldBuilder::ValueChangeHandler * pkHandler);
    void RegisterValueHandler(xp2::Type<"GameCore::Player::ComponentID::Type"> eComponentType, unsigned int uiType, GameCore::WorldBuilder::ValueChangeHandler * pkHandler);
public:
    // XP2 declaration 0x2d59870
    GameCore::Player::CityID Create(GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d599c0
    void Remove(const GameCore::Player::CityID & kCity);
    // XP2 declaration 0x2d59a70
    void RemoveAll(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d59ba0
    // DWARF: void SetCityValue(const GameCore::Player::CityID & kCity, uint uiType, const char * pszName, Data::TypedVariant && kValue);
    void SetCityValue(const GameCore::Player::CityID & kCity, unsigned int uiType, const char * pszName, xp2::Type<"Data::TypedVariant"> && kValue);
    // XP2 declaration 0x2d59c20
    void SetCityValue(const GameCore::Player::CityID & kCity, unsigned int uiType, GameCore::WorldBuilder::ValueEntry && kValue);
private:
    // XP2 declaration 0x2d59c80
    // DWARF: GameCore::WorldBuilder::ValueChangeHandler * FindValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType);
    GameCore::WorldBuilder::ValueChangeHandler * FindValueHandler(xp2::Type<"GameCore::Player::ComponentID::Type"> eComponentType, unsigned int uiType);
public:
    // XP2 declaration 0x2d59cd0
    const GameCore::WorldBuilder::ValueEntry & GetCityValue(const GameCore::Player::CityID & kCity, unsigned int uiType);
    // XP2 declaration 0x2d59d10
    const GameCore::WorldBuilder::ValueEntry & GetCityValue(const GameCore::Player::CityID & kCity, unsigned int uiType, const char * pszName);
    // XP2 declaration 0x2d59d60
    // DWARF: void SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, const char * pszName, Data::TypedVariant && kValue);
    void SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, unsigned int uiType, const char * pszName, xp2::Type<"Data::TypedVariant"> && kValue);
    // XP2 declaration 0x2d59de0
    void SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, unsigned int uiType, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d59e40
    const GameCore::WorldBuilder::ValueEntry & GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, unsigned int uiType);
    // XP2 declaration 0x2d59e80
    const GameCore::WorldBuilder::ValueEntry & GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, unsigned int uiType, const char * pszName);
    // XP2 declaration 0x2d59ed0
    void SetPlotOwner(const GameCore::PlotCoord & kLocation, const GameCore::Player::CityID & kCity);
    // XP2 declaration 0x2d5a010
    // DWARF: bool CreateBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation, GameCore::Requirements::Results * pkResult);
    bool CreateBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding, unsigned int uiConstructionPercent, const GameCore::PlotCoord & kLocation, xp2::Type<"GameCore::Requirements::Results"> * pkResult);
    // XP2 declaration 0x2d5a130
    bool RemoveBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2d5a220
    bool RemoveAllBuildings(const GameCore::Player::CityID & kOwningCity);
    // XP2 declaration 0x2d5a230
    // DWARF: bool CreateDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation, GameCore::Requirements::Results * pkResult);
    bool CreateDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict, unsigned int uiConstructionPercent, const GameCore::PlotCoord & kLocation, xp2::Type<"GameCore::Requirements::Results"> * pkResult);
    // XP2 declaration 0x2d5a350
    bool RemoveDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2d5a440
    bool RemoveAllDistricts(const GameCore::Player::CityID & kOwningCity);
private:
    // XP2 declaration 0x2d5a450
    // DWARF: GameCore::WorldBuilder::City::Manager::ValueHandlerMap * GetValueHandlerMap(GameCore::Player::ComponentID::Type eComponentType);
    xp2::Type<"GameCore::WorldBuilder::City::Manager::ValueHandlerMap"> * GetValueHandlerMap(xp2::Type<"GameCore::Player::ComponentID::Type"> eComponentType);
public:
    // XP2 declaration 0x2d5a470
    static GameCore::WorldBuilder::City::Manager & GetInstance();
    // XP2 declaration 0x2d5cbe0
    const GameCore::WorldBuilder::ChangedObjects & GetChangedObjects() const;
private:
    xp2::Type<"GameCore::WorldBuilder::City::Manager::ValueHandlerMap"> m_kCityValueHandlers;  // 0x0
    xp2::Type<"GameCore::WorldBuilder::City::Manager::ValueHandlerMap"> m_kDistrictValueHandlers;  // 0x48
    xp2::Type<"GameCore::WorldBuilder::ChangedObjects"> m_kChangedObjects;  // 0x90
};

} // namespace xp2::GameCore::WorldBuilder::City
