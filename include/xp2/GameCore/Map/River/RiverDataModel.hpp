#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/River/IRiverDataModel.hpp"

namespace xp2::GameCore::Map::River {

class RiverDataModel : public GameCore::Map::River::IRiverDataModel {
public:
    // XP2 declaration 0x2de4d20
    // XP2 declaration 0x2de4dd0
    virtual ~RiverDataModel();
private:
    GameCore::Map::River::RiverList m_aRivers;  // 0x8
    xp2::Type<"FAutoVariable<int, GameCore::Map::River::RiverDataModel>"> m_NextRiverID;  // 0x28
    xp2::Type<"FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>"> m_aRiverPlots;  // 0x40
    xp2::Type<"FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>"> m_aRiverFloodPlains;  // 0xa0
};

} // namespace xp2::GameCore::Map::River
