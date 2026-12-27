#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~CoastalLowland();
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
