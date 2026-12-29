#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Type.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Type.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ec70
const char * Type::GetTypeName() const {
    return m_Type.c_str();
}

} // namespace GameCore::Definition
