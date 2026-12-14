#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Boost : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21eb5a0
    void SetBoostClass(const char * boostClass);
    // XP2 declaration 0x21eb5c0
    void SetBoostingCivicType(const char * boostingCivicType);
    // XP2 declaration 0x21eb620
    void SetBoostingTechType(const char * boostingTechType);
    // XP2 declaration 0x21eb680
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21eb6e0
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x21eb740
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21eb7a0
    void SetGovernmentSlotType(const char * governmentSlotType);
    // XP2 declaration 0x21eb810
    void SetGovernmentTierType(const char * governmentTierType);
    // XP2 declaration 0x21eb880
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x21eb8f0
    void SetRequirementSetId(const char * requirementSetId);
    // XP2 declaration 0x21eb960
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x21eb9d0
    void SetTechnologyType(const char * technologyType);
    // XP2 declaration 0x21eba40
    void SetTriggerDescription(const char * triggerDescription);
    // XP2 declaration 0x21eba60
    void SetTriggerLongDescription(const char * triggerLongDescription);
    // XP2 declaration 0x21eba80
    void SetUnit1Type(const char * unit1Type);
    // XP2 declaration 0x21ebaf0
    void SetUnit2Type(const char * unit2Type);
    // XP2 declaration 0x2223520
    Boost();
    // XP2 declaration 0x2223760
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2223770
    void SetBoost(int32_t boost);
    // XP2 declaration 0x2223780
    void SetBoostID(int32_t boostID);
    // XP2 declaration 0x2223790
    void SetNumItems(int32_t numItems);
    // XP2 declaration 0x22237a0
    void SetIsRequiresResource(bool requiresResource);
    // XP2 declaration 0x22237c0
    void SetTriggerId(int32_t triggerId);
    // XP2 declaration 0x2278cd0
    // XP2 declaration 0x2278da0
    virtual ~Boost();
    // XP2 declaration 0x2284260
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2284280
    void SetBoostingCivicReference(const GameCore::Definition::Civic * boostingCivicReference);
    // XP2 declaration 0x22842b0
    void SetBoostingTechReference(const GameCore::Definition::Technology * boostingTechReference);
    // XP2 declaration 0x2284340
    void SetBoostReference(const GameCore::Definition::BoostName * boostReference);
    // XP2 declaration 0x2284370
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x22843a0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x22843d0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2284460
    void SetGovernmentTierReference(const GameCore::Definition::GovernmentTier * governmentTierReference);
    // XP2 declaration 0x2284490
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x22844c0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x22844f0
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    // XP2 declaration 0x2284520
    void SetUnit1Reference(const GameCore::Definition::Unit * unit1Reference);
    // XP2 declaration 0x2284550
    void SetUnit2Reference(const GameCore::Definition::Unit * unit2Reference);
    // XP2 declaration 0x22afba0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231af20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2849c60
    const char * GetGovernmentSlotType() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_Boost;  // 0x18
    int32_t m_BoostID;  // 0x1c
    int32_t m_NumItems;  // 0x20
    int32_t m_TriggerId;  // 0x24
    String::Basic m_BoostClass;  // 0x28
    String::Basic m_TriggerDescription;  // 0x30
    String::Basic m_TriggerLongDescription;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_BoostingCivicType;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_BoostingTechType;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_BuildingType;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_CivicType;  // 0x70
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_DistrictType;  // 0x80
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_GovernmentSlotType;  // 0x90
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_GovernmentTierType;  // 0xa0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ImprovementType;  // 0xb0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_RequirementSetId;  // 0xc0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ResourceType;  // 0xd0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TechnologyType;  // 0xe0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Unit1Type;  // 0xf0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Unit2Type;  // 0x100
    bool m_RequiresResource;  // 0x110
    const GameCore::Definition::Civic * m_BoostingCivicReference;  // 0x118
    const GameCore::Definition::Technology * m_BoostingTechReference;  // 0x120
    const GameCore::Definition::BoostName * m_BoostReference;  // 0x128
    const GameCore::Definition::Building * m_BuildingReference;  // 0x130
    const GameCore::Definition::Civic * m_CivicReference;  // 0x138
    const GameCore::Definition::District * m_DistrictReference;  // 0x140
    const GameCore::Definition::GovernmentTier * m_GovernmentTierReference;  // 0x148
    const GameCore::Definition::Improvement * m_ImprovementReference;  // 0x150
    const GameCore::Definition::Resource * m_ResourceReference;  // 0x158
    const GameCore::Definition::Technology * m_TechnologyReference;  // 0x160
    const GameCore::Definition::Unit * m_Unit1Reference;  // 0x168
    const GameCore::Definition::Unit * m_Unit2Reference;  // 0x170
};

} // namespace xp2::GameCore::Definition
