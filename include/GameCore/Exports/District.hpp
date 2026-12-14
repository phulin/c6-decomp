#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/api.hpp"
#include "GameCore/Interfaces/IDistrict1.hpp"

namespace GameCore::Exports {

class District : public GameCore::Interfaces::IDistrict1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    District(GameCore::District::Instance * pkDistrict);
    District(const GameCore::Cache::District::Instance * pkDistrict);
    ~District();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c85870
    unsigned int GetID() const override;
    // XP2 declaration 0x2c85890
    GameCore::Player::DistrictID GetComponentID() const override;
    // XP2 declaration 0x2c858c0
    GameCore::PlayerTypes GetOwner() const override;
    // XP2 declaration 0x2c858e0
    GameCore::Player::CityID GetCityID() const override;
    // XP2 declaration 0x2c85930
    GameCore::DistrictTypes GetType() const override;
    // XP2 declaration 0x2c85950
    GameCore::PlotCoord GetLocation() const override;
    // XP2 declaration 0x2c85980
    bool IsCityCenter() const override;
    // XP2 declaration 0x2c859a0
    bool IsComplete() const override;
    // XP2 declaration 0x2c859c0
    bool IsPillaged() const override;
    // XP2 declaration 0x2c859e0
    int GetMaxDamage(GameCore::DefenseTypes eDefenseType) const override;
    // XP2 declaration 0x2c85a00
    GameCore::FixedPoint GetDefenseStrength() const override;
    // XP2 declaration 0x2c85a30
    GameCore::FixedPoint GetYield(GameCore::YieldTypes eYieldType) const override;
    // XP2 declaration 0x2c85a70
    void FillCache(GameCore::District::Reflection::Constants1 * pkData) const override;
    // XP2 declaration 0x2c85a80
    void FillCache(GameCore::District::Reflection::Variants1 * pkData, bool bOnlyChanged) const override;
    // XP2 declaration 0x2c85a90
    // DWARF: virtual void Push(lua_State * L) const;
    void Push(lua_State * L) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::District::Instance * m_pkDistrict;  // 0x8
    const GameCore::Cache::District::Instance * m_pkCacheDistrict;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
