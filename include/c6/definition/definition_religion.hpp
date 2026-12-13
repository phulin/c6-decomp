#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Religion : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ReligionTypeHash{};

    // Linux XP2 RVA 0x217a490
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2907750
    [[nodiscard]] std::uint32_t GetReligionTypeHash() const { return m_ReligionTypeHash; }
    // Linux XP2 RVA 0x217a740
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ReligionTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Religion
    // XP2 declaration 0x2246310
    Religion();
    // XP2 declaration 0x227f970
    // XP2 declaration 0x227f9b0
    virtual ~Religion();  // virtual slot 0
    // No separate body
    Religion(const GameCore::Definition::Religion &);
    // No separate body
    Religion(GameCore::Definition::Religion &&);
    // No separate body
    GameCore::Definition::Religion & operator=(const GameCore::Definition::Religion &);
    // No separate body
    GameCore::Definition::Religion & operator=(GameCore::Definition::Religion &&);
    // XP2 declaration 0x2289ea0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22463a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22fb990
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231dcc0  stock catalog-id
    const char * GetTypeName() const;
    // No separate body
    const char * GetColor() const;
    // XP2 declaration 0x220a070
    void SetColor(const char * color);
    // No separate body
    const char * GetIconString() const;
    // XP2 declaration 0x220a090
    void SetIconString(const char * iconString);
    // XP2 declaration 0x27673d0
    const char * GetName() const;
    // XP2 declaration 0x220a0b0
    void SetName(const char * name);
    // No separate body
    bool IsPantheon() const;
    // XP2 declaration 0x22463b0
    void SetIsPantheon(bool pantheon);
    // XP2 declaration 0x29074a0  stock definition
    const char * GetReligionType() const;
    // XP2 declaration 0x220a0d0
    void SetReligionType(const char * religionType);
    // XP2 declaration 0x217a4e0  stock definition
    bool IsRequiresCustomName() const;
    // XP2 declaration 0x22463c0
    void SetIsRequiresCustomName(bool requiresCustomName);
    // XP2 declaration 0x231dc90
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_Color;  // offset 0x20
    String::Basic m_IconString;  // offset 0x28
    String::Basic m_Name;  // offset 0x30
    String::Basic m_ReligionType;  // offset 0x38
    bool m_Pantheon : 1;  // offset 0x40
    bool m_RequiresCustomName : 1;  // offset 0x40
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::ReligionCollectionBuilder
namespace GameCore::Definition {
class ReligionCollectionBuilder {
public:
    // XP2 declaration 0x220a110
    static GameCore::Definition::Religion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x220a230
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x220a240
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
