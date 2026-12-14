#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class EmergencyReward : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f6c40
    void SetDescription(const char * description);
    // XP2 declaration 0x21f6ca0
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x21f6ce0
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x2231c20
    EmergencyReward();
    // XP2 declaration 0x2231ca0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2231cb0
    void SetIsBottomTier(bool bottomTier);
    // XP2 declaration 0x2231cc0
    void SetIsFirstPlace(bool firstPlace);
    // XP2 declaration 0x2231cd0
    void SetIsOnSuccess(bool onSuccess);
    // XP2 declaration 0x2231ce0
    void SetIsTopTier(bool topTier);
    // XP2 declaration 0x227b610
    // XP2 declaration 0x227b650
    virtual ~EmergencyReward();
    // XP2 declaration 0x2290210
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22c7110
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bcb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x272e980
    const char * GetDescription() const;
    // XP2 declaration 0x272e9c0
    bool IsFirstPlace() const;
    // XP2 declaration 0x272e9d0
    bool IsBottomTier() const;
    // XP2 declaration 0x272e9e0
    bool IsTopTier() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_EmergencyTypeHash;  // 0x18
    uint32_t m_ModifierIDHash;  // 0x1c
    String::Basic m_EmergencyType;  // 0x20
    String::Basic m_ModifierID;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x30
    bool m_BottomTier;  // 0x40
    bool m_FirstPlace;  // 0x40
    bool m_OnSuccess;  // 0x40
    bool m_TopTier;  // 0x40
};

} // namespace xp2::GameCore::Definition
