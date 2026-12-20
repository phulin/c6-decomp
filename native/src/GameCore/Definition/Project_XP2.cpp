#include "GameCore/Definition/Project_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x1fe2860
bool GameCore::Definition::Project_XP2::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}

// Linux XP2 RVA 0x1fe84f0
uint32 GameCore::Definition::Project_XP2::GetTypeHash() const {
    return m_ProjectTypeHash;
}

// Linux XP2 RVA 0x2243930
void GameCore::Definition::Project_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2243960
void GameCore::Definition::Project_XP2::SetReligiousPressureModifier(int32 religiousPressureModifier) {
    this->m_ReligiousPressureModifier = religiousPressureModifier;
}

// Linux XP2 RVA 0x2243970
void GameCore::Definition::Project_XP2::SetRequiredPowerWhileActive(int32 requiredPowerWhileActive) {
    this->m_RequiredPowerWhileActive = requiredPowerWhileActive;
}

// Linux XP2 RVA 0x2243980
void GameCore::Definition::Project_XP2::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    this->m_UnlocksFromEffect = unlocksFromEffect;
}

// Linux XP2 RVA 0x229ba20
int32 GameCore::Definition::Project_XP2::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f32b0
void GameCore::Definition::Project_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x28c0370
int32 GameCore::Definition::Project_XP2::GetRequiredPowerWhileActive() const {
    return m_RequiredPowerWhileActive;
}

// Linux XP2 RVA 0x28c5370
int32 GameCore::Definition::Project_XP2::GetReligiousPressureModifier() const {
    return m_ReligiousPressureModifier;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6190
const char * Project_XP2::GetCreateBuilding() const {
    return m_CreateBuilding ? m_CreateBuilding.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x21d61c0
const GameCore::Definition::Building * Project_XP2::GetCreateBuildingReference() const { return m_CreateBuildingReference; }

// Linux XP2 RVA 0x2207020
void Project_XP2::SetCreateBuilding(const char * createBuilding) {
    if (createBuilding) m_CreateBuilding = createBuilding;
    else m_CreateBuilding.Clear();
    m_CreateBuildingHash = createBuilding ? GameCore::Utilities::MakeHash(createBuilding) : 0;
}

// Linux XP2 RVA 0x22070a0
void Project_XP2::SetProjectType(const char * projectType) {
    m_ProjectType = projectType ? projectType : "";
    m_ProjectTypeHash = projectType ? GameCore::Utilities::MakeHash(projectType) : 0;
}

// Linux XP2 RVA 0x22070e0
void Project_XP2::SetRequiredBuilding(const char * requiredBuilding) {
    if (requiredBuilding) m_RequiredBuilding = requiredBuilding;
    else m_RequiredBuilding.Clear();
    m_RequiredBuildingHash = requiredBuilding ? GameCore::Utilities::MakeHash(requiredBuilding) : 0;
}

// Linux XP2 RVA 0x229bdb0
void Project_XP2::SetCreateBuildingReference(const GameCore::Definition::Building * createBuildingReference) { m_CreateBuildingReference = createBuildingReference; }

// Linux XP2 RVA 0x229be10
void Project_XP2::SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference) { m_RequiredBuildingReference = requiredBuildingReference; }

// Linux XP2 RVA 0x231d680
void Project_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d6b0
const char * Project_XP2::GetTypeName() const {
    return m_ProjectType.c_str();
}

// Linux XP2 RVA 0x285fda0
const GameCore::Definition::Building * Project_XP2::GetRequiredBuildingReference() const { return m_RequiredBuildingReference; }

} // namespace GameCore::Definition
