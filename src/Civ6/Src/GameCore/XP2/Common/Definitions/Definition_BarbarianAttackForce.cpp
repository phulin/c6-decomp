#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BarbarianAttackForce.cpp.h"

namespace GameCore::Definition {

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

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/BarbarianAttackForceCollectionBuilder.cpp.h"

namespace GameCore::Definition {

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

} // namespace GameCore::Definition
