#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BonusMinorStartingUnitDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284110
    static const char * GetPropertySql();
    // XP2 declaration 0x2284150
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Difficulty * difficultyReference);
};

inline const char * BonusMinorStartingUnitDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join BonusMinorStartingUnits as T2 on T2.MinDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BonusMinorStartingUnitDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BonusMinorStartingUnit * row, const GameCore::Definition::Difficulty * value) {
    row->SetDifficultyReference(value);
}

class BonusMinorStartingUnitEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284170
    static const char * GetPropertySql();
    // XP2 declaration 0x22841d0
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Era * eraReference);
};

inline const char * BonusMinorStartingUnitEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join BonusMinorStartingUnits as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BonusMinorStartingUnitEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::BonusMinorStartingUnit * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

class BonusMinorStartingUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284200
    static const char * GetPropertySql();
    // XP2 declaration 0x2284210
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Unit * unitReference);
};

inline const char * BonusMinorStartingUnitUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join BonusMinorStartingUnits as T2 on T2.Unit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BonusMinorStartingUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::BonusMinorStartingUnit * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}

// Linux XP2 RVA 0x21eb370
void BonusMinorStartingUnit::SetMinDifficulty(const char * minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.Clear();
}

// Linux XP2 RVA 0x21eb3f0
GameCore::Definition::BonusMinorStartingUnit * BonusMinorStartingUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2223150
    auto* row = new BonusMinorStartingUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDifficultyDelta(query->GetFloat(1));
    row->SetDistrict(query->GetText(2));
    row->SetEra(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinDifficulty(nullptr);
    } else {
        row->SetMinDifficulty(query->GetText(4));
    }
    row->SetIsOnDistrictCreated(query->GetBool(5));
    row->SetQuantity(query->GetInt(6));
    row->SetUnit(query->GetText(7));
    return row;
}

// Linux XP2 RVA 0x21eb570
void ResolveReferences_BonusMinorStartingUnitDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BonusMinorStartingUnitCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    BonusMinorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eb580
void ResolveReferences_BonusMinorStartingUnitEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BonusMinorStartingUnitCollection & rows, const GameCore::Definition::EraCollection & targets) {
    BonusMinorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eb590
void ResolveReferences_BonusMinorStartingUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BonusMinorStartingUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    BonusMinorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eb310
void BonusMinorStartingUnit::SetDistrict(const char * district) {
    if (district) {
        m_District = district;
        m_DistrictHash = GameCore::Utilities::MakeHash(district);
    } else {
        m_District.Empty();
        m_DistrictHash = 0;
    }
}

// Linux XP2 RVA 0x21eb350
void BonusMinorStartingUnit::SetEra(const char * era) {
    if (era) m_Era = era;
    else m_Era.Empty();
}

// Linux XP2 RVA 0x21eb3d0
void BonusMinorStartingUnit::SetUnit(const char * unit) {
    if (unit) m_Unit = unit;
    else m_Unit.Empty();
}

// Linux XP2 RVA 0x21eb550
const char * BonusMinorStartingUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BonusMinorStartingUnits";
}

// Linux XP2 RVA 0x21eb560
const char * BonusMinorStartingUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DifficultyDelta, District, Era, MinDifficulty, OnDistrictCreated, Quantity, Unit FROM "
           "BonusMinorStartingUnits ORDER BY rowid";
}

} // namespace GameCore::Definition
