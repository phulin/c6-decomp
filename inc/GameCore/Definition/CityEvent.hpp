#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class CityEvent final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EventTypeHash;
    ::String::Basic m_EventType;
public:
    // XP2 declaration 0x2228420
    CityEvent() = default;
    // XP2 declaration 0x22798c0
    // XP2 declaration 0x22798f0
    virtual ~CityEvent();
    CityEvent(const GameCore::Definition::CityEvent &);
    CityEvent(GameCore::Definition::CityEvent &&);
    GameCore::Definition::CityEvent & operator=(const GameCore::Definition::CityEvent &);
    GameCore::Definition::CityEvent & operator=(GameCore::Definition::CityEvent &&);
    // XP2 declaration 0x210e160
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2228460
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x210e150
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b53a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b58c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b230
    const char * GetTypeName() const;
    const char * GetEventType() const;
    uint32 GetEventTypeHash() const;
    // XP2 declaration 0x21eed40
    void SetEventType(const char * eventType);
    // XP2 declaration 0x231b200
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
