#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Policy : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x210c7d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2205320
    void SetDescription(const char * description);
    // XP2 declaration 0x2205380
    void SetGovernmentSlotType(const char * governmentSlotType);
    // XP2 declaration 0x22053a0
    void SetName(const char * name);
    // XP2 declaration 0x22053c0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2205400
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2205460
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2241660
    Policy();
    // XP2 declaration 0x2241750
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2241760
    void SetIsExplicitUnlock(bool explicitUnlock);
    // XP2 declaration 0x2241770
    // DWARF: void SetIsRequiresGovernmentUnlock(const GameCore::Optional<bool> & requiresGovernmentUnlock);
    void SetIsRequiresGovernmentUnlock(const xp2::Type<"GameCore::Optional<bool>"> & requiresGovernmentUnlock);
    // XP2 declaration 0x227e890
    // XP2 declaration 0x227e8f0
    virtual ~Policy();
    // XP2 declaration 0x229aa20
    void SetPolicyModifiers(GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers);
    // XP2 declaration 0x229aae0
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x229ab10
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x229ab40
    void SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference);
    // XP2 declaration 0x22ef820
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d450
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2849c90
    const char * GetGovernmentSlotType() const;
    // XP2 declaration 0x295ba60
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_PolicyTypeHash;  // 0x18
    String::Basic m_GovernmentSlotType;  // 0x20
    String::Basic m_Name;  // 0x28
    String::Basic m_PolicyType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0x58
    bool m_ExplicitUnlock;  // 0x68
    xp2::Type<"GameCore::Optional<bool>"> m_RequiresGovernmentUnlock;  // 0x69
    GameCore::Definition::PolicyModifierReferenceCollection m_PolicyModifiers;  // 0x70
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0x88
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x90
    const GameCore::Definition::GovernmentSlot * m_SlotReference;  // 0x98
};

} // namespace xp2::GameCore::Definition
