#pragma once
#include "GameCore/City/Citizens.hpp"
namespace GameCore::City {
inline int Citizens::GetNumUnassignedCitizens() const {
    return m_iNumUnassignedCitizens;
}
}
