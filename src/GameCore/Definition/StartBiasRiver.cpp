#include "String/BasicT.inl"
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/StartBiasRiver.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x2217e80
void StartBiasRiver::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231e4e0
const char * StartBiasRiver::GetTypeName() const {
    return m_CivilizationType.c_str();
}





} // namespace GameCore::Definition
