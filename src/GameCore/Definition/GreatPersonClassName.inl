#pragma once

#include "GameCore/Definition/GreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x28e11b0
inline const char * GreatPersonClass::GetName() const { return m_Name.c_str(); }

} // namespace GameCore::Definition
