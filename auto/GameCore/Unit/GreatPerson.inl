#pragma once
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/GreatPerson.inl"
inline int GameCore::Unit::GreatPerson::GetActionCharges() const {
    return m_iActionCharges;
}
namespace GameCore::Unit {
inline bool GreatPerson::IsGreatPerson() const {
    return m_eIndividual != GreatPersonIndividualTypes(-1) && m_eClass != GreatPersonClassTypes(-1);
}
}
