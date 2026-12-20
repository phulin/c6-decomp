#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ImprovementCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ffb50
const char * ImprovementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvements";
}

// Linux XP2 RVA 0x21ffb60
const char * ImprovementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentSeaResource, AdjacentToLand, AirSlots, Appeal, BarbarianCamp, Buildable, "
           "BuildInLine, BuildOnFrontier, CanBuildOutsideTerritory, Capturable, Coast, DefenseModifier, "
           "Description, DispersalGold, Domain, EnforceTerrain, Goody, GoodyNotify, GoodyRange, "
           "GrantFortification, Housing, Icon, ImprovementOnRemove, ImprovementType, MinimumAppeal, "
           "MovementChange, Name, NoAdjacentSpecialtyDistrict, OnePerCity, OnlyOpenBorders, PlunderAmount, "
           "PlunderType, PrereqCivic, PrereqTech, ReligiousUnitHealRate, Removable, RemoveOnEntry, "
           "RequiresAdjacentBonusOrLuxury, RequiresAdjacentLuxury, RequiresRiver, SameAdjacentValid, "
           "TilesPerGoody, TilesRequired, TraitType, ValidAdjacentTerrainAmount, WeaponSlots, Workable, "
           "YieldFromAppeal, YieldFromAppealPercent FROM Improvements ORDER BY rowid";
}

// Linux XP2 RVA 0x21ff420
Improvement * ImprovementCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Improvement>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAdjacentSeaResource(query->GetBool(1));
    row->SetIsAdjacentToLand(query->GetBool(2));
    row->SetAirSlots(query->GetInt(3));
    row->SetAppeal(query->GetInt(4));
    row->SetIsBarbarianCamp(query->GetBool(5));
    row->SetIsBuildable(query->GetBool(6));
    row->SetIsBuildInLine(query->GetBool(7));
    row->SetIsBuildOnFrontier(query->GetBool(8));
    row->SetIsCanBuildOutsideTerritory(query->GetBool(9));
    row->SetIsCapturable(query->GetBool(10));
    row->SetIsCoast(query->GetBool(11));
    row->SetDefenseModifier(query->GetInt(12));
    row->SetDescription(query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(13));
    row->SetDispersalGold(query->GetInt(14));
    row->SetDomain(query->GetText(15));
    row->SetIsEnforceTerrain(query->GetBool(16));
    row->SetIsGoody(query->GetBool(17));
    row->SetIsGoodyNotify(query->GetBool(18));
    row->SetGoodyRange(query->ColumnType(19) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(19)));
    row->SetGrantFortification(query->GetInt(20));
    row->SetHousing(query->GetInt(21));
    row->SetIcon(query->GetText(22));
    row->SetImprovementOnRemove(query->ColumnType(23) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(23));
    row->SetImprovementType(query->GetText(24));
    row->SetMinimumAppeal(query->ColumnType(25) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(25)));
    row->SetMovementChange(query->GetInt(26));
    row->SetName(query->GetText(27));
    row->SetIsNoAdjacentSpecialtyDistrict(query->GetBool(28));
    row->SetIsOnePerCity(query->GetBool(29));
    row->SetIsOnlyOpenBorders(query->GetBool(30));
    row->SetPlunderAmount(query->GetInt(31));
    row->SetPlunderType(query->GetText(32));
    row->SetPrereqCivic(query->ColumnType(33) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(33));
    row->SetPrereqTech(query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(34));
    row->SetReligiousUnitHealRate(query->GetInt(35));
    row->SetIsRemovable(query->GetBool(36));
    row->SetIsRemoveOnEntry(query->GetBool(37));
    row->SetIsRequiresAdjacentBonusOrLuxury(query->GetBool(38));
    row->SetIsRequiresAdjacentLuxury(query->GetBool(39));
    row->SetRequiresRiver(query->GetInt(40));
    row->SetIsSameAdjacentValid(query->GetBool(41));
    row->SetTilesPerGoody(query->ColumnType(42) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(42)));
    row->SetTilesRequired(query->GetInt(43));
    row->SetTraitType(query->ColumnType(44) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(44));
    row->SetValidAdjacentTerrainAmount(query->GetInt(45));
    row->SetWeaponSlots(query->GetInt(46));
    row->SetIsWorkable(query->GetBool(47));
    row->SetYieldFromAppeal(query->ColumnType(48) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(48));
    row->SetYieldFromAppealPercent(query->GetInt(49));
    return row.release();
}

} // namespace GameCore::Definition
