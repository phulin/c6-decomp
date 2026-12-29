#pragma once
namespace GameCore::Exports { class InfluenceMap; }

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class InfluenceMap; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::AI {

class InfluenceMap {
    friend class ::GameCore::Exports::InfluenceMap;
public:
    using ShortArray = ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    GameCore::Cache::Player::Instance * m_pkParent;
    GameCore::Cache::AI::InfluenceMap::ShortArray m_influence;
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
};

} // namespace GameCore::Cache::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
namespace GameCore::Cache::AI {
inline uint InfluenceMap::NumCells() const {
    return m_influence.size();
}
}
