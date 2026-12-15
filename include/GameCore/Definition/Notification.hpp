#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Notification : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NotificationTypeHash{};
    std::uint32_t m_GroupTypeHash{};
    std::uint32_t m_SeverityTypeHash{};
    std::uint32_t m_SubTypeHash{};
    std::string m_NotificationType{};
    std::optional<std::string> m_GroupType{};
    std::optional<std::string> m_Icon{};
    std::optional<std::string> m_Message{};
    std::optional<std::string> m_SeverityType{};
    std::optional<std::string> m_SubType{};
    std::optional<std::string> m_Summary{};
    bool m_AutoActivate{};
    bool m_AutoNotify{};
    bool m_ExpiresEndOfNextTurn{};
    bool m_ExpiresEndOfTurn{};
    bool m_ShowIconSinglePlayer{};
    bool m_VisibleInUI{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsAutoActivate(bool autoActivate);
    void SetIsAutoNotify(bool autoNotify);
    void SetIsExpiresEndOfNextTurn(bool expiresEndOfNextTurn);
    void SetIsExpiresEndOfTurn(bool expiresEndOfTurn);
    void SetIsShowIconSinglePlayer(bool showIconSinglePlayer);
    [[nodiscard]] bool IsVisibleInUI() const;
    void SetIsVisibleInUI(bool visibleInUI);

    [[nodiscard]] const char* GetSummary() const;

    [[nodiscard]] const char* GetGroupType() const;
    [[nodiscard]] const char* GetMessageA() const;
    [[nodiscard]] const char* GetSeverityType() const;
    [[nodiscard]] bool IsAutoActivate() const;
    [[nodiscard]] bool IsAutoNotify() const;
    [[nodiscard]] bool IsExpiresEndOfNextTurn() const;
    [[nodiscard]] bool IsExpiresEndOfTurn() const;
    [[nodiscard]] bool IsShowIconSinglePlayer() const;

    [[nodiscard]] std::uint32_t GetGroupTypeHash() const;
    [[nodiscard]] std::uint32_t GetSeverityTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetGroupType(const char * groupType);
    void SetIcon(const char * icon);
    void SetMessage(const char * message);
    void SetNotificationType(const char * notificationType);
    void SetSeverityType(const char * severityType);
    void SetSubType(const char * subType);
    void SetSummary(const char * summary);
    Notification();
    ~Notification() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetIcon() const;
};
}
