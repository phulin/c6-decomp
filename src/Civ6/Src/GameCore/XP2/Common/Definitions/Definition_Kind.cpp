#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Kind.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Kind.cpp.h"
#include "au/GameCore/Definition/KindCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201290
GameCore::Definition::Kind * KindCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d900
    auto* row = new Kind();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetHash(query->GetInt(1));
    row->SetKind(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
