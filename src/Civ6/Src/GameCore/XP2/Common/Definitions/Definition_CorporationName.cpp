#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CorporationName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/CorporationName.cpp.h"
#include "au/GameCore/Definition/CorporationNameCollectionBuilder.cpp.h"

namespace GameCore::Definition {

GameCore::Definition::CorporationName * CorporationNameCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b4a0
    auto* row = new CorporationName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetID(query->GetInt(1));
    row->SetNameType(query->GetText(2));
    row->SetTextKey(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
