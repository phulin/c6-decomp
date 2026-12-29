#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Era final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EraTypeHash;
    int32 m_ChronologyIndex;
    int32 m_EmbarkedUnitStrength;
    int32 m_EraCivicBackgroundTextureOffsetX;
    int32 m_EraTechBackgroundTextureOffsetX;
    int32 m_GreatPersonBaseCost;
    int32 m_WarmongerPoints;
    GameCore::Optional<int> m_TechTreeLayoutMethod;
    ::String::Basic m_EraType;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EraCivicBackgroundTexture;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EraTechBackgroundTexture;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_WarmongerLevelDescription;
    GameCore::Definition::BonusMinorStartingUnitReferenceCollection m_BonusMinorStartingUnitCollection;
    GameCore::Definition::CivicReferenceCollection m_CivicCollectionReference;
    GameCore::Definition::MajorStartingUnitReferenceCollection m_MajorStartingUnitCollection;
    GameCore::Definition::StartingBuildingReferenceCollection m_StartingBuildingCollection;
    GameCore::Definition::StartingBoostedCivicReferenceCollection m_StartingCivicBoostedCollection;
    GameCore::Definition::StartingCivicReferenceCollection m_StartingCivicCollection;
    GameCore::Definition::StartEraReferenceCollection m_StartingEraCollection;
    GameCore::Definition::StartingGovernmentReferenceCollection m_StartingGovernmentCollection;
    GameCore::Definition::StartingBoostedTechnologyReferenceCollection m_StartingTechnologyBoostedCollection;
    GameCore::Definition::TechnologyReferenceCollection m_TechCollectionReference;
public:
    // XP2 declaration 0x22320c0
    Era() = default;
    // XP2 declaration 0x227b7f0
    // XP2 declaration 0x227b8c0
    Era(const GameCore::Definition::Era &);
    Era(GameCore::Definition::Era &&);
    GameCore::Definition::Era & operator=(const GameCore::Definition::Era &);
    GameCore::Definition::Era & operator=(GameCore::Definition::Era &&);
    // XP2 declaration 0x22841e0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2232220
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2059240
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c8490
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21df1a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e2c20
    const char * GetTypeName() const;
    // XP2 declaration 0x20368d0
    int32 GetChronologyIndex() const;
    // XP2 declaration 0x2232230
    void SetChronologyIndex(int32 chronologyIndex);
    const char * GetDescription() const;
    // XP2 declaration 0x21f7a10
    void SetDescription(const char * description);
    // XP2 declaration 0x2c2c4c0
    int32 GetEmbarkedUnitStrength() const;
    // XP2 declaration 0x2232240
    void SetEmbarkedUnitStrength(int32 embarkedUnitStrength);
    const char * GetEraCivicBackgroundTexture() const;
    // XP2 declaration 0x21f7a70
    void SetEraCivicBackgroundTexture(const char * eraCivicBackgroundTexture);
    int32 GetEraCivicBackgroundTextureOffsetX() const;
    // XP2 declaration 0x2232250
    void SetEraCivicBackgroundTextureOffsetX(int32 eraCivicBackgroundTextureOffsetX);
    const char * GetEraTechBackgroundTexture() const;
    // XP2 declaration 0x21f7ad0
    void SetEraTechBackgroundTexture(const char * eraTechBackgroundTexture);
    int32 GetEraTechBackgroundTextureOffsetX() const;
    // XP2 declaration 0x2232260
    void SetEraTechBackgroundTextureOffsetX(int32 eraTechBackgroundTextureOffsetX);
    // XP2 declaration 0x21e3c50
    const char * GetEraType() const;
    // XP2 declaration 0x24226e0
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x21f7b30
    void SetEraType(const char * eraType);
    // XP2 declaration 0x29d4280
    int32 GetGreatPersonBaseCost() const;
    // XP2 declaration 0x2232270
    void SetGreatPersonBaseCost(int32 greatPersonBaseCost);
    // XP2 declaration 0x278e9d0
    const char * GetName() const;
    // XP2 declaration 0x21f7b70
    void SetName(const char * name);
    GameCore::Optional<int> GetTechTreeLayoutMethod() const;
    // XP2 declaration 0x2232280
    void SetTechTreeLayoutMethod(const GameCore::Optional<int> & techTreeLayoutMethod);
    // XP2 declaration 0x2bf1ea0
    const char * GetWarmongerLevelDescription() const;
    // XP2 declaration 0x21f7b90
    void SetWarmongerLevelDescription(const char * warmongerLevelDescription);
    // XP2 declaration 0x28e1270
    int32 GetWarmongerPoints() const;
    // XP2 declaration 0x2232290
    void SetWarmongerPoints(int32 warmongerPoints);
    // XP2 declaration 0x2b2c3c0
    const GameCore::Definition::BonusMinorStartingUnitReferenceCollection & GetBonusMinorStartingUnitCollection() const;
    // XP2 declaration 0x2290f30
    void SetBonusMinorStartingUnitCollection(GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
    // XP2 declaration 0x20e0130
    const GameCore::Definition::CivicReferenceCollection & GetCivicCollectionReference() const;
    // XP2 declaration 0x2291250
    void SetCivicCollectionReference(GameCore::Definition::CivicReferenceCollection && civicCollectionReference);
    // XP2 declaration 0x2b2c2e0
    const GameCore::Definition::MajorStartingUnitReferenceCollection & GetMajorStartingUnitCollection() const;
    // XP2 declaration 0x22915d0
    void SetMajorStartingUnitCollection(GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
    // XP2 declaration 0x2b2c640
    const GameCore::Definition::StartingBuildingReferenceCollection & GetStartingBuildingCollection() const;
    // XP2 declaration 0x2291690
    void SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
    // XP2 declaration 0x2b2c510
    const GameCore::Definition::StartingBoostedCivicReferenceCollection & GetStartingCivicBoostedCollection() const;
    // XP2 declaration 0x2291980
    void SetStartingCivicBoostedCollection(GameCore::Definition::StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection);
    // XP2 declaration 0x2b2c4c0
    const GameCore::Definition::StartingCivicReferenceCollection & GetStartingCivicCollection() const;
    // XP2 declaration 0x2291a40
    void SetStartingCivicCollection(GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
    const GameCore::Definition::StartEraReferenceCollection & GetStartingEraCollection() const;
    // XP2 declaration 0x2291d30
    void SetStartingEraCollection(GameCore::Definition::StartEraReferenceCollection && startingEraCollection);
    // XP2 declaration 0x2b2c470
    const GameCore::Definition::StartingGovernmentReferenceCollection & GetStartingGovernmentCollection() const;
    // XP2 declaration 0x22920b0
    void SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
    // XP2 declaration 0x2b2c550
    const GameCore::Definition::StartingBoostedTechnologyReferenceCollection & GetStartingTechnologyBoostedCollection() const;
    // XP2 declaration 0x2292430
    void SetStartingTechnologyBoostedCollection(GameCore::Definition::StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection);
    // XP2 declaration 0x20dfcd0
    const GameCore::Definition::TechnologyReferenceCollection & GetTechCollectionReference() const;
    // XP2 declaration 0x2292750
    void SetTechCollectionReference(GameCore::Definition::TechnologyReferenceCollection && techCollectionReference);
    // XP2 declaration 0x231bda0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }

namespace GameCore::Definition {

class EraCollectionBuilder {
public:
    // XP2 declaration 0x21f7bf0
    static GameCore::Definition::Era * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f7e80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f7e90
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x20368d0
inline int32 Era::GetChronologyIndex() const {
    return m_ChronologyIndex;
}

// Linux XP2 RVA 0x2059240
inline uint32 Era::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20dfcd0
inline const TechnologyReferenceCollection & Era::GetTechCollectionReference() const {
    return m_TechCollectionReference;
}

// Linux XP2 RVA 0x20e0130
inline const CivicReferenceCollection & Era::GetCivicCollectionReference() const {
    return m_CivicCollectionReference;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::Era::GetTypeHash() const {
    return m_EraTypeHash;
}
inline void GameCore::Definition::Era::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Era::SetChronologyIndex(int32 chronologyIndex) {
    this->m_ChronologyIndex = chronologyIndex;
}
inline void GameCore::Definition::Era::SetEmbarkedUnitStrength(int32 embarkedUnitStrength) {
    this->m_EmbarkedUnitStrength = embarkedUnitStrength;
}
inline void GameCore::Definition::Era::SetEraCivicBackgroundTextureOffsetX(int32 eraCivicBackgroundTextureOffsetX) {
    this->m_EraCivicBackgroundTextureOffsetX = eraCivicBackgroundTextureOffsetX;
}
inline void GameCore::Definition::Era::SetEraTechBackgroundTextureOffsetX(int32 eraTechBackgroundTextureOffsetX) {
    this->m_EraTechBackgroundTextureOffsetX = eraTechBackgroundTextureOffsetX;
}
inline void GameCore::Definition::Era::SetGreatPersonBaseCost(int32 greatPersonBaseCost) {
    this->m_GreatPersonBaseCost = greatPersonBaseCost;
}
inline void GameCore::Definition::Era::SetWarmongerPoints(int32 warmongerPoints) {
    this->m_WarmongerPoints = warmongerPoints;
}
inline int32 GameCore::Definition::Era::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Era::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Era::GetWarmongerPoints() const {
    return m_WarmongerPoints;
}
inline int32 GameCore::Definition::Era::GetGreatPersonBaseCost() const {
    return m_GreatPersonBaseCost;
}
inline int32 GameCore::Definition::Era::GetEmbarkedUnitStrength() const {
    return m_EmbarkedUnitStrength;
}
namespace GameCore::Definition {
inline const char * Era::GetTypeName() const { return m_EraType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Era::GetEraType() const {
    return m_EraType.c_str();
}
}

namespace GameCore::Definition {
inline void Era::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Era::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * Era::GetWarmongerLevelDescription() const {
    return m_WarmongerLevelDescription.IsValid() ? m_WarmongerLevelDescription.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline void Era::SetTechTreeLayoutMethod(const GameCore::Optional<int> & techTreeLayoutMethod) {
    m_TechTreeLayoutMethod = techTreeLayoutMethod;
}
}
namespace GameCore::Definition {
inline const BonusMinorStartingUnitReferenceCollection & Era::GetBonusMinorStartingUnitCollection() const {
    return m_BonusMinorStartingUnitCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetBonusMinorStartingUnitCollection(BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    m_BonusMinorStartingUnitCollection = std::move(bonusMinorStartingUnitCollection);
}
}
namespace GameCore::Definition {
inline void Era::SetCivicCollectionReference(CivicReferenceCollection && civicCollectionReference) {
    m_CivicCollectionReference = std::move(civicCollectionReference);
}
}
namespace GameCore::Definition {
inline const MajorStartingUnitReferenceCollection & Era::GetMajorStartingUnitCollection() const {
    return m_MajorStartingUnitCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetMajorStartingUnitCollection(MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    m_MajorStartingUnitCollection = std::move(majorStartingUnitCollection);
}
}
namespace GameCore::Definition {
inline const StartingBuildingReferenceCollection & Era::GetStartingBuildingCollection() const {
    return m_StartingBuildingCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetStartingBuildingCollection(StartingBuildingReferenceCollection && startingBuildingCollection) {
    m_StartingBuildingCollection = std::move(startingBuildingCollection);
}
}
namespace GameCore::Definition {
inline const StartingBoostedCivicReferenceCollection & Era::GetStartingCivicBoostedCollection() const {
    return m_StartingCivicBoostedCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetStartingCivicBoostedCollection(StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection) {
    m_StartingCivicBoostedCollection = std::move(startingCivicBoostedCollection);
}
}
namespace GameCore::Definition {
inline const StartingCivicReferenceCollection & Era::GetStartingCivicCollection() const {
    return m_StartingCivicCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetStartingCivicCollection(StartingCivicReferenceCollection && startingCivicCollection) {
    m_StartingCivicCollection = std::move(startingCivicCollection);
}
}
namespace GameCore::Definition {
inline void Era::SetStartingEraCollection(StartEraReferenceCollection && startingEraCollection) {
    m_StartingEraCollection = std::move(startingEraCollection);
}
}
namespace GameCore::Definition {
inline const StartingGovernmentReferenceCollection & Era::GetStartingGovernmentCollection() const {
    return m_StartingGovernmentCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetStartingGovernmentCollection(StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    m_StartingGovernmentCollection = std::move(startingGovernmentCollection);
}
}
namespace GameCore::Definition {
inline const StartingBoostedTechnologyReferenceCollection & Era::GetStartingTechnologyBoostedCollection() const {
    return m_StartingTechnologyBoostedCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetStartingTechnologyBoostedCollection(StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection) {
    m_StartingTechnologyBoostedCollection = std::move(startingTechnologyBoostedCollection);
}
}
namespace GameCore::Definition {
inline void Era::SetTechCollectionReference(TechnologyReferenceCollection && techCollectionReference) {
    m_TechCollectionReference = std::move(techCollectionReference);
}
}

// Linux XP2 RVA 0x24226e0
inline uint32 GameCore::Definition::Era::GetEraTypeHash() const {
    return m_EraTypeHash;
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21f7ea0
void ResolveReferences_EraBonusMinorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & era, const GameCore::Definition::BonusMinorStartingUnitCollection & bonusMinorStartingUnitDefinitions);
// XP2 declaration 0x21f7eb0
void ResolveReferences_EraCivicCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & era, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21f7ec0
void ResolveReferences_EraMajorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & era, const GameCore::Definition::MajorStartingUnitCollection & majorStartingUnitDefinitions);
// XP2 declaration 0x21f7ed0
void ResolveReferences_EraStartingBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & era, const GameCore::Definition::StartingBuildingCollection & startingBuildingDefinitions);
// XP2 declaration 0x21f7ee0
void ResolveReferences_EraStartingCivicBoostedCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & era, const GameCore::Definition::StartingBoostedCivicCollection & startingBoostedCivicDefinitions);
// XP2 declaration 0x21f7ef0
void ResolveReferences_EraStartingCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & era, const GameCore::Definition::StartingCivicCollection & startingCivicDefinitions);
// XP2 declaration 0x21f7f00
void ResolveReferences_EraStartingEraCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & era, const GameCore::Definition::StartEraCollection & startEraDefinitions);
// XP2 declaration 0x21f7f10
void ResolveReferences_EraStartingGovernmentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & era, const GameCore::Definition::StartingGovernmentCollection & startingGovernmentDefinitions);
// XP2 declaration 0x21f7f20
void ResolveReferences_EraStartingTechnologyBoostedCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & era, const GameCore::Definition::StartingBoostedTechnologyCollection & startingBoostedTechnologyDefinitions);
// XP2 declaration 0x21f7f30
void ResolveReferences_EraTechCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & era, const GameCore::Definition::TechnologyCollection & technologyDefinitions);

} // namespace GameCore::Definition
