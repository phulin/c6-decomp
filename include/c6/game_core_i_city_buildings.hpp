#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICityBuildings1
namespace GameCore::Interfaces {
class ICityBuildings1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b010
    ICityBuildings1();
    // XP2 declaration 0x2c7b030
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual void FillCache(GameCore::CityBuildings::Reflection::Constants1 *) = 0;  // virtual slot 2
    // No separate body
    virtual void FillCache(GameCore::CityBuildings::Reflection::Variants1 *, bool) = 0;  // virtual slot 3
    // No separate body
    virtual uint GetBuildingLocationListSize() const = 0;  // virtual slot 4
    // No separate body
    virtual uint GetBuildingLocationList(short *, uint) const = 0;  // virtual slot 5
    // No separate body
    virtual uint GetWonderCount() const = 0;  // virtual slot 6
    // No separate body
    virtual bool IsPillaged(GameCore::BuildingTypes) const = 0;  // virtual slot 7
    // No separate body
    virtual bool HasBuilding(GameCore::BuildingTypes) const = 0;  // virtual slot 8
    // No separate body
    virtual int GetBuildingLocation(GameCore::BuildingTypes) const = 0;  // virtual slot 9
};
}
#endif // XP2 scaffold
