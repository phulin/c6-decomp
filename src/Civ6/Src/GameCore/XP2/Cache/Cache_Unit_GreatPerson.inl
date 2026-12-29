#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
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
