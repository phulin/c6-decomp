#pragma once
#include "GameEffects/Collections/PlayerCapturedCities.hpp"
namespace GameEffects::Collections {
inline PlayerCapturedCities::~PlayerCapturedCities() {
    m_OnCityConqueredEventHandle.Unsubscribe();
    m_OnCityOccupiedEventHandle.Unsubscribe();
    m_OnLastCityOccupiedEventHandle.Unsubscribe();
}
}
