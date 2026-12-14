#pragma once

#include "xp2/types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::AI {

class InfluenceMap {
public:
    using ShortArray = ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0>>;

    InfluenceMap(GameCore::Cache::Player::Instance * pkParent);
    ~InfluenceMap();
    // XP2 declaration 0x2708710
    void Initialize(const GameCore::AI::InfluenceMap * pkMap);
    // XP2 declaration 0x2708720
    void Update(const GameCore::AI::InfluenceMap * pkInfluenceMap, bool bSyncCheck);
    // XP2 declaration 0x2708810
    void Uninitialize();
    // DWARF: void Update(const GameCore::Cache::AI::InfluenceMap::ShortArray & kArray);
    void Update(const ShortArray & kArray);
    // XP2 declaration 0x2708830
    // DWARF: static void Fill(const GameCore::AI::InfluenceMap * pkInfluenceMap, GameCore::Cache::AI::InfluenceMap::ShortArray * pkBuffer);
    static void Fill(const GameCore::AI::InfluenceMap * pkInfluenceMap, ShortArray * pkBuffer);
    int Find(unsigned int index) const;
    // XP2 declaration 0x27088d0
    int Find(GameCore::PlotCoord plot) const;
    unsigned int NumCells() const;
protected:
    GameCore::Cache::Player::Instance * m_pkParent;  // 0x0
    ShortArray m_influence;  // 0x8
};

static_assert(sizeof(InfluenceMap) == 32);

} // namespace GameCore::Cache::AI
