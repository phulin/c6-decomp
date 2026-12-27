#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Gossip.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Gossip.cpp.h"

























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











} // namespace GameCore::Definition
