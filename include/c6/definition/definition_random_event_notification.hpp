#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Notification : public IProperties {
public:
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
    // XP2 declaration 0x2974d10  stock definition
    GameCore::Optional<int> GetCompilationRadius() const;
    // XP2 declaration 0x2245fa0
    void SetCompilationRadius(const GameCore::Optional<int> & compilationRadius);
    // XP2 declaration 0x2974cb0  stock definition
    GameCore::Optional<int> GetMaxTurn() const;
    // XP2 declaration 0x2245fb0
    void SetMaxTurn(const GameCore::Optional<int> & maxTurn);
    // XP2 declaration 0x2974c90  stock definition
    GameCore::Optional<int> GetMinTurn() const;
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
    // XP2 declaration 0x2974fa0  stock definition
    const char * GetSummary() const;
    // XP2 declaration 0x2209550
    void SetSummary(const char * summary);
    // XP2 declaration 0x2974f90  stock definition
    const char * GetTitle() const;
    // XP2 declaration 0x2209570
    void SetTitle(const char * title);
    // XP2 declaration 0x231db10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    GameCore::Optional<int> m_CompilationRadius;  // offset 0x20
    GameCore::Optional<int> m_MaxTurn;  // offset 0x28
    GameCore::Optional<int> m_MinTurn;  // offset 0x30
    String::Basic m_NotificationType;  // offset 0x38
    String::Basic m_RandomEventType;  // offset 0x40
    String::Basic m_Summary;  // offset 0x48
    String::Basic m_Title;  // offset 0x50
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
