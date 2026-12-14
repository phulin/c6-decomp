#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICityCulture1.hpp"

namespace xp2::GameCore::Exports {

class CityCulture : public GameCore::Interfaces::ICityCulture1 {
public:
    // XP2 declaration 0x2c7b5c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c7b5d0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c7b5e0
    CityCulture(GameCore::City::Culture * pkCulture);
    // XP2 declaration 0x2c7b620
    CityCulture(const GameCore::Cache::City::Culture * pkCulture);
    // XP2 declaration 0x2c7b660
    ~CityCulture();
    // XP2 declaration 0x2c7b670
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c7b6d0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c7b6e0
    virtual void FillCache(GameCore::CityCulture::Reflection::Constants1 * pkData);
    // XP2 declaration 0x2c7b6f0
    virtual void FillCache(GameCore::CityCulture::Reflection::Variants1 * pkData, bool bOnlyChanged);
protected:
    // XP2 declaration 0x2c7b740
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b750
    unsigned int DecrementReference();
private:
    GameCore::City::Culture * m_pkCulture;  // 0x8
    const GameCore::Cache::City::Culture * m_pkCacheCulture;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
