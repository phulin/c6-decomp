#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness_XP1.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Happiness_XP1.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c9d0
const char * Happiness_XP1::GetTypeName() const {
    return m_HappinessType.c_str();
}

} // namespace GameCore::Definition
