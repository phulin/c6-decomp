#include "GameCore/Definition/HeroClassCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/HeroClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fea00
HeroClass* HeroClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<HeroClass>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetArtifactGreatWorkType(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetCreationProjectType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    row->SetDiscoveryMinEraType(query->ColumnType(4) == Database::Null ? nullptr : query->GetText(4));
    row->SetEpicGreatWorkType(query->ColumnType(5) == Database::Null ? nullptr : query->GetText(5));
    row->SetHeroClassType(query->GetText(6));
    row->SetName(query->GetText(7));
    row->SetUnitType(query->GetText(8));
    return row.release();
}

// Linux XP2 RVA 0x21febd0
const char* HeroClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from HeroClasses";
}

// Linux XP2 RVA 0x21febe0
const char* HeroClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ArtifactGreatWorkType, CreationProjectType, Description, DiscoveryMinEraType, "
           "EpicGreatWorkType, HeroClassType, Name, UnitType FROM HeroClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
