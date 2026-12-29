#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class CongressAiChangeDiscussionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeDiscussionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bae0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb20
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Discussion * discussionReference);
};

inline const char * CongressAiChangeDiscussionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Discussions as T1 "
           "inner join CongressAiChanges as T2 on T2.DiscussionType = T1.DiscussionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void CongressAiChangeDiscussionReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange * row, const GameCore::Definition::Discussion * value) {
    row->SetDiscussionReference(value);
}

class CongressAiChangePseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangePseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bb40
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb50
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

inline const char * CongressAiChangePseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join CongressAiChanges as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void CongressAiChangePseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange * row, const GameCore::Definition::PseudoYield * value) {
    row->SetPseudoYieldReference(value);
}

class CongressAiChangeResolutionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeResolutionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bb70
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb80
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Resolution * resolutionReference);
};

inline const char * CongressAiChangeResolutionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resolutions as T1 "
           "inner join CongressAiChanges as T2 on T2.ResolutionType = T1.ResolutionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void CongressAiChangeResolutionReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange * row, const GameCore::Definition::Resolution * value) {
    row->SetResolutionReference(value);
}

class CongressAiChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bba0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bbb0
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Yield * yieldReference);
};

inline const char * CongressAiChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join CongressAiChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void CongressAiChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21f0b90
void CongressAiChange::SetDiscussionType(const char * discussionType) {
    if (discussionType) m_DiscussionType = discussionType;
    else m_DiscussionType.Clear();
}

// Linux XP2 RVA 0x21f0bf0
void CongressAiChange::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x21f0c50
void CongressAiChange::SetResolutionType(const char * resolutionType) {
    if (resolutionType) m_ResolutionType = resolutionType;
    else m_ResolutionType.Clear();
}

// Linux XP2 RVA 0x21f0cb0
void CongressAiChange::SetYieldType(const char * yieldType) {
    if (yieldType) m_YieldType = yieldType;
    else m_YieldType.Clear();
}

// Linux XP2 RVA 0x21f0d10
GameCore::Definition::CongressAiChange * CongressAiChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222af80
    auto* row = new CongressAiChange();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDiscussionType(nullptr);
    } else {
        row->SetDiscussionType(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPseudoYieldType(nullptr);
    } else {
        row->SetPseudoYieldType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResolutionType(nullptr);
    } else {
        row->SetResolutionType(query->GetText(3));
    }
    row->SetValue(query->GetInt(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetYieldType(nullptr);
    } else {
        row->SetYieldType(query->GetText(5));
    }
    return row;
}

// Linux XP2 RVA 0x21f0eb0
void ResolveReferences_CongressAiChangeDiscussionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & rows, const GameCore::Definition::DiscussionCollection & targets) {
    CongressAiChangeDiscussionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0ec0
void ResolveReferences_CongressAiChangePseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    CongressAiChangePseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0ed0
void ResolveReferences_CongressAiChangeResolutionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & rows, const GameCore::Definition::ResolutionCollection & targets) {
    CongressAiChangeResolutionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0ee0
void ResolveReferences_CongressAiChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    CongressAiChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0e90
const char * CongressAiChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CongressAiChanges";
}

// Linux XP2 RVA 0x21f0ea0
const char * CongressAiChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiscussionType, PseudoYieldType, ResolutionType, Value, YieldType FROM "
           "CongressAiChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
