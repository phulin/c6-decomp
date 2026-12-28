#pragma once
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClass.inl"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::HeroClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::HeroClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::HeroClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::HeroClass::GetTypeHash() const {
    return m_HeroClassTypeHash;
}
inline uint32 GameCore::Definition::HeroClass::GetArtifactGreatWorkTypeHash() const {
    return m_ArtifactGreatWorkTypeHash;
}
inline uint32 GameCore::Definition::HeroClass::GetCreationProjectTypeHash() const {
    return m_CreationProjectTypeHash;
}
inline uint32 GameCore::Definition::HeroClass::GetEpicGreatWorkTypeHash() const {
    return m_EpicGreatWorkTypeHash;
}
inline uint32 GameCore::Definition::HeroClass::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}
namespace GameCore::Definition {
inline const char * HeroClass::GetTypeName() const {
    return m_HeroClassType.c_str();
}
}
namespace GameCore::Definition {
inline void HeroClass::SetArtifactGreatWorkType(const char * artifactGreatWorkType) {
    if (artifactGreatWorkType) {
        m_ArtifactGreatWorkType = artifactGreatWorkType;
        m_ArtifactGreatWorkTypeHash = GameCore::Utilities::MakeHash(artifactGreatWorkType);
    } else {
        m_ArtifactGreatWorkType.Clear();
        m_ArtifactGreatWorkTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void HeroClass::SetCreationProjectType(const char * creationProjectType) {
    if (creationProjectType) {
        m_CreationProjectType = creationProjectType;
        m_CreationProjectTypeHash = GameCore::Utilities::MakeHash(creationProjectType);
    } else {
        m_CreationProjectType.Empty();
        m_CreationProjectTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void HeroClass::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}
}
namespace GameCore::Definition {
inline void HeroClass::SetDiscoveryMinEraType(const char * discoveryMinEraType) {
    if (discoveryMinEraType) {
        m_DiscoveryMinEraType = discoveryMinEraType;
        m_DiscoveryMinEraTypeHash = GameCore::Utilities::MakeHash(discoveryMinEraType);
    } else {
        m_DiscoveryMinEraType.Clear();
        m_DiscoveryMinEraTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void HeroClass::SetEpicGreatWorkType(const char * epicGreatWorkType) {
    if (epicGreatWorkType) {
        m_EpicGreatWorkType = epicGreatWorkType;
        m_EpicGreatWorkTypeHash = GameCore::Utilities::MakeHash(epicGreatWorkType);
    } else {
        m_EpicGreatWorkType.Clear();
        m_EpicGreatWorkTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void HeroClass::SetHeroClassType(const char * heroClassType) {
    if (heroClassType) {
        m_HeroClassType = heroClassType;
        m_HeroClassTypeHash = GameCore::Utilities::MakeHash(heroClassType);
    } else {
        m_HeroClassType.Empty();
        m_HeroClassTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void HeroClass::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void HeroClass::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void HeroClass::SetDiscoveryMinEraReference(const GameCore::Definition::Era * discoveryMinEraReference) { m_DiscoveryMinEraReference = discoveryMinEraReference; }
}
namespace GameCore::Definition {
inline void HeroClass::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline void HeroClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * HeroClass::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * HeroClass::GetEpicGreatWorkType() const {
    return m_EpicGreatWorkType.IsValid() ? m_EpicGreatWorkType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * HeroClass::GetArtifactGreatWorkType() const {
    return m_ArtifactGreatWorkType.IsValid() ? m_ArtifactGreatWorkType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * HeroClass::GetDiscoveryMinEraReference() const { return m_DiscoveryMinEraReference; }
}
namespace GameCore::Definition {
}
