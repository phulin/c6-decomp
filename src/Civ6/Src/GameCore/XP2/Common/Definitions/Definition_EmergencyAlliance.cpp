#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/EmergencyAlliance.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5e50
void EmergencyAlliance::SetMemberRequirementSet(const char * memberRequirementSet) {
    if (memberRequirementSet) m_MemberRequirementSet = memberRequirementSet;
    else m_MemberRequirementSet.Clear();
}

// Linux XP2 RVA 0x21f5ed0
void EmergencyAlliance::SetTargetRequirementSet(const char * targetRequirementSet) {
    if (targetRequirementSet) m_TargetRequirementSet = targetRequirementSet;
    else m_TargetRequirementSet.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/EmergencyAllianceCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5f70
GameCore::Definition::EmergencyAlliance * EmergencyAllianceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230ed0
    auto* row = new EmergencyAlliance();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDuration(query->GetInt(1));
    row->SetEmergencyText(query->GetText(2));
    row->SetEmergencyType(query->GetText(3));
    row->SetGoalText(query->GetText(4));
    row->SetGoalTrigger(query->GetText(5));
    row->SetIsInformTarget(query->GetBool(6));
    row->SetIsKillFriendship(query->GetBool(7));
    row->SetLockoutTime(query->GetInt(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMemberRequirementSet(nullptr);
    } else {
        row->SetMemberRequirementSet(query->GetText(9));
    }
    row->SetName(query->GetText(10));
    row->SetIsOpenBorders(query->GetBool(11));
    row->SetIsRemovesWarState(query->GetBool(12));
    row->SetIsShareVis(query->GetBool(13));
    if (query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTargetRequirementSet(nullptr);
    } else {
        row->SetTargetRequirementSet(query->GetText(14));
    }
    row->SetTrigger(query->GetText(15));
    row->SetIsWarOnTarget(query->GetBool(16));
    return row;
}

} // namespace GameCore::Definition
