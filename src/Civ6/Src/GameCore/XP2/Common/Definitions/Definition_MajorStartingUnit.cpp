#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class MajorStartingUnitDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22997d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299800
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Difficulty * difficultyReference);
};

inline const char * MajorStartingUnitDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join MajorStartingUnits as T2 on T2.MinDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void MajorStartingUnitDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit * row, const GameCore::Definition::Difficulty * value) {
    row->SetDifficultyReference(value);
}

class MajorStartingUnitEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299820
    static const char * GetPropertySql();
    // XP2 declaration 0x2299830
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Era * eraReference);
};

inline const char * MajorStartingUnitEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join MajorStartingUnits as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void MajorStartingUnitEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

class MajorStartingUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299850
    static const char * GetPropertySql();
    // XP2 declaration 0x2299860
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Unit * unitReference);
};

inline const char * MajorStartingUnitUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join MajorStartingUnits as T2 on T2.Unit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void MajorStartingUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}

// Linux XP2 RVA 0x2201bf0
void MajorStartingUnit::SetMinDifficulty(const char * minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.Clear();
}

// Linux XP2 RVA 0x2201c70
GameCore::Definition::MajorStartingUnit * MajorStartingUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e210
    auto* row = new MajorStartingUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAiOnly(query->GetBool(1));
    row->SetDifficultyDelta(query->GetFloat(2));
    row->SetDistrict(query->GetText(3));
    row->SetEra(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinDifficulty(nullptr);
    } else {
        row->SetMinDifficulty(query->GetText(5));
    }
    row->SetIsNotStartTile(query->GetBool(6));
    row->SetIsOnDistrictCreated(query->GetBool(7));
    row->SetQuantity(query->GetInt(8));
    row->SetUnit(query->GetText(9));
    return row;
}

// Linux XP2 RVA 0x2201e20
void ResolveReferences_MajorStartingUnitDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    MajorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201e30
void ResolveReferences_MajorStartingUnitEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MajorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201e40
void ResolveReferences_MajorStartingUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    MajorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201b90
void MajorStartingUnit::SetDistrict(const char * district) {
    if (district) {
        m_District = district;
        m_DistrictHash = GameCore::Utilities::MakeHash(district);
    } else {
        m_District.Empty();
        m_DistrictHash = 0;
    }
}

// Linux XP2 RVA 0x2201bd0
void MajorStartingUnit::SetEra(const char * era) {
    if (era) m_Era = era;
    else m_Era.Empty();
}

// Linux XP2 RVA 0x2201c50
void MajorStartingUnit::SetUnit(const char * unit) {
    if (unit) m_Unit = unit;
    else m_Unit.Empty();
}

// Linux XP2 RVA 0x2201e00
const char * MajorStartingUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MajorStartingUnits";
}

// Linux XP2 RVA 0x2201e10
const char * MajorStartingUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiOnly, DifficultyDelta, District, Era, MinDifficulty, NotStartTile, "
           "OnDistrictCreated, Quantity, Unit FROM MajorStartingUnits ORDER BY rowid";
}

} // namespace GameCore::Definition
