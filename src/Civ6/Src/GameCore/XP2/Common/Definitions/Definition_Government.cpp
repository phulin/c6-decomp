#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GovernmentGovernmentSlotsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentGovernmentSlotsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount> > {
public:
    // XP2 declaration 0x22949a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294a50
    static void AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference);
};

inline const char * GovernmentGovernmentSlotsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Government_SlotCounts as T1 "
           "inner join Governments as T2 on T2.GovernmentType = T1.GovernmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GovernmentGovernmentSlotsReferencePropertyBuilder::AssignProperty(Government * government, Government_SlotCountReferenceCollection && governmentSlotsReference) {
    government->SetGovernmentSlotsReference(std::move(governmentSlotsReference));
}

class GovernmentPolicyToUnlockReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294d40
    static const char * GetPropertySql();
    // XP2 declaration 0x2294d50
    static void AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Policy * policyToUnlockReference);
};

inline const char * GovernmentPolicyToUnlockReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Policies as T1 "
           "inner join Governments as T2 on T2.PolicyToUnlock = T1.PolicyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GovernmentPolicyToUnlockReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government * row, const GameCore::Definition::Policy * value) {
    row->SetPolicyToUnlockReference(value);
}

class GovernmentPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernmentPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294d70
    static const char * GetPropertySql();
    // XP2 declaration 0x2294d80
    static void AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * GovernmentPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Governments as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GovernmentPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class GovernmentStartingGovernmentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> > {
public:
    // XP2 declaration 0x2294da0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294db0
    static void AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
};

inline const char * GovernmentStartingGovernmentCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingGovernments as T1 "
           "inner join Governments as T2 on T2.GovernmentType = T1.Government "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GovernmentStartingGovernmentCollectionPropertyBuilder::AssignProperty(Government * government, StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    government->SetStartingGovernmentCollection(std::move(startingGovernmentCollection));
}

// Linux XP2 RVA 0x21faa60
void Government::SetPolicyToUnlock(const char * policyToUnlock) {
    if (policyToUnlock) m_PolicyToUnlock = ::String::Basic(policyToUnlock);
    else m_PolicyToUnlock.Clear();
}

// Linux XP2 RVA 0x21faac0
void Government::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = ::String::Basic(prereqCivic);
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21fab20
void Government::SetTier(const char * tier) {
    if (tier) m_Tier = ::String::Basic(tier);
    else m_Tier.Clear();
}

// Linux XP2 RVA 0x21fab80
GameCore::Definition::Government * GovernmentCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235cf0
    auto* row = new Government();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAccumulatedBonusDesc(query->GetText(1));
    row->SetAccumulatedBonusShortDesc(query->GetText(2));
    row->SetBonusType(query->GetText(3));
    row->SetGovernmentType(query->GetText(4));
    row->SetInfluencePointsPerTurn(query->GetInt(5));
    row->SetInfluencePointsThreshold(query->GetInt(6));
    row->SetInfluenceTokensPerThreshold(query->GetInt(7));
    row->SetInherentBonusDesc(query->GetText(8));
    row->SetName(query->GetText(9));
    row->SetOtherGovernmentIntolerance(query->GetInt(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPolicyToUnlock(nullptr);
    } else {
        row->SetPolicyToUnlock(query->GetText(11));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(12));
    }
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTier(nullptr);
    } else {
        row->SetTier(query->GetText(13));
    }
    return row;
}

// Linux XP2 RVA 0x21fae10
void ResolveReferences_GovernmentGovernmentSlotsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & rows, const GameCore::Definition::Government_SlotCountCollection & targets) {
    GovernmentGovernmentSlotsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fae20
void ResolveReferences_GovernmentPolicyToUnlockReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    GovernmentPolicyToUnlockReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fae30
void ResolveReferences_GovernmentPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    GovernmentPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fae40
void ResolveReferences_GovernmentStartingGovernmentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & rows, const GameCore::Definition::StartingGovernmentCollection & targets) {
    GovernmentStartingGovernmentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa980
void Government::SetAccumulatedBonusDesc(const char * accumulatedBonusDesc) {
    if (accumulatedBonusDesc) m_AccumulatedBonusDesc = accumulatedBonusDesc;
    else m_AccumulatedBonusDesc.Empty();
}

// Linux XP2 RVA 0x21fa9a0
void Government::SetAccumulatedBonusShortDesc(const char * accumulatedBonusShortDesc) {
    if (accumulatedBonusShortDesc) m_AccumulatedBonusShortDesc = accumulatedBonusShortDesc;
    else m_AccumulatedBonusShortDesc.Empty();
}

// Linux XP2 RVA 0x21fa9c0
void Government::SetBonusType(const char * bonusType) {
    if (bonusType) m_BonusType = bonusType;
    else m_BonusType.Empty();
}

// Linux XP2 RVA 0x21fa9e0
void Government::SetGovernmentType(const char * governmentType) {
    if (governmentType) {
        m_GovernmentType = governmentType;
        m_GovernmentTypeHash = GameCore::Utilities::MakeHash(governmentType);
    } else {
        m_GovernmentType.Empty();
        m_GovernmentTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21faa20
void Government::SetInherentBonusDesc(const char * inherentBonusDesc) {
    if (inherentBonusDesc) m_InherentBonusDesc = inherentBonusDesc;
    else m_InherentBonusDesc.Empty();
}

// Linux XP2 RVA 0x21faa40
void Government::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21fadf0
const char * GovernmentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Governments";
}

// Linux XP2 RVA 0x21fae00
const char * GovernmentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AccumulatedBonusDesc, AccumulatedBonusShortDesc, BonusType, GovernmentType, "
           "InfluencePointsPerTurn, InfluencePointsThreshold, InfluenceTokensPerThreshold, InherentBonusDesc, "
           "Name, OtherGovernmentIntolerance, PolicyToUnlock, PrereqCivic, Tier FROM Governments ORDER BY rowid";
}

} // namespace GameCore::Definition
