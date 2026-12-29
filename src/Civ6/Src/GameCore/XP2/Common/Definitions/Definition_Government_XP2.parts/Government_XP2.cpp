#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Government_XP2.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c3a0
const char * Government_XP2::GetTypeName() const {
    return m_GovernmentType.c_str();
}

} // namespace GameCore::Definition
