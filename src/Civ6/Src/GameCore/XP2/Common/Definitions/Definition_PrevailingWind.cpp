#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PrevailingWind.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/PrevailingWind.cpp.h"
#include "au/GameCore/Definition/PrevailingWindCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205c90
GameCore::Definition::PrevailingWind * PrevailingWindCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241f40
    auto* row = new PrevailingWind();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDirectionType(query->GetText(1));
    row->SetMaximumLatitude(query->GetInt(2));
    row->SetMinimumLatitude(query->GetInt(3));
    row->SetWeight(query->GetInt(4));
    return row;
}

} // namespace GameCore::Definition
