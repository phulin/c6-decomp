#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Project : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x20a0fa0
    bool IsWMD() const;
    // XP2 declaration 0x210e3b0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21d5fd0
    const GameCore::Definition::ProjectPrereqReferenceCollection & GetAntecedantProjectCollectionReference() const;
    // XP2 declaration 0x2205d80
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x2205de0
    void SetCostProgressionModel(const char * costProgressionModel);
    // XP2 declaration 0x2205e20
    void SetDescription(const char * description);
    // XP2 declaration 0x2205e80
    void SetName(const char * name);
    // XP2 declaration 0x2205ea0
    void SetPopupText(const char * popupText);
    // XP2 declaration 0x2205f00
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2205f70
    void SetPrereqDistrict(const char * prereqDistrict);
    // XP2 declaration 0x2205fe0
    void SetPrereqResource(const char * prereqResource);
    // XP2 declaration 0x2206050
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x22060c0
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2206100
    void SetRequiredBuilding(const char * requiredBuilding);
    // XP2 declaration 0x2206170
    void SetShortName(const char * shortName);
    // XP2 declaration 0x2206190
    void SetVisualBuildingType(const char * visualBuildingType);
    // XP2 declaration 0x2241fc0
    Project();
    // XP2 declaration 0x22421d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22421e0
    // DWARF: void SetAmenitiesWhileActive(const GameCore::Optional<int> & amenitiesWhileActive);
    void SetAmenitiesWhileActive(const xp2::Type<"GameCore::Optional<int>"> & amenitiesWhileActive);
    // XP2 declaration 0x22421f0
    void SetCost(int32_t cost);
    // XP2 declaration 0x2242200
    void SetCostProgressionParam1(int32_t costProgressionParam1);
    // XP2 declaration 0x2242210
    // DWARF: void SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances);
    void SetMaxPlayerInstances(const xp2::Type<"GameCore::Optional<int>"> & maxPlayerInstances);
    // XP2 declaration 0x2242220
    void SetIsOuterDefenseRepair(bool outerDefenseRepair);
    // XP2 declaration 0x2242240
    void SetIsSpaceRace(bool spaceRace);
    // XP2 declaration 0x2242260
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x2242280
    void SetIsWMD(bool wMD);
    // XP2 declaration 0x227eac0
    // XP2 declaration 0x227eba0
    virtual ~Project();
    // XP2 declaration 0x229aee0
    void SetAntecedantProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference);
    // XP2 declaration 0x229b260
    void SetGreatPersonPointsReference(GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference);
    // XP2 declaration 0x229b320
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x229b350
    void SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference);
    // XP2 declaration 0x229b380
    void SetPrereqProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference);
    // XP2 declaration 0x229b3b0
    void SetPrereqResourceReference(const GameCore::Definition::Resource * prereqResourceReference);
    // XP2 declaration 0x229b3e0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x229b410
    void SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference);
    // XP2 declaration 0x229b440
    void SetVisualBuildingReference(const GameCore::Definition::Building * visualBuildingReference);
    // XP2 declaration 0x229b730
    void SetYieldConversionsCollectionReference(GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference);
    // XP2 declaration 0x22f1150
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d560
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x277ea20
    const char * GetName() const;
    // XP2 declaration 0x285f7a0
    const GameCore::Definition::Building * GetVisualBuildingReference() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CostProgressionModelHash;  // 0x18
    uint32_t m_ProjectTypeHash;  // 0x1c
    int32_t m_Cost;  // 0x20
    int32_t m_CostProgressionParam1;  // 0x24
    xp2::Type<"GameCore::Optional<int>"> m_AmenitiesWhileActive;  // 0x28
    xp2::Type<"GameCore::Optional<int>"> m_MaxPlayerInstances;  // 0x30
    String::Basic m_CostProgressionModel;  // 0x38
    String::Basic m_Name;  // 0x40
    String::Basic m_ProjectType;  // 0x48
    String::Basic m_ShortName;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdvisorType;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x68
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PopupText;  // 0x78
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0x88
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqDistrict;  // 0x98
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqResource;  // 0xa8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0xb8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_RequiredBuilding;  // 0xc8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_VisualBuildingType;  // 0xd8
    bool m_OuterDefenseRepair;  // 0xe8
    bool m_SpaceRace;  // 0xe8
    bool m_UnlocksFromEffect;  // 0xe8
    bool m_WMD;  // 0xe8
    GameCore::Definition::ProjectPrereqReferenceCollection m_AntecedantProjectCollectionReference;  // 0xf0
    GameCore::Definition::Project_GreatPersonPointReferenceCollection m_GreatPersonPointsReference;  // 0x108
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0x120
    const GameCore::Definition::District * m_PrereqDistrictReference;  // 0x128
    GameCore::Definition::ProjectPrereqReferenceCollection m_PrereqProjectCollectionReference;  // 0x130
    const GameCore::Definition::Resource * m_PrereqResourceReference;  // 0x148
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x150
    const GameCore::Definition::Building * m_RequiredBuildingReference;  // 0x158
    const GameCore::Definition::Building * m_VisualBuildingReference;  // 0x160
    GameCore::Definition::Project_YieldConversionReferenceCollection m_YieldConversionsCollectionReference;  // 0x168
};

} // namespace xp2::GameCore::Definition
