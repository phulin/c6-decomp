#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
namespace GameCore::City {
inline InitializationParameters::InitializationParameters()
    : m_szName(""), m_bCapital(false), m_bOriginalCapital(false), m_iTurnCityFounded(-1) {}
}
