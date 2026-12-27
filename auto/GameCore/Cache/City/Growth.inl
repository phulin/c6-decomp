#pragma once
#include "GameCore/Cache/City/Growth.hpp"
namespace GameCore::Cache::City {
inline int Growth::GetHousingFromGreatWorks() const {
    return m_kValues.m_kVariants.m_iHousingFromGreatWorks;
}
}
