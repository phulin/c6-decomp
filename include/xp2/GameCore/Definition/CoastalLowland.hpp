#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class CoastalLowland : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f0270
    void SetCoastalLowlandType(const char * coastalLowlandType);
    // XP2 declaration 0x21f02b0
    void SetDescription(const char * description);
    // XP2 declaration 0x21f02d0
    void SetFloodedEvent(const char * floodedEvent);
    // XP2 declaration 0x21f0310
    void SetName(const char * name);
    // XP2 declaration 0x21f0330
    void SetSubmergedEvent(const char * submergedEvent);
    // XP2 declaration 0x222a860
    CoastalLowland();
    // XP2 declaration 0x222a910
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227a140
    // XP2 declaration 0x227a190
    virtual ~CoastalLowland();
    // XP2 declaration 0x22b8e40
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b460
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b490
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CoastalLowlandTypeHash;  // 0x18
    uint32_t m_FloodedEventHash;  // 0x1c
    uint32_t m_SubmergedEventHash;  // 0x20
    String::Basic m_CoastalLowlandType;  // 0x28
    String::Basic m_Description;  // 0x30
    String::Basic m_FloodedEvent;  // 0x38
    String::Basic m_Name;  // 0x40
    String::Basic m_SubmergedEvent;  // 0x48
};

} // namespace xp2::GameCore::Definition
