#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PolicyModifier.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class PolicyPolicyModifiersPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::PolicyPolicyModifiersPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier> > {
public:
    // XP2 declaration 0x229a720
    static const char * GetPropertySql();
    // XP2 declaration 0x229a7d0
    static void AssignProperty(GameCore::Definition::Policy * policy, GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers);
};

inline const char * PolicyPolicyModifiersPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PolicyModifiers as T1 "
           "inner join Policies as T2 on T2.PolicyType = T1.PolicyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void PolicyPolicyModifiersPropertyBuilder::AssignProperty(Policy * policy, PolicyModifierReferenceCollection && policyModifiers) {
    policy->SetPolicyModifiers(std::move(policyModifiers));
}

class PolicyPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229aac0
    static const char * GetPropertySql();
    // XP2 declaration 0x229aad0
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * PolicyPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Policies as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void PolicyPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class PolicyPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229aaf0
    static const char * GetPropertySql();
    // XP2 declaration 0x229ab00
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * PolicyPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Policies as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void PolicyPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class PolicySlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicySlotReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229ab20
    static const char * GetPropertySql();
    // XP2 declaration 0x229ab30
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::GovernmentSlot * slotReference);
};

inline const char * PolicySlotReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernmentSlots as T1 "
           "inner join Policies as T2 on T2.GovernmentSlotType = T1.GovernmentSlotType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void PolicySlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * row, const GameCore::Definition::GovernmentSlot * value) {
    row->SetSlotReference(value);
}

// Linux XP2 RVA 0x2205320
void Policy::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x2205400
void Policy::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2205460
void Policy::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x22054c0
Policy * PolicyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241660
    auto* row = new Policy();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    row->SetIsExplicitUnlock(query->GetBool(2));
    row->SetGovernmentSlotType(query->GetText(3));
    row->SetName(query->GetText(4));
    row->SetPolicyType(query->GetText(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(7));
    }
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsRequiresGovernmentUnlock(Optional<bool>(nullptr));
    } else {
        row->SetIsRequiresGovernmentUnlock(Optional<bool>(query->GetBool(8)));
    }
    return row;
}

// Linux XP2 RVA 0x22056f0
void ResolveReferences_PolicyPolicyModifiers(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::PolicyModifierCollection & targets) {
    PolicyPolicyModifiersPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205700
void ResolveReferences_PolicyPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    PolicyPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205710
void ResolveReferences_PolicyPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    PolicyPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205720
void ResolveReferences_PolicySlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::GovernmentSlotCollection & targets) {
    PolicySlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205380
void Policy::SetGovernmentSlotType(const char * governmentSlotType) {
    if (governmentSlotType) m_GovernmentSlotType = governmentSlotType;
    else m_GovernmentSlotType.Empty();
}

// Linux XP2 RVA 0x22053a0
void Policy::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x22053c0
void Policy::SetPolicyType(const char * policyType) {
    if (policyType) {
        m_PolicyType = policyType;
        m_PolicyTypeHash = GameCore::Utilities::MakeHash(policyType);
    } else {
        m_PolicyType.Empty();
        m_PolicyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22056d0
const char * PolicyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Policies";
}

// Linux XP2 RVA 0x22056e0
const char * PolicyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, ExplicitUnlock, GovernmentSlotType, Name, PolicyType, PrereqCivic, "
           "PrereqTech, RequiresGovernmentUnlock FROM Policies ORDER BY rowid";
}

} // namespace GameCore::Definition
