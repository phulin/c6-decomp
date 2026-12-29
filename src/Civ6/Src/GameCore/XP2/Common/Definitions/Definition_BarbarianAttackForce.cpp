#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.parts/BarbarianAttackForce.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BarbarianAttackForceMaxDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianAttackForceMaxDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22832e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283320
    static void AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * maxDifficultyReference);
};

inline const char * BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join BarbarianAttackForces as T2 on T2.MaxTargetDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianAttackForce * row, const GameCore::Definition::Difficulty * value) {
    row->SetMaxDifficultyReference(value);
}

class BarbarianAttackForceMinDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianAttackForceMinDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283340
    static const char * GetPropertySql();
    // XP2 declaration 0x2283350
    static void AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * minDifficultyReference);
};

inline const char * BarbarianAttackForceMinDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join BarbarianAttackForces as T2 on T2.MinTargetDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BarbarianAttackForceMinDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianAttackForce * row, const GameCore::Definition::Difficulty * value) {
    row->SetMinDifficultyReference(value);
}

// Linux XP2 RVA 0x21e9450
void BarbarianAttackForce::SetMaxTargetDifficulty(const char * maxTargetDifficulty) {
    if (maxTargetDifficulty) m_MaxTargetDifficulty = maxTargetDifficulty;
    else m_MaxTargetDifficulty.Clear();
}

// Linux XP2 RVA 0x21e94b0
void BarbarianAttackForce::SetMeleeTag(const char * meleeTag) {
    if (meleeTag) m_MeleeTag = meleeTag;
    else m_MeleeTag.Clear();
}

// Linux XP2 RVA 0x21e9510
void BarbarianAttackForce::SetMinTargetDifficulty(const char * minTargetDifficulty) {
    if (minTargetDifficulty) m_MinTargetDifficulty = minTargetDifficulty;
    else m_MinTargetDifficulty.Clear();
}

// Linux XP2 RVA 0x21e9570
void BarbarianAttackForce::SetRangeTag(const char * rangeTag) {
    if (rangeTag) m_RangeTag = rangeTag;
    else m_RangeTag.Clear();
}

// Linux XP2 RVA 0x21e95d0
void BarbarianAttackForce::SetSiegeTag(const char * siegeTag) {
    if (siegeTag) m_SiegeTag = siegeTag;
    else m_SiegeTag.Clear();
}

// Linux XP2 RVA 0x21e9630
void BarbarianAttackForce::SetSupportTag(const char * supportTag) {
    if (supportTag) m_SupportTag = supportTag;
    else m_SupportTag.Clear();
}

// Linux XP2 RVA 0x231acf0
const char * BarbarianAttackForce::GetTypeName() const {
    return m_AttackForceType.c_str();
}

// Linux XP2 RVA 0x21e96a0
GameCore::Definition::BarbarianAttackForce * BarbarianAttackForceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221bc0
    auto* row = new BarbarianAttackForce();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAttackForceType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxTargetDifficulty(nullptr);
    } else {
        row->SetMaxTargetDifficulty(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMeleeTag(nullptr);
    } else {
        row->SetMeleeTag(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinTargetDifficulty(nullptr);
    } else {
        row->SetMinTargetDifficulty(query->GetText(4));
    }
    row->SetNumMeleeUnits(query->GetInt(5));
    row->SetNumRangeUnits(query->GetInt(6));
    row->SetNumSiegeUnits(query->GetInt(7));
    row->SetNumSupportUnits(query->GetInt(8));
    row->SetIsRaidingForce(query->GetBool(9));
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRangeTag(nullptr);
    } else {
        row->SetRangeTag(query->GetText(10));
    }
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSiegeTag(nullptr);
    } else {
        row->SetSiegeTag(query->GetText(11));
    }
    row->SetSpawnRate(query->GetInt(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSupportTag(nullptr);
    } else {
        row->SetSupportTag(query->GetText(13));
    }
    return row;
}

// Linux XP2 RVA 0x21e9970
void ResolveReferences_BarbarianAttackForceMaxDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianAttackForceCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9980
void ResolveReferences_BarbarianAttackForceMinDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianAttackForceCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    BarbarianAttackForceMinDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9410
void BarbarianAttackForce::SetAttackForceType(const char * attackForceType) {
    if (attackForceType) {
        m_AttackForceType = attackForceType;
        m_AttackForceTypeHash = GameCore::Utilities::MakeHash(attackForceType);
    } else {
        m_AttackForceType.Empty();
        m_AttackForceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21e9950
const char * BarbarianAttackForceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianAttackForces";
}

// Linux XP2 RVA 0x21e9960
const char * BarbarianAttackForceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackForceType, MaxTargetDifficulty, MeleeTag, MinTargetDifficulty, NumMeleeUnits, "
           "NumRangeUnits, NumSiegeUnits, NumSupportUnits, RaidingForce, RangeTag, SiegeTag, SpawnRate, "
           "SupportTag FROM BarbarianAttackForces ORDER BY rowid";
}

} // namespace GameCore::Definition
