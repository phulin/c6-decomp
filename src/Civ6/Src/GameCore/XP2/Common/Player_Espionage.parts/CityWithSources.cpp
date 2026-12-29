#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/CityWithSources.cpp.h"

// Linux XP2 RVA 0x2af3d90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityWithSources & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "au/GameCore/Player/MissionHistoryRecord.cpp.h"

// Linux XP2 RVA 0x2af3de0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::MissionHistoryRecord & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
