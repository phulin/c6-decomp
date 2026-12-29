#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Policy_XP1MaximumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Policy_XP1MaximumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229ab50
    static const char * GetPropertySql();
    // XP2 declaration 0x229ab90
    static void AssignProperty(GameCore::Definition::Policy_XP1 * policy_XP1, const GameCore::Definition::Era * maximumGameEraReference);
};

inline const char * Policy_XP1MaximumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Policies_XP1 as T2 on T2.MaximumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Policy_XP1MaximumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy_XP1 * row, const GameCore::Definition::Era * value) {
    row->SetMaximumGameEraReference(value);
}

class Policy_XP1MinimumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Policy_XP1MinimumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229abb0
    static const char * GetPropertySql();
    // XP2 declaration 0x229abc0
    static void AssignProperty(GameCore::Definition::Policy_XP1 * policy_XP1, const GameCore::Definition::Era * minimumGameEraReference);
};

inline const char * Policy_XP1MinimumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Policies_XP1 as T2 on T2.MinimumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Policy_XP1MinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy_XP1 * row, const GameCore::Definition::Era * value) {
    row->SetMinimumGameEraReference(value);
}

// Linux XP2 RVA 0x22059f0
void Policy_XP1::SetMaximumGameEra(const char * maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.Clear();
}

// Linux XP2 RVA 0x2205a50
void Policy_XP1::SetMinimumGameEra(const char * minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.Clear();
}

// Linux XP2 RVA 0x231d4f0
const char * Policy_XP1::GetTypeName() const {
    return m_PolicyType.c_str();
}

// Linux XP2 RVA 0x2205af0
GameCore::Definition::Policy_XP1 * Policy_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241c90
    auto* row = new Policy_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaximumGameEra(nullptr);
    } else {
        row->SetMaximumGameEra(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinimumGameEra(nullptr);
    } else {
        row->SetMinimumGameEra(query->GetText(2));
    }
    row->SetPolicyType(query->GetText(3));
    row->SetIsRequiresDarkAge(query->GetBool(4));
    row->SetIsRequiresGoldenAge(query->GetBool(5));
    return row;
}

// Linux XP2 RVA 0x2205c50
void ResolveReferences_Policy_XP1MaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Policy_XP1Collection & rows, const GameCore::Definition::EraCollection & targets) {
    Policy_XP1MaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205c60
void ResolveReferences_Policy_XP1MinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Policy_XP1Collection & rows, const GameCore::Definition::EraCollection & targets) {
    Policy_XP1MinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205ab0
void Policy_XP1::SetPolicyType(const char * policyType) {
    if (policyType) {
        m_PolicyType = policyType;
        m_PolicyTypeHash = GameCore::Utilities::MakeHash(policyType);
    } else {
        m_PolicyType.Empty();
        m_PolicyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2205c30
const char * Policy_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Policies_XP1";
}

// Linux XP2 RVA 0x2205c40
const char * Policy_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MaximumGameEra, MinimumGameEra, PolicyType, RequiresDarkAge, RequiresGoldenAge FROM "
           "Policies_XP1 ORDER BY rowid";
}

} // namespace GameCore::Definition
