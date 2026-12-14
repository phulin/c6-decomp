#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IInfluenceMap1.hpp"

namespace xp2::GameCore::Exports {

class InfluenceMap : public GameCore::Interfaces::IInfluenceMap1 {
public:
    // XP2 declaration 0x2c89640
    static void operator delete(void * p);
    // XP2 declaration 0x2c89650
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c89660
    InfluenceMap(GameCore::AI::InfluenceMap * pkInfluenceMap);
    // XP2 declaration 0x2c896a0
    InfluenceMap(const GameCore::Cache::AI::InfluenceMap * pkInfluenceMap);
    // XP2 declaration 0x2c896e0
    ~InfluenceMap();
    // XP2 declaration 0x2c896f0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c89750
    virtual void Destroy();
public:
    // XP2 declaration 0x2c89760
    virtual int NumCells() const;
    // XP2 declaration 0x2c89780
    virtual void FillCells(short * cellData, unsigned int mapSize) const;
    // XP2 declaration 0x2c89820
    virtual int Find(GameCore::PlotCoord plot) const;
    // XP2 declaration 0x2c89860
    virtual int Find(int plot) const;
protected:
    // XP2 declaration 0x2c898c0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c898d0
    unsigned int DecrementReference();
private:
    GameCore::AI::InfluenceMap * m_pkInfluenceMap;  // 0x8
    const GameCore::Cache::AI::InfluenceMap * m_pkCacheInfluenceMap;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
