#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class AiListMaxDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiListMaxDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282eb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282f40
    static void AssignProperty(GameCore::Definition::AiList * aiList, const GameCore::Definition::Difficulty * maxDifficultyReference);
};

inline const char * AiListMaxDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join AiLists as T2 on T2.MaxDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void AiListMaxDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiList * row, const GameCore::Definition::Difficulty * value) {
    row->SetMaxDifficultyReference(value);
}

class AiListMinDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiListMinDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2282f80
    static void AssignProperty(GameCore::Definition::AiList * aiList, const GameCore::Definition::Difficulty * minDifficultyReference);
};

inline const char * AiListMinDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join AiLists as T2 on T2.MinDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void AiListMinDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiList * row, const GameCore::Definition::Difficulty * value) {
    row->SetMinDifficultyReference(value);
}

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

// Linux XP2 RVA 0x21e8bd0
void ResolveReferences_AiListMaxDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiListCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    AiListMaxDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8be0
void ResolveReferences_AiListMinDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiListCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    AiListMinDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8910
void AiList::SetListType(const char * listType) {
    if (listType) {
        m_ListType = listType;
    } else {
        m_ListType.Empty();
    }
}

// Linux XP2 RVA 0x21e89f0
void AiList::SetSystem(const char * system) {
    if (system) {
        m_System = system;
    } else {
        m_System.Empty();
    }
}

// Linux XP2 RVA 0x21e8bb0
const char * AiListCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiLists";
}

// Linux XP2 RVA 0x21e8bc0
const char * AiListCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, LeaderType, ListType, MaxDifficulty, MinDifficulty, System FROM AiLists "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
