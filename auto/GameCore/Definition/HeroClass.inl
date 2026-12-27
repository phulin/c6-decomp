#pragma once
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClass.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "Database/IDatabaseQuery1.hpp"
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
inline void HeroClass::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}
}
namespace GameCore::Definition {
inline void HeroClass::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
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
inline HeroClass::~HeroClass() = default;
}
