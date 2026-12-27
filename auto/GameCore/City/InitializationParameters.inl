#pragma once
#include "GameCore/City/InitializationParameters.hpp"
namespace GameCore::City {
inline InitializationParameters::InitializationParameters()
    : m_szName(""), m_bCapital(false), m_bOriginalCapital(false), m_iTurnCityFounded(-1) {}
}
