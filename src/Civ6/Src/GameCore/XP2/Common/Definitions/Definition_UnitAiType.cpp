#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitAiType.cpp.h"
#include "au/GameCore/Definition/UnitAiTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ef50
const char * UnitAiType::GetTypeName() const {
    return m_AiType.c_str();
}

// Linux XP2 RVA 0x221c680
UnitAiType * UnitAiTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22755f0
    auto* row = new UnitAiType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAiType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsPriority(Optional<bool>(nullptr));
    } else {
        row->SetIsPriority(Optional<bool>(query->GetBool(2)));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTypeValue(Optional<int>(nullptr));
    } else {
        row->SetTypeValue(Optional<int>(query->GetInt(3)));
    }
    return row;
}

} // namespace GameCore::Definition
