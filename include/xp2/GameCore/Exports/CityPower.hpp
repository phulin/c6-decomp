#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICityPower1.hpp"

namespace xp2::GameCore::Exports {

class CityPower : public GameCore::Interfaces::ICityPower1 {
public:
    // XP2 declaration 0x2c7c170
    static void operator delete(void * p);
    // XP2 declaration 0x2c7c180
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c7c190
    CityPower(GameCore::City::Power * pkPower);
    // XP2 declaration 0x2c7c1d0
    CityPower(const GameCore::Cache::City::Power * pkPower);
    // XP2 declaration 0x2c7c210
    ~CityPower();
    // XP2 declaration 0x2c7c220
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c7c280
    virtual void Destroy();
public:
    // XP2 declaration 0x2c7c290
    virtual GameCore::FixedPoint GetFreePower() const;
    // XP2 declaration 0x2c7c2c0
    virtual GameCore::FixedPoint GetTemporaryPower() const;
    // XP2 declaration 0x2c7c2f0
    virtual GameCore::FixedPoint GetRequiredPower() const;
    // XP2 declaration 0x2c7c320
    virtual GameCore::FixedPoint GetMissingPower() const;
    // XP2 declaration 0x2c7c350
    virtual bool IsFullyPowered() const;
protected:
    // XP2 declaration 0x2c7c3b0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7c3c0
    unsigned int DecrementReference();
private:
    GameCore::City::Power * m_pkPower;  // 0x8
    const GameCore::Cache::City::Power * m_pkCachePower;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
