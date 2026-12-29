#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

} // namespace GameCore::Definition
