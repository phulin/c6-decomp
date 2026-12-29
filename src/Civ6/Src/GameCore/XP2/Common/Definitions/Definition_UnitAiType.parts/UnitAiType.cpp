#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitAiType.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ef50
const char * UnitAiType::GetTypeName() const {
    return m_AiType.c_str();
}

} // namespace GameCore::Definition
