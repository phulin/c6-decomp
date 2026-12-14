#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Visibility : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221efb0
    void SetName(const char * name);
    // XP2 declaration 0x221efd0
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x2277750
    Visibility();
    // XP2 declaration 0x22777b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22777c0
    void SetIsRevealAgendas(bool revealAgendas);
    // XP2 declaration 0x2281cb0
    // XP2 declaration 0x2281ce0
    virtual ~Visibility();
    // XP2 declaration 0x229c650
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23178b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x2317de0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231f2c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231f2f0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_VisibilityTypeHash;  // 0x18
    String::Basic m_Name;  // 0x20
    String::Basic m_VisibilityType;  // 0x28
    bool m_RevealAgendas;  // 0x30
};

} // namespace xp2::GameCore::Definition
