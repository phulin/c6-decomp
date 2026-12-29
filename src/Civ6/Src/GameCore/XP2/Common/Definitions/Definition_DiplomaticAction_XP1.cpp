#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.parts/DiplomaticAction_XP1.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DiplomaticAction_XP1AllianceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticAction_XP1AllianceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c060
    static const char * GetPropertySql();
    // XP2 declaration 0x228c0a0
    static void AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * diplomaticAction_XP1, const GameCore::Definition::Alliance * allianceReference);
};

inline const char * DiplomaticAction_XP1AllianceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Alliances as T1 "
           "inner join DiplomaticActions_XP1 as T2 on T2.AllianceType = T1.AllianceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticAction_XP1AllianceReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * row, const GameCore::Definition::Alliance * value) {
    row->SetAllianceReference(value);
}

class DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c0c0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c0d0
    static void AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * diplomaticAction_XP1, const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference);
};

inline const char * DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CommemorationTypes as T1 "
           "inner join DiplomaticActions_XP1 as T2 on T2.RequiresGoldenAgeCommemorationType = T1.CommemorationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * row, const GameCore::Definition::CommemorationType * value) {
    row->SetRequiresGoldenAgeCommemorationTypeReference(value);
}

// Linux XP2 RVA 0x21f2d40
void DiplomaticAction_XP1::SetAllianceType(const char * allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.Clear();
}

// Linux XP2 RVA 0x21f2de0
void DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationType(const char * requiresGoldenAgeCommemorationType) {
    if (requiresGoldenAgeCommemorationType) m_RequiresGoldenAgeCommemorationType = requiresGoldenAgeCommemorationType;
    else m_RequiresGoldenAgeCommemorationType.Clear();
}

// Linux XP2 RVA 0x231b830
const char * DiplomaticAction_XP1::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

// Linux XP2 RVA 0x21f2e40
GameCore::Definition::DiplomaticAction_XP1 * DiplomaticAction_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222c2c0
    auto* row = new DiplomaticAction_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAllianceType(nullptr);
    } else {
        row->SetAllianceType(query->GetText(1));
    }
    row->SetDiplomaticActionType(query->GetText(2));
    row->SetIsRequiresAllianceSoonToEnd(query->GetBool(3));
    row->SetIsRequiresBrokenPromise(query->GetBool(4));
    row->SetIsRequiresDifferentLateGovernment(query->GetBool(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiresGoldenAgeCommemorationType(nullptr);
    } else {
        row->SetRequiresGoldenAgeCommemorationType(query->GetText(6));
    }
    return row;
}

// Linux XP2 RVA 0x21f2fc0
void ResolveReferences_DiplomaticAction_XP1AllianceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticAction_XP1Collection & rows, const GameCore::Definition::AllianceCollection & targets) {
    DiplomaticAction_XP1AllianceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2fd0
void ResolveReferences_DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticAction_XP1Collection & rows, const GameCore::Definition::CommemorationTypeCollection & targets) {
    DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2da0
void DiplomaticAction_XP1::SetDiplomaticActionType(const char * diplomaticActionType) {
    if (diplomaticActionType) {
        m_DiplomaticActionType = diplomaticActionType;
        m_DiplomaticActionTypeHash = GameCore::Utilities::MakeHash(diplomaticActionType);
    } else {
        m_DiplomaticActionType.Empty();
        m_DiplomaticActionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f2fa0
const char * DiplomaticAction_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticActions_XP1";
}

// Linux XP2 RVA 0x21f2fb0
const char * DiplomaticAction_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllianceType, DiplomaticActionType, RequiresAllianceSoonToEnd, RequiresBrokenPromise, "
           "RequiresDifferentLateGovernment, RequiresGoldenAgeCommemorationType FROM DiplomaticActions_XP1 ORDER"
           " BY rowid";
}

} // namespace GameCore::Definition
