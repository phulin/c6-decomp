#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLeader.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/CivilizationLeader.cpp.h"
#include "au/GameCore/Definition/CivilizationLeaderCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efe30
GameCore::Definition::CivilizationLeader * CivilizationLeaderCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a4b0
    auto* row = new CivilizationLeader();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCapitalName(query->GetText(1));
    row->SetCivilizationType(query->GetText(2));
    row->SetLeaderType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
