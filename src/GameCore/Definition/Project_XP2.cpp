#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6190
const char* Project_XP2::GetCreateBuilding() const {
    return m_CreateBuilding ? m_CreateBuilding->c_str() : nullptr;
}

// Linux XP2 RVA 0x2207020
void Project_XP2::SetCreateBuilding(const char* createBuilding) {
    if (createBuilding) m_CreateBuilding = createBuilding;
    else m_CreateBuilding.reset();
    m_CreateBuildingHash = createBuilding ? GameCore::Utilities::MakeHash(createBuilding) : 0;
}

// Linux XP2 RVA 0x22070a0
void Project_XP2::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
    m_ProjectTypeHash = projectType ? GameCore::Utilities::MakeHash(projectType) : 0;
}

// Linux XP2 RVA 0x22070e0
void Project_XP2::SetRequiredBuilding(const char* requiredBuilding) {
    if (requiredBuilding) m_RequiredBuilding = requiredBuilding;
    else m_RequiredBuilding.reset();
    m_RequiredBuildingHash = requiredBuilding ? GameCore::Utilities::MakeHash(requiredBuilding) : 0;
}

// Linux XP2 RVA 0x2243880
Project_XP2::Project_XP2() = default;

// Linux XP2 RVA 0x227ee60
// Linux XP2 RVA 0x227eeb0
Project_XP2::~Project_XP2() = default;

// Linux XP2 RVA 0x231d680
void Project_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d6b0
const char* Project_XP2::GetTypeName() const {
    return m_ProjectType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229ba20
    [[nodiscard]] std::int32_t Project_XP2::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2243930
    void Project_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f32b0
    void Project_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2243940
    void Project_XP2::SetIsFullyPoweredWhileActive(const std::optional<bool>& fullyPoweredWhileActive) { m_FullyPoweredWhileActive = fullyPoweredWhileActive; }

    // Linux XP2 RVA 0x2243950
    void Project_XP2::SetMaxSimultaneousInstances(const std::optional<std::int32_t>& maxSimultaneousInstances) { m_MaxSimultaneousInstances = maxSimultaneousInstances; }

    // Linux XP2 RVA 0x2243960
    void Project_XP2::SetReligiousPressureModifier(std::int32_t religiousPressureModifier) { m_ReligiousPressureModifier = religiousPressureModifier; }

    // Linux XP2 RVA 0x2243970
    void Project_XP2::SetRequiredPowerWhileActive(std::int32_t requiredPowerWhileActive) { m_RequiredPowerWhileActive = requiredPowerWhileActive; }

    // Linux XP2 RVA 0x2243980
    void Project_XP2::SetIsUnlocksFromEffect(bool unlocksFromEffect) { m_UnlocksFromEffect = unlocksFromEffect; }

    // Linux XP2 RVA 0x21d61d0
    [[nodiscard]] const Project_BuildingCostReferenceCollection& Project_XP2::GetBuildingCostCollectionReference() const { return m_BuildingCostCollectionReference; }

    // Linux XP2 RVA 0x229bcf0
    void Project_XP2::SetBuildingCostCollectionReference(Project_BuildingCostReferenceCollection&& buildingCostCollectionReference) { m_BuildingCostCollectionReference = std::move(buildingCostCollectionReference); }

    // Linux XP2 RVA 0x229bdb0
    void Project_XP2::SetCreateBuildingReference(const Building* createBuildingReference) { m_CreateBuildingReference = createBuildingReference; }

    // Linux XP2 RVA 0x21d60f0
    [[nodiscard]] const EmergencyScoreSourceReferenceCollection& Project_XP2::GetEmergencyScoreCollectionReference() const { return m_EmergencyScoreCollectionReference; }

    // Linux XP2 RVA 0x229bde0
    void Project_XP2::SetEmergencyScoreCollectionReference(EmergencyScoreSourceReferenceCollection&& emergencyScoreCollectionReference) { m_EmergencyScoreCollectionReference = std::move(emergencyScoreCollectionReference); }

    // Linux XP2 RVA 0x229be10
    void Project_XP2::SetRequiredBuildingReference(const Building* requiredBuildingReference) { m_RequiredBuildingReference = requiredBuildingReference; }

    // Linux XP2 RVA 0x28c0310
    [[nodiscard]] std::optional<bool> Project_XP2::IsFullyPoweredWhileActive() const { return m_FullyPoweredWhileActive; }

    // Linux XP2 RVA 0x21d61c0
    [[nodiscard]] const Building* Project_XP2::GetCreateBuildingReference() const { return m_CreateBuildingReference; }

    // Linux XP2 RVA 0x285fd40
    [[nodiscard]] std::optional<std::int32_t> Project_XP2::GetMaxSimultaneousInstances() const { return m_MaxSimultaneousInstances; }

    // Linux XP2 RVA 0x285fda0
    [[nodiscard]] const Building* Project_XP2::GetRequiredBuildingReference() const { return m_RequiredBuildingReference; }

    // Linux XP2 RVA 0x1fe2860
    [[nodiscard]] bool Project_XP2::IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    // Linux XP2 RVA 0x28c5370
    [[nodiscard]] std::int32_t Project_XP2::GetReligiousPressureModifier() const { return m_ReligiousPressureModifier; }

    // Linux XP2 RVA 0x28c0370
    [[nodiscard]] std::int32_t Project_XP2::GetRequiredPowerWhileActive() const { return m_RequiredPowerWhileActive; }

    // Linux XP2 RVA 0x1fe84f0
    [[nodiscard]] std::uint32_t Project_XP2::GetTypeHash() const { return m_ProjectTypeHash; }

}
