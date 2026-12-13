#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::AI::InfluenceMap
namespace GameCore::Cache::AI {
class InfluenceMap {
private:
    using ShortArray = Types::Vector<short, Types::LinearAlloc::Default<1, 0> >;
public:
    // XP2 declaration 0x27086f0
    InfluenceMap(GameCore::Cache::Player::Instance * pkParent);
    // XP2 declaration 0x2708700
    ~InfluenceMap();
    // XP2 declaration 0x2708710
    void Initialize(const GameCore::AI::InfluenceMap * pkMap);
    // XP2 declaration 0x2708810
    void Uninitialize();
    // XP2 declaration 0x2708720
    void Update(const GameCore::AI::InfluenceMap * pkInfluenceMap, bool bSyncCheck);
    // XP2 declaration 0x2708820
    void Update(const GameCore::Cache::AI::InfluenceMap::ShortArray & kArray);
    // XP2 declaration 0x2c898f0
    uint NumCells() const;
    // XP2 declaration 0x2708890
    int Find(uint index) const;
    // XP2 declaration 0x27088d0
    int Find(GameCore::PlotCoord plot) const;
    // XP2 declaration 0x2708830
    static void Fill(const GameCore::AI::InfluenceMap * pkInfluenceMap, GameCore::Cache::AI::InfluenceMap::ShortArray * pkBuffer);
protected:
    GameCore::Cache::Player::Instance * m_pkParent;  // offset 0x0
    GameCore::Cache::AI::InfluenceMap::ShortArray m_influence;  // offset 0x8
};
}
#endif // XP2 scaffold
