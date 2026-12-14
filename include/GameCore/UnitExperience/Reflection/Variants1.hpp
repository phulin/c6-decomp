#pragma once

#include "XP2/Types.hpp"
#include <string>

namespace GameCore::UnitExperience::Reflection {

// Linux XP2 RVA 0x27f4680 (implicit destructor)
// Linux XP2 RVA 0x28016a0 (implicit copy assignment)
// Linux XP2 RVA 0x28016d0 (implicit default constructor)
class Variants1 {
public:
    int m_iExperience;  // 0x0
    int m_iExperienceForNextLevel;  // 0x4
    int m_iLevel;  // 0x8
    std::string m_sVeteranName;  // 0x10
};

} // namespace GameCore::UnitExperience::Reflection
