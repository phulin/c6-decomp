#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::InfluenceMap
namespace GameCore::Exports {
class InfluenceMap : public GameCore::Interfaces::IInfluenceMap1 {
public:
    // XP2 declaration 0x2c89660
    InfluenceMap(GameCore::AI::InfluenceMap * pkInfluenceMap);
    // XP2 declaration 0x2c896a0
    InfluenceMap(const GameCore::Cache::AI::InfluenceMap * pkInfluenceMap);
    // XP2 declaration 0x2c896e0
    ~InfluenceMap();
    // XP2 declaration 0x2c896f0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c89760
    virtual int NumCells() const;  // virtual slot 2
    // XP2 declaration 0x2c89780
    virtual void FillCells(short * cellData, uint mapSize) const;  // virtual slot 3
    // XP2 declaration 0x2c89820
    virtual int Find(GameCore::PlotCoord plot) const;  // virtual slot 4
    // XP2 declaration 0x2c89860
    virtual int Find(int plot) const;  // virtual slot 5
protected:
    GameCore::AI::InfluenceMap * m_pkInfluenceMap;  // offset 0x8
    const GameCore::Cache::AI::InfluenceMap * m_pkCacheInfluenceMap;  // offset 0x10
    // XP2 declaration 0x2c89750
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c898c0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c898d0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c89640
    static void operator delete(void * p);
    // XP2 declaration 0x2c89650
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
