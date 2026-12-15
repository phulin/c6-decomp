#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class EmergencyReward : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EmergencyTypeHash{};
    std::uint32_t m_ModifierIDHash{};
    std::string m_EmergencyType{};
    std::string m_ModifierID{};
    std::optional<std::string> m_Description{};
    bool m_BottomTier{};
    bool m_FirstPlace{};
    bool m_OnSuccess{};
    bool m_TopTier{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] bool IsBottomTier() const;
    void SetIsBottomTier(bool bottomTier);
    [[nodiscard]] bool IsFirstPlace() const;
    void SetIsFirstPlace(bool firstPlace);
    void SetIsOnSuccess(bool onSuccess);
    [[nodiscard]] bool IsTopTier() const;
    void SetIsTopTier(bool topTier);

    [[nodiscard]] const char* GetModifierID() const;
    [[nodiscard]] bool IsOnSuccess() const;

    void SetDescription(const char * description);
    void SetEmergencyType(const char * emergencyType);
    void SetModifierID(const char * modifierID);
    EmergencyReward();
    ~EmergencyReward() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    const char * GetDescription() const;
};
}
