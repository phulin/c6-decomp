#include "GameCore/Definition/Era.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e3c50
const char* Era::GetEraType() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x21f7a10
void Era::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f7a70
void Era::SetEraCivicBackgroundTexture(const char* eraCivicBackgroundTexture) {
    if (eraCivicBackgroundTexture) m_EraCivicBackgroundTexture = eraCivicBackgroundTexture;
    else m_EraCivicBackgroundTexture.reset();
}

// Linux XP2 RVA 0x21f7ad0
void Era::SetEraTechBackgroundTexture(const char* eraTechBackgroundTexture) {
    if (eraTechBackgroundTexture) m_EraTechBackgroundTexture = eraTechBackgroundTexture;
    else m_EraTechBackgroundTexture.reset();
}

// Linux XP2 RVA 0x21f7b30
void Era::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x21f7b70
void Era::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f7b90
void Era::SetWarmongerLevelDescription(const char* warmongerLevelDescription) {
    if (warmongerLevelDescription) m_WarmongerLevelDescription = warmongerLevelDescription;
    else m_WarmongerLevelDescription.reset();
}

// Linux XP2 RVA 0x22320c0
Era::Era() = default;

// Linux XP2 RVA 0x227b7f0
// Linux XP2 RVA 0x227b8c0
Era::~Era() = default;

// Linux XP2 RVA 0x231bda0
void Era::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2bf1ea0
const char* Era::GetWarmongerLevelDescription() const {
    return m_WarmongerLevelDescription ? m_WarmongerLevelDescription->c_str() : nullptr;
}

} // namespace GameCore::Definition
