#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Happiness.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Happiness.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe3b0
void Happiness::SetHappinessType(const char * happinessType) {
    if (happinessType) {
        m_HappinessType = happinessType;
        m_HappinessTypeHash = GameCore::Utilities::MakeHash(happinessType);
    } else {
        m_HappinessType.Empty();
        m_HappinessTypeHash = 0;
    }
}





























} // namespace GameCore::Definition
