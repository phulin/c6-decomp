#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/CivilizationLevel.cpp.h"

















































namespace GameCore::Definition {

// Linux XP2 RVA 0x21eff10
void CivilizationLevel::SetCivilizationLevelType(const char * civilizationLevelType) {
    if (civilizationLevelType) {
        m_CivilizationLevelType = civilizationLevelType;
        m_CivilizationLevelTypeHash = GameCore::Utilities::MakeHash(civilizationLevelType);
    } else {
        m_CivilizationLevelType.Empty();
        m_CivilizationLevelTypeHash = 0;
    }
}















} // namespace GameCore::Definition
