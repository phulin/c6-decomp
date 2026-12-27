#include "String/BasicT.inl"
#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/StartBiasTerrain.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x2217f80
void StartBiasTerrain::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}











} // namespace GameCore::Definition
