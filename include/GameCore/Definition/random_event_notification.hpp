#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Notification : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x2245f90
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f9f40
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2245fa0
    void SetCompilationRadius(const std::optional<std::int32_t>& compilationRadius) { m_CompilationRadius = compilationRadius; }
    // Linux XP2 RVA 0x2245fb0
    void SetMaxTurn(const std::optional<std::int32_t>& maxTurn) { m_MaxTurn = maxTurn; }
    // Linux XP2 RVA 0x2245fc0
    void SetMinTurn(const std::optional<std::int32_t>& minTurn) { m_MinTurn = minTurn; }

    std::optional<std::int32_t> m_CompilationRadius{};
    std::optional<std::int32_t> m_MaxTurn{};
    std::optional<std::int32_t> m_MinTurn{};
    std::string m_Summary{};
    std::string m_Title{};

    // Linux XP2 RVA 0x2974d10
    [[nodiscard]] std::optional<std::int32_t> GetCompilationRadius() const { return m_CompilationRadius; }
    // Linux XP2 RVA 0x2974cb0
    [[nodiscard]] std::optional<std::int32_t> GetMaxTurn() const { return m_MaxTurn; }
    // Linux XP2 RVA 0x2974c90
    [[nodiscard]] std::optional<std::int32_t> GetMinTurn() const { return m_MinTurn; }
    // Linux XP2 RVA 0x2974fa0
    [[nodiscard]] const char* GetSummary() const { return m_Summary.c_str(); }
    // Linux XP2 RVA 0x2974f90
    [[nodiscard]] const char* GetTitle() const { return m_Title.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NotificationTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};

    // Linux XP2 RVA 0x2974d00
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2974fb0
    [[nodiscard]] std::uint32_t GetNotificationTypeHash() const { return m_NotificationTypeHash; }
    // Linux XP2 RVA 0x2974c80
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

    // XP2 declaration 0x22094d0
    void SetNotificationType(const char * notificationType);
    // XP2 declaration 0x2209510
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2209550
    void SetSummary(const char * summary);
    // XP2 declaration 0x2209570
    void SetTitle(const char * title);
    // XP2 declaration 0x2245ee0
    static void Construct();
    // XP2 declaration 0x227f720
    // XP2 declaration 0x227f760
    void Destruct();
    // XP2 declaration 0x231db10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
