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
