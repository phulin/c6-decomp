#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2Scores.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.parts/EmergencyScoreSource.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion> > {
public:
    // XP2 declaration 0x22904f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2290560
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, GameCore::Definition::DiscussionReferenceCollection && discussionCollectionReference);
};

inline const char * EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Discussions as T1 "
           "inner join Emergencies_XP2 as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::AssignProperty(EmergencyAlliance_XP2 * emergencyAlliance_XP2, DiscussionReferenceCollection && discussionCollectionReference) {
    emergencyAlliance_XP2->SetDiscussionCollectionReference(std::move(discussionCollectionReference));
}

class EmergencyAlliance_XP2EmergencyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2EmergencyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2290840
    static const char * GetPropertySql();
    // XP2 declaration 0x2290850
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, const GameCore::Definition::EmergencyAlliance * emergencyReference);
};

inline const char * EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyAlliances as T1 "
           "inner join Emergencies_XP2 as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * row, const GameCore::Definition::EmergencyAlliance * value) {
    row->SetEmergencyReference(value);
}

class EmergencyAlliance_XP2ScoreSourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2ScoreSourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource> > {
public:
    // XP2 declaration 0x2290870
    static const char * GetPropertySql();
    // XP2 declaration 0x2290900
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && scoreSources);
};

inline const char * EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyScoreSources as T1 "
           "inner join Emergencies_XP2 as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::AssignProperty(EmergencyAlliance_XP2 * emergencyAlliance_XP2, EmergencyScoreSourceReferenceCollection && scoreSources) {
    emergencyAlliance_XP2->SetScoreSources(std::move(scoreSources));
}

// Linux XP2 RVA 0x21f6270
void EmergencyAlliance_XP2::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Clear();
        m_EmergencyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f62f0
void EmergencyAlliance_XP2::SetUIBackgroundPrefix(const char * uIBackgroundPrefix) {
    if (uIBackgroundPrefix) m_UIBackgroundPrefix = uIBackgroundPrefix;
    else m_UIBackgroundPrefix.Clear();
}

// Linux XP2 RVA 0x21f6350
void EmergencyAlliance_XP2::SetUIType(const char * uIType) {
    if (uIType) {
        m_UIType = uIType;
        m_UITypeHash = GameCore::Utilities::MakeHash(uIType);
    } else {
        m_UIType.Clear();
        m_UITypeHash = 0;
    }
}

// Linux XP2 RVA 0x231bbf0
const char * EmergencyAlliance_XP2::GetTypeName() const {
    return m_EmergencyType ? m_EmergencyType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x21f63d0
GameCore::Definition::EmergencyAlliance_XP2 * EmergencyAlliance_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2231550
    auto* row = new EmergencyAlliance_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEmergencyType(nullptr);
    } else {
        row->SetEmergencyType(query->GetText(1));
    }
    row->SetIsHostile(query->GetBool(2));
    row->SetIsNoCongress(query->GetBool(3));
    row->SetIsNoTarget(query->GetBool(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUIBackgroundPrefix(nullptr);
    } else {
        row->SetUIBackgroundPrefix(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUIType(nullptr);
    } else {
        row->SetUIType(query->GetText(6));
    }
    return row;
}

// Linux XP2 RVA 0x21f6580
void ResolveReferences_EmergencyAlliance_XP2DiscussionCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAlliance_XP2Collection & rows, const GameCore::Definition::DiscussionCollection & targets) {
    EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f6590
void ResolveReferences_EmergencyAlliance_XP2EmergencyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAlliance_XP2Collection & rows, const GameCore::Definition::EmergencyAllianceCollection & targets) {
    EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f65a0
void ResolveReferences_EmergencyAlliance_XP2ScoreSources(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAlliance_XP2Collection & rows, const GameCore::Definition::EmergencyScoreSourceCollection & targets) {
    EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f6560
const char * EmergencyAlliance_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Emergencies_XP2";
}

// Linux XP2 RVA 0x21f6570
const char * EmergencyAlliance_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EmergencyType, Hostile, NoCongress, NoTarget, UIBackgroundPrefix, UIType FROM "
           "Emergencies_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
