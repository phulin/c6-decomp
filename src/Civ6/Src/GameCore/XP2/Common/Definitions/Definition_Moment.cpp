#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Moment.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202860
void Moment::SetBackgroundTexture(const char * backgroundTexture) {
    if (backgroundTexture) m_BackgroundTexture = backgroundTexture;
    else m_BackgroundTexture.Clear();
}

// Linux XP2 RVA 0x22028c0
void Moment::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) m_CommemorationType = commemorationType;
    else m_CommemorationType.Clear();
}

// Linux XP2 RVA 0x2202940
void Moment::SetIconTexture(const char * iconTexture) {
    if (iconTexture) m_IconTexture = iconTexture;
    else m_IconTexture.Clear();
}

// Linux XP2 RVA 0x22029a0
void Moment::SetInstanceDescription(const char * instanceDescription) {
    if (instanceDescription) m_InstanceDescription = instanceDescription;
    else m_InstanceDescription.Clear();
}

// Linux XP2 RVA 0x2202a10
void Moment::SetMaximumGameEra(const char * maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.Clear();
}

// Linux XP2 RVA 0x2202a70
void Moment::SetMinimumGameEra(const char * minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.Clear();
}

// Linux XP2 RVA 0x2202ad0
void Moment::SetMomentIllustrationType(const char * momentIllustrationType) {
    if (momentIllustrationType) m_MomentIllustrationType = momentIllustrationType;
    else m_MomentIllustrationType.Clear();
}

// Linux XP2 RVA 0x2202ba0
void Moment::SetObsoleteEra(const char * obsoleteEra) {
    if (obsoleteEra) m_ObsoleteEra = obsoleteEra;
    else m_ObsoleteEra.Clear();
}

// Linux XP2 RVA 0x2792530
const char * Moment::GetMomentType() const {
    return m_MomentType.c_str();
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/MomentCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202c10
Moment * MomentCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223ed30
    auto* row = new Moment();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBackgroundTexture(nullptr);
    } else {
        row->SetBackgroundTexture(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCommemorationType(nullptr);
    } else {
        row->SetCommemorationType(query->GetText(2));
    }
    row->SetDescription(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEraScore(Optional<int>(nullptr));
    } else {
        row->SetEraScore(Optional<int>(query->GetInt(4)));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIconTexture(nullptr);
    } else {
        row->SetIconTexture(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInstanceDescription(nullptr);
    } else {
        row->SetInstanceDescription(query->GetText(6));
    }
    row->SetInterestLevel(query->GetInt(7));
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaximumGameEra(nullptr);
    } else {
        row->SetMaximumGameEra(query->GetText(8));
    }
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinimumGameEra(nullptr);
    } else {
        row->SetMinimumGameEra(query->GetText(9));
    }
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMomentIllustrationType(nullptr);
    } else {
        row->SetMomentIllustrationType(query->GetText(10));
    }
    row->SetMomentType(query->GetText(11));
    row->SetName(query->GetText(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoleteEra(nullptr);
    } else {
        row->SetObsoleteEra(query->GetText(13));
    }
    if (query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRepeatTurnCooldown(Optional<int>(nullptr));
    } else {
        row->SetRepeatTurnCooldown(Optional<int>(query->GetInt(14)));
    }
    return row;
}

} // namespace GameCore::Definition
