#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/HeroClass.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/HeroClass.cpp.h"

















namespace GameCore::Definition {



// Linux XP2 RVA 0x21fe780
void HeroClass::SetArtifactGreatWorkType(const char * artifactGreatWorkType) {
    if (artifactGreatWorkType) m_ArtifactGreatWorkType = artifactGreatWorkType;
    else m_ArtifactGreatWorkType.Clear();
    m_ArtifactGreatWorkTypeHash = artifactGreatWorkType ? GameCore::Utilities::MakeHash(artifactGreatWorkType) : 0;
}

// Linux XP2 RVA 0x21fe800
void HeroClass::SetCreationProjectType(const char * creationProjectType) {
    if (creationProjectType) {
        m_CreationProjectType = creationProjectType;
        m_CreationProjectTypeHash = GameCore::Utilities::MakeHash(creationProjectType);
    } else {
        m_CreationProjectType.Empty();
        m_CreationProjectTypeHash = 0;
    }
}



// Linux XP2 RVA 0x21fe860
void HeroClass::SetDiscoveryMinEraType(const char * discoveryMinEraType) {
    if (discoveryMinEraType) m_DiscoveryMinEraType = discoveryMinEraType;
    else m_DiscoveryMinEraType.Clear();
    m_DiscoveryMinEraTypeHash = discoveryMinEraType ? GameCore::Utilities::MakeHash(discoveryMinEraType) : 0;
}

// Linux XP2 RVA 0x21fe8e0
void HeroClass::SetEpicGreatWorkType(const char * epicGreatWorkType) {
    if (epicGreatWorkType) m_EpicGreatWorkType = epicGreatWorkType;
    else m_EpicGreatWorkType.Clear();
    m_EpicGreatWorkTypeHash = epicGreatWorkType ? GameCore::Utilities::MakeHash(epicGreatWorkType) : 0;
}

// Linux XP2 RVA 0x21fe960
void HeroClass::SetHeroClassType(const char * heroClassType) {
    if (heroClassType) {
        m_HeroClassType = heroClassType;
        m_HeroClassTypeHash = GameCore::Utilities::MakeHash(heroClassType);
    } else {
        m_HeroClassType.Empty();
        m_HeroClassTypeHash = 0;
    }
}



// Linux XP2 RVA 0x21fe9c0
void HeroClass::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

















} // namespace GameCore::Definition
