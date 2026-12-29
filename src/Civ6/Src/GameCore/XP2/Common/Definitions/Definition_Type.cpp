#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Type.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Type.cpp.h"
#include "au/GameCore/Definition/TypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ec70
const char * Type::GetTypeName() const {
    return m_Type.c_str();
}

// Linux XP2 RVA 0x221ae60
GameCore::Definition::Type * TypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22732b0
    auto* row = new Type();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetHash(query->GetInt(1));
    row->SetKind(query->GetText(2));
    row->SetType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
