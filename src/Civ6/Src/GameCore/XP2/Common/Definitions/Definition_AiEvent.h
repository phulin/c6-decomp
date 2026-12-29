#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AiEvent; }

namespace GameCore::Definition {

class AiEventCollectionBuilder {
public:
    // XP2 declaration 0x21e87b0
    static GameCore::Definition::AiEvent * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8830
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8840
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::AiEvent::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::AiEvent::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AiEvent::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::AiEvent::GetTypeHash() const {
    return m_EventTypeHash;
}
inline int32 GameCore::Definition::AiEvent::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {
inline void AiEvent::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * AiEvent::GetTypeName() const {
    return m_EventType.c_str();
}
}
namespace GameCore::Definition {
inline const char * AiEvent::GetEventType() const {
    return m_EventType.c_str();
}
}
