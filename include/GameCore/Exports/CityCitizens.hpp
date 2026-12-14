#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICityCitizens1.hpp"

namespace GameCore::Exports {

class CityCitizens : public GameCore::Interfaces::ICityCitizens1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    CityCitizens(GameCore::City::Citizens * pkCityCitizens);
    CityCitizens(const GameCore::Cache::City::Citizens * pkCityCitizens);
    ~CityCitizens();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c7b1a0
    bool IsPlotWorked(const GameCore::PlotCoord & kLocation) const override;
    // XP2 declaration 0x2c7b1c0
    // DWARF: virtual void FillCache(GameCore::CityCitizens::Reflection::Constants1 * pkData);
    void FillCache(xp2::Type<"GameCore::CityCitizens::Reflection::Constants1"> * pkData) override;
    // XP2 declaration 0x2c7b1d0
    // DWARF: virtual void FillCache(GameCore::CityCitizens::Reflection::Variants1 * pkData, bool bOnlyChanged);
    void FillCache(xp2::Type<"GameCore::CityCitizens::Reflection::Variants1"> * pkData, bool bOnlyChanged) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::City::Citizens * m_pkCityCitizens;  // 0x8
    const GameCore::Cache::City::Citizens * m_pkCacheCityCitizens;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
