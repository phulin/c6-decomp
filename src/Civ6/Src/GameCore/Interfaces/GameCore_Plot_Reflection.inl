#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
namespace GameCore::Map {
inline bool Plot::Reflection::CityAttributes1::IsValid() const {
    return m_ePlayer != -1;
}
}
