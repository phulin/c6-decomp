#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Project_XP1.cpp.h"
#include "au/GameCore/Definition/Project_XP1CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d670
const char * Project_XP1::GetTypeName() const {
    return m_ProjectType.c_str();
}

// Linux XP2 RVA 0x2206f40
GameCore::Definition::Project_XP1 * Project_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243810
    auto* row = new Project_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIdentityPerCitizenChange(query->GetFloat(1));
    row->SetProjectType(query->GetText(2));
    row->SetIsUnlocksFromEffect(query->GetBool(3));
    return row;
}

} // namespace GameCore::Definition
