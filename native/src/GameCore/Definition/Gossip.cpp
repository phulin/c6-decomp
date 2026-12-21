#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Gossip.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2235ca0
void GameCore::Definition::Gossip::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2235cb0
void GameCore::Definition::Gossip::SetErasUntilObsolete(int32 erasUntilObsolete) {
    this->m_ErasUntilObsolete = erasUntilObsolete;
}

// Linux XP2 RVA 0x2235cc0
void GameCore::Definition::Gossip::SetIsFilter(bool filter) {
    this->m_Filter = filter;
}

// Linux XP2 RVA 0x2235cd0
void GameCore::Definition::Gossip::SetLevelRequired(int32 levelRequired) {
    this->m_LevelRequired = levelRequired;
}

// Linux XP2 RVA 0x2235ce0
void GameCore::Definition::Gossip::SetVisibilityLevel(int32 visibilityLevel) {
    this->m_VisibilityLevel = visibilityLevel;
}

// Linux XP2 RVA 0x22d0ca0
void GameCore::Definition::Gossip::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22d11d0
uint32 GameCore::Definition::Gossip::GetTypeHash() const {
    return m_GossipTypeHash;
}

// Linux XP2 RVA 0x2756e30
int32 GameCore::Definition::Gossip::GetVisibilityLevel() const {
    return m_VisibilityLevel;
}

// Linux XP2 RVA 0x295be20
uint32 GameCore::Definition::Gossip::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x29b3620
bool GameCore::Definition::Gossip::IsFilter() const {
    return m_Filter;
}

// Linux XP2 RVA 0x29b3630
uint32 GameCore::Definition::Gossip::GetGossipTypeHash() const {
    return m_GossipTypeHash;
}

// Linux XP2 RVA 0x29c43c0
int32 GameCore::Definition::Gossip::GetErasUntilObsolete() const {
    return m_ErasUntilObsolete;
}

// Linux XP2 RVA 0x29c5610
int32 GameCore::Definition::Gossip::GetLevelRequired() const {
    return m_LevelRequired;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa680
void Gossip::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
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

// Linux XP2 RVA 0x21fa720
void Gossip::SetGroupType(const char * groupType) {
    if (groupType) m_GroupType = groupType;
    else m_GroupType.Clear();
    m_GroupTypeHash = groupType ? GameCore::Utilities::MakeHash(groupType) : 0;
}

// Linux XP2 RVA 0x21fa7a0
void Gossip::SetMessage(const char * message) {
    if (message) {
        m_Message = message;
    } else {
        m_Message.Empty();
    }
}

// Linux XP2 RVA 0x231c2c0
void Gossip::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c2f0
const char * Gossip::GetTypeName() const {
    return m_GossipType.c_str();
}

// Linux XP2 RVA 0x295be30
const char * Gossip::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2235c10
Gossip::Gossip() = default;

// Linux XP2 RVA 0x227c460
// Linux XP2 RVA 0x227c4a0
Gossip::~Gossip() = default;

} // namespace GameCore::Definition
