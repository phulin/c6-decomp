#include "String/BasicT.inl"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/StartBiasFeature.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x2217c00
void StartBiasFeature::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}











} // namespace GameCore::Definition
