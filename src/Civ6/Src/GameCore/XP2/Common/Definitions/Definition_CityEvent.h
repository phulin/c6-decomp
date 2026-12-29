#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CityEvent; }

namespace GameCore::Definition {

class CityEventCollectionBuilder {
public:
    // XP2 declaration 0x21eed80
    static GameCore::Definition::CityEvent * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eee00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eee10
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::CityEvent::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::CityEvent::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CityEvent::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::CityEvent::GetTypeHash() const {
    return m_EventTypeHash;
}

namespace GameCore::Definition {
inline void CityEvent::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

// Linux XP2 RVA 0x210e160
inline int32 GameCore::Definition::CityEvent::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b230
inline const char * CityEvent::GetTypeName() const {
    return m_EventType.c_str();
}

} // namespace GameCore::Definition
