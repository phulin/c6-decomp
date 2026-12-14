#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GreatWork : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x20591c0
    const GameCore::Definition::GreatPersonIndividual * GetGreatPersonReference() const;
    // XP2 declaration 0x21fd440
    void SetAudio(const char * audio);
    // XP2 declaration 0x21fd4a0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x21fd500
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    // XP2 declaration 0x21fd560
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    // XP2 declaration 0x21fd5a0
    void SetGreatWorkType(const char * greatWorkType);
    // XP2 declaration 0x21fd5e0
    void SetImage(const char * image);
    // XP2 declaration 0x21fd640
    void SetName(const char * name);
    // XP2 declaration 0x21fd660
    void SetQuote(const char * quote);
    // XP2 declaration 0x2238860
    GreatWork();
    // XP2 declaration 0x22389a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22389b0
    void SetTourism(int32_t tourism);
    // XP2 declaration 0x227cdb0
    // XP2 declaration 0x227ce30
    virtual ~GreatWork();
    // XP2 declaration 0x2296140
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2296460
    void SetBuildingCollection(GameCore::Definition::BuildingReferenceCollection && buildingCollection);
    // XP2 declaration 0x2296490
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x22964c0
    void SetGreatPersonReference(const GameCore::Definition::GreatPersonIndividual * greatPersonReference);
    // XP2 declaration 0x22964f0
    void SetGreatWorkObjectReference(const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference);
    // XP2 declaration 0x22967e0
    void SetYieldChanges(GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x22d8840
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c740
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x242fb70
    const char * GetGreatWorkType() const;
    // XP2 declaration 0x26d7520
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollection() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GreatWorkObjectTypeHash;  // 0x18
    uint32_t m_GreatWorkTypeHash;  // 0x1c
    int32_t m_Tourism;  // 0x20
    String::Basic m_GreatWorkObjectType;  // 0x28
    String::Basic m_GreatWorkType;  // 0x30
    String::Basic m_Name;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Audio;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EraType;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_GreatPersonIndividualType;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Image;  // 0x70
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Quote;  // 0x80
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollection;  // 0x90
    const GameCore::Definition::Era * m_EraReference;  // 0xa8
    const GameCore::Definition::GreatPersonIndividual * m_GreatPersonReference;  // 0xb0
    const GameCore::Definition::GreatWorkObjectType * m_GreatWorkObjectReference;  // 0xb8
    GameCore::Definition::GreatWork_YieldChangeReferenceCollection m_YieldChanges;  // 0xc0
};

} // namespace xp2::GameCore::Definition
