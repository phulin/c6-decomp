#pragma once
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/CityHexspace.inl"
namespace GameCore::City {
inline uint CityHexspace::GetNumPlots() {
    return ComputePlotsFromRadius(3);
}
}
