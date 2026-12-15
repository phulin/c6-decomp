#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ProjectTypeHash{};
    std::uint32_t m_CreateBuildingHash{};
    std::uint32_t m_RequiredBuildingHash{};
    std::int32_t m_ReligiousPressureModifier{};
    std::int32_t m_RequiredPowerWhileActive{};
    std::optional<std::int32_t> m_MaxSimultaneousInstances{};
    std::string m_ProjectType{};
    std::optional<std::string> m_CreateBuilding{};
    std::optional<std::string> m_RequiredBuilding{};
    bool m_UnlocksFromEffect{};
    std::optional<bool> m_FullyPoweredWhileActive{};
    Project_BuildingCostReferenceCollection m_BuildingCostCollectionReference{};
    const Building* m_CreateBuildingReference{};
    EmergencyScoreSourceReferenceCollection m_EmergencyScoreCollectionReference{};
    const Building* m_RequiredBuildingReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsFullyPoweredWhileActive(const std::optional<bool>& fullyPoweredWhileActive);
    void SetMaxSimultaneousInstances(const std::optional<std::int32_t>& maxSimultaneousInstances);
    void SetReligiousPressureModifier(std::int32_t religiousPressureModifier);
    void SetRequiredPowerWhileActive(std::int32_t requiredPowerWhileActive);
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    [[nodiscard]] const Project_BuildingCostReferenceCollection& GetBuildingCostCollectionReference() const;
    void SetBuildingCostCollectionReference(Project_BuildingCostReferenceCollection&& buildingCostCollectionReference);
    void SetCreateBuildingReference(const Building* createBuildingReference);
    [[nodiscard]] const EmergencyScoreSourceReferenceCollection& GetEmergencyScoreCollectionReference() const;
    void SetEmergencyScoreCollectionReference(EmergencyScoreSourceReferenceCollection&& emergencyScoreCollectionReference);
    void SetRequiredBuildingReference(const Building* requiredBuildingReference);

    [[nodiscard]] std::optional<bool> IsFullyPoweredWhileActive() const;

    [[nodiscard]] const Building* GetCreateBuildingReference() const;
    [[nodiscard]] std::optional<std::int32_t> GetMaxSimultaneousInstances() const;
    [[nodiscard]] const Building* GetRequiredBuildingReference() const;
    [[nodiscard]] bool IsUnlocksFromEffect() const;

    [[nodiscard]] std::int32_t GetReligiousPressureModifier() const;
    [[nodiscard]] std::int32_t GetRequiredPowerWhileActive() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    const char * GetCreateBuilding() const;
    void SetCreateBuilding(const char * createBuilding);
    void SetProjectType(const char * projectType);
    void SetRequiredBuilding(const char * requiredBuilding);
    Project_XP2();
    ~Project_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
