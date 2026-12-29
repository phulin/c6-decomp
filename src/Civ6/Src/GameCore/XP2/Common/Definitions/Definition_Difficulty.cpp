#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Difficulty.cpp.h"
#include "au/GameCore/Definition/DifficultyCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f22e0
GameCore::Definition::Difficulty * DifficultyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b7e0
    auto* row = new Difficulty();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDifficultyType(query->GetText(1));
    row->SetName(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
