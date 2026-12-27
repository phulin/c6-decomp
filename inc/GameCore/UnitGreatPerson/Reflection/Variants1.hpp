#pragma once

#include "Libraries.hpp"

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::UnitGreatPerson::Reflection {

struct Variants1 {
    GameCore::GreatPersonIndividualTypes m_eIndividual;
    GameCore::GreatPersonClassTypes m_eClass;
    int m_iActionCharges;
    bool m_bHasPassiveEffect;
    ::String::Basic m_sPassiveNameText;
    ::String::Basic m_sPassiveEffectText;
    bool operator==(const GameCore::UnitGreatPerson::Reflection::Variants1 &) const;
};

} // namespace GameCore::UnitGreatPerson::Reflection
