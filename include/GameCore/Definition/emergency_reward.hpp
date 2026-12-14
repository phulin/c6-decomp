#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class EmergencyReward : public IProperties {
public:
    std::optional<std::string> m_Description{};
    std::string m_EmergencyType{};
    std::uint32_t m_EmergencyTypeHash{};
    std::uint32_t m_ModifierIDHash{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    bool m_BottomTier{};
    bool m_FirstPlace{};
    bool m_TopTier{};

    // Linux XP2 RVA 0x2290210
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2231ca0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c7110
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x272e9d0
    [[nodiscard]] bool IsBottomTier() const { return m_BottomTier; }
    // Linux XP2 RVA 0x2231cb0
    void SetIsBottomTier(bool bottomTier) { m_BottomTier = bottomTier; }
    // Linux XP2 RVA 0x272e9c0
    [[nodiscard]] bool IsFirstPlace() const { return m_FirstPlace; }
    // Linux XP2 RVA 0x2231cc0
    void SetIsFirstPlace(bool firstPlace) { m_FirstPlace = firstPlace; }
    // Linux XP2 RVA 0x2231cd0
    void SetIsOnSuccess(bool onSuccess) { m_OnSuccess = onSuccess; }
    // Linux XP2 RVA 0x272e9e0
    [[nodiscard]] bool IsTopTier() const { return m_TopTier; }
    // Linux XP2 RVA 0x2231ce0
    void SetIsTopTier(bool topTier) { m_TopTier = topTier; }

    std::string m_ModifierID{};
    bool m_OnSuccess{};

    // Linux XP2 RVA 0x2939120
    [[nodiscard]] const char* GetModifierID() const { return m_ModifierID.c_str(); }
    // Linux XP2 RVA 0x272e9b0
    [[nodiscard]] bool IsOnSuccess() const { return m_OnSuccess; }

    void SetDescription(const char * description);
    void SetEmergencyType(const char * emergencyType);
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x2231c20
    static void Construct();
    // XP2 declaration 0x227b610
    // XP2 declaration 0x227b650
    void Destruct();
    // XP2 declaration 0x231bcb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    const char * GetDescription() const;
};
}
