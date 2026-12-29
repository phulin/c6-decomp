#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/SecretSociety.cpp.h"

namespace GameCore::Definition {

void SecretSociety::SetGovernorType(const char * governorType) {
    if (governorType) m_GovernorType = governorType;
    else m_GovernorType.Clear();
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

void SecretSociety::SetSecretSocietyType(const char * secretSocietyType) {
    if (secretSocietyType) {
        m_SecretSocietyType = secretSocietyType;
        m_SecretSocietyTypeHash = GameCore::Utilities::MakeHash(secretSocietyType);
    } else {
        m_SecretSocietyType.Empty();
        m_SecretSocietyTypeHash = 0;
    }
}

} // namespace GameCore::Definition
