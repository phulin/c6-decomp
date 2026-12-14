#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class EmergencyReward : public IProperties {
public:
    std::string m_ModifierID{};
    bool m_OnSuccess{};

    // Linux XP2 RVA 0x2939120
    [[nodiscard]] const char* GetModifierID() const { return m_ModifierID.c_str(); }
    // Linux XP2 RVA 0x272e9b0
    [[nodiscard]] bool IsOnSuccess() const { return m_OnSuccess; }

public:
    // XP2 declaration 0x21f6c40
    void SetDescription(const char * description);
    // XP2 declaration 0x21f6ca0
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x21f6ce0
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x2231c20
    static void Construct();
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
    void Destruct();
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
};
}
