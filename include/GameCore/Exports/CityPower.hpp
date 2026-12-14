#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICityPower1.hpp"

namespace GameCore::Exports {

class CityPower : public GameCore::Interfaces::ICityPower1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    CityPower(GameCore::City::Power * pkPower);
    CityPower(const GameCore::Cache::City::Power * pkPower);
    ~CityPower();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c7c290
    GameCore::FixedPoint GetFreePower() const override;
    // XP2 declaration 0x2c7c2c0
    GameCore::FixedPoint GetTemporaryPower() const override;
    // XP2 declaration 0x2c7c2f0
    GameCore::FixedPoint GetRequiredPower() const override;
    // XP2 declaration 0x2c7c320
    GameCore::FixedPoint GetMissingPower() const override;
    // XP2 declaration 0x2c7c350
    bool IsFullyPowered() const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::City::Power * m_pkPower;  // 0x8
    const GameCore::Cache::City::Power * m_pkCachePower;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
