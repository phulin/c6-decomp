#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "au/GameCore/Definition/ObsoletePolicy.cpp.h"

namespace GameCore::Definition {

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

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/ObsoletePolicyCollectionBuilder.cpp.h"

namespace GameCore::Definition {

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

} // namespace GameCore::Definition
