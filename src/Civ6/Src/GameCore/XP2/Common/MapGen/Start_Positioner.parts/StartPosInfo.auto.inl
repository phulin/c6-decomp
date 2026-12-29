#pragma once
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
namespace GameCore::Map {
inline StartPosInfo::StartPosInfo() : m_eType(StartPosType::NONE), m_ePlayer(static_cast<PlayerTypes>(-1)) {}
}
namespace GameCore::Map {
inline GameCore::Map::StartPosInfo StartPosInfo::RandomMajor() {
    return StartPosInfo(StartPosType::RANDOM_MAJOR);
}
}
namespace GameCore::Map {
inline GameCore::Map::StartPosInfo StartPosInfo::RandomMinor() {
    return StartPosInfo(StartPosType::RANDOM_MINOR);
}
}
namespace GameCore::Map {
inline GameCore::Map::StartPosInfo StartPosInfo::None() {
    return StartPosInfo(StartPosType::NONE);
}
}
namespace GameCore::Map {
inline bool StartPosInfo::operator==(const GameCore::Map::StartPosInfo & rhs) const {
    return m_eType == rhs.m_eType && std::memcmp(&m_ePlayer, &rhs.m_ePlayer, sizeof(m_ePlayer)) == 0;
}
}
namespace GameCore::Map {
inline StartPosInfo::StartPosInfo(GameCore::PlayerTypes ePlayer) : m_eType(StartPosType::PLAYER), m_ePlayer(ePlayer) {}
}
namespace GameCore::Map {
inline StartPosInfo::StartPosInfo(GameCore::Map::StartPosType eType) : m_eType(eType), m_ePlayer(static_cast<PlayerTypes>(-1)) {}
}
