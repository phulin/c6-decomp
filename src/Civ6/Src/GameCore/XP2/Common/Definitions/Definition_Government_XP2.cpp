#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Government_XP2.cpp.h"
#include "au/GameCore/Definition/Government_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c3a0
const char * Government_XP2::GetTypeName() const {
    return m_GovernmentType.c_str();
}

// Linux XP2 RVA 0x21fb320
GameCore::Definition::Government_XP2 * Government_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22367f0
    auto* row = new Government_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFavor(query->GetInt(1));
    row->SetGovernmentType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
