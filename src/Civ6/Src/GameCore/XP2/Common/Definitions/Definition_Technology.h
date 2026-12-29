#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Technology final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TechnologyTypeHash;
    int32 m_Cost;
    GameCore::Optional<int> m_UITreeRow;
    ::String::Basic m_EraType;
    ::String::Basic m_Name;
    ::String::Basic m_TechnologyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdvisorType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EmbarkUnitType;
    bool m_BarbarianFree : 1;
    bool m_Critical : 1;
    bool m_EmbarkAll : 1;
    bool m_Repeatable : 1;
    GameCore::Definition::BoostReferenceCollection m_BoostCollectionReference;
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollectionReference;
    GameCore::Definition::DistrictReferenceCollection m_DistrictCollectionReference;
    const GameCore::Definition::Unit * m_EmbarkUnitReference;
    const GameCore::Definition::Era * m_EraReference;
    GameCore::Definition::ImprovementReferenceCollection m_ImprovementCollection;
    GameCore::Definition::Improvement_TourismReferenceCollection m_ImprovementTourismCollection;
    GameCore::Definition::UnitReferenceCollection m_MandatoryObsoleteTechCollection;
    GameCore::Definition::UnitReferenceCollection m_ObsoleteTechCollection;
    GameCore::Definition::PolicyReferenceCollection m_PolicyCollection;
    GameCore::Definition::TechnologyPrereqReferenceCollection m_PrereqTechCollection;
    GameCore::Definition::ProjectReferenceCollection m_ProjectCollection;
    GameCore::Definition::UnitReferenceCollection m_UnitCollection;
public:
    // XP2 declaration 0x22709c0
    Technology() = default;
    // XP2 declaration 0x2280a80
    // XP2 declaration 0x2280b60
    Technology(const GameCore::Definition::Technology &);
    Technology(GameCore::Definition::Technology &&);
    GameCore::Definition::Technology & operator=(const GameCore::Definition::Technology &);
    GameCore::Definition::Technology & operator=(GameCore::Definition::Technology &&);
    // XP2 declaration 0x210ce20
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2270b20
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fccd30
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2309e70
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20165d0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e890
    const char * GetTypeName() const;
    const char * GetAdvisorType() const;
    // XP2 declaration 0x22194c0
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x2832d30
    bool IsBarbarianFree() const;
    // XP2 declaration 0x2270b30
    void SetIsBarbarianFree(bool barbarianFree);
    // XP2 declaration 0x2a2e470
    int32 GetCost() const;
    // XP2 declaration 0x2270b40
    void SetCost(int32 cost);
    // XP2 declaration 0x263d620
    bool IsCritical() const;
    // XP2 declaration 0x2270b50
    void SetIsCritical(bool critical);
    const char * GetDescription() const;
    // XP2 declaration 0x2219520
    void SetDescription(const char * description);
    // XP2 declaration 0x21d6240
    bool IsEmbarkAll() const;
    // XP2 declaration 0x2270b60
    void SetIsEmbarkAll(bool embarkAll);
    // XP2 declaration 0x2baaa60
    const char * GetEmbarkUnitType() const;
    // XP2 declaration 0x2219580
    void SetEmbarkUnitType(const char * embarkUnitType);
    // XP2 declaration 0x21e3a00
    const char * GetEraType() const;
    // XP2 declaration 0x22195e0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x21e39f0
    const char * GetName() const;
    // XP2 declaration 0x2219600
    void SetName(const char * name);
    // XP2 declaration 0x2189420
    bool IsRepeatable() const;
    // XP2 declaration 0x2270b70
    void SetIsRepeatable(bool repeatable);
    // XP2 declaration 0x1fcec00
    const char * GetTechnologyType() const;
    // XP2 declaration 0x2a2e560
    uint32 GetTechnologyTypeHash() const;
    // XP2 declaration 0x2219620
    void SetTechnologyType(const char * technologyType);
    GameCore::Optional<int> GetUITreeRow() const;
    // XP2 declaration 0x2270b80
    void SetUITreeRow(const GameCore::Optional<int> & uITreeRow);
    // XP2 declaration 0x1fcca50
    const GameCore::Definition::BoostReferenceCollection & GetBoostCollectionReference() const;
    // XP2 declaration 0x2321ef0
    void SetBoostCollectionReference(GameCore::Definition::BoostReferenceCollection && boostCollectionReference);
    // XP2 declaration 0x21d62a0
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollectionReference() const;
    // XP2 declaration 0x2321f20
    void SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
    // XP2 declaration 0x21d62b0
    const GameCore::Definition::DistrictReferenceCollection & GetDistrictCollectionReference() const;
    // XP2 declaration 0x2321f50
    void SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
    // XP2 declaration 0x21d6230
    const GameCore::Definition::Unit * GetEmbarkUnitReference() const;
    // XP2 declaration 0x2321f80
    void SetEmbarkUnitReference(const GameCore::Definition::Unit * embarkUnitReference);
    // XP2 declaration 0x20de450
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2321fb0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x21d62d0
    const GameCore::Definition::ImprovementReferenceCollection & GetImprovementCollection() const;
    // XP2 declaration 0x2322240
    void SetImprovementCollection(GameCore::Definition::ImprovementReferenceCollection && improvementCollection);
    // XP2 declaration 0x21d6280
    const GameCore::Definition::Improvement_TourismReferenceCollection & GetImprovementTourismCollection() const;
    // XP2 declaration 0x2322300
    void SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
    const GameCore::Definition::UnitReferenceCollection & GetMandatoryObsoleteTechCollection() const;
    // XP2 declaration 0x2322330
    void SetMandatoryObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection);
    const GameCore::Definition::UnitReferenceCollection & GetObsoleteTechCollection() const;
    // XP2 declaration 0x2322360
    void SetObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && obsoleteTechCollection);
    // XP2 declaration 0x21d6300
    const GameCore::Definition::PolicyReferenceCollection & GetPolicyCollection() const;
    // XP2 declaration 0x2322390
    void SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection);
    // XP2 declaration 0x252ad20
    const GameCore::Definition::TechnologyPrereqReferenceCollection & GetPrereqTechCollection() const;
    // XP2 declaration 0x2322680
    void SetPrereqTechCollection(GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection);
    // XP2 declaration 0x21d62c0
    const GameCore::Definition::ProjectReferenceCollection & GetProjectCollection() const;
    // XP2 declaration 0x2322740
    void SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection);
    // XP2 declaration 0x21d6270
    const GameCore::Definition::UnitReferenceCollection & GetUnitCollection() const;
    // XP2 declaration 0x2322770
    void SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection);
    // XP2 declaration 0x231e860
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Technology; }

namespace GameCore::Definition {

class TechnologyCollectionBuilder {
public:
    // XP2 declaration 0x2219660
    static GameCore::Definition::Technology * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22198c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22198d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
