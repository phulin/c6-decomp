#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/SecretSociety.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/SecretSociety.cpp.h"



























namespace GameCore::Definition {













// Linux XP2 RVA 0x2217850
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
