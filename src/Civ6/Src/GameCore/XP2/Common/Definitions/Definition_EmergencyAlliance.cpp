#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.parts/EmergencyGoalText.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.parts/EmergencyText.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.parts/EmergencyBuff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.parts/EmergencyRewardTiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.parts/EmergencyReward.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class EmergencyAllianceEffectsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAllianceEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff> > {
public:
    // XP2 declaration 0x228fcb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228fd60
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyBuffReferenceCollection && effects);
};

inline const char * EmergencyAllianceEffectsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyBuffs as T1 "
           "inner join EmergencyAlliances as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EmergencyAllianceEffectsPropertyBuilder::AssignProperty(EmergencyAlliance * emergencyAlliance, EmergencyBuffReferenceCollection && effects) {
    emergencyAlliance->SetEffects(std::move(effects));
}

class EmergencyAllianceEmergencyTextBlockPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAllianceEmergencyTextBlockPropertyBuilder> {
public:
    // XP2 declaration 0x2290050
    static const char * GetPropertySql();
    // XP2 declaration 0x22900b0
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, const GameCore::Definition::EmergencyText * emergencyTextBlock);
};

inline const char * EmergencyAllianceEmergencyTextBlockPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyTexts as T1 "
           "inner join EmergencyAlliances as T2 on T2.EmergencyText = T1.Type "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void EmergencyAllianceEmergencyTextBlockPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * row, const GameCore::Definition::EmergencyText * value) {
    row->SetEmergencyTextBlock(value);
}

class EmergencyAllianceGoalTextBlockPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAllianceGoalTextBlockPropertyBuilder> {
public:
    // XP2 declaration 0x22900e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2290140
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, const GameCore::Definition::EmergencyGoalText * goalTextBlock);
};

inline const char * EmergencyAllianceGoalTextBlockPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyGoalTexts as T1 "
           "inner join EmergencyAlliances as T2 on T2.GoalText = T1.GoalType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void EmergencyAllianceGoalTextBlockPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * row, const GameCore::Definition::EmergencyGoalText * value) {
    row->SetGoalTextBlock(value);
}

class EmergencyAllianceRewardsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAllianceRewardsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward> > {
public:
    // XP2 declaration 0x2290170
    static const char * GetPropertySql();
    // XP2 declaration 0x2290200
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyRewardReferenceCollection && rewards);
};

inline const char * EmergencyAllianceRewardsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyRewards as T1 "
           "inner join EmergencyAlliances as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EmergencyAllianceRewardsPropertyBuilder::AssignProperty(EmergencyAlliance * emergencyAlliance, EmergencyRewardReferenceCollection && rewards) {
    emergencyAlliance->SetRewards(std::move(rewards));
}

// Linux XP2 RVA 0x21f5e50
void EmergencyAlliance::SetMemberRequirementSet(const char * memberRequirementSet) {
    if (memberRequirementSet) m_MemberRequirementSet = memberRequirementSet;
    else m_MemberRequirementSet.Clear();
}

// Linux XP2 RVA 0x21f5ed0
void EmergencyAlliance::SetTargetRequirementSet(const char * targetRequirementSet) {
    if (targetRequirementSet) m_TargetRequirementSet = targetRequirementSet;
    else m_TargetRequirementSet.Clear();
}

// Linux XP2 RVA 0x21f5f70
GameCore::Definition::EmergencyAlliance * EmergencyAllianceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230ed0
    auto* row = new EmergencyAlliance();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDuration(query->GetInt(1));
    row->SetEmergencyText(query->GetText(2));
    row->SetEmergencyType(query->GetText(3));
    row->SetGoalText(query->GetText(4));
    row->SetGoalTrigger(query->GetText(5));
    row->SetIsInformTarget(query->GetBool(6));
    row->SetIsKillFriendship(query->GetBool(7));
    row->SetLockoutTime(query->GetInt(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMemberRequirementSet(nullptr);
    } else {
        row->SetMemberRequirementSet(query->GetText(9));
    }
    row->SetName(query->GetText(10));
    row->SetIsOpenBorders(query->GetBool(11));
    row->SetIsRemovesWarState(query->GetBool(12));
    row->SetIsShareVis(query->GetBool(13));
    if (query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTargetRequirementSet(nullptr);
    } else {
        row->SetTargetRequirementSet(query->GetText(14));
    }
    row->SetTrigger(query->GetText(15));
    row->SetIsWarOnTarget(query->GetBool(16));
    return row;
}

// Linux XP2 RVA 0x21f6230
void ResolveReferences_EmergencyAllianceEffects(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & rows, const GameCore::Definition::EmergencyBuffCollection & targets) {
    EmergencyAllianceEffectsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f6240
void ResolveReferences_EmergencyAllianceEmergencyTextBlock(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & rows, const GameCore::Definition::EmergencyTextCollection & targets) {
    EmergencyAllianceEmergencyTextBlockPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f6250
void ResolveReferences_EmergencyAllianceGoalTextBlock(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & rows, const GameCore::Definition::EmergencyGoalTextCollection & targets) {
    EmergencyAllianceGoalTextBlockPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f6260
void ResolveReferences_EmergencyAllianceRewards(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & rows, const GameCore::Definition::EmergencyRewardCollection & targets) {
    EmergencyAllianceRewardsPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5d50
void EmergencyAlliance::SetEmergencyText(const char * emergencyText) {
    if (emergencyText) {
        m_EmergencyText = emergencyText;
        m_EmergencyTextHash = GameCore::Utilities::MakeHash(emergencyText);
    } else {
        m_EmergencyText.Empty();
        m_EmergencyTextHash = 0;
    }
}

// Linux XP2 RVA 0x21f5d90
void EmergencyAlliance::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Empty();
        m_EmergencyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f5dd0
void EmergencyAlliance::SetGoalText(const char * goalText) {
    if (goalText) {
        m_GoalText = goalText;
        m_GoalTextHash = GameCore::Utilities::MakeHash(goalText);
    } else {
        m_GoalText.Empty();
        m_GoalTextHash = 0;
    }
}

// Linux XP2 RVA 0x21f5e10
void EmergencyAlliance::SetGoalTrigger(const char * goalTrigger) {
    if (goalTrigger) {
        m_GoalTrigger = goalTrigger;
        m_GoalTriggerHash = GameCore::Utilities::MakeHash(goalTrigger);
    } else {
        m_GoalTrigger.Empty();
        m_GoalTriggerHash = 0;
    }
}

// Linux XP2 RVA 0x21f5eb0
void EmergencyAlliance::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21f5f30
void EmergencyAlliance::SetTrigger(const char * trigger) {
    if (trigger) {
        m_Trigger = trigger;
        m_TriggerHash = GameCore::Utilities::MakeHash(trigger);
    } else {
        m_Trigger.Empty();
        m_TriggerHash = 0;
    }
}

// Linux XP2 RVA 0x21f6210
const char * EmergencyAllianceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyAlliances";
}

// Linux XP2 RVA 0x21f6220
const char * EmergencyAllianceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duration, EmergencyText, EmergencyType, GoalText, GoalTrigger, InformTarget, "
           "KillFriendship, LockoutTime, MemberRequirementSet, Name, OpenBorders, RemovesWarState, ShareVis, "
           "TargetRequirementSet, Trigger, WarOnTarget FROM EmergencyAlliances ORDER BY rowid";
}

} // namespace GameCore::Definition
