#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Religion : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x220a070
    void SetColor(const char * color);
    // XP2 declaration 0x220a090
    void SetIconString(const char * iconString);
    // XP2 declaration 0x220a0b0
    void SetName(const char * name);
    // XP2 declaration 0x220a0d0
    void SetReligionType(const char * religionType);
    // XP2 declaration 0x2246310
    Religion();
    // XP2 declaration 0x22463a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22463b0
    void SetIsPantheon(bool pantheon);
    // XP2 declaration 0x22463c0
    void SetIsRequiresCustomName(bool requiresCustomName);
    // XP2 declaration 0x227f970
    // XP2 declaration 0x227f9b0
    virtual ~Religion();
    // XP2 declaration 0x2289ea0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22fb990
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dc90
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ReligionTypeHash;  // 0x18
    String::Basic m_Color;  // 0x20
    String::Basic m_IconString;  // 0x28
    String::Basic m_Name;  // 0x30
    String::Basic m_ReligionType;  // 0x38
    bool m_Pantheon;  // 0x40
    bool m_RequiresCustomName;  // 0x40
};

} // namespace xp2::GameCore::Definition
