#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class UnitAbility : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x20dfbb0
    const GameCore::Definition::UnitAbilityModifierReferenceCollection & GetUnitAbilityModifierCollection() const;
    // XP2 declaration 0x221c1a0
    void SetDescription(const char * description);
    // XP2 declaration 0x221c200
    void SetName(const char * name);
    // XP2 declaration 0x221c260
    void SetUnitAbilityType(const char * unitAbilityType);
    // XP2 declaration 0x2275210
    UnitAbility();
    // XP2 declaration 0x22752a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22752b0
    void SetIsInactive(bool inactive);
    // XP2 declaration 0x22752c0
    void SetIsPermanent(bool permanent);
    // XP2 declaration 0x22752d0
    void SetIsShowFloatTextWhenEarned(bool showFloatTextWhenEarned);
    // XP2 declaration 0x2281450
    // XP2 declaration 0x2281490
    virtual ~UnitAbility();
    // XP2 declaration 0x2311d60
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ee70
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x23249a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2324c80
    void SetUnitAbilityModifierCollection(GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection);
    // XP2 declaration 0x295b9e0
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_UnitAbilityTypeHash;  // 0x18
    String::Basic m_UnitAbilityType;  // 0x20
    bool m_Inactive;  // 0x28
    bool m_Permanent;  // 0x28
    bool m_ShowFloatTextWhenEarned;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Name;  // 0x40
    GameCore::Definition::UnitAbilityModifierReferenceCollection m_UnitAbilityModifierCollection;  // 0x50
};

} // namespace xp2::GameCore::Definition
