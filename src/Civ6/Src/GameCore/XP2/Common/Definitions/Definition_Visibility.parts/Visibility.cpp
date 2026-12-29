#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Visibility.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f2f0
const char * Visibility::GetTypeName() const {
    return m_VisibilityType.c_str();
}

} // namespace GameCore::Definition
