#include "AutoVariableString.hpp"
#include "GameCore/Player/MissionHistoryRecord.hpp"
#include "au/GameCore/Player/MissionHistoryRecord.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3de0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::MissionHistoryRecord & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
