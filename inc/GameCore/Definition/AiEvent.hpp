#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class AiEvent final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EventTypeHash;
    ::String::Basic m_EventType;
public:
    // XP2 declaration 0x2221480
    AiEvent() = default;
    // XP2 declaration 0x22783f0
    // XP2 declaration 0x2278420
    virtual ~AiEvent();
    AiEvent(const GameCore::Definition::AiEvent &);
    AiEvent(GameCore::Definition::AiEvent &&);
    GameCore::Definition::AiEvent & operator=(const GameCore::Definition::AiEvent &);
    GameCore::Definition::AiEvent & operator=(GameCore::Definition::AiEvent &&);
    // XP2 declaration 0x23236f0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22214c0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2112150
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a8760
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22a8c80
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231aab0
    const char * GetTypeName() const;
    // XP2 declaration 0x26e6190
    const char * GetEventType() const;
    uint32 GetEventTypeHash() const;
    // XP2 declaration 0x21e8770
    void SetEventType(const char * eventType);
    // XP2 declaration 0x231aa80
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
