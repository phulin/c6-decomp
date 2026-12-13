#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Notification : public IProperties {
public:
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

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_Notification
    // XP2 declaration 0x2245ee0
    RandomEvent_Notification();
    // XP2 declaration 0x227f720
    // XP2 declaration 0x227f760
    virtual ~RandomEvent_Notification();  // virtual slot 0
    // No separate body
    RandomEvent_Notification(const GameCore::Definition::RandomEvent_Notification &);
    // No separate body
    RandomEvent_Notification(GameCore::Definition::RandomEvent_Notification &&);
    // No separate body
    GameCore::Definition::RandomEvent_Notification & operator=(const GameCore::Definition::RandomEvent_Notification &);
    // No separate body
    GameCore::Definition::RandomEvent_Notification & operator=(GameCore::Definition::RandomEvent_Notification &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245f90
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22f9f40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2245fa0
    void SetCompilationRadius(const GameCore::Optional<int> & compilationRadius);
    // XP2 declaration 0x2245fb0
    void SetMaxTurn(const GameCore::Optional<int> & maxTurn);
    // XP2 declaration 0x2245fc0
    void SetMinTurn(const GameCore::Optional<int> & minTurn);
    // No separate body
    const char * GetNotificationType() const;
    // XP2 declaration 0x22094d0
    void SetNotificationType(const char * notificationType);
    // No separate body
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2209510
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2209550
    void SetSummary(const char * summary);
    // XP2 declaration 0x2209570
    void SetTitle(const char * title);
    // XP2 declaration 0x231db10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_NotificationType;  // offset 0x38
    String::Basic m_RandomEventType;  // offset 0x40
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_NotificationCollectionBuilder
namespace GameCore::Definition {
class RandomEvent_NotificationCollectionBuilder {
public:
    // XP2 declaration 0x2209590
    static GameCore::Definition::RandomEvent_Notification * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22097a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22097b0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
