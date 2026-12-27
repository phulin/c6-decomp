#pragma once
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
namespace GameCore::Map {
inline bool Plot::Reflection::CityAttributes1::IsValid() const {
    return m_ePlayer != -1;
}
}
