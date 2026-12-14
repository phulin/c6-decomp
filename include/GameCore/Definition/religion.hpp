#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Religion : public IProperties {
public:
    std::string m_Name{};
    std::string m_ReligionType{};
    bool m_RequiresCustomName{};

    // Linux XP2 RVA 0x27673d0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x29074a0
    [[nodiscard]] const char* GetReligionType() const { return m_ReligionType.c_str(); }
    // Linux XP2 RVA 0x231dcc0
    [[nodiscard]] const char* GetTypeName() const { return m_ReligionType.c_str(); }
    // Linux XP2 RVA 0x217a4e0
    [[nodiscard]] bool IsRequiresCustomName() const { return m_RequiresCustomName; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ReligionTypeHash{};

    // Linux XP2 RVA 0x217a490
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2907750
    [[nodiscard]] std::uint32_t GetReligionTypeHash() const { return m_ReligionTypeHash; }
    // Linux XP2 RVA 0x217a740
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ReligionTypeHash; }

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
    static void Construct();
    // XP2 declaration 0x22463a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22463b0
    void SetIsPantheon(bool pantheon);
    // XP2 declaration 0x22463c0
    void SetIsRequiresCustomName(bool requiresCustomName);
    // XP2 declaration 0x227f970
    // XP2 declaration 0x227f9b0
    void Destruct();
    // XP2 declaration 0x2289ea0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22fb990
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dc90
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
