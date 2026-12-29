#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BoostName; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class GovernmentTier; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Boost final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Boost;
    int32 m_BoostID;
    int32 m_NumItems;
    int32 m_TriggerId;
    ::String::Basic m_BoostClass;
    ::String::Basic m_TriggerDescription;
    ::String::Basic m_TriggerLongDescription;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_BoostingCivicType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_BoostingTechType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_BuildingType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_CivicType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_DistrictType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GovernmentSlotType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GovernmentTierType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ImprovementType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RequirementSetId;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ResourceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TechnologyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Unit1Type;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Unit2Type;
    bool m_RequiresResource : 1;
    const GameCore::Definition::Civic * m_BoostingCivicReference;
    const GameCore::Definition::Technology * m_BoostingTechReference;
    const GameCore::Definition::BoostName * m_BoostReference;
    const GameCore::Definition::Building * m_BuildingReference;
    const GameCore::Definition::Civic * m_CivicReference;
    const GameCore::Definition::District * m_DistrictReference;
    const GameCore::Definition::GovernmentTier * m_GovernmentTierReference;
    const GameCore::Definition::Improvement * m_ImprovementReference;
    const GameCore::Definition::Resource * m_ResourceReference;
    const GameCore::Definition::Technology * m_TechnologyReference;
    const GameCore::Definition::Unit * m_Unit1Reference;
    const GameCore::Definition::Unit * m_Unit2Reference;
public:
    // XP2 declaration 0x2223520
    Boost() = default;
    // XP2 declaration 0x2278cd0
    // XP2 declaration 0x2278da0
    Boost(const GameCore::Definition::Boost &);
    Boost(GameCore::Definition::Boost &&);
    GameCore::Definition::Boost & operator=(const GameCore::Definition::Boost &);
    GameCore::Definition::Boost & operator=(GameCore::Definition::Boost &&);
    // XP2 declaration 0x2284260
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2223760
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22afba0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2849bd0
    int32 GetBoost() const;
    // XP2 declaration 0x2223770
    void SetBoost(int32 boost);
    const char * GetBoostClass() const;
    // XP2 declaration 0x21eb5a0
    void SetBoostClass(const char * boostClass);
    int32 GetBoostID() const;
    // XP2 declaration 0x2223780
    void SetBoostID(int32 boostID);
    const char * GetBoostingCivicType() const;
    // XP2 declaration 0x21eb5c0
    void SetBoostingCivicType(const char * boostingCivicType);
    const char * GetBoostingTechType() const;
    // XP2 declaration 0x21eb620
    void SetBoostingTechType(const char * boostingTechType);
    const char * GetBuildingType() const;
    // XP2 declaration 0x21eb680
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2a81140
    const char * GetCivicType() const;
    // XP2 declaration 0x21eb6e0
    void SetCivicType(const char * civicType);
    const char * GetDistrictType() const;
    // XP2 declaration 0x21eb740
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2849c60
    const char * GetGovernmentSlotType() const;
    // XP2 declaration 0x21eb7a0
    void SetGovernmentSlotType(const char * governmentSlotType);
    const char * GetGovernmentTierType() const;
    // XP2 declaration 0x21eb810
    void SetGovernmentTierType(const char * governmentTierType);
    const char * GetImprovementType() const;
    // XP2 declaration 0x21eb880
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x1fcd100
    int32 GetNumItems() const;
    // XP2 declaration 0x2223790
    void SetNumItems(int32 numItems);
    // XP2 declaration 0x28499a0
    const char * GetRequirementSetId() const;
    // XP2 declaration 0x21eb8f0
    void SetRequirementSetId(const char * requirementSetId);
    // XP2 declaration 0x1fcd180
    bool IsRequiresResource() const;
    // XP2 declaration 0x22237a0
    void SetIsRequiresResource(bool requiresResource);
    const char * GetResourceType() const;
    // XP2 declaration 0x21eb960
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2b8e830
    const char * GetTechnologyType() const;
    // XP2 declaration 0x21eb9d0
    void SetTechnologyType(const char * technologyType);
    const char * GetTriggerDescription() const;
    // XP2 declaration 0x21eba40
    void SetTriggerDescription(const char * triggerDescription);
    int32 GetTriggerId() const;
    // XP2 declaration 0x22237c0
    void SetTriggerId(int32 triggerId);
    const char * GetTriggerLongDescription() const;
    // XP2 declaration 0x21eba60
    void SetTriggerLongDescription(const char * triggerLongDescription);
    const char * GetUnit1Type() const;
    // XP2 declaration 0x21eba80
    void SetUnit1Type(const char * unit1Type);
    const char * GetUnit2Type() const;
    // XP2 declaration 0x21ebaf0
    void SetUnit2Type(const char * unit2Type);
    // XP2 declaration 0x2849c50
    const GameCore::Definition::Civic * GetBoostingCivicReference() const;
    // XP2 declaration 0x2284280
    void SetBoostingCivicReference(const GameCore::Definition::Civic * boostingCivicReference);
    // XP2 declaration 0x1fccd20
    const GameCore::Definition::Technology * GetBoostingTechReference() const;
    // XP2 declaration 0x22842b0
    void SetBoostingTechReference(const GameCore::Definition::Technology * boostingTechReference);
    // XP2 declaration 0x1fccb90
    const GameCore::Definition::BoostName * GetBoostReference() const;
    // XP2 declaration 0x2284340
    void SetBoostReference(const GameCore::Definition::BoostName * boostReference);
    // XP2 declaration 0x1fccc50
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2284370
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x1fccdc0
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x22843a0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x1fccce0
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x22843d0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2849ca0
    const GameCore::Definition::GovernmentTier * GetGovernmentTierReference() const;
    // XP2 declaration 0x2284460
    void SetGovernmentTierReference(const GameCore::Definition::GovernmentTier * governmentTierReference);
    // XP2 declaration 0x1fccd00
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2284490
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x1fcd1b0
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x22844c0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x1fccd40
    const GameCore::Definition::Technology * GetTechnologyReference() const;
    // XP2 declaration 0x22844f0
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    // XP2 declaration 0x1fccca0
    const GameCore::Definition::Unit * GetUnit1Reference() const;
    // XP2 declaration 0x2284520
    void SetUnit1Reference(const GameCore::Definition::Unit * unit1Reference);
    // XP2 declaration 0x1fcccc0
    const GameCore::Definition::Unit * GetUnit2Reference() const;
    // XP2 declaration 0x2284550
    void SetUnit2Reference(const GameCore::Definition::Unit * unit2Reference);
    // XP2 declaration 0x231af20
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Boost; }

namespace GameCore::Definition {

class BoostCollectionBuilder {
public:
    // XP2 declaration 0x21ebb60
    static GameCore::Definition::Boost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ebf90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ebfa0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

inline int32 GameCore::Definition::Boost::GetNumItems() const {
    return m_NumItems;
}
inline void GameCore::Definition::Boost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Boost::SetBoost(int32 boost) {
    this->m_Boost = boost;
}
inline void GameCore::Definition::Boost::SetBoostID(int32 boostID) {
    this->m_BoostID = boostID;
}
inline void GameCore::Definition::Boost::SetNumItems(int32 numItems) {
    this->m_NumItems = numItems;
}
inline void GameCore::Definition::Boost::SetTriggerId(int32 triggerId) {
    this->m_TriggerId = triggerId;
}
inline int32 GameCore::Definition::Boost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Boost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Boost::GetBoost() const {
    return m_Boost;
}
namespace GameCore::Definition {
inline void Boost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace GameCore::Definition {
inline const char * Boost::GetCivicType() const {
    return m_CivicType.IsValid() ? m_CivicType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * Boost::GetGovernmentSlotType() const {
    return m_GovernmentSlotType.IsValid() ? m_GovernmentSlotType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * Boost::GetRequirementSetId() const {
    return m_RequirementSetId.IsValid() ? m_RequirementSetId.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline bool Boost::IsRequiresResource() const {
    return m_RequiresResource;
}
}
namespace GameCore::Definition {
inline void Boost::SetIsRequiresResource(bool requiresResource) {
    m_RequiresResource = requiresResource;
}
}
namespace GameCore::Definition {
inline const char * Boost::GetTechnologyType() const {
    return m_TechnologyType.IsValid() ? m_TechnologyType.Get().c_str() : nullptr;
}
}

namespace GameCore::Definition {
inline const Civic * Boost::GetBoostingCivicReference() const {
    return m_BoostingCivicReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetBoostingCivicReference(const Civic * boostingCivicReference) {
    m_BoostingCivicReference = boostingCivicReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetBoostingTechReference(const Technology * boostingTechReference) {
    m_BoostingTechReference = boostingTechReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetBoostReference(const BoostName * boostReference) {
    m_BoostReference = boostReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetBuildingReference(const Building * buildingReference) {
    m_BuildingReference = buildingReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetCivicReference(const Civic * civicReference) {
    m_CivicReference = civicReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetDistrictReference(const District * districtReference) {
    m_DistrictReference = districtReference;
}
}
namespace GameCore::Definition {
inline const GovernmentTier * Boost::GetGovernmentTierReference() const {
    return m_GovernmentTierReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetGovernmentTierReference(const GovernmentTier * governmentTierReference) {
    m_GovernmentTierReference = governmentTierReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetImprovementReference(const Improvement * improvementReference) {
    m_ImprovementReference = improvementReference;
}
}
namespace GameCore::Definition {
inline const Resource * Boost::GetResourceReference() const {
    return m_ResourceReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetResourceReference(const Resource * resourceReference) {
    m_ResourceReference = resourceReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetTechnologyReference(const Technology * technologyReference) {
    m_TechnologyReference = technologyReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetUnit1Reference(const Unit * unit1Reference) {
    m_Unit1Reference = unit1Reference;
}
}
namespace GameCore::Definition {
inline void Boost::SetUnit2Reference(const Unit * unit2Reference) {
    m_Unit2Reference = unit2Reference;
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fccd20
inline const Technology * Boost::GetBoostingTechReference() const {
    return m_BoostingTechReference;
}

// Linux XP2 RVA 0x1fccb90
inline const BoostName * Boost::GetBoostReference() const {
    return m_BoostReference;
}

// Linux XP2 RVA 0x1fccc50
inline const Building * Boost::GetBuildingReference() const {
    return m_BuildingReference;
}

// Linux XP2 RVA 0x1fccdc0
inline const Civic * Boost::GetCivicReference() const {
    return m_CivicReference;
}

// Linux XP2 RVA 0x1fccce0
inline const District * Boost::GetDistrictReference() const {
    return m_DistrictReference;
}

// Linux XP2 RVA 0x1fccd00
inline const Improvement * Boost::GetImprovementReference() const {
    return m_ImprovementReference;
}

// Linux XP2 RVA 0x1fccd40
inline const Technology * Boost::GetTechnologyReference() const {
    return m_TechnologyReference;
}

// Linux XP2 RVA 0x1fccca0
inline const Unit * Boost::GetUnit1Reference() const {
    return m_Unit1Reference;
}

// Linux XP2 RVA 0x1fcccc0
inline const Unit * Boost::GetUnit2Reference() const {
    return m_Unit2Reference;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21ebfd0
void ResolveReferences_BoostBoostReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & boost, const GameCore::Definition::BoostNameCollection & boostNameDefinitions);
// XP2 declaration 0x21ebfb0
void ResolveReferences_BoostBoostingCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & boost, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21ebfc0
void ResolveReferences_BoostBoostingTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & boost, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x21ebfe0
void ResolveReferences_BoostBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & boost, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x21ebff0
void ResolveReferences_BoostCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & boost, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21ec000
void ResolveReferences_BoostDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & boost, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x21ec010
void ResolveReferences_BoostGovernmentTierReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & boost, const GameCore::Definition::GovernmentTierCollection & governmentTierDefinitions);
// XP2 declaration 0x21ec020
void ResolveReferences_BoostImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & boost, const GameCore::Definition::ImprovementCollection & improvementDefinitions);
// XP2 declaration 0x21ec030
void ResolveReferences_BoostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & boost, const GameCore::Definition::ResourceCollection & resourceDefinitions);
// XP2 declaration 0x21ec040
void ResolveReferences_BoostTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & boost, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x21ec050
void ResolveReferences_BoostUnit1Reference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & boost, const GameCore::Definition::UnitCollection & unitDefinitions);
// XP2 declaration 0x21ec060
void ResolveReferences_BoostUnit2Reference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & boost, const GameCore::Definition::UnitCollection & unitDefinitions);

} // namespace GameCore::Definition
