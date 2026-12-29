#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Project_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ProjectTypeHash;
    uint32 m_CreateBuildingHash;
    uint32 m_RequiredBuildingHash;
    int32 m_ReligiousPressureModifier;
    int32 m_RequiredPowerWhileActive;
    GameCore::Optional<int> m_MaxSimultaneousInstances;
    ::String::Basic m_ProjectType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_CreateBuilding;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RequiredBuilding;
    bool m_UnlocksFromEffect : 1;
    GameCore::Optional<bool> m_FullyPoweredWhileActive;
    GameCore::Definition::Project_BuildingCostReferenceCollection m_BuildingCostCollectionReference;
    const GameCore::Definition::Building * m_CreateBuildingReference;
    GameCore::Definition::EmergencyScoreSourceReferenceCollection m_EmergencyScoreCollectionReference;
    const GameCore::Definition::Building * m_RequiredBuildingReference;
public:
    // XP2 declaration 0x2243880
    Project_XP2() = default;
    // XP2 declaration 0x227ee60
    // XP2 declaration 0x227eeb0
    Project_XP2(const GameCore::Definition::Project_XP2 &);
    Project_XP2(GameCore::Definition::Project_XP2 &&);
    GameCore::Definition::Project_XP2 & operator=(const GameCore::Definition::Project_XP2 &);
    GameCore::Definition::Project_XP2 & operator=(GameCore::Definition::Project_XP2 &&);
    // XP2 declaration 0x229ba20
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2243930
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f32b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fe84f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d6b0
    const char * GetTypeName() const;
    // XP2 declaration 0x21d6190
    const char * GetCreateBuilding() const;
    uint32 GetCreateBuildingHash() const;
    // XP2 declaration 0x2207020
    void SetCreateBuilding(const char * createBuilding);
    // XP2 declaration 0x28c0310
    GameCore::Optional<bool> IsFullyPoweredWhileActive() const;
    // XP2 declaration 0x2243940
    void SetIsFullyPoweredWhileActive(const GameCore::Optional<bool> & fullyPoweredWhileActive);
    // XP2 declaration 0x285fd40
    GameCore::Optional<int> GetMaxSimultaneousInstances() const;
    // XP2 declaration 0x2243950
    void SetMaxSimultaneousInstances(const GameCore::Optional<int> & maxSimultaneousInstances);
    const char * GetProjectType() const;
    uint32 GetProjectTypeHash() const;
    // XP2 declaration 0x22070a0
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x28c5370
    int32 GetReligiousPressureModifier() const;
    // XP2 declaration 0x2243960
    void SetReligiousPressureModifier(int32 religiousPressureModifier);
    const char * GetRequiredBuilding() const;
    uint32 GetRequiredBuildingHash() const;
    // XP2 declaration 0x22070e0
    void SetRequiredBuilding(const char * requiredBuilding);
    // XP2 declaration 0x28c0370
    int32 GetRequiredPowerWhileActive() const;
    // XP2 declaration 0x2243970
    void SetRequiredPowerWhileActive(int32 requiredPowerWhileActive);
    // XP2 declaration 0x1fe2860
    bool IsUnlocksFromEffect() const;
    // XP2 declaration 0x2243980
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x21d61d0
    const GameCore::Definition::Project_BuildingCostReferenceCollection & GetBuildingCostCollectionReference() const;
    // XP2 declaration 0x229bcf0
    void SetBuildingCostCollectionReference(GameCore::Definition::Project_BuildingCostReferenceCollection && buildingCostCollectionReference);
    // XP2 declaration 0x21d61c0
    const GameCore::Definition::Building * GetCreateBuildingReference() const;
    // XP2 declaration 0x229bdb0
    void SetCreateBuildingReference(const GameCore::Definition::Building * createBuildingReference);
    // XP2 declaration 0x21d60f0
    const GameCore::Definition::EmergencyScoreSourceReferenceCollection & GetEmergencyScoreCollectionReference() const;
    // XP2 declaration 0x229bde0
    void SetEmergencyScoreCollectionReference(GameCore::Definition::EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference);
    // XP2 declaration 0x285fda0
    const GameCore::Definition::Building * GetRequiredBuildingReference() const;
    // XP2 declaration 0x229be10
    void SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference);
    // XP2 declaration 0x231d680
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project_XP2; }

namespace GameCore::Definition {

class Project_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2207160
    static GameCore::Definition::Project_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22073a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22073b0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x21d61c0
inline const GameCore::Definition::Building * Project_XP2::GetCreateBuildingReference() const { return m_CreateBuildingReference; }

// Linux XP2 RVA 0x21d61d0
inline const Project_BuildingCostReferenceCollection & Project_XP2::GetBuildingCostCollectionReference() const {
    return m_BuildingCostCollectionReference;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d6b0
inline const char * Project_XP2::GetTypeName() const {
    return m_ProjectType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x22073c0
void ResolveReferences_Project_XP2BuildingCostCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & project_XP2, const GameCore::Definition::Project_BuildingCostCollection & project_BuildingCostDefinitions);
// XP2 declaration 0x22073d0
void ResolveReferences_Project_XP2CreateBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & project_XP2, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x22073e0
void ResolveReferences_Project_XP2EmergencyScoreCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & project_XP2, const GameCore::Definition::EmergencyScoreSourceCollection & emergencyScoreSourceDefinitions);
// XP2 declaration 0x22073f0
void ResolveReferences_Project_XP2RequiredBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & project_XP2, const GameCore::Definition::BuildingCollection & buildingDefinitions);

} // namespace GameCore::Definition
