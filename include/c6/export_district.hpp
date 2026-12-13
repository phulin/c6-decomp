#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::District
namespace GameCore::Exports {
class District : public GameCore::Interfaces::IDistrict1 {
public:
    // XP2 declaration 0x2c85770
    District(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x2c857b0
    District(const GameCore::Cache::District::Instance * pkDistrict);
    // XP2 declaration 0x2c857f0
    ~District();
    // XP2 declaration 0x2c85800
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c85870
    virtual uint GetID() const;  // virtual slot 2
    // XP2 declaration 0x2c85890
    virtual GameCore::Player::DistrictID GetComponentID() const;  // virtual slot 3
    // XP2 declaration 0x2c85930
    virtual GameCore::DistrictTypes GetType() const;  // virtual slot 4
    // XP2 declaration 0x2c858c0
    virtual GameCore::PlayerTypes GetOwner() const;  // virtual slot 5
    // XP2 declaration 0x2c858e0
    virtual GameCore::Player::CityID GetCityID() const;  // virtual slot 6
    // XP2 declaration 0x2c85950
    virtual GameCore::PlotCoord GetLocation() const;  // virtual slot 7
    // XP2 declaration 0x2c85980
    virtual bool IsCityCenter() const;  // virtual slot 8
    // XP2 declaration 0x2c859a0
    virtual bool IsComplete() const;  // virtual slot 9
    // XP2 declaration 0x2c859c0
    virtual bool IsPillaged() const;  // virtual slot 10
    // XP2 declaration 0x2c859e0
    virtual int GetMaxDamage(GameCore::DefenseTypes eDefenseType) const;  // virtual slot 11
    // XP2 declaration 0x2c85a00
    virtual GameCore::FixedPoint GetDefenseStrength() const;  // virtual slot 12
    // XP2 declaration 0x2c85a30
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes eYieldType) const;  // virtual slot 13
    // XP2 declaration 0x2c85a70
    virtual void FillCache(GameCore::District::Reflection::Constants1 * pkData) const;  // virtual slot 14
    // XP2 declaration 0x2c85a80
    virtual void FillCache(GameCore::District::Reflection::Variants1 * pkData, bool bOnlyChanged) const;  // virtual slot 15
    // XP2 declaration 0x2c85a90
    virtual void Push(lua_State * L) const;  // virtual slot 16
protected:
    GameCore::District::Instance * m_pkDistrict;  // offset 0x8
    const GameCore::Cache::District::Instance * m_pkCacheDistrict;  // offset 0x10
    // XP2 declaration 0x2c85860
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c85ae0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c85af0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c85750
    static void operator delete(void * p);
    // XP2 declaration 0x2c85760
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
