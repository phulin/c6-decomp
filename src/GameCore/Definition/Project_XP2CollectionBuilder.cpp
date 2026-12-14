#include "GameCore/Definition/Project_XP2CollectionBuilder.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Definition/Project_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207160
Project_XP2* Project_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Project_XP2>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCreateBuilding(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetIsFullyPoweredWhileActive(query->ColumnType(2) == Database::Null ? std::nullopt : std::optional{query->GetBool(2)});
    row->SetMaxSimultaneousInstances(query->ColumnType(3) == Database::Null ? std::nullopt : std::optional{query->GetInt(3)});
    row->SetProjectType(query->GetText(4));
    row->SetReligiousPressureModifier(query->GetInt(5));
    row->SetRequiredBuilding(query->ColumnType(6) == Database::Null ? nullptr : query->GetText(6));
    row->SetRequiredPowerWhileActive(query->GetInt(7));
    row->SetIsUnlocksFromEffect(query->GetBool(8));
    return row.release();
}

// Linux XP2 RVA 0x22073a0
const char* Project_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects_XP2";
}

// Linux XP2 RVA 0x22073b0
const char* Project_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CreateBuilding, FullyPoweredWhileActive, MaxSimultaneousInstances, ProjectType, "
           "ReligiousPressureModifier, RequiredBuilding, RequiredPowerWhileActive, UnlocksFromEffect FROM "
           "Projects_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
