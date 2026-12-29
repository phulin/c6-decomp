#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "au/GameCore/Definition/AiList.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8850
void AiList::SetAgendaType(const char * agendaType) {
    if (agendaType) m_AgendaType = agendaType;
    else m_AgendaType.Clear();
}

// Linux XP2 RVA 0x21e88b0
void AiList::SetLeaderType(const char * leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.Clear();
}

// Linux XP2 RVA 0x21e8930
void AiList::SetMaxDifficulty(const char * maxDifficulty) {
    if (maxDifficulty) m_MaxDifficulty = maxDifficulty;
    else m_MaxDifficulty.Clear();
}

// Linux XP2 RVA 0x21e8990
void AiList::SetMinDifficulty(const char * minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/AiListCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8a10
GameCore::Definition::AiList * AiListCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22214d0
    auto* row = new AiList();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAgendaType(nullptr);
    } else {
        row->SetAgendaType(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLeaderType(nullptr);
    } else {
        row->SetLeaderType(query->GetText(2));
    }
    row->SetListType(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxDifficulty(nullptr);
    } else {
        row->SetMaxDifficulty(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinDifficulty(nullptr);
    } else {
        row->SetMinDifficulty(query->GetText(5));
    }
    row->SetSystem(query->GetText(6));
    return row;
}

} // namespace GameCore::Definition
