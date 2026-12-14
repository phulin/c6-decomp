#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_XP2 : public IProperties {
public:
    std::optional<std::string> m_CreateBuilding{};
    std::uint32_t m_CreateBuildingHash{};
    std::string m_ProjectType{};
    std::optional<std::string> m_RequiredBuilding{};
    std::uint32_t m_RequiredBuildingHash{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    Project_BuildingCostReferenceCollection m_BuildingCostCollectionReference{};
    EmergencyScoreSourceReferenceCollection m_EmergencyScoreCollectionReference{};

    // Linux XP2 RVA 0x229ba20
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2243930
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f32b0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2243940
    void SetIsFullyPoweredWhileActive(const std::optional<bool>& fullyPoweredWhileActive) { m_FullyPoweredWhileActive = fullyPoweredWhileActive; }
    // Linux XP2 RVA 0x2243950
    void SetMaxSimultaneousInstances(const std::optional<std::int32_t>& maxSimultaneousInstances) { m_MaxSimultaneousInstances = maxSimultaneousInstances; }
    // Linux XP2 RVA 0x2243960
    void SetReligiousPressureModifier(std::int32_t religiousPressureModifier) { m_ReligiousPressureModifier = religiousPressureModifier; }
    // Linux XP2 RVA 0x2243970
    void SetRequiredPowerWhileActive(std::int32_t requiredPowerWhileActive) { m_RequiredPowerWhileActive = requiredPowerWhileActive; }
    // Linux XP2 RVA 0x2243980
    void SetIsUnlocksFromEffect(bool unlocksFromEffect) { m_UnlocksFromEffect = unlocksFromEffect; }
    // Linux XP2 RVA 0x21d61d0
    [[nodiscard]] const Project_BuildingCostReferenceCollection& GetBuildingCostCollectionReference() const { return m_BuildingCostCollectionReference; }
    // Linux XP2 RVA 0x229bcf0
    void SetBuildingCostCollectionReference(Project_BuildingCostReferenceCollection&& buildingCostCollectionReference) { m_BuildingCostCollectionReference = std::move(buildingCostCollectionReference); }
    // Linux XP2 RVA 0x229bdb0
    void SetCreateBuildingReference(const Building* createBuildingReference) { m_CreateBuildingReference = createBuildingReference; }
    // Linux XP2 RVA 0x21d60f0
    [[nodiscard]] const EmergencyScoreSourceReferenceCollection& GetEmergencyScoreCollectionReference() const { return m_EmergencyScoreCollectionReference; }
    // Linux XP2 RVA 0x229bde0
    void SetEmergencyScoreCollectionReference(EmergencyScoreSourceReferenceCollection&& emergencyScoreCollectionReference) { m_EmergencyScoreCollectionReference = std::move(emergencyScoreCollectionReference); }
    // Linux XP2 RVA 0x229be10
    void SetRequiredBuildingReference(const Building* requiredBuildingReference) { m_RequiredBuildingReference = requiredBuildingReference; }

    std::optional<bool> m_FullyPoweredWhileActive{};

    // Linux XP2 RVA 0x28c0310
    [[nodiscard]] std::optional<bool> IsFullyPoweredWhileActive() const { return m_FullyPoweredWhileActive; }

    std::optional<std::int32_t> m_MaxSimultaneousInstances{};
    bool m_UnlocksFromEffect{};
    const Building* m_CreateBuildingReference{};
    const Building* m_RequiredBuildingReference{};

    // Linux XP2 RVA 0x21d61c0
    [[nodiscard]] const Building* GetCreateBuildingReference() const { return m_CreateBuildingReference; }
    // Linux XP2 RVA 0x285fd40
    [[nodiscard]] std::optional<std::int32_t> GetMaxSimultaneousInstances() const { return m_MaxSimultaneousInstances; }
    // Linux XP2 RVA 0x285fda0
    [[nodiscard]] const Building* GetRequiredBuildingReference() const { return m_RequiredBuildingReference; }
    // Linux XP2 RVA 0x1fe2860
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_ProjectTypeHash{};
    std::int32_t m_ReligiousPressureModifier{};
    std::int32_t m_RequiredPowerWhileActive{};

    // Linux XP2 RVA 0x28c5370
    [[nodiscard]] std::int32_t GetReligiousPressureModifier() const { return m_ReligiousPressureModifier; }
    // Linux XP2 RVA 0x28c0370
    [[nodiscard]] std::int32_t GetRequiredPowerWhileActive() const { return m_RequiredPowerWhileActive; }
    // Linux XP2 RVA 0x1fe84f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ProjectTypeHash; }

    const char * GetCreateBuilding() const;
    void SetCreateBuilding(const char * createBuilding);
    void SetProjectType(const char * projectType);
    void SetRequiredBuilding(const char * requiredBuilding);
    // XP2 declaration 0x2243880
    static void Construct();
    // XP2 declaration 0x227ee60
    // XP2 declaration 0x227eeb0
    void Destruct();
    // XP2 declaration 0x231d680
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
