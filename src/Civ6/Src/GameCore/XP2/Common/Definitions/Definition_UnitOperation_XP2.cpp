#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitOperation_XP2.cpp.h"
#include "au/GameCore/Definition/UnitOperation_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f090
const char * UnitOperation_XP2::GetTypeName() const {
    return m_OperationType.c_str();
}

// Linux XP2 RVA 0x221d860
GameCore::Definition::UnitOperation_XP2 * UnitOperation_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2276150
    auto* row = new UnitOperation_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCO2Production(query->GetInt(1));
    row->SetIsIsDisabled(query->GetBool(2));
    row->SetOperationType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
