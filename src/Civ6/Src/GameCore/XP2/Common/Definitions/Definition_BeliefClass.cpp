#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BeliefClass.cpp.h"
#include "au/GameCore/Definition/BeliefClassCollectionBuilder.cpp.h"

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
