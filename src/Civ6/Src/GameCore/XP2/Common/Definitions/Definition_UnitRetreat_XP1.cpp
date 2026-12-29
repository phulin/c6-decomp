#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.parts/UnitRetreat_XP1.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.h"

namespace GameCore::Definition {

void UnitRetreat_XP1::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Clear();
        m_BuildingTypeHash = 0;
    }
}

void UnitRetreat_XP1::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Clear();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221e110
GameCore::Definition::UnitRetreat_XP1 * UnitRetreat_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2276ca0
    auto* row = new UnitRetreat_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBuildingType(nullptr);
    } else {
        row->SetBuildingType(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetImprovementType(nullptr);
    } else {
        row->SetImprovementType(query->GetText(2));
    }
    row->SetUnitRetreatType(query->GetText(3));
    row->SetUnitType(query->GetText(4));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.parts/UnitRetreat_XP1.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e090
void UnitRetreat_XP1::SetUnitRetreatType(const char * unitRetreatType) {
    if (unitRetreatType) {
        m_UnitRetreatType = unitRetreatType;
        m_UnitRetreatTypeHash = GameCore::Utilities::MakeHash(unitRetreatType);
    } else {
        m_UnitRetreatType.Empty();
        m_UnitRetreatTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221e0d0
void UnitRetreat_XP1::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221e230
const char * UnitRetreat_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitRetreats_XP1";
}

// Linux XP2 RVA 0x221e240
const char * UnitRetreat_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, ImprovementType, UnitRetreatType, UnitType FROM UnitRetreats_XP1 ORDER "
           "BY rowid";
}

} // namespace GameCore::Definition
