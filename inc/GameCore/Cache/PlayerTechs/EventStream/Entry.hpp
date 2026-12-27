#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Player/Techs.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerTechs::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::Player::Techs::Values m_kValues;
    std::vector<int, std::allocator<int> > m_TurnsLeftForTech;
};

} // namespace GameCore::Cache::PlayerTechs::EventStream
