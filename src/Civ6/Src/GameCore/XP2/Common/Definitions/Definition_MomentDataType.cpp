#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentDataType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/MomentDataType.cpp.h"
#include "au/GameCore/Definition/MomentDataTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231cfd0
const char * MomentDataType::GetTypeName() const {
    return m_MomentDataType.c_str();
}

// Linux XP2 RVA 0x2203070
MomentDataType * MomentDataTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f320
    auto* row = new MomentDataType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMomentDataType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetInt(2));
    }
    return row;
}

} // namespace GameCore::Definition
