#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x28e11b0
inline const char * GreatPersonClass::GetName() const { return m_Name.c_str(); }

} // namespace GameCore::Definition
