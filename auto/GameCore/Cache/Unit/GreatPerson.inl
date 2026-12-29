#pragma once
#include "GameCore/Cache/Unit/GreatPerson.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#ifndef _MSC_VER
namespace GameCore::Cache::Unit {
inline GameCore::GreatPersonIndividualTypes GreatPerson::GetIndividual() const {
    return m_Variants.m_eIndividual;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::GreatPersonClassTypes GreatPerson::GetClass() const {
    return m_Variants.m_eClass;
}
}
#endif
