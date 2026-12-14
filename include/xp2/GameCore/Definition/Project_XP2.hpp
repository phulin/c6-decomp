#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Project_XP2 : public GameCore::Definition::IProperties {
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
    Project_XP2();
    // XP2 declaration 0x2243930
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2243940
    // DWARF: void SetIsFullyPoweredWhileActive(const GameCore::Optional<bool> & fullyPoweredWhileActive);
    void SetIsFullyPoweredWhileActive(const xp2::Type<"GameCore::Optional<bool>"> & fullyPoweredWhileActive);
    // XP2 declaration 0x2243950
    // DWARF: void SetMaxSimultaneousInstances(const GameCore::Optional<int> & maxSimultaneousInstances);
    void SetMaxSimultaneousInstances(const xp2::Type<"GameCore::Optional<int>"> & maxSimultaneousInstances);
    // XP2 declaration 0x2243960
    void SetReligiousPressureModifier(int32_t religiousPressureModifier);
    // XP2 declaration 0x2243970
    void SetRequiredPowerWhileActive(int32_t requiredPowerWhileActive);
    // XP2 declaration 0x2243980
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x227ee60
    // XP2 declaration 0x227eeb0
    virtual ~Project_XP2();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ProjectTypeHash;  // 0x18
    uint32_t m_CreateBuildingHash;  // 0x1c
    uint32_t m_RequiredBuildingHash;  // 0x20
    int32_t m_ReligiousPressureModifier;  // 0x24
    int32_t m_RequiredPowerWhileActive;  // 0x28
    xp2::Type<"GameCore::Optional<int>"> m_MaxSimultaneousInstances;  // 0x2c
    String::Basic m_ProjectType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_CreateBuilding;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_RequiredBuilding;  // 0x50
    bool m_UnlocksFromEffect;  // 0x60
    xp2::Type<"GameCore::Optional<bool>"> m_FullyPoweredWhileActive;  // 0x61
    GameCore::Definition::Project_BuildingCostReferenceCollection m_BuildingCostCollectionReference;  // 0x68
    const GameCore::Definition::Building * m_CreateBuildingReference;  // 0x80
    GameCore::Definition::EmergencyScoreSourceReferenceCollection m_EmergencyScoreCollectionReference;  // 0x88
    const GameCore::Definition::Building * m_RequiredBuildingReference;  // 0xa0
};

} // namespace xp2::GameCore::Definition
