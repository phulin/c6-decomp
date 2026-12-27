#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Religion final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ReligionTypeHash;
    ::String::Basic m_Color;
    ::String::Basic m_IconString;
    ::String::Basic m_Name;
    ::String::Basic m_ReligionType;
    bool m_Pantheon : 1;
    bool m_RequiresCustomName : 1;
public:
    // XP2 declaration 0x2246310
    Religion() = default;
    // XP2 declaration 0x227f970
    // XP2 declaration 0x227f9b0
    virtual ~Religion();
    Religion(const GameCore::Definition::Religion &);
    Religion(GameCore::Definition::Religion &&);
    GameCore::Definition::Religion & operator=(const GameCore::Definition::Religion &);
    GameCore::Definition::Religion & operator=(GameCore::Definition::Religion &&);
    // XP2 declaration 0x2289ea0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22463a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x217a490
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fb990
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x217a740
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231dcc0
    const char * GetTypeName() const;
    const char * GetColor() const;
    // XP2 declaration 0x220a070
    void SetColor(const char * color);
    const char * GetIconString() const;
    // XP2 declaration 0x220a090
    void SetIconString(const char * iconString);
    // XP2 declaration 0x27673d0
    const char * GetName() const;
    // XP2 declaration 0x220a0b0
    void SetName(const char * name);
    bool IsPantheon() const;
    // XP2 declaration 0x22463b0
    void SetIsPantheon(bool pantheon);
    // XP2 declaration 0x29074a0
    const char * GetReligionType() const;
    // XP2 declaration 0x2907750
    uint32 GetReligionTypeHash() const;
    // XP2 declaration 0x220a0d0
    void SetReligionType(const char * religionType);
    // XP2 declaration 0x217a4e0
    bool IsRequiresCustomName() const;
    // XP2 declaration 0x22463c0
    void SetIsRequiresCustomName(bool requiresCustomName);
    // XP2 declaration 0x231dc90
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
