#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IDistrict1.hpp"

namespace xp2::GameCore::Exports {

class District : public GameCore::Interfaces::IDistrict1 {
public:
    // XP2 declaration 0x2c85750
    static void operator delete(void * p);
    // XP2 declaration 0x2c85760
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c85770
    District(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x2c857b0
    District(const GameCore::Cache::District::Instance * pkDistrict);
    // XP2 declaration 0x2c857f0
    ~District();
    // XP2 declaration 0x2c85800
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c85860
    virtual void Destroy();
public:
    // XP2 declaration 0x2c85870
    virtual unsigned int GetID() const;
    // XP2 declaration 0x2c85890
    virtual GameCore::Player::DistrictID GetComponentID() const;
    // XP2 declaration 0x2c858c0
    virtual GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2c858e0
    virtual GameCore::Player::CityID GetCityID() const;
    // XP2 declaration 0x2c85930
    virtual GameCore::DistrictTypes GetType() const;
    // XP2 declaration 0x2c85950
    virtual GameCore::PlotCoord GetLocation() const;
    // XP2 declaration 0x2c85980
    virtual bool IsCityCenter() const;
    // XP2 declaration 0x2c859a0
    virtual bool IsComplete() const;
    // XP2 declaration 0x2c859c0
    virtual bool IsPillaged() const;
    // XP2 declaration 0x2c859e0
    virtual int GetMaxDamage(GameCore::DefenseTypes eDefenseType) const;
    // XP2 declaration 0x2c85a00
    virtual GameCore::FixedPoint GetDefenseStrength() const;
    // XP2 declaration 0x2c85a30
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes eYieldType) const;
    // XP2 declaration 0x2c85a70
    virtual void FillCache(GameCore::District::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x2c85a80
    virtual void FillCache(GameCore::District::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x2c85a90
    // DWARF: virtual void Push(lua_State * L) const;
    virtual void Push(xp2::Type<"lua_State"> * L) const;
protected:
    // XP2 declaration 0x2c85ae0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c85af0
    unsigned int DecrementReference();
private:
    GameCore::District::Instance * m_pkDistrict;  // 0x8
    const GameCore::Cache::District::Instance * m_pkCacheDistrict;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
