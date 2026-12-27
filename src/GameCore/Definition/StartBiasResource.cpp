#include "String/BasicT.inl"
#include "GameCore/Definition/StartBiasResource.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/StartBiasResource.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x2217d40
void StartBiasResource::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}











} // namespace GameCore::Definition
