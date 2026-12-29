#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "au/GameCore/Definition/CongressAiChange.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0b90
void CongressAiChange::SetDiscussionType(const char * discussionType) {
    if (discussionType) m_DiscussionType = discussionType;
    else m_DiscussionType.Clear();
}

// Linux XP2 RVA 0x21f0bf0
void CongressAiChange::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x21f0c50
void CongressAiChange::SetResolutionType(const char * resolutionType) {
    if (resolutionType) m_ResolutionType = resolutionType;
    else m_ResolutionType.Clear();
}

// Linux XP2 RVA 0x21f0cb0
void CongressAiChange::SetYieldType(const char * yieldType) {
    if (yieldType) m_YieldType = yieldType;
    else m_YieldType.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/CongressAiChangeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0d10
GameCore::Definition::CongressAiChange * CongressAiChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222af80
    auto* row = new CongressAiChange();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDiscussionType(nullptr);
    } else {
        row->SetDiscussionType(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPseudoYieldType(nullptr);
    } else {
        row->SetPseudoYieldType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResolutionType(nullptr);
    } else {
        row->SetResolutionType(query->GetText(3));
    }
    row->SetValue(query->GetInt(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetYieldType(nullptr);
    } else {
        row->SetYieldType(query->GetText(5));
    }
    return row;
}

} // namespace GameCore::Definition
