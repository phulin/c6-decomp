#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Continent.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Continent.cpp.h"







namespace GameCore::Definition {



// Linux XP2 RVA 0x21f0f30
void Continent::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}











} // namespace GameCore::Definition
