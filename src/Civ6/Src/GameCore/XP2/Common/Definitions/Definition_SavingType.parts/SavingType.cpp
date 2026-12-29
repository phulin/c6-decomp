#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SavingType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/SavingType.cpp.h"

// Linux XP2 RVA 0x210d560
int32 GameCore::Definition::SavingType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e1f0
const char * SavingType::GetTypeName() const {
    return m_SavingType.c_str();
}

} // namespace GameCore::Definition
