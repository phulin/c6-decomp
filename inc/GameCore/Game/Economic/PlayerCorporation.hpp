#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "String/BasicT.hpp"
#include "String/BasicU8.hpp"

namespace GameCore::Game::Economic {

struct PlayerCorporation {
    GameCore::PlayerTypes m_ePlayer;
    GameCore::ResourceTypes m_eResource;
    bool m_bDisabled;
    GameCore::PlotCoord m_kLocation;
    ::String::BasicU8 m_sName;
    // XP2 declaration 0x264d140
    AutoVariableString toString() const;
    // XP2 declaration 0x264cc20
    PlayerCorporation();
};

} // namespace GameCore::Game::Economic
