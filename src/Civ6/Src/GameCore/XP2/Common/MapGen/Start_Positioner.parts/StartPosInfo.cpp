#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "au/GameCore/Map/StartPosInfo.cpp.h"
#include <cstring>

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0f800
StartPosInfo::StartPosInfo(GameCore::LeaderTypes eLeader) : m_eType(StartPosType::LEADER), m_eLeader(GameCore::Types::GetIndex(eLeader)) {}

// Linux XP2 RVA 0x2d0f820
StartPosInfo::StartPosInfo(GameCore::CivilizationTypes eCiv) : m_eType(StartPosType::CIV), m_eCiv(GameCore::Types::GetIndex(eCiv)) {}

} // namespace GameCore::Map
