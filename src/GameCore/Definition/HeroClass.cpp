#include "GameCore/Definition/HeroClass.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e32e0
const char* HeroClass::GetTypeName() const {
    return m_HeroClassType.c_str();
}

// Linux XP2 RVA 0x21fe780
void HeroClass::SetArtifactGreatWorkType(const char* artifactGreatWorkType) {
    if (artifactGreatWorkType) m_ArtifactGreatWorkType = artifactGreatWorkType;
    else m_ArtifactGreatWorkType.reset();
    m_ArtifactGreatWorkTypeHash = artifactGreatWorkType ? c6::initialization::MakeHash(artifactGreatWorkType) : 0;
}

// Linux XP2 RVA 0x21fe800
void HeroClass::SetCreationProjectType(const char* creationProjectType) {
    m_CreationProjectType = creationProjectType ? creationProjectType : "";
    m_CreationProjectTypeHash = creationProjectType ? c6::initialization::MakeHash(creationProjectType) : 0;
}

// Linux XP2 RVA 0x21fe840
void HeroClass::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21fe860
void HeroClass::SetDiscoveryMinEraType(const char* discoveryMinEraType) {
    if (discoveryMinEraType) m_DiscoveryMinEraType = discoveryMinEraType;
    else m_DiscoveryMinEraType.reset();
    m_DiscoveryMinEraTypeHash = discoveryMinEraType ? c6::initialization::MakeHash(discoveryMinEraType) : 0;
}

// Linux XP2 RVA 0x21fe8e0
void HeroClass::SetEpicGreatWorkType(const char* epicGreatWorkType) {
    if (epicGreatWorkType) m_EpicGreatWorkType = epicGreatWorkType;
    else m_EpicGreatWorkType.reset();
    m_EpicGreatWorkTypeHash = epicGreatWorkType ? c6::initialization::MakeHash(epicGreatWorkType) : 0;
}

// Linux XP2 RVA 0x21fe960
void HeroClass::SetHeroClassType(const char* heroClassType) {
    m_HeroClassType = heroClassType ? heroClassType : "";
    m_HeroClassTypeHash = heroClassType ? c6::initialization::MakeHash(heroClassType) : 0;
}

// Linux XP2 RVA 0x21fe9a0
void HeroClass::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21fe9c0
void HeroClass::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2239920
HeroClass::HeroClass() = default;

// Linux XP2 RVA 0x227d1a0
// Linux XP2 RVA 0x227d210
HeroClass::~HeroClass() = default;

// XP2 pending 0x231c9e0
void HeroClass::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c9e0: push   r14
    0x231c9e2: push   rbx
    0x231c9e3: push   rax
    0x231c9e4: mov    r14,rsi
    0x231c9e7: mov    rbx,rdi
    0x231c9ea: call   1ec2300 <GameCore::Definition::HeroClass::GetTypeName() const@plt>
    0x231c9ef: mov    rdi,rbx
    0x231c9f2: mov    rsi,r14
    0x231c9f5: mov    rdx,rax
    0x231c9f8: add    rsp,0x8
    0x231c9fc: pop    rbx
    0x231c9fd: pop    r14
    0x231c9ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c9e0);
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
