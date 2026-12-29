#pragma once

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasCivic.parts/CivicTypesHash.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasTechnology.parts/TechTypesHash.hpp"
#include "Reconstruction/src/MSVC2012.inl"

// Linux XP2 RVA 0x2520560
template<class T>
typename std::underlying_type<T>::type CivicTypesHash::operator()(T value) const {
    return static_cast<typename std::underlying_type<T>::type>(value);
}

// Linux XP2 RVA 0x252b1b0
template<class T>
typename std::underlying_type<T>::type TechTypesHash::operator()(T value) const {
    return static_cast<typename std::underlying_type<T>::type>(value);
}
