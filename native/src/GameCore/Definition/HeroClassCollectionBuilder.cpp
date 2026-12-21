#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/HeroClassCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/HeroClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fea00
GameCore::Definition::HeroClass * HeroClassCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239920
    auto* row = new HeroClass();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetArtifactGreatWorkType(nullptr);
    } else {
        row->SetArtifactGreatWorkType(query->GetText(1));
    }
    row->SetCreationProjectType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDiscoveryMinEraType(nullptr);
    } else {
        row->SetDiscoveryMinEraType(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEpicGreatWorkType(nullptr);
    } else {
        row->SetEpicGreatWorkType(query->GetText(5));
    }
    row->SetHeroClassType(query->GetText(6));
    row->SetName(query->GetText(7));
    row->SetUnitType(query->GetText(8));
    return row;
}

// Linux XP2 RVA 0x21febd0
const char * HeroClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from HeroClasses";
}

// Linux XP2 RVA 0x21febe0
const char * HeroClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ArtifactGreatWorkType, CreationProjectType, Description, DiscoveryMinEraType, "
           "EpicGreatWorkType, HeroClassType, Name, UnitType FROM HeroClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
