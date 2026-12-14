#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Era : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21e3c50
    const char * GetEraType() const;
    // XP2 declaration 0x21f7a10
    void SetDescription(const char * description);
    // XP2 declaration 0x21f7a70
    void SetEraCivicBackgroundTexture(const char * eraCivicBackgroundTexture);
    // XP2 declaration 0x21f7ad0
    void SetEraTechBackgroundTexture(const char * eraTechBackgroundTexture);
    // XP2 declaration 0x21f7b30
    void SetEraType(const char * eraType);
    // XP2 declaration 0x21f7b70
    void SetName(const char * name);
    // XP2 declaration 0x21f7b90
    void SetWarmongerLevelDescription(const char * warmongerLevelDescription);
    // XP2 declaration 0x22320c0
    Era();
    // XP2 declaration 0x2232220
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2232230
    void SetChronologyIndex(int32_t chronologyIndex);
    // XP2 declaration 0x2232240
    void SetEmbarkedUnitStrength(int32_t embarkedUnitStrength);
    // XP2 declaration 0x2232250
    void SetEraCivicBackgroundTextureOffsetX(int32_t eraCivicBackgroundTextureOffsetX);
    // XP2 declaration 0x2232260
    void SetEraTechBackgroundTextureOffsetX(int32_t eraTechBackgroundTextureOffsetX);
    // XP2 declaration 0x2232270
    void SetGreatPersonBaseCost(int32_t greatPersonBaseCost);
    // XP2 declaration 0x2232280
    // DWARF: void SetTechTreeLayoutMethod(const GameCore::Optional<int> & techTreeLayoutMethod);
    void SetTechTreeLayoutMethod(const xp2::Type<"GameCore::Optional<int>"> & techTreeLayoutMethod);
    // XP2 declaration 0x2232290
    void SetWarmongerPoints(int32_t warmongerPoints);
    // XP2 declaration 0x227b7f0
    // XP2 declaration 0x227b8c0
    virtual ~Era();
    // XP2 declaration 0x22841e0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2290f30
    void SetBonusMinorStartingUnitCollection(GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
    // XP2 declaration 0x2291250
    void SetCivicCollectionReference(GameCore::Definition::CivicReferenceCollection && civicCollectionReference);
    // XP2 declaration 0x22915d0
    void SetMajorStartingUnitCollection(GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
    // XP2 declaration 0x2291690
    void SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
    // XP2 declaration 0x2291980
    void SetStartingCivicBoostedCollection(GameCore::Definition::StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection);
    // XP2 declaration 0x2291a40
    void SetStartingCivicCollection(GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
    // XP2 declaration 0x2291d30
    void SetStartingEraCollection(GameCore::Definition::StartEraReferenceCollection && startingEraCollection);
    // XP2 declaration 0x22920b0
    void SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
    // XP2 declaration 0x2292430
    void SetStartingTechnologyBoostedCollection(GameCore::Definition::StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection);
    // XP2 declaration 0x2292750
    void SetTechCollectionReference(GameCore::Definition::TechnologyReferenceCollection && techCollectionReference);
    // XP2 declaration 0x22c8490
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bda0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2bf1ea0
    const char * GetWarmongerLevelDescription() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_EraTypeHash;  // 0x18
    int32_t m_ChronologyIndex;  // 0x1c
    int32_t m_EmbarkedUnitStrength;  // 0x20
    int32_t m_EraCivicBackgroundTextureOffsetX;  // 0x24
    int32_t m_EraTechBackgroundTextureOffsetX;  // 0x28
    int32_t m_GreatPersonBaseCost;  // 0x2c
    int32_t m_WarmongerPoints;  // 0x30
    xp2::Type<"GameCore::Optional<int>"> m_TechTreeLayoutMethod;  // 0x34
    String::Basic m_EraType;  // 0x40
    String::Basic m_Name;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EraCivicBackgroundTexture;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EraTechBackgroundTexture;  // 0x70
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_WarmongerLevelDescription;  // 0x80
    GameCore::Definition::BonusMinorStartingUnitReferenceCollection m_BonusMinorStartingUnitCollection;  // 0x90
    GameCore::Definition::CivicReferenceCollection m_CivicCollectionReference;  // 0xa8
    GameCore::Definition::MajorStartingUnitReferenceCollection m_MajorStartingUnitCollection;  // 0xc0
    GameCore::Definition::StartingBuildingReferenceCollection m_StartingBuildingCollection;  // 0xd8
    GameCore::Definition::StartingBoostedCivicReferenceCollection m_StartingCivicBoostedCollection;  // 0xf0
    GameCore::Definition::StartingCivicReferenceCollection m_StartingCivicCollection;  // 0x108
    GameCore::Definition::StartEraReferenceCollection m_StartingEraCollection;  // 0x120
    GameCore::Definition::StartingGovernmentReferenceCollection m_StartingGovernmentCollection;  // 0x138
    GameCore::Definition::StartingBoostedTechnologyReferenceCollection m_StartingTechnologyBoostedCollection;  // 0x150
    GameCore::Definition::TechnologyReferenceCollection m_TechCollectionReference;  // 0x168
};

} // namespace xp2::GameCore::Definition
