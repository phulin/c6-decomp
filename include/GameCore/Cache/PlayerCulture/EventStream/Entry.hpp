#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Player/Culture.hpp"

#include <vector>

namespace GameCore::Cache::PlayerCulture::EventStream {

class Entry {
public:
    Entry();
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::Player::Culture::Values m_kValues;  // 0x8
    std::vector<int> m_TurnsLeftForCivic;  // 0x148
};

} // namespace GameCore::Cache::PlayerCulture::EventStream
