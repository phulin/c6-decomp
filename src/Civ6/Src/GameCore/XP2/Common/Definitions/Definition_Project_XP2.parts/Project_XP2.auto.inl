#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/ProjectBuilding.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline bool GameCore::Definition::Project_XP2::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}
inline uint32 GameCore::Definition::Project_XP2::GetTypeHash() const {
    return m_ProjectTypeHash;
}
inline void GameCore::Definition::Project_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Project_XP2::SetReligiousPressureModifier(int32 religiousPressureModifier) {
    this->m_ReligiousPressureModifier = religiousPressureModifier;
}
inline void GameCore::Definition::Project_XP2::SetRequiredPowerWhileActive(int32 requiredPowerWhileActive) {
    this->m_RequiredPowerWhileActive = requiredPowerWhileActive;
}
inline void GameCore::Definition::Project_XP2::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    this->m_UnlocksFromEffect = unlocksFromEffect;
}
inline int32 GameCore::Definition::Project_XP2::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Project_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Project_XP2::GetRequiredPowerWhileActive() const {
    return m_RequiredPowerWhileActive;
}
inline int32 GameCore::Definition::Project_XP2::GetReligiousPressureModifier() const {
    return m_ReligiousPressureModifier;
}
namespace GameCore::Definition {
inline const char * Project_XP2::GetCreateBuilding() const {
    return m_CreateBuilding.IsValid() ? m_CreateBuilding.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline void Project_XP2::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Project_XP2::SetCreateBuildingReference(const GameCore::Definition::Building * createBuildingReference) { m_CreateBuildingReference = createBuildingReference; }
}
namespace GameCore::Definition {
inline void Project_XP2::SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference) { m_RequiredBuildingReference = requiredBuildingReference; }
}
namespace GameCore::Definition {
inline void Project_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Building * Project_XP2::GetRequiredBuildingReference() const { return m_RequiredBuildingReference; }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<bool> Project_XP2::IsFullyPoweredWhileActive() const {
    return m_FullyPoweredWhileActive;
}
}
namespace GameCore::Definition {
inline void Project_XP2::SetIsFullyPoweredWhileActive(const GameCore::Optional<bool> & fullyPoweredWhileActive) {
    m_FullyPoweredWhileActive = fullyPoweredWhileActive;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Project_XP2::GetMaxSimultaneousInstances() const {
    return m_MaxSimultaneousInstances;
}
}
namespace GameCore::Definition {
inline void Project_XP2::SetMaxSimultaneousInstances(const GameCore::Optional<int> & maxSimultaneousInstances) {
    m_MaxSimultaneousInstances = maxSimultaneousInstances;
}
}
namespace GameCore::Definition {
inline void Project_XP2::SetBuildingCostCollectionReference(Project_BuildingCostReferenceCollection && buildingCostCollectionReference) {
    m_BuildingCostCollectionReference = std::move(buildingCostCollectionReference);
}
}
namespace GameCore::Definition {
inline const EmergencyScoreSourceReferenceCollection & Project_XP2::GetEmergencyScoreCollectionReference() const {
    return m_EmergencyScoreCollectionReference;
}
}
namespace GameCore::Definition {
inline void Project_XP2::SetEmergencyScoreCollectionReference(EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference) {
    m_EmergencyScoreCollectionReference = std::move(emergencyScoreCollectionReference);
}
}
