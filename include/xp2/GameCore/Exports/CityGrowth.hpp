#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICityGrowth1.hpp"

namespace xp2::GameCore::Exports {

class CityGrowth : public GameCore::Interfaces::ICityGrowth1 {
public:
    // XP2 declaration 0x2c7bcb0
    static void operator delete(void * p);
    // XP2 declaration 0x2c7bcc0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c7bcd0
    CityGrowth(GameCore::City::Growth * pkGrowth);
    // XP2 declaration 0x2c7bd10
    CityGrowth(const GameCore::Cache::City::Growth * pkGrowth);
    // XP2 declaration 0x2c7bd50
    ~CityGrowth();
    // XP2 declaration 0x2c7bd60
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c7bdc0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c7bdd0
    virtual void FillCache(GameCore::CityGrowth::Reflection::Constants1 * pkData);
    // XP2 declaration 0x2c7bde0
    virtual void FillCache(GameCore::CityGrowth::Reflection::Variants1 * pkData, bool bOnlyChanged);
protected:
    // XP2 declaration 0x2c7be30
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7be40
    unsigned int DecrementReference();
private:
    GameCore::City::Growth * m_pkGrowth;  // 0x8
    const GameCore::Cache::City::Growth * m_pkCacheGrowth;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
