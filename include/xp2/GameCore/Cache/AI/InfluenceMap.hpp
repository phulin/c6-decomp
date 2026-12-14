#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::AI {

class InfluenceMap {
public:
    // XP2 declaration 0x27086f0
    InfluenceMap(GameCore::Cache::Player::Instance * pkParent);
    // XP2 declaration 0x2708700
    ~InfluenceMap();
    // XP2 declaration 0x2708710
    void Initialize(const GameCore::AI::InfluenceMap * pkMap);
    // XP2 declaration 0x2708720
    void Update(const GameCore::AI::InfluenceMap * pkInfluenceMap, bool bSyncCheck);
    // XP2 declaration 0x2708810
    void Uninitialize();
    // XP2 declaration 0x2708820
    // DWARF: void Update(const GameCore::Cache::AI::InfluenceMap::ShortArray & kArray);
    void Update(const xp2::Type<"GameCore::Cache::AI::InfluenceMap::ShortArray"> & kArray);
    // XP2 declaration 0x2708830
    // DWARF: static void Fill(const GameCore::AI::InfluenceMap * pkInfluenceMap, GameCore::Cache::AI::InfluenceMap::ShortArray * pkBuffer);
    static void Fill(const GameCore::AI::InfluenceMap * pkInfluenceMap, xp2::Type<"GameCore::Cache::AI::InfluenceMap::ShortArray"> * pkBuffer);
    // XP2 declaration 0x2708890
    int Find(unsigned int index) const;
    // XP2 declaration 0x27088d0
    int Find(GameCore::PlotCoord plot) const;
    // XP2 declaration 0x2c898f0
    unsigned int NumCells() const;
private:
    GameCore::Cache::Player::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::AI::InfluenceMap::ShortArray"> m_influence;  // 0x8
};

} // namespace xp2::GameCore::Cache::AI
