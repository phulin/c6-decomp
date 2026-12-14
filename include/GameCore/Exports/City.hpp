#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Interfaces/ICity1.hpp"

namespace GameCore::Exports {

class City : public GameCore::Interfaces::ICity1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    City(GameCore::City::Instance * pkCity);
    City(const GameCore::Cache::City::Instance * pkCity);
    ~City();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c79ae0
    unsigned int GetID() const override;
    // XP2 declaration 0x2c79b00
    GameCore::Player::CityID GetComponentID() const override;
    // XP2 declaration 0x2c79b30
    GameCore::PlayerTypes GetOwner() const override;
    // XP2 declaration 0x2c79b50
    GameCore::PlayerTypes GetOriginalOwner() const override;
    // XP2 declaration 0x2c79b70
    GameCore::PlotCoord GetLocation() const override;
    // XP2 declaration 0x2c79ba0
    bool IsOccupied() const override;
    // XP2 declaration 0x2c79bc0
    bool IsCapital() const override;
    // XP2 declaration 0x2c79be0
    int GetPopulation() const override;
    // XP2 declaration 0x2c79c00
    GameCore::FixedPoint GetYield(GameCore::YieldTypes eYield) const override;
    // XP2 declaration 0x2c79c30
    const char * GetName() const override;
    // XP2 declaration 0x2c79c50
    const GameCore::Interfaces::ICityCitizens1 * GetCitizens() const override;
    // XP2 declaration 0x2c79cc0
    GameCore::Interfaces::ICityCitizens1 * EditCitizens() override;
    // XP2 declaration 0x2c79d30
    const GameCore::Interfaces::ICityDistricts1 * GetDistricts() const override;
    // XP2 declaration 0x2c79da0
    GameCore::Interfaces::ICityDistricts1 * EditDistricts() override;
    // XP2 declaration 0x2c79e10
    const GameCore::Interfaces::ICityBuildings1 * GetBuildings() const override;
    // XP2 declaration 0x2c79e80
    GameCore::Interfaces::ICityBuildings1 * EditBuildings() override;
    // XP2 declaration 0x2c79ef0
    const GameCore::Interfaces::ICityBuildQueue1 * GetBuildQueue() const override;
    // XP2 declaration 0x2c79f60
    GameCore::Interfaces::ICityBuildQueue1 * EditBuildQueue() override;
    // XP2 declaration 0x2c79fd0
    const GameCore::Interfaces::ICityGrowth1 * GetGrowth() const override;
    // XP2 declaration 0x2c7a040
    GameCore::Interfaces::ICityGrowth1 * EditGrowth() override;
    // XP2 declaration 0x2c7a0b0
    const GameCore::Interfaces::ICityCulture1 * GetCulture() const override;
    // XP2 declaration 0x2c7a120
    GameCore::Interfaces::ICityCulture1 * EditCulture() override;
    // XP2 declaration 0x2c7a190
    const GameCore::Interfaces::ICityGold1 * GetGold() const override;
    // XP2 declaration 0x2c7a200
    GameCore::Interfaces::ICityGold1 * EditGold() override;
    // XP2 declaration 0x2c7a270
    const GameCore::Interfaces::ICityReligion1 * GetReligion() const override;
    // XP2 declaration 0x2c7a2e0
    GameCore::Interfaces::ICityReligion1 * EditReligion() override;
    // XP2 declaration 0x2c7a350
    const GameCore::Interfaces::ICityPower1 * GetPower() const override;
    // XP2 declaration 0x2c7a3c0
    GameCore::Interfaces::ICityPower1 * EditPower() override;
    // XP2 declaration 0x2c7a430
    // DWARF: virtual const Data::TypedVariantMap & GetProperties() const;
    const ::Data::TypedVariantMap & GetProperties() const override;
    // XP2 declaration 0x2c7a450
    void FillCache(GameCore::City::Reflection::Constants1 * pkData) override;
    // XP2 declaration 0x2c7a460
    void FillCache(GameCore::City::Reflection::Variants1 * pkData, bool bOnlyChanged) override;
    // XP2 declaration 0x2c7a470
    // DWARF: virtual void Push(lua_State * L) const;
    void Push(lua_State * L) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::City::Instance * m_pkCity;  // 0x8
    const GameCore::Cache::City::Instance * m_pkCacheCity;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
