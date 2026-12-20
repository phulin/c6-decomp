#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Project_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22073a0
const char * Project_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects_XP2";
}

// Linux XP2 RVA 0x22073b0
const char * Project_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CreateBuilding, FullyPoweredWhileActive, MaxSimultaneousInstances, ProjectType, "
           "ReligiousPressureModifier, RequiredBuilding, RequiredPowerWhileActive, UnlocksFromEffect FROM "
           "Projects_XP2 ORDER BY rowid";
}

// Linux XP2 RVA 0x2207160
Project_XP2 * Project_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Project_XP2>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCreateBuilding(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetIsFullyPoweredWhileActive(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? Optional<bool>(nullptr) : Optional<bool>(query->GetBool(2)));
    row->SetMaxSimultaneousInstances(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(3)));
    row->SetProjectType(query->GetText(4));
    row->SetReligiousPressureModifier(query->GetInt(5));
    row->SetRequiredBuilding(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetRequiredPowerWhileActive(query->GetInt(7));
    row->SetIsUnlocksFromEffect(query->GetBool(8));
    return row.release();
}

} // namespace GameCore::Definition
