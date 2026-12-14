#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e32e0
const char* HeroClass::GetTypeName() const {
    return m_HeroClassType.c_str();
}

// Linux XP2 RVA 0x21fe780
void HeroClass::SetArtifactGreatWorkType(const char* artifactGreatWorkType) {
    if (artifactGreatWorkType) m_ArtifactGreatWorkType = artifactGreatWorkType;
    else m_ArtifactGreatWorkType.reset();
    m_ArtifactGreatWorkTypeHash = artifactGreatWorkType ? GameCore::Utilities::MakeHash(artifactGreatWorkType) : 0;
}

// Linux XP2 RVA 0x21fe800
void HeroClass::SetCreationProjectType(const char* creationProjectType) {
    m_CreationProjectType = creationProjectType ? creationProjectType : "";
    m_CreationProjectTypeHash = creationProjectType ? GameCore::Utilities::MakeHash(creationProjectType) : 0;
}

// Linux XP2 RVA 0x21fe840
void HeroClass::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21fe860
void HeroClass::SetDiscoveryMinEraType(const char* discoveryMinEraType) {
    if (discoveryMinEraType) m_DiscoveryMinEraType = discoveryMinEraType;
    else m_DiscoveryMinEraType.reset();
    m_DiscoveryMinEraTypeHash = discoveryMinEraType ? GameCore::Utilities::MakeHash(discoveryMinEraType) : 0;
}

// Linux XP2 RVA 0x21fe8e0
void HeroClass::SetEpicGreatWorkType(const char* epicGreatWorkType) {
    if (epicGreatWorkType) m_EpicGreatWorkType = epicGreatWorkType;
    else m_EpicGreatWorkType.reset();
    m_EpicGreatWorkTypeHash = epicGreatWorkType ? GameCore::Utilities::MakeHash(epicGreatWorkType) : 0;
}

// Linux XP2 RVA 0x21fe960
void HeroClass::SetHeroClassType(const char* heroClassType) {
    m_HeroClassType = heroClassType ? heroClassType : "";
    m_HeroClassTypeHash = heroClassType ? GameCore::Utilities::MakeHash(heroClassType) : 0;
}

// Linux XP2 RVA 0x21fe9a0
void HeroClass::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21fe9c0
void HeroClass::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? GameCore::Utilities::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2239920
HeroClass::HeroClass() = default;

// Linux XP2 RVA 0x227d1a0
// Linux XP2 RVA 0x227d210
HeroClass::~HeroClass() = default;

// Linux XP2 RVA 0x231c9e0
void HeroClass::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x265a750
const char* HeroClass::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x265b1e0
const char* HeroClass::GetEpicGreatWorkType() const {
    return m_EpicGreatWorkType ? m_EpicGreatWorkType->c_str() : nullptr;
}

// Linux XP2 RVA 0x265b290
const char* HeroClass::GetArtifactGreatWorkType() const {
    return m_ArtifactGreatWorkType ? m_ArtifactGreatWorkType->c_str() : nullptr;
}

} // namespace GameCore::Definition
