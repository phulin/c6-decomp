#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class InfluenceMap; }
namespace GameCore::Cache::AI { class InfluenceMap; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/Interfaces/IInfluenceMap1.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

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
    ~InfluenceMap() = default;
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
