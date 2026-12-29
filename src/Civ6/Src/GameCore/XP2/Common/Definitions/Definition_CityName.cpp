#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eee40
void CityName::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) m_CivilizationType = civilizationType;
    else m_CivilizationType.Clear();
}

// Linux XP2 RVA 0x21eeea0
void CityName::SetContinentType(const char * continentType) {
    if (continentType) m_ContinentType = continentType;
    else m_ContinentType.Clear();
}

// Linux XP2 RVA 0x21eef00
void CityName::SetLeaderType(const char * leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.Clear();
}

// Linux XP2 RVA 0x21eef60
CityName * CityNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2228470
    auto* row = new CityName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCityName(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCivilizationType(nullptr);
    } else {
        row->SetCivilizationType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetContinentType(nullptr);
    } else {
        row->SetContinentType(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetID(Optional<int>(nullptr));
    } else {
        row->SetID(Optional<int>(query->GetInt(4)));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLeaderType(nullptr);
    } else {
        row->SetLeaderType(query->GetText(5));
    }
    row->SetSortIndex(query->GetInt(6));
    return row;
}

// Linux XP2 RVA 0x21eee20
void CityName::SetCityName(const char * cityName) {
    if (cityName) {
        m_CityName = cityName;
    } else {
        m_CityName.Empty();
    }
}

// Linux XP2 RVA 0x21ef120
const char * CityNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CityNames";
}

// Linux XP2 RVA 0x21ef130
const char * CityNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CityName, CivilizationType, ContinentType, ID, LeaderType, SortIndex FROM CityNames "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
