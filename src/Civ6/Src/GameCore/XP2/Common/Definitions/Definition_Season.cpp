#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Season.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e340
const char * Season::GetTypeName() const {
    return m_SeasonType.c_str();
}

// Linux XP2 RVA 0x29651f0
const char * Season::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x2217690
GameCore::Definition::Season * SeasonCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226e1e0
    auto* row = new Season();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetSeasonType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Season.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217630
void Season::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x2217650
void Season::SetSeasonType(const char * seasonType) {
    if (seasonType) {
        m_SeasonType = seasonType;
        m_SeasonTypeHash = GameCore::Utilities::MakeHash(seasonType);
    } else {
        m_SeasonType.Empty();
        m_SeasonTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2217730
const char * SeasonCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Seasons";
}

// Linux XP2 RVA 0x2217740
const char * SeasonCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, SeasonType FROM Seasons ORDER BY rowid";
}

} // namespace GameCore::Definition
