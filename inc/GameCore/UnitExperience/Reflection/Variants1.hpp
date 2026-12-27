#pragma once

#include "Libraries.hpp"

#include "GameCore/UnitExperience/Reflection/NameString.hpp"
#include "String/BasicT.hpp"
#include "String/BasicU8.hpp"

namespace GameCore::UnitExperience::Reflection {

struct Variants1 {
    int m_iExperience;
    int m_iExperienceForNextLevel;
    int m_iLevel;
    GameCore::UnitExperience::Reflection::NameString m_sVeteranName;
    bool operator==(const GameCore::UnitExperience::Reflection::Variants1 &) const;
};

} // namespace GameCore::UnitExperience::Reflection
