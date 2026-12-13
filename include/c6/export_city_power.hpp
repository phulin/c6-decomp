#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::CityPower
namespace GameCore::Exports {
class CityPower : public GameCore::Interfaces::ICityPower1 {
public:
    // XP2 declaration 0x2c7c190
    CityPower(GameCore::City::Power * pkPower);
    // XP2 declaration 0x2c7c1d0
    CityPower(const GameCore::Cache::City::Power * pkPower);
    // XP2 declaration 0x2c7c210
    ~CityPower();
    // XP2 declaration 0x2c7c220
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c7c290
    virtual GameCore::FixedPoint GetFreePower() const;  // virtual slot 2
    // XP2 declaration 0x2c7c2c0
    virtual GameCore::FixedPoint GetTemporaryPower() const;  // virtual slot 3
    // XP2 declaration 0x2c7c2f0
    virtual GameCore::FixedPoint GetRequiredPower() const;  // virtual slot 4
    // XP2 declaration 0x2c7c320
    virtual GameCore::FixedPoint GetMissingPower() const;  // virtual slot 5
    // XP2 declaration 0x2c7c350
    virtual bool IsFullyPowered() const;  // virtual slot 6
protected:
    GameCore::City::Power * m_pkPower;  // offset 0x8
    const GameCore::Cache::City::Power * m_pkCachePower;  // offset 0x10
    // XP2 declaration 0x2c7c280
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c7c3b0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7c3c0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7c170
    static void operator delete(void * p);
    // XP2 declaration 0x2c7c180
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
