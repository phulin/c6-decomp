#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/Belief.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.parts/BeliefClass.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BeliefBeliefClassTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BeliefBeliefClassTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284050
    static const char * GetPropertySql();
    // XP2 declaration 0x22840e0
    static void AssignProperty(GameCore::Definition::Belief * belief, const GameCore::Definition::BeliefClass * beliefClassTypeReference);
};

inline const char * BeliefBeliefClassTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BeliefClasses as T1 "
           "inner join Beliefs as T2 on T2.BeliefClassType = T1.BeliefClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BeliefBeliefClassTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Belief * row, const GameCore::Definition::BeliefClass * value) {
    row->SetBeliefClassTypeReference(value);
}

// Linux XP2 RVA 0x21eb0a0
GameCore::Definition::Belief * BeliefCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222f20
    auto* row = new Belief();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBeliefClassType(query->GetText(1));
    row->SetBeliefType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    row->SetName(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x21eb1a0
void ResolveReferences_BeliefBeliefClassTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BeliefCollection & rows, const GameCore::Definition::BeliefClassCollection & targets) {
    BeliefBeliefClassTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eafe0
void Belief::SetBeliefClassType(const char * beliefClassType) {
    if (beliefClassType) {
        m_BeliefClassType = beliefClassType;
        m_BeliefClassTypeHash = GameCore::Utilities::MakeHash(beliefClassType);
    } else {
        m_BeliefClassType.Empty();
        m_BeliefClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eb020
void Belief::SetBeliefType(const char * beliefType) {
    if (beliefType) {
        m_BeliefType = beliefType;
        m_BeliefTypeHash = GameCore::Utilities::MakeHash(beliefType);
    } else {
        m_BeliefType.Empty();
        m_BeliefTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eb060
void Belief::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21eb080
void Belief::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21eb180
const char * BeliefCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Beliefs";
}

// Linux XP2 RVA 0x21eb190
const char * BeliefCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BeliefClassType, BeliefType, Description, Name FROM Beliefs ORDER BY rowid";
}

} // namespace GameCore::Definition
