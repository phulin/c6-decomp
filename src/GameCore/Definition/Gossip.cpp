#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa680
void Gossip::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21fa6e0
void Gossip::SetGossipType(const char* gossipType) {
    m_GossipType = gossipType ? gossipType : "";
    m_GossipTypeHash = gossipType ? GameCore::Utilities::MakeHash(gossipType) : 0;
}

// Linux XP2 RVA 0x21fa720
void Gossip::SetGroupType(const char* groupType) {
    if (groupType) m_GroupType = groupType;
    else m_GroupType.reset();
    m_GroupTypeHash = groupType ? GameCore::Utilities::MakeHash(groupType) : 0;
}

// Linux XP2 RVA 0x21fa7a0
void Gossip::SetMessage(const char* message) {
    m_Message = message ? message : "";
}

// Linux XP2 RVA 0x2235c10
Gossip::Gossip() = default;

// Linux XP2 RVA 0x227c460
// Linux XP2 RVA 0x227c4a0
Gossip::~Gossip() = default;

// Linux XP2 RVA 0x231c2c0
void Gossip::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c2f0
const char* Gossip::GetTypeName() const {
    return m_GossipType.c_str();
}

// Linux XP2 RVA 0x295be30
const char* Gossip::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2235ca0
    void Gossip::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x295be20
    [[nodiscard]] std::uint32_t Gossip::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22d0ca0
    void Gossip::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22d11d0
    [[nodiscard]] std::uint32_t Gossip::GetTypeHash() const { return m_GossipTypeHash; }

    // Linux XP2 RVA 0x29c43c0
    [[nodiscard]] std::int32_t Gossip::GetErasUntilObsolete() const { return m_ErasUntilObsolete; }

    // Linux XP2 RVA 0x2235cb0
    void Gossip::SetErasUntilObsolete(std::int32_t erasUntilObsolete) { m_ErasUntilObsolete = erasUntilObsolete; }

    // Linux XP2 RVA 0x29b3620
    [[nodiscard]] bool Gossip::IsFilter() const { return m_Filter; }

    // Linux XP2 RVA 0x2235cc0
    void Gossip::SetIsFilter(bool filter) { m_Filter = filter; }

    // Linux XP2 RVA 0x29b3630
    [[nodiscard]] std::uint32_t Gossip::GetGossipTypeHash() const { return m_GossipTypeHash; }

    // Linux XP2 RVA 0x29c5610
    [[nodiscard]] std::int32_t Gossip::GetLevelRequired() const { return m_LevelRequired; }

    // Linux XP2 RVA 0x2235cd0
    void Gossip::SetLevelRequired(std::int32_t levelRequired) { m_LevelRequired = levelRequired; }

    // Linux XP2 RVA 0x2756e30
    [[nodiscard]] std::int32_t Gossip::GetVisibilityLevel() const { return m_VisibilityLevel; }

    // Linux XP2 RVA 0x2235ce0
    void Gossip::SetVisibilityLevel(std::int32_t visibilityLevel) { m_VisibilityLevel = visibilityLevel; }

}
