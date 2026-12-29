#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.parts/AiOperationType.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/AiOperationType.cpp.h"

// Linux XP2 RVA 0x21143b0
int32 GameCore::Definition::AiOperationType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ab20
const char * AiOperationType::GetTypeName() const {
    return m_OperationType.c_str();
}

} // namespace GameCore::Definition
