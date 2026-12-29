#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.parts/Gossip.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa680
void Gossip::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21fa720
void Gossip::SetGroupType(const char * groupType) {
    if (groupType) {
        m_GroupType = groupType;
        m_GroupTypeHash = GameCore::Utilities::MakeHash(groupType);
    } else {
        m_GroupType.Clear();
        m_GroupTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fa7c0
GameCore::Definition::Gossip * GossipCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235c10
    auto* row = new Gossip();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    row->SetErasUntilObsolete(query->GetInt(2));
    row->SetIsFilter(query->GetBool(3));
    row->SetGossipType(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGroupType(nullptr);
    } else {
        row->SetGroupType(query->GetText(5));
    }
    row->SetLevelRequired(query->GetInt(6));
    row->SetMessage(query->GetText(7));
    row->SetVisibilityLevel(query->GetInt(8));
    return row;
}

// Linux XP2 RVA 0x21fa6e0
void Gossip::SetGossipType(const char * gossipType) {
    if (gossipType) {
        m_GossipType = gossipType;
        m_GossipTypeHash = GameCore::Utilities::MakeHash(gossipType);
    } else {
        m_GossipType.Empty();
        m_GossipTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fa7a0
void Gossip::SetMessage(const char * message) {
    if (message) {
        m_Message = message;
    } else {
        m_Message.Empty();
    }
}

// Linux XP2 RVA 0x21fa960
const char * GossipCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Gossips";
}

// Linux XP2 RVA 0x21fa970
const char * GossipCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, ErasUntilObsolete, Filter, GossipType, GroupType, LevelRequired, Message,"
           " VisibilityLevel FROM Gossips ORDER BY rowid";
}

} // namespace GameCore::Definition
