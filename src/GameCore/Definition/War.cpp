#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/War.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/War.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x221f5b0
void War::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221f610
void War::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x221f670
void War::SetWarType(const char * warType) {
    if (warType) {
        m_WarType = warType;
        m_WarTypeHash = GameCore::Utilities::MakeHash(warType);
    } else {
        m_WarType.Empty();
        m_WarTypeHash = 0;
    }
}







} // namespace GameCore::Definition
