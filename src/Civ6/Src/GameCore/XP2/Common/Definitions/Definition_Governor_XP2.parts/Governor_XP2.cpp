#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Governor_XP2.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c530
const char * Governor_XP2::GetTypeName() const {
    return m_GovernorType.c_str();
}

} // namespace GameCore::Definition
