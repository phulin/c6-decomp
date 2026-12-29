#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Era_XP2.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231be80
const char * Era_XP2::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition
