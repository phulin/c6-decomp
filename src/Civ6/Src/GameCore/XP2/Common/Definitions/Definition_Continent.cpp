#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0f30
void Continent::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f0f90
GameCore::Definition::Continent * ContinentCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b430
    auto* row = new Continent();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetContinentType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(2));
    }
    return row;
}

// Linux XP2 RVA 0x21f0ef0
void Continent::SetContinentType(const char * continentType) {
    if (continentType) {
        m_ContinentType = continentType;
        m_ContinentTypeHash = GameCore::Utilities::MakeHash(continentType);
    } else {
        m_ContinentType.Empty();
        m_ContinentTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f1050
const char * ContinentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Continents";
}

// Linux XP2 RVA 0x21f1060
const char * ContinentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ContinentType, Description FROM Continents ORDER BY rowid";
}

} // namespace GameCore::Definition
