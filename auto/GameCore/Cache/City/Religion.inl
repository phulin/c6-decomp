#pragma once
#include "GameCore/Cache/City/Religion.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Player/Religion.hpp"
namespace GameCore::Cache::City {
inline GameCore::ReligionTypes Religion::GetMajorityReligion() const {
    return m_kValues.m_kVariants.m_eMajorityReligion;
}
}
namespace GameCore::Cache::City {
inline GameCore::BeliefTypes Religion::GetActivePantheon() const {
    return m_kValues.m_kVariants.m_eActivePantheon;
}
}
