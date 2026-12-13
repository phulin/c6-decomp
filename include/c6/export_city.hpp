#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::City
namespace GameCore::Exports {
class City : public GameCore::Interfaces::ICity1 {
public:
    // XP2 declaration 0x2c799e0
    City(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2c79a20
    City(const GameCore::Cache::City::Instance * pkCity);
    // XP2 declaration 0x2c79a60
    ~City();
    // XP2 declaration 0x2c79a70
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c79ae0
    virtual uint GetID() const;  // virtual slot 2
    // XP2 declaration 0x2c79b00
    virtual GameCore::Player::CityID GetComponentID() const;  // virtual slot 3
    // XP2 declaration 0x2c79b30
    virtual GameCore::PlayerTypes GetOwner() const;  // virtual slot 4
    // XP2 declaration 0x2c79b50
    virtual GameCore::PlayerTypes GetOriginalOwner() const;  // virtual slot 5
    // XP2 declaration 0x2c79b70
    virtual GameCore::PlotCoord GetLocation() const;  // virtual slot 6
    // XP2 declaration 0x2c79ba0
    virtual bool IsOccupied() const;  // virtual slot 7
    // XP2 declaration 0x2c79bc0
    virtual bool IsCapital() const;  // virtual slot 8
    // XP2 declaration 0x2c79be0
    virtual int GetPopulation() const;  // virtual slot 9
    // XP2 declaration 0x2c79c00
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes eYield) const;  // virtual slot 10
    // XP2 declaration 0x2c79c30
    virtual const char * GetName() const;  // virtual slot 11
    // XP2 declaration 0x2c7a450
    virtual void FillCache(GameCore::City::Reflection::Constants1 * pkData);  // virtual slot 12
    // XP2 declaration 0x2c7a460
    virtual void FillCache(GameCore::City::Reflection::Variants1 * pkData, bool bOnlyChanged);  // virtual slot 13
    // XP2 declaration 0x2c79c50
    virtual const GameCore::Interfaces::ICityCitizens1 * GetCitizens() const;  // virtual slot 14
    // XP2 declaration 0x2c79cc0
    virtual GameCore::Interfaces::ICityCitizens1 * EditCitizens();  // virtual slot 15
    // XP2 declaration 0x2c79d30
    virtual const GameCore::Interfaces::ICityDistricts1 * GetDistricts() const;  // virtual slot 16
    // XP2 declaration 0x2c79da0
    virtual GameCore::Interfaces::ICityDistricts1 * EditDistricts();  // virtual slot 17
    // XP2 declaration 0x2c79e10
    virtual const GameCore::Interfaces::ICityBuildings1 * GetBuildings() const;  // virtual slot 18
    // XP2 declaration 0x2c79e80
    virtual GameCore::Interfaces::ICityBuildings1 * EditBuildings();  // virtual slot 19
    // XP2 declaration 0x2c79ef0
    virtual const GameCore::Interfaces::ICityBuildQueue1 * GetBuildQueue() const;  // virtual slot 20
    // XP2 declaration 0x2c79f60
    virtual GameCore::Interfaces::ICityBuildQueue1 * EditBuildQueue();  // virtual slot 21
    // XP2 declaration 0x2c79fd0
    virtual const GameCore::Interfaces::ICityGrowth1 * GetGrowth() const;  // virtual slot 22
    // XP2 declaration 0x2c7a040
    virtual GameCore::Interfaces::ICityGrowth1 * EditGrowth();  // virtual slot 23
    // XP2 declaration 0x2c7a0b0
    virtual const GameCore::Interfaces::ICityCulture1 * GetCulture() const;  // virtual slot 24
    // XP2 declaration 0x2c7a120
    virtual GameCore::Interfaces::ICityCulture1 * EditCulture();  // virtual slot 25
    // XP2 declaration 0x2c7a190
    virtual const GameCore::Interfaces::ICityGold1 * GetGold() const;  // virtual slot 26
    // XP2 declaration 0x2c7a200
    virtual GameCore::Interfaces::ICityGold1 * EditGold();  // virtual slot 27
    // XP2 declaration 0x2c7a270
    virtual const GameCore::Interfaces::ICityReligion1 * GetReligion() const;  // virtual slot 28
    // XP2 declaration 0x2c7a2e0
    virtual GameCore::Interfaces::ICityReligion1 * EditReligion();  // virtual slot 29
    // XP2 declaration 0x2c7a350
    virtual const GameCore::Interfaces::ICityPower1 * GetPower() const;  // virtual slot 30
    // XP2 declaration 0x2c7a3c0
    virtual GameCore::Interfaces::ICityPower1 * EditPower();  // virtual slot 31
    // XP2 declaration 0x2c7a430
    virtual const Data::TypedVariantMap & GetProperties() const;  // virtual slot 32
    // XP2 declaration 0x2c7a470
    virtual void Push(lua_State * L) const;  // virtual slot 33
protected:
    GameCore::City::Instance * m_pkCity;  // offset 0x8
    const GameCore::Cache::City::Instance * m_pkCacheCity;  // offset 0x10
    // XP2 declaration 0x2c79ad0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c7a4c0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7a4d0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c799c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c799d0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
