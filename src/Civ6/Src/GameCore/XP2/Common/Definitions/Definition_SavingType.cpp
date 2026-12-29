#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SavingType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/SavingType.cpp.h"
#include "au/GameCore/Definition/SavingTypeCollectionBuilder.cpp.h"

// Linux XP2 RVA 0x210d560
int32 GameCore::Definition::SavingType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e1f0
const char * SavingType::GetTypeName() const {
    return m_SavingType.c_str();
}

// Linux XP2 RVA 0x2216f00
GameCore::Definition::SavingType * SavingTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226dbc0
    auto* row = new SavingType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetSavingType(query->GetText(1));
    return row;
}

} // namespace GameCore::Definition
