#pragma once

#include "GameCore/City/Growth.hpp"

// Linux XP2 RVA 0x2a092b0
inline void GameCore::City::Growth::ChangeAmenitiesFromNationalParks(int value) {
    m_iAmenitiesFromNationalParksModifier += value;
}
