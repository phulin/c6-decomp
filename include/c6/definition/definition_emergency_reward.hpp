#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class EmergencyReward : public IProperties {
public:
    std::string m_ModifierID{};
    bool m_OnSuccess{};

    // Linux XP2 RVA 0x2939120
    [[nodiscard]] const char* GetModifierID() const { return m_ModifierID.c_str(); }
    // Linux XP2 RVA 0x272e9b0
    [[nodiscard]] bool IsOnSuccess() const { return m_OnSuccess; }

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyReward
    // XP2 declaration 0x2231c20
    EmergencyReward();
    // XP2 declaration 0x227b610
    // XP2 declaration 0x227b650
    virtual ~EmergencyReward();  // virtual slot 0
    // No separate body
    EmergencyReward(const GameCore::Definition::EmergencyReward &);
    // No separate body
    EmergencyReward(GameCore::Definition::EmergencyReward &&);
    // No separate body
    GameCore::Definition::EmergencyReward & operator=(const GameCore::Definition::EmergencyReward &);
    // No separate body
    GameCore::Definition::EmergencyReward & operator=(GameCore::Definition::EmergencyReward &&);
    // XP2 declaration 0x2290210
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2231ca0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c7110
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x272e9d0
    bool IsBottomTier() const;
    // XP2 declaration 0x2231cb0
    void SetIsBottomTier(bool bottomTier);
    // XP2 declaration 0x272e980
    const char * GetDescription() const;
    // XP2 declaration 0x21f6c40
    void SetDescription(const char * description);
    // No separate body
    const char * GetEmergencyType() const;
    // No separate body
    uint32 GetEmergencyTypeHash() const;
    // XP2 declaration 0x21f6ca0
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x272e9c0
    bool IsFirstPlace() const;
    // XP2 declaration 0x2231cc0
    void SetIsFirstPlace(bool firstPlace);
    // No separate body
    uint32 GetModifierIDHash() const;
    // XP2 declaration 0x21f6ce0
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x2231cd0
    void SetIsOnSuccess(bool onSuccess);
    // XP2 declaration 0x272e9e0
    bool IsTopTier() const;
    // XP2 declaration 0x2231ce0
    void SetIsTopTier(bool topTier);
    // XP2 declaration 0x231bcb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_EmergencyTypeHash;  // offset 0x18
    uint32 m_ModifierIDHash;  // offset 0x1c
    String::Basic m_EmergencyType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x30
    bool m_BottomTier : 1;  // offset 0x40
    bool m_FirstPlace : 1;  // offset 0x40
    bool m_TopTier : 1;  // offset 0x40
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyRewardCollectionBuilder
namespace GameCore::Definition {
class EmergencyRewardCollectionBuilder {
public:
    // XP2 declaration 0x21f6d20
    static GameCore::Definition::EmergencyReward * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6e80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6e90
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
