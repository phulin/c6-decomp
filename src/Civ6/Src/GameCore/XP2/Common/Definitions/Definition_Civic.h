#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Civic final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivicTypeHash;
    int32 m_Cost;
    GameCore::Optional<int> m_UITreeRow;
    ::String::Basic m_CivicType;
    ::String::Basic m_EraType;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdvisorType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EmbarkUnitType;
    bool m_BarbarianFree : 1;
    bool m_EmbarkAll : 1;
    bool m_Repeatable : 1;
    GameCore::Definition::BoostReferenceCollection m_BoostCollectionRef;
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollectionReference;
    GameCore::Definition::DistrictReferenceCollection m_DistrictCollectionReference;
    const GameCore::Definition::Era * m_EraReference;
    GameCore::Definition::GovernmentReferenceCollection m_GovernmentCollection;
    GameCore::Definition::Improvement_TourismReferenceCollection m_ImprovementTourismCollection;
    GameCore::Definition::UnitReferenceCollection m_MandatoryObsoleteCivicCollection;
    GameCore::Definition::UnitReferenceCollection m_ObsoleteCivicCollection;
    GameCore::Definition::PolicyReferenceCollection m_PolicyCollection;
    GameCore::Definition::CivicPrereqReferenceCollection m_PrereqCivicCollection;
    GameCore::Definition::StartingCivicReferenceCollection m_StartingCivicCollection;
    GameCore::Definition::UnitReferenceCollection m_UnitCollection;
public:
    // XP2 declaration 0x2228540
    Civic() = default;
    // XP2 declaration 0x22799e0
    // XP2 declaration 0x2279ac0
    Civic(const GameCore::Definition::Civic &);
    Civic(GameCore::Definition::Civic &&);
    GameCore::Definition::Civic & operator=(const GameCore::Definition::Civic &);
    GameCore::Definition::Civic & operator=(GameCore::Definition::Civic &&);
    // XP2 declaration 0x210bf90
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22286a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fccdd0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b5ec0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20172a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b2a0
    const char * GetTypeName() const;
    const char * GetAdvisorType() const;
    // XP2 declaration 0x21ef140
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x2832d40
    bool IsBarbarianFree() const;
    // XP2 declaration 0x22286b0
    void SetIsBarbarianFree(bool barbarianFree);
    // XP2 declaration 0x1fcebc0
    const char * GetCivicType() const;
    // XP2 declaration 0x297acd0
    uint32 GetCivicTypeHash() const;
    // XP2 declaration 0x21ef1a0
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x20a0e60
    int32 GetCost() const;
    // XP2 declaration 0x22286c0
    void SetCost(int32 cost);
    const char * GetDescription() const;
    // XP2 declaration 0x21ef1e0
    void SetDescription(const char * description);
    // XP2 declaration 0x2baaa90
    bool IsEmbarkAll() const;
    // XP2 declaration 0x22286d0
    void SetIsEmbarkAll(bool embarkAll);
    // XP2 declaration 0x2baaaa0
    const char * GetEmbarkUnitType() const;
    // XP2 declaration 0x21ef240
    void SetEmbarkUnitType(const char * embarkUnitType);
    // XP2 declaration 0x21e3a60
    const char * GetEraType() const;
    // XP2 declaration 0x21ef2a0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x21e3a50
    const char * GetName() const;
    // XP2 declaration 0x21ef2c0
    void SetName(const char * name);
    // XP2 declaration 0x2035480
    bool IsRepeatable() const;
    // XP2 declaration 0x22286e0
    void SetIsRepeatable(bool repeatable);
    GameCore::Optional<int> GetUITreeRow() const;
    // XP2 declaration 0x22286f0
    void SetUITreeRow(const GameCore::Optional<int> & uITreeRow);
    // XP2 declaration 0x1fcc9f0
    const GameCore::Definition::BoostReferenceCollection & GetBoostCollectionRef() const;
    // XP2 declaration 0x2288020
    void SetBoostCollectionRef(GameCore::Definition::BoostReferenceCollection && boostCollectionRef);
    // XP2 declaration 0x21d5620
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollectionReference() const;
    // XP2 declaration 0x22880e0
    void SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
    // XP2 declaration 0x21d5630
    const GameCore::Definition::DistrictReferenceCollection & GetDistrictCollectionReference() const;
    // XP2 declaration 0x2288370
    void SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
    // XP2 declaration 0x20de400
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2288430
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x20363d0
    const GameCore::Definition::GovernmentReferenceCollection & GetGovernmentCollection() const;
    // XP2 declaration 0x2288720
    void SetGovernmentCollection(GameCore::Definition::GovernmentReferenceCollection && governmentCollection);
    const GameCore::Definition::Improvement_TourismReferenceCollection & GetImprovementTourismCollection() const;
    // XP2 declaration 0x2288aa0
    void SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
    const GameCore::Definition::UnitReferenceCollection & GetMandatoryObsoleteCivicCollection() const;
    // XP2 declaration 0x2288b60
    void SetMandatoryObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteCivicCollection);
    const GameCore::Definition::UnitReferenceCollection & GetObsoleteCivicCollection() const;
    // XP2 declaration 0x2288b90
    void SetObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && obsoleteCivicCollection);
    // XP2 declaration 0x2036490
    const GameCore::Definition::PolicyReferenceCollection & GetPolicyCollection() const;
    // XP2 declaration 0x2288e20
    void SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection);
    // XP2 declaration 0x25200d0
    const GameCore::Definition::CivicPrereqReferenceCollection & GetPrereqCivicCollection() const;
    // XP2 declaration 0x22891a0
    void SetPrereqCivicCollection(GameCore::Definition::CivicPrereqReferenceCollection && prereqCivicCollection);
    const GameCore::Definition::StartingCivicReferenceCollection & GetStartingCivicCollection() const;
    // XP2 declaration 0x2289520
    void SetStartingCivicCollection(GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
    // XP2 declaration 0x21d55d0
    const GameCore::Definition::UnitReferenceCollection & GetUnitCollection() const;
    // XP2 declaration 0x22895e0
    void SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection);
    // XP2 declaration 0x231b270
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }

namespace GameCore::Definition {

class CivicCollectionBuilder {
public:
    // XP2 declaration 0x21ef2e0
    static GameCore::Definition::Civic * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ef520
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef530
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x1fccdd0
inline uint32 Civic::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20172a0
inline uint32 Civic::GetTypeHash() const {
    return m_CivicTypeHash;
}

// Linux XP2 RVA 0x20a0e60
inline int32 Civic::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x297acd0
inline uint32 Civic::GetCivicTypeHash() const {
    return m_CivicTypeHash;
}

// Linux XP2 RVA 0x25200d0
inline const CivicPrereqReferenceCollection & Civic::GetPrereqCivicCollection() const {
    return m_PrereqCivicCollection;
}

// Linux XP2 RVA 0x1fcc9f0
inline const BoostReferenceCollection & Civic::GetBoostCollectionRef() const {
    return m_BoostCollectionRef;
}

// Linux XP2 RVA 0x20de400
inline const Era * Civic::GetEraReference() const {
    return m_EraReference;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
inline int32 GameCore::Definition::Civic::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Civic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Civic::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::Civic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::GovernmentReferenceCollection & Civic::GetGovernmentCollection() const {
    return m_GovernmentCollection;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::PolicyReferenceCollection & Civic::GetPolicyCollection() const {
    return m_PolicyCollection;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::UnitReferenceCollection & Civic::GetUnitCollection() const {
    return m_UnitCollection;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::BuildingReferenceCollection & Civic::GetBuildingCollectionReference() const {
    return m_BuildingCollectionReference;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::DistrictReferenceCollection & Civic::GetDistrictCollectionReference() const {
    return m_DistrictCollectionReference;
}
}
namespace GameCore::Definition {
inline void Civic::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Civic::GetTypeName() const {
    return m_CivicType.c_str();
}
}
namespace GameCore::Definition {
inline bool Civic::IsBarbarianFree() const {
    return m_BarbarianFree;
}
}
namespace GameCore::Definition {
inline void Civic::SetIsBarbarianFree(bool barbarianFree) {
    m_BarbarianFree = barbarianFree;
}
}
namespace GameCore::Definition {
inline const char * Civic::GetCivicType() const {
    return m_CivicType.c_str();
}
}

namespace GameCore::Definition {
inline bool Civic::IsEmbarkAll() const {
    return m_EmbarkAll;
}
}
namespace GameCore::Definition {
inline void Civic::SetIsEmbarkAll(bool embarkAll) {
    m_EmbarkAll = embarkAll;
}
}
namespace GameCore::Definition {
inline const char * Civic::GetEmbarkUnitType() const {
    return m_EmbarkUnitType.IsValid() ? m_EmbarkUnitType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * Civic::GetEraType() const {
    return m_EraType.c_str();
}
}

namespace GameCore::Definition {
inline const char * Civic::GetName() const {
    return m_Name.c_str();
}
}

namespace GameCore::Definition {
inline bool Civic::IsRepeatable() const {
    return m_Repeatable;
}
}
namespace GameCore::Definition {
inline void Civic::SetIsRepeatable(bool repeatable) {
    m_Repeatable = repeatable;
}
}
namespace GameCore::Definition {
inline void Civic::SetUITreeRow(const GameCore::Optional<int> & uITreeRow) {
    m_UITreeRow = uITreeRow;
}
}
namespace GameCore::Definition {
inline void Civic::SetBoostCollectionRef(BoostReferenceCollection && boostCollectionRef) {
    m_BoostCollectionRef = std::move(boostCollectionRef);
}
}
namespace GameCore::Definition {
inline void Civic::SetBuildingCollectionReference(BuildingReferenceCollection && buildingCollectionReference) {
    m_BuildingCollectionReference = std::move(buildingCollectionReference);
}
}
namespace GameCore::Definition {
inline void Civic::SetDistrictCollectionReference(DistrictReferenceCollection && districtCollectionReference) {
    m_DistrictCollectionReference = std::move(districtCollectionReference);
}
}
namespace GameCore::Definition {
inline void Civic::SetEraReference(const Era * eraReference) {
    m_EraReference = eraReference;
}
}
namespace GameCore::Definition {
inline void Civic::SetGovernmentCollection(GovernmentReferenceCollection && governmentCollection) {
    m_GovernmentCollection = std::move(governmentCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetImprovementTourismCollection(Improvement_TourismReferenceCollection && improvementTourismCollection) {
    m_ImprovementTourismCollection = std::move(improvementTourismCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetMandatoryObsoleteCivicCollection(UnitReferenceCollection && mandatoryObsoleteCivicCollection) {
    m_MandatoryObsoleteCivicCollection = std::move(mandatoryObsoleteCivicCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetObsoleteCivicCollection(UnitReferenceCollection && obsoleteCivicCollection) {
    m_ObsoleteCivicCollection = std::move(obsoleteCivicCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetPolicyCollection(PolicyReferenceCollection && policyCollection) {
    m_PolicyCollection = std::move(policyCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetPrereqCivicCollection(CivicPrereqReferenceCollection && prereqCivicCollection) {
    m_PrereqCivicCollection = std::move(prereqCivicCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetStartingCivicCollection(StartingCivicReferenceCollection && startingCivicCollection) {
    m_StartingCivicCollection = std::move(startingCivicCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetUnitCollection(UnitReferenceCollection && unitCollection) {
    m_UnitCollection = std::move(unitCollection);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21ef540
void ResolveReferences_CivicBoostCollectionRef(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & civic, const GameCore::Definition::BoostCollection & boostDefinitions);
// XP2 declaration 0x21ef550
void ResolveReferences_CivicBuildingCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & civic, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x21ef560
void ResolveReferences_CivicDistrictCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & civic, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x21ef570
void ResolveReferences_CivicEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & civic, const GameCore::Definition::EraCollection & eraDefinitions);
// XP2 declaration 0x21ef580
void ResolveReferences_CivicGovernmentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & civic, const GameCore::Definition::GovernmentCollection & governmentDefinitions);
// XP2 declaration 0x21ef590
void ResolveReferences_CivicImprovementTourismCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & civic, const GameCore::Definition::Improvement_TourismCollection & improvement_TourismDefinitions);
// XP2 declaration 0x21ef5a0
void ResolveReferences_CivicMandatoryObsoleteCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & civic, const GameCore::Definition::UnitCollection & unitDefinitions);
// XP2 declaration 0x21ef5b0
void ResolveReferences_CivicObsoleteCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & civic, const GameCore::Definition::UnitCollection & unitDefinitions);
// XP2 declaration 0x21ef5c0
void ResolveReferences_CivicPolicyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & civic, const GameCore::Definition::PolicyCollection & policyDefinitions);
// XP2 declaration 0x21ef5d0
void ResolveReferences_CivicPrereqCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & civic, const GameCore::Definition::CivicPrereqCollection & civicPrereqDefinitions);
// XP2 declaration 0x21ef5e0
void ResolveReferences_CivicStartingCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & civic, const GameCore::Definition::StartingCivicCollection & startingCivicDefinitions);
// XP2 declaration 0x21ef5f0
void ResolveReferences_CivicUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & civic, const GameCore::Definition::UnitCollection & unitDefinitions);

} // namespace GameCore::Definition
