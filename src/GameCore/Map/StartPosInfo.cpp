#include "GameCore/Map/StartPosInfo.hpp"
#include "GameCore/Types/Functions.hpp"
#include <cstring>

namespace GameCore::Map {

// Linux XP2 RVA 0x2d14250
StartPosInfo::StartPosInfo() : m_eType(StartPosType::NONE), m_ePlayer(static_cast<PlayerTypes>(-1)) {}

// Linux XP2 RVA 0x2b35b50
StartPosInfo::StartPosInfo(GameCore::PlayerTypes ePlayer) : m_eType(StartPosType::PLAYER), m_ePlayer(ePlayer) {}

// Linux XP2 RVA 0x2d0f800
StartPosInfo::StartPosInfo(GameCore::LeaderTypes eLeader) : m_eType(StartPosType::LEADER), m_eLeader(GameCore::Types::GetIndex(eLeader)) {}

// Linux XP2 RVA 0x2d0f820
StartPosInfo::StartPosInfo(GameCore::CivilizationTypes eCiv) : m_eType(StartPosType::CIV), m_eCiv(GameCore::Types::GetIndex(eCiv)) {}

// Linux XP2 RVA 0x29fb850
GameCore::Map::StartPosInfo StartPosInfo::RandomMajor() {
    return StartPosInfo(StartPosType::RANDOM_MAJOR);
}

// Linux XP2 RVA 0x29fb870
GameCore::Map::StartPosInfo StartPosInfo::RandomMinor() {
    return StartPosInfo(StartPosType::RANDOM_MINOR);
}

// Linux XP2 RVA 0x2d134e0
GameCore::Map::StartPosInfo StartPosInfo::None() {
    return StartPosInfo(StartPosType::NONE);
}

// Linux XP2 RVA 0x2d13500
bool StartPosInfo::operator==(const GameCore::Map::StartPosInfo & rhs) const {
    return m_eType == rhs.m_eType && std::memcmp(&m_ePlayer, &rhs.m_ePlayer, sizeof(m_ePlayer)) == 0;
}

// Linux XP2 RVA 0x29fbe20
StartPosInfo::StartPosInfo(GameCore::Map::StartPosType eType) : m_eType(eType), m_ePlayer(static_cast<PlayerTypes>(-1)) {}

} // namespace GameCore::Map
