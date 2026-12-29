#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Project final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CostProgressionModelHash;
    uint32 m_ProjectTypeHash;
    int32 m_Cost;
    int32 m_CostProgressionParam1;
    GameCore::Optional<int> m_AmenitiesWhileActive;
    GameCore::Optional<int> m_MaxPlayerInstances;
    ::String::Basic m_CostProgressionModel;
    ::String::Basic m_Name;
    ::String::Basic m_ProjectType;
    ::String::Basic m_ShortName;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdvisorType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PopupText;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqDistrict;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqResource;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RequiredBuilding;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_VisualBuildingType;
    bool m_OuterDefenseRepair : 1;
    bool m_SpaceRace : 1;
    bool m_UnlocksFromEffect : 1;
    bool m_WMD : 1;
    GameCore::Definition::ProjectPrereqReferenceCollection m_AntecedantProjectCollectionReference;
    GameCore::Definition::Project_GreatPersonPointReferenceCollection m_GreatPersonPointsReference;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::District * m_PrereqDistrictReference;
    GameCore::Definition::ProjectPrereqReferenceCollection m_PrereqProjectCollectionReference;
    const GameCore::Definition::Resource * m_PrereqResourceReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    const GameCore::Definition::Building * m_RequiredBuildingReference;
    const GameCore::Definition::Building * m_VisualBuildingReference;
    GameCore::Definition::Project_YieldConversionReferenceCollection m_YieldConversionsCollectionReference;
public:
    // XP2 declaration 0x2241fc0
    Project() = default;
    // XP2 declaration 0x227eac0
    // XP2 declaration 0x227eba0
    Project(const GameCore::Definition::Project &);
    Project(GameCore::Definition::Project &&);
    GameCore::Definition::Project & operator=(const GameCore::Definition::Project &);
    GameCore::Definition::Project & operator=(GameCore::Definition::Project &&);
    // XP2 declaration 0x210e3b0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22421d0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fe2770
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f1150
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fe2840
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e2c50
    const char * GetTypeName() const;
    const char * GetAdvisorType() const;
    // XP2 declaration 0x2205d80
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x288c780
    GameCore::Optional<int> GetAmenitiesWhileActive() const;
    // XP2 declaration 0x22421e0
    void SetAmenitiesWhileActive(const GameCore::Optional<int> & amenitiesWhileActive);
    // XP2 declaration 0x20a0f90
    int32 GetCost() const;
    // XP2 declaration 0x22421f0
    void SetCost(int32 cost);
    const char * GetCostProgressionModel() const;
    // XP2 declaration 0x285f860
    uint32 GetCostProgressionModelHash() const;
    // XP2 declaration 0x2205de0
    void SetCostProgressionModel(const char * costProgressionModel);
    // XP2 declaration 0x285f870
    int32 GetCostProgressionParam1() const;
    // XP2 declaration 0x2242200
    void SetCostProgressionParam1(int32 costProgressionParam1);
    const char * GetDescription() const;
    // XP2 declaration 0x2205e20
    void SetDescription(const char * description);
    // XP2 declaration 0x1fe2780
    GameCore::Optional<int> GetMaxPlayerInstances() const;
    // XP2 declaration 0x2242210
    void SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances);
    // XP2 declaration 0x277ea20
    const char * GetName() const;
    // XP2 declaration 0x2205e80
    void SetName(const char * name);
    // XP2 declaration 0x21d60e0
    bool IsOuterDefenseRepair() const;
    // XP2 declaration 0x2242220
    void SetIsOuterDefenseRepair(bool outerDefenseRepair);
    const char * GetPopupText() const;
    // XP2 declaration 0x2205ea0
    void SetPopupText(const char * popupText);
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x2205f00
    void SetPrereqCivic(const char * prereqCivic);
    const char * GetPrereqDistrict() const;
    // XP2 declaration 0x2205f70
    void SetPrereqDistrict(const char * prereqDistrict);
    const char * GetPrereqResource() const;
    // XP2 declaration 0x2205fe0
    void SetPrereqResource(const char * prereqResource);
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2206050
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x1fe4b30
    const char * GetProjectType() const;
    // XP2 declaration 0x21d5fc0
    uint32 GetProjectTypeHash() const;
    // XP2 declaration 0x22060c0
    void SetProjectType(const char * projectType);
    const char * GetRequiredBuilding() const;
    // XP2 declaration 0x2206100
    void SetRequiredBuilding(const char * requiredBuilding);
    // XP2 declaration 0x29e1310
    const char * GetShortName() const;
    // XP2 declaration 0x2206170
    void SetShortName(const char * shortName);
    // XP2 declaration 0x20a0f80
    bool IsSpaceRace() const;
    // XP2 declaration 0x2242240
    void SetIsSpaceRace(bool spaceRace);
    // XP2 declaration 0x1fe2850
    bool IsUnlocksFromEffect() const;
    // XP2 declaration 0x2242260
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    const char * GetVisualBuildingType() const;
    // XP2 declaration 0x2206190
    void SetVisualBuildingType(const char * visualBuildingType);
    // XP2 declaration 0x20a0fa0
    bool IsWMD() const;
    // XP2 declaration 0x2242280
    void SetIsWMD(bool wMD);
    // XP2 declaration 0x21d5fd0
    const GameCore::Definition::ProjectPrereqReferenceCollection & GetAntecedantProjectCollectionReference() const;
    // XP2 declaration 0x229aee0
    void SetAntecedantProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference);
    // XP2 declaration 0x21d6080
    const GameCore::Definition::Project_GreatPersonPointReferenceCollection & GetGreatPersonPointsReference() const;
    // XP2 declaration 0x229b260
    void SetGreatPersonPointsReference(GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference);
    // XP2 declaration 0x1fe28a0
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x229b320
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x1fe28d0
    const GameCore::Definition::District * GetPrereqDistrictReference() const;
    // XP2 declaration 0x229b350
    void SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference);
    // XP2 declaration 0x1fe28f0
    const GameCore::Definition::ProjectPrereqReferenceCollection & GetPrereqProjectCollectionReference() const;
    // XP2 declaration 0x229b380
    void SetPrereqProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference);
    // XP2 declaration 0x21d5ff0
    const GameCore::Definition::Resource * GetPrereqResourceReference() const;
    // XP2 declaration 0x229b3b0
    void SetPrereqResourceReference(const GameCore::Definition::Resource * prereqResourceReference);
    // XP2 declaration 0x1fe28c0
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x229b3e0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x1fe28e0
    const GameCore::Definition::Building * GetRequiredBuildingReference() const;
    // XP2 declaration 0x229b410
    void SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference);
    // XP2 declaration 0x285f7a0
    const GameCore::Definition::Building * GetVisualBuildingReference() const;
    // XP2 declaration 0x229b440
    void SetVisualBuildingReference(const GameCore::Definition::Building * visualBuildingReference);
    // XP2 declaration 0x285f750
    const GameCore::Definition::Project_YieldConversionReferenceCollection & GetYieldConversionsCollectionReference() const;
    // XP2 declaration 0x229b730
    void SetYieldConversionsCollectionReference(GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference);
    // XP2 declaration 0x231d560
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project; }

namespace GameCore::Definition {

class ProjectCollectionBuilder {
public:
    // XP2 declaration 0x2206200
    static GameCore::Definition::Project * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206640
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206650
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
