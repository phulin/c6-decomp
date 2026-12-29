#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.parts/ObsoletePolicy.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class ObsoletePolicyObsoletePolicyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyObsoletePolicyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a660
    static const char * GetPropertySql();
    // XP2 declaration 0x229a6a0
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * obsoletePolicyReference);
};

inline const char * ObsoletePolicyObsoletePolicyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Policies as T1 "
           "inner join ObsoletePolicies as T2 on T2.ObsoletePolicy = T1.PolicyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ObsoletePolicyObsoletePolicyReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy * row, const GameCore::Definition::Policy * value) {
    row->SetObsoletePolicyReference(value);
}

class ObsoletePolicyPolicyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyPolicyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a6c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a6d0
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * policyReference);
};

inline const char * ObsoletePolicyPolicyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Policies as T1 "
           "inner join ObsoletePolicies as T2 on T2.PolicyType = T1.PolicyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ObsoletePolicyPolicyReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy * row, const GameCore::Definition::Policy * value) {
    row->SetPolicyReference(value);
}

class ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a6f0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a700
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference);
};

inline const char * ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join ObsoletePolicies as T2 on T2.RequiresAvailableGreatPersonClass = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy * row, const GameCore::Definition::GreatPersonClass * value) {
    row->SetRequiresAvailableGreatPersonClassReference(value);
}

// Linux XP2 RVA 0x2204e80
void ObsoletePolicy::SetObsoletePolicy(const char * obsoletePolicy) {
    if (obsoletePolicy) m_ObsoletePolicy = obsoletePolicy;
    else m_ObsoletePolicy.Clear();
}

// Linux XP2 RVA 0x2204f00
void ObsoletePolicy::SetRequiresAvailableGreatPersonClass(const char * requiresAvailableGreatPersonClass) {
    if (requiresAvailableGreatPersonClass) m_RequiresAvailableGreatPersonClass = requiresAvailableGreatPersonClass;
    else m_RequiresAvailableGreatPersonClass.Clear();
}

// Linux XP2 RVA 0x2204f60
GameCore::Definition::ObsoletePolicy * ObsoletePolicyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241210
    auto* row = new ObsoletePolicy();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoletePolicy(nullptr);
    } else {
        row->SetObsoletePolicy(query->GetText(1));
    }
    row->SetPolicyType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiresAvailableGreatPersonClass(nullptr);
    } else {
        row->SetRequiresAvailableGreatPersonClass(query->GetText(3));
    }
    return row;
}

// Linux XP2 RVA 0x2205080
void ResolveReferences_ObsoletePolicyObsoletePolicyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    ObsoletePolicyObsoletePolicyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205090
void ResolveReferences_ObsoletePolicyPolicyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    ObsoletePolicyPolicyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22050a0
void ResolveReferences_ObsoletePolicyRequiresAvailableGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204ee0
void ObsoletePolicy::SetPolicyType(const char * policyType) {
    if (policyType) {
        m_PolicyType = policyType;
    } else {
        m_PolicyType.Empty();
    }
}

// Linux XP2 RVA 0x2205060
const char * ObsoletePolicyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ObsoletePolicies";
}

// Linux XP2 RVA 0x2205070
const char * ObsoletePolicyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ObsoletePolicy, PolicyType, RequiresAvailableGreatPersonClass FROM ObsoletePolicies "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
