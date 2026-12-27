#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Victory.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Victory.cpp.h"



















namespace GameCore::Definition {



// Linux XP2 RVA 0x221ec30
void Victory::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221ec90
void Victory::SetIcon(const char * icon) {
    if (icon) m_Icon = icon;
    else m_Icon.Clear();
}





















} // namespace GameCore::Definition
