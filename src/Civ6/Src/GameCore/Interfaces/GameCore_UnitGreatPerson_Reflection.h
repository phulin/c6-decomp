#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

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
