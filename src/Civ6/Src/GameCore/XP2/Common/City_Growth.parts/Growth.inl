#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

// Linux XP2 RVA 0x2a092b0
inline void GameCore::City::Growth::ChangeAmenitiesFromNationalParks(int value) {
    m_iAmenitiesFromNationalParksModifier += value;
}
