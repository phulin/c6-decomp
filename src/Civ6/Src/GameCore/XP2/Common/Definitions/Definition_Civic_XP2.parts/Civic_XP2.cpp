#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.parts/Civic_XP2.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Civic_XP2.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b300
const char * Civic_XP2::GetTypeName() const {
    return m_CivicType.c_str();
}

} // namespace GameCore::Definition
