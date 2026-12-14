#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerTechs::EventStream {

class Entry {
public:
    // XP2 declaration 0x27edcc0
    Entry();
    // XP2 declaration 0x27ee6a0
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::Cache::Player::Techs::Values"> m_kValues;  // 0x8
    xp2::Type<"std::__1::vector<int, std::__1::allocator<int> >"> m_TurnsLeftForTech;  // 0x100
};

} // namespace xp2::GameCore::Cache::PlayerTechs::EventStream
