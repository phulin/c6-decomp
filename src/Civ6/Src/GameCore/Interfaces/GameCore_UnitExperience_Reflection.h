#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::UnitExperience::Reflection {

using NameString = ::String::BasicU8;

} // namespace GameCore::UnitExperience::Reflection

namespace GameCore::UnitExperience::Reflection {

struct Variants1 {
    int m_iExperience;
    int m_iExperienceForNextLevel;
    int m_iLevel;
    GameCore::UnitExperience::Reflection::NameString m_sVeteranName;
    bool operator==(const GameCore::UnitExperience::Reflection::Variants1 &) const;
};

} // namespace GameCore::UnitExperience::Reflection
