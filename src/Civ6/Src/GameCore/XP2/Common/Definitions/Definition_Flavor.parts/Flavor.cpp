#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Flavor.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Flavor.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c0d0
const char * Flavor::GetTypeName() const {
    return m_FlavorType.c_str();
}

} // namespace GameCore::Definition
