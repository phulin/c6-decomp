#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_Notification : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22094d0
    void SetNotificationType(const char * notificationType);
    // XP2 declaration 0x2209510
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2209550
    void SetSummary(const char * summary);
    // XP2 declaration 0x2209570
    void SetTitle(const char * title);
    // XP2 declaration 0x2245ee0
    RandomEvent_Notification();
    // XP2 declaration 0x2245f90
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2245fa0
    // DWARF: void SetCompilationRadius(const GameCore::Optional<int> & compilationRadius);
    void SetCompilationRadius(const xp2::Type<"GameCore::Optional<int>"> & compilationRadius);
    // XP2 declaration 0x2245fb0
    // DWARF: void SetMaxTurn(const GameCore::Optional<int> & maxTurn);
    void SetMaxTurn(const xp2::Type<"GameCore::Optional<int>"> & maxTurn);
    // XP2 declaration 0x2245fc0
    // DWARF: void SetMinTurn(const GameCore::Optional<int> & minTurn);
    void SetMinTurn(const xp2::Type<"GameCore::Optional<int>"> & minTurn);
    // XP2 declaration 0x227f720
    // XP2 declaration 0x227f760
    virtual ~RandomEvent_Notification();
    // XP2 declaration 0x22f9f40
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231db10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_NotificationTypeHash;  // 0x18
    uint32_t m_RandomEventTypeHash;  // 0x1c
    xp2::Type<"GameCore::Optional<int>"> m_CompilationRadius;  // 0x20
    xp2::Type<"GameCore::Optional<int>"> m_MaxTurn;  // 0x28
    xp2::Type<"GameCore::Optional<int>"> m_MinTurn;  // 0x30
    String::Basic m_NotificationType;  // 0x38
    String::Basic m_RandomEventType;  // 0x40
    String::Basic m_Summary;  // 0x48
    String::Basic m_Title;  // 0x50
};

} // namespace xp2::GameCore::Definition
