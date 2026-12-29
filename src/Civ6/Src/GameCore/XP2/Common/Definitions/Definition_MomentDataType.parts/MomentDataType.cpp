#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentDataType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/MomentDataType.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231cfd0
const char * MomentDataType::GetTypeName() const {
    return m_MomentDataType.c_str();
}

} // namespace GameCore::Definition
