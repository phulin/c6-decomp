#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICityCitizens1.hpp"

namespace xp2::GameCore::Exports {

class CityCitizens : public GameCore::Interfaces::ICityCitizens1 {
public:
    // XP2 declaration 0x2c7b080
    static void operator delete(void * p);
    // XP2 declaration 0x2c7b090
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c7b0a0
    CityCitizens(GameCore::City::Citizens * pkCityCitizens);
    // XP2 declaration 0x2c7b0e0
    CityCitizens(const GameCore::Cache::City::Citizens * pkCityCitizens);
    // XP2 declaration 0x2c7b120
    ~CityCitizens();
    // XP2 declaration 0x2c7b130
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c7b190
    virtual void Destroy();
public:
    // XP2 declaration 0x2c7b1a0
    virtual bool IsPlotWorked(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c7b1c0
    // DWARF: virtual void FillCache(GameCore::CityCitizens::Reflection::Constants1 * pkData);
    virtual void FillCache(xp2::Type<"GameCore::CityCitizens::Reflection::Constants1"> * pkData);
    // XP2 declaration 0x2c7b1d0
    // DWARF: virtual void FillCache(GameCore::CityCitizens::Reflection::Variants1 * pkData, bool bOnlyChanged);
    virtual void FillCache(xp2::Type<"GameCore::CityCitizens::Reflection::Variants1"> * pkData, bool bOnlyChanged);
protected:
    // XP2 declaration 0x2c7b220
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b230
    unsigned int DecrementReference();
private:
    GameCore::City::Citizens * m_pkCityCitizens;  // 0x8
    const GameCore::Cache::City::Citizens * m_pkCacheCityCitizens;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
