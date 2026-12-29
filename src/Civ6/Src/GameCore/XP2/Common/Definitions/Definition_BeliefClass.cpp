#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231af00
const char * BeliefClass::GetTypeName() const {
    return m_BeliefClassType.c_str();
}

// Linux XP2 RVA 0x21eb210
GameCore::Definition::BeliefClass * BeliefClassCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22230c0
    auto* row = new BeliefClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAdoptionOrder(query->GetInt(1));
    row->SetBeliefClassType(query->GetText(2));
    row->SetMaxInReligion(query->GetInt(3));
    row->SetName(query->GetText(4));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.parts/BeliefClass.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb1b0
void BeliefClass::SetBeliefClassType(const char * beliefClassType) {
    if (beliefClassType) {
        m_BeliefClassType = beliefClassType;
        m_BeliefClassTypeHash = GameCore::Utilities::MakeHash(beliefClassType);
    } else {
        m_BeliefClassType.Empty();
        m_BeliefClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eb1f0
void BeliefClass::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21eb2f0
const char * BeliefClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BeliefClasses";
}

// Linux XP2 RVA 0x21eb300
const char * BeliefClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdoptionOrder, BeliefClassType, MaxInReligion, Name FROM BeliefClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
