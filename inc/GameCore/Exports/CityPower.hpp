#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::City { class Power; }
namespace GameCore::City { class Power; }

#include "GameCore/FixedPoint.hpp"
#include "GameCore/Interfaces/ICityPower1.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class CityPower : public GameCore::Interfaces::ICityPower1 {
protected:
    GameCore::City::Power * m_pkPower;
    const GameCore::Cache::City::Power * m_pkCachePower;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c7c190
    CityPower(GameCore::City::Power * pkPower);
    // XP2 declaration 0x2c7c1d0
    CityPower(const GameCore::Cache::City::Power * pkPower);
    // XP2 declaration 0x2c7c210
    ~CityPower() = default;
    // XP2 declaration 0x2c7c220
    virtual void * QueryInterface(::Types::GUID guidInterface);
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
    // XP2 declaration 0x2c7c280
    virtual void Destroy();
    // XP2 declaration 0x2c7c3b0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7c3c0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7c170
    static void operator delete(void * p);
    // XP2 declaration 0x2c7c180
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
