#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_XP2 : public IProperties {
public:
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

public:
    // XP2 declaration 0x21d60f0
    const GameCore::Definition::EmergencyScoreSourceReferenceCollection & GetEmergencyScoreCollectionReference() const;
    // XP2 declaration 0x21d6190
    const char * GetCreateBuilding() const;
    // XP2 declaration 0x21d61d0
    const GameCore::Definition::Project_BuildingCostReferenceCollection & GetBuildingCostCollectionReference() const;
    // XP2 declaration 0x2207020
    void SetCreateBuilding(const char * createBuilding);
    // XP2 declaration 0x22070a0
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x22070e0
    void SetRequiredBuilding(const char * requiredBuilding);
    // XP2 declaration 0x2243880
    static void Construct();
    // XP2 declaration 0x2243930
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2243940
    // DWARF: void SetIsFullyPoweredWhileActive(const GameCore::Optional<bool> & fullyPoweredWhileActive);
    void SetIsFullyPoweredWhileActive(const ::xp2::Type<"GameCore::Optional<bool>"> & fullyPoweredWhileActive);
    // XP2 declaration 0x2243950
    // DWARF: void SetMaxSimultaneousInstances(const GameCore::Optional<int> & maxSimultaneousInstances);
    void SetMaxSimultaneousInstances(const ::xp2::Type<"GameCore::Optional<int>"> & maxSimultaneousInstances);
    // XP2 declaration 0x2243960
    void SetReligiousPressureModifier(int32_t religiousPressureModifier);
    // XP2 declaration 0x2243970
    void SetRequiredPowerWhileActive(int32_t requiredPowerWhileActive);
    // XP2 declaration 0x2243980
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x227ee60
    // XP2 declaration 0x227eeb0
    void Destruct();
    // XP2 declaration 0x229ba20
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229bcf0
    void SetBuildingCostCollectionReference(GameCore::Definition::Project_BuildingCostReferenceCollection && buildingCostCollectionReference);
    // XP2 declaration 0x229bdb0
    void SetCreateBuildingReference(const GameCore::Definition::Building * createBuildingReference);
    // XP2 declaration 0x229bde0
    void SetEmergencyScoreCollectionReference(GameCore::Definition::EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference);
    // XP2 declaration 0x229be10
    void SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference);
    // XP2 declaration 0x22f32b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d680
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d6b0
    const char * GetTypeName() const;
};
}
