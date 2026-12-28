#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/HeroClass.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/HeroClass.cpp.h"

















namespace GameCore::Definition {



































} // namespace GameCore::Definition

namespace GameCore::Definition {

void HeroClass::SetArtifactGreatWorkType(const char * artifactGreatWorkType) {
    if (artifactGreatWorkType) {
        m_ArtifactGreatWorkType = artifactGreatWorkType;
        m_ArtifactGreatWorkTypeHash = GameCore::Utilities::MakeHash(artifactGreatWorkType);
    } else {
        m_ArtifactGreatWorkType.Clear();
        m_ArtifactGreatWorkTypeHash = 0;
    }
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

void HeroClass::SetDiscoveryMinEraType(const char * discoveryMinEraType) {
    if (discoveryMinEraType) {
        m_DiscoveryMinEraType = discoveryMinEraType;
        m_DiscoveryMinEraTypeHash = GameCore::Utilities::MakeHash(discoveryMinEraType);
    } else {
        m_DiscoveryMinEraType.Clear();
        m_DiscoveryMinEraTypeHash = 0;
    }
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

void HeroClass::SetEpicGreatWorkType(const char * epicGreatWorkType) {
    if (epicGreatWorkType) {
        m_EpicGreatWorkType = epicGreatWorkType;
        m_EpicGreatWorkTypeHash = GameCore::Utilities::MakeHash(epicGreatWorkType);
    } else {
        m_EpicGreatWorkType.Clear();
        m_EpicGreatWorkTypeHash = 0;
    }
}

} // namespace GameCore::Definition
