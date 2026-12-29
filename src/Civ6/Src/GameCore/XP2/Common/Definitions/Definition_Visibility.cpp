#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Visibility.cpp.h"
#include "au/GameCore/Definition/VisibilityCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f2f0
const char * Visibility::GetTypeName() const {
    return m_VisibilityType.c_str();
}

// Linux XP2 RVA 0x221f010
GameCore::Definition::Visibility * VisibilityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277750
    auto* row = new Visibility();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetIsRevealAgendas(query->GetBool(2));
    row->SetVisibilityType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
