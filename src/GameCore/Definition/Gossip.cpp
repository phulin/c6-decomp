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











} // namespace GameCore::Definition
