#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LeaderTrait.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/LeaderTrait.cpp.h"
#include "au/GameCore/Definition/LeaderTraitCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22016f0
GameCore::Definition::LeaderTrait * LeaderTraitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e040
    auto* row = new LeaderTrait();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetLeaderType(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
