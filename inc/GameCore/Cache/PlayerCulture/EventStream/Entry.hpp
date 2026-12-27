#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerCulture::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::Player::Culture::Values m_kValues;
    std::vector<int, std::allocator<int> > m_TurnsLeftForCivic;
};

} // namespace GameCore::Cache::PlayerCulture::EventStream
