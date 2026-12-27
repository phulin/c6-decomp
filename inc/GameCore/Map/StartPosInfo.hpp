#pragma once

#include "Libraries.hpp"

#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/LeaderTypes.hpp"
#include "GameCore/Map/StartPosType.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Map {

struct StartPosInfo {
    GameCore::Map::StartPosType m_eType;
    union {
        GameCore::PlayerTypes m_ePlayer;
        GameCore::LeaderTypes m_eLeader;
        GameCore::CivilizationTypes m_eCiv;
    };
    // XP2 declaration 0x2d14250
    StartPosInfo();
    // XP2 declaration 0x2b35b50
    StartPosInfo(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d0f800
    StartPosInfo(GameCore::LeaderTypes eLeader);
    // XP2 declaration 0x2d0f820
    StartPosInfo(GameCore::CivilizationTypes eCiv);
    // XP2 declaration 0x29fb850
    static GameCore::Map::StartPosInfo RandomMajor();
    // XP2 declaration 0x29fb870
    static GameCore::Map::StartPosInfo RandomMinor();
    // XP2 declaration 0x2d134e0
    static GameCore::Map::StartPosInfo None();
    // XP2 declaration 0x2d13500
    bool operator==(const GameCore::Map::StartPosInfo & rhs) const;
    bool operator!=(const GameCore::Map::StartPosInfo &) const;
private:
    // XP2 declaration 0x29fbe20
    StartPosInfo(GameCore::Map::StartPosType eType);
};

} // namespace GameCore::Map
