#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Government : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fa980
    void SetAccumulatedBonusDesc(const char * accumulatedBonusDesc);
    // XP2 declaration 0x21fa9a0
    void SetAccumulatedBonusShortDesc(const char * accumulatedBonusShortDesc);
    // XP2 declaration 0x21fa9c0
    void SetBonusType(const char * bonusType);
    // XP2 declaration 0x21fa9e0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x21faa20
    void SetInherentBonusDesc(const char * inherentBonusDesc);
    // XP2 declaration 0x21faa40
    void SetName(const char * name);
    // XP2 declaration 0x21faa60
    void SetPolicyToUnlock(const char * policyToUnlock);
    // XP2 declaration 0x21faac0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x21fab20
    void SetTier(const char * tier);
    // XP2 declaration 0x2235cf0
    Government();
    // XP2 declaration 0x2235e50
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235e60
    void SetInfluencePointsPerTurn(int32_t influencePointsPerTurn);
    // XP2 declaration 0x2235e70
    void SetInfluencePointsThreshold(int32_t influencePointsThreshold);
    // XP2 declaration 0x2235e80
    void SetInfluenceTokensPerThreshold(int32_t influenceTokensPerThreshold);
    // XP2 declaration 0x2235e90
    void SetOtherGovernmentIntolerance(int32_t otherGovernmentIntolerance);
    // XP2 declaration 0x227c4d0
    // XP2 declaration 0x227c560
    virtual ~Government();
    // XP2 declaration 0x22884e0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2294ca0
    void SetGovernmentSlotsReference(GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference);
    // XP2 declaration 0x2294d60
    void SetPolicyToUnlockReference(const GameCore::Definition::Policy * policyToUnlockReference);
    // XP2 declaration 0x2294d90
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2294dc0
    void SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
    // XP2 declaration 0x22d14d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c300
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2645860
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GovernmentTypeHash;  // 0x18
    int32_t m_InfluencePointsPerTurn;  // 0x1c
    int32_t m_InfluencePointsThreshold;  // 0x20
    int32_t m_InfluenceTokensPerThreshold;  // 0x24
    int32_t m_OtherGovernmentIntolerance;  // 0x28
    String::Basic m_AccumulatedBonusDesc;  // 0x30
    String::Basic m_AccumulatedBonusShortDesc;  // 0x38
    String::Basic m_BonusType;  // 0x40
    String::Basic m_GovernmentType;  // 0x48
    String::Basic m_InherentBonusDesc;  // 0x50
    String::Basic m_Name;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PolicyToUnlock;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0x70
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Tier;  // 0x80
    GameCore::Definition::Government_SlotCountReferenceCollection m_GovernmentSlotsReference;  // 0x90
    const GameCore::Definition::Policy * m_PolicyToUnlockReference;  // 0xa8
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0xb0
    GameCore::Definition::StartingGovernmentReferenceCollection m_StartingGovernmentCollection;  // 0xb8
};

} // namespace xp2::GameCore::Definition
