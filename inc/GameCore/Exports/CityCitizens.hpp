#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::City { class Citizens; }
namespace GameCore::City { class Citizens; }
namespace GameCore::CityCitizens::Reflection { struct Constants1; }
namespace GameCore::CityCitizens::Reflection { struct Variants1; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/Interfaces/ICityCitizens1.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class CityCitizens : public GameCore::Interfaces::ICityCitizens1 {
protected:
    GameCore::City::Citizens * m_pkCityCitizens;
    const GameCore::Cache::City::Citizens * m_pkCacheCityCitizens;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c7b0a0
    CityCitizens(GameCore::City::Citizens * pkCityCitizens);
    // XP2 declaration 0x2c7b0e0
    CityCitizens(const GameCore::Cache::City::Citizens * pkCityCitizens);
    // XP2 declaration 0x2c7b120
    ~CityCitizens() = default;
    // XP2 declaration 0x2c7b130
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7b1a0
    virtual bool IsPlotWorked(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c7b1c0
    virtual void FillCache(GameCore::CityCitizens::Reflection::Constants1 * pkData);
    // XP2 declaration 0x2c7b1d0
    virtual void FillCache(GameCore::CityCitizens::Reflection::Variants1 * pkData, bool bOnlyChanged);
protected:
    // XP2 declaration 0x2c7b190
    virtual void Destroy();
    // XP2 declaration 0x2c7b220
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b230
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7b080
    static void operator delete(void * p);
    // XP2 declaration 0x2c7b090
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
