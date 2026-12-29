#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class InfluenceMap; }
namespace GameCore::Cache::AI { class InfluenceMap; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IInfluenceMap.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class InfluenceMap : public GameCore::Interfaces::IInfluenceMap1 {
protected:
    GameCore::AI::InfluenceMap * m_pkInfluenceMap;
    const GameCore::Cache::AI::InfluenceMap * m_pkCacheInfluenceMap;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c89660
    InfluenceMap(GameCore::AI::InfluenceMap * pkInfluenceMap);
    // XP2 declaration 0x2c896a0
    InfluenceMap(const GameCore::Cache::AI::InfluenceMap * pkInfluenceMap);
    // XP2 declaration 0x2c896e0
    ~InfluenceMap();
    // XP2 declaration 0x2c896f0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c89760
    virtual int NumCells() const;
    // XP2 declaration 0x2c89780
    virtual void FillCells(short * cellData, uint mapSize) const;
    // XP2 declaration 0x2c89820
    virtual int Find(GameCore::PlotCoord plot) const;
    // XP2 declaration 0x2c89860
    virtual int Find(int plot) const;
protected:
    // XP2 declaration 0x2c89750
    virtual void Destroy();
    // XP2 declaration 0x2c898c0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c898d0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c89640
    static void operator delete(void * p);
    // XP2 declaration 0x2c89650
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int InfluenceMap::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c898c0
inline unsigned int InfluenceMap::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
