#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICity1
namespace GameCore::Interfaces {
class ICity1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7a480
    ICity1();
    // XP2 declaration 0x2c7a4a0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual uint GetID() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::Player::CityID GetComponentID() const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::PlayerTypes GetOwner() const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::PlayerTypes GetOriginalOwner() const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::PlotCoord GetLocation() const = 0;  // virtual slot 6
    // No separate body
    virtual bool IsOccupied() const = 0;  // virtual slot 7
    // No separate body
    virtual bool IsCapital() const = 0;  // virtual slot 8
    // No separate body
    virtual int GetPopulation() const = 0;  // virtual slot 9
    // No separate body
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes) const = 0;  // virtual slot 10
    // No separate body
    virtual const char * GetName() const = 0;  // virtual slot 11
    // No separate body
    virtual void FillCache(GameCore::City::Reflection::Constants1 *) = 0;  // virtual slot 12
    // No separate body
    virtual void FillCache(GameCore::City::Reflection::Variants1 *, bool) = 0;  // virtual slot 13
    // No separate body
    virtual const GameCore::Interfaces::ICityCitizens1 * GetCitizens() const = 0;  // virtual slot 14
    // No separate body
    virtual GameCore::Interfaces::ICityCitizens1 * EditCitizens() = 0;  // virtual slot 15
    // No separate body
    virtual const GameCore::Interfaces::ICityDistricts1 * GetDistricts() const = 0;  // virtual slot 16
    // No separate body
    virtual GameCore::Interfaces::ICityDistricts1 * EditDistricts() = 0;  // virtual slot 17
    // No separate body
    virtual const GameCore::Interfaces::ICityBuildings1 * GetBuildings() const = 0;  // virtual slot 18
    // No separate body
    virtual GameCore::Interfaces::ICityBuildings1 * EditBuildings() = 0;  // virtual slot 19
    // No separate body
    virtual const GameCore::Interfaces::ICityBuildQueue1 * GetBuildQueue() const = 0;  // virtual slot 20
    // No separate body
    virtual GameCore::Interfaces::ICityBuildQueue1 * EditBuildQueue() = 0;  // virtual slot 21
    // No separate body
    virtual const GameCore::Interfaces::ICityGrowth1 * GetGrowth() const = 0;  // virtual slot 22
    // No separate body
    virtual GameCore::Interfaces::ICityGrowth1 * EditGrowth() = 0;  // virtual slot 23
    // No separate body
    virtual const GameCore::Interfaces::ICityCulture1 * GetCulture() const = 0;  // virtual slot 24
    // No separate body
    virtual GameCore::Interfaces::ICityCulture1 * EditCulture() = 0;  // virtual slot 25
    // No separate body
    virtual const GameCore::Interfaces::ICityGold1 * GetGold() const = 0;  // virtual slot 26
    // No separate body
    virtual GameCore::Interfaces::ICityGold1 * EditGold() = 0;  // virtual slot 27
    // No separate body
    virtual const GameCore::Interfaces::ICityReligion1 * GetReligion() const = 0;  // virtual slot 28
    // No separate body
    virtual GameCore::Interfaces::ICityReligion1 * EditReligion() = 0;  // virtual slot 29
    // No separate body
    virtual const GameCore::Interfaces::ICityPower1 * GetPower() const = 0;  // virtual slot 30
    // No separate body
    virtual GameCore::Interfaces::ICityPower1 * EditPower() = 0;  // virtual slot 31
    // No separate body
    virtual const Data::TypedVariantMap & GetProperties() const = 0;  // virtual slot 32
    // No separate body
    virtual void Push(lua_State *) const = 0;  // virtual slot 33
};
}
#endif // XP2 scaffold
