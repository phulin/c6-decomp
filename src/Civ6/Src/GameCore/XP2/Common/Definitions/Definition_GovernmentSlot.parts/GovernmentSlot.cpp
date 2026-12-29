#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GovernmentSlot.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x29c6000
const char * GovernmentSlot::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
