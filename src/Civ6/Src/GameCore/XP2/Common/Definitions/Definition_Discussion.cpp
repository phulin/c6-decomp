#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceText.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DiscussionAiChangeCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiscussionAiChangeCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange> > {
public:
    // XP2 declaration 0x228cdc0
    static const char * GetPropertySql();
    // XP2 declaration 0x228ce70
    static void AssignProperty(GameCore::Definition::Discussion * discussion, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
};

inline const char * DiscussionAiChangeCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CongressAiChanges as T1 "
           "inner join Discussions as T2 on T2.DiscussionType = T1.DiscussionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DiscussionAiChangeCollectionReferencePropertyBuilder::AssignProperty(Discussion * discussion, CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    discussion->SetAiChangeCollectionReference(std::move(aiChangeCollectionReference));
}

class DiscussionEmergencyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228d150
    static const char * GetPropertySql();
    // XP2 declaration 0x228d1b0
    static void AssignProperty(GameCore::Definition::Discussion * discussion, const GameCore::Definition::EmergencyAlliance * emergencyReference);
};

inline const char * DiscussionEmergencyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyAlliances as T1 "
           "inner join Emergencies_XP2 as T2 on T2.EmergencyType = T1.EmergencyType "
           "inner join Discussions as T3 on T3.EmergencyType = T2.EmergencyType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiscussionEmergencyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Discussion * row, const GameCore::Definition::EmergencyAlliance * value) {
    row->SetEmergencyReference(value);
}
}

// Linux XP2 RVA 0x27ba890
uint32 GameCore::Definition::Discussion::GetProposalTypeHash() const {
    return m_ProposalTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f4610
void Discussion::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Clear();
        m_EmergencyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x27ba8d0
const char * Discussion::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x21f46f0
GameCore::Definition::Discussion * DiscussionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222e170
    auto* row = new Discussion();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetDiscussionType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEmergencyType(nullptr);
    } else {
        row->SetEmergencyType(query->GetText(3));
    }
    row->SetName(query->GetText(4));
    row->SetProposalType(query->GetText(5));
    return row;
}

// Linux XP2 RVA 0x21f4840
void ResolveReferences_DiscussionAiChangeCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiscussionCollection & rows, const GameCore::Definition::CongressAiChangeCollection & targets) {
    DiscussionAiChangeCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f4850
void ResolveReferences_DiscussionEmergencyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiscussionCollection & rows, const GameCore::Definition::EmergencyAllianceCollection & targets) {
    DiscussionEmergencyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f45b0
void Discussion::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21f45d0
void Discussion::SetDiscussionType(const char * discussionType) {
    if (discussionType) {
        m_DiscussionType = discussionType;
        m_DiscussionTypeHash = GameCore::Utilities::MakeHash(discussionType);
    } else {
        m_DiscussionType.Empty();
        m_DiscussionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f4690
void Discussion::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21f46b0
void Discussion::SetProposalType(const char * proposalType) {
    if (proposalType) {
        m_ProposalType = proposalType;
        m_ProposalTypeHash = GameCore::Utilities::MakeHash(proposalType);
    } else {
        m_ProposalType.Empty();
        m_ProposalTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f4820
const char * DiscussionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Discussions";
}

// Linux XP2 RVA 0x21f4830
const char * DiscussionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, DiscussionType, EmergencyType, Name, ProposalType FROM Discussions ORDER "
           "BY rowid";
}

} // namespace GameCore::Definition
