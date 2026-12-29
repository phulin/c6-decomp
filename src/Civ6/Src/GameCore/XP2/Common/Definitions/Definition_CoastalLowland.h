#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class CoastalLowland final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CoastalLowlandTypeHash;
    uint32 m_FloodedEventHash;
    uint32 m_SubmergedEventHash;
    ::String::Basic m_CoastalLowlandType;
    ::String::Basic m_Description;
    ::String::Basic m_FloodedEvent;
    ::String::Basic m_Name;
    ::String::Basic m_SubmergedEvent;
public:
    // XP2 declaration 0x222a860
    CoastalLowland() = default;
    // XP2 declaration 0x227a140
    // XP2 declaration 0x227a190
    CoastalLowland(const GameCore::Definition::CoastalLowland &);
    CoastalLowland(GameCore::Definition::CoastalLowland &&);
    GameCore::Definition::CoastalLowland & operator=(const GameCore::Definition::CoastalLowland &);
    GameCore::Definition::CoastalLowland & operator=(GameCore::Definition::CoastalLowland &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222a910
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295e880
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b8e40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b9370
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b490
    const char * GetTypeName() const;
    const char * GetCoastalLowlandType() const;
    uint32 GetCoastalLowlandTypeHash() const;
    // XP2 declaration 0x21f0270
    void SetCoastalLowlandType(const char * coastalLowlandType);
    const char * GetDescription() const;
    // XP2 declaration 0x21f02b0
    void SetDescription(const char * description);
    const char * GetFloodedEvent() const;
    // XP2 declaration 0x2974470
    uint32 GetFloodedEventHash() const;
    // XP2 declaration 0x21f02d0
    void SetFloodedEvent(const char * floodedEvent);
    // XP2 declaration 0x295e9f0
    const char * GetName() const;
    // XP2 declaration 0x21f0310
    void SetName(const char * name);
    const char * GetSubmergedEvent() const;
    // XP2 declaration 0x2974480
    uint32 GetSubmergedEventHash() const;
    // XP2 declaration 0x21f0330
    void SetSubmergedEvent(const char * submergedEvent);
    // XP2 declaration 0x231b460
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CoastalLowland; }

namespace GameCore::Definition {

class CoastalLowlandCollectionBuilder {
public:
    // XP2 declaration 0x21f0370
    static GameCore::Definition::CoastalLowland * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0470
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0480
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::CoastalLowland::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CoastalLowland::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::CoastalLowland::GetTypeHash() const {
    return m_CoastalLowlandTypeHash;
}
inline uint32 GameCore::Definition::CoastalLowland::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::CoastalLowland::GetFloodedEventHash() const {
    return m_FloodedEventHash;
}
inline uint32 GameCore::Definition::CoastalLowland::GetSubmergedEventHash() const {
    return m_SubmergedEventHash;
}

namespace GameCore::Definition {
inline void CoastalLowland::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * CoastalLowland::GetTypeName() const {
    return m_CoastalLowlandType.c_str();
}
}
namespace GameCore::Definition {
inline const char * CoastalLowland::GetName() const { return m_Name.c_str(); }
}
