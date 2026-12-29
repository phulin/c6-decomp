#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2280
void Difficulty::SetDifficultyType(const char * difficultyType) {
    if (difficultyType) {
        m_DifficultyType = difficultyType;
        m_DifficultyTypeHash = GameCore::Utilities::MakeHash(difficultyType);
    } else {
        m_DifficultyType.Empty();
        m_DifficultyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f22c0
void Difficulty::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21f2380
const char * DifficultyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Difficulties";
}

// Linux XP2 RVA 0x21f2390
const char * DifficultyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DifficultyType, Name FROM Difficulties ORDER BY rowid";
}

} // namespace GameCore::Definition
