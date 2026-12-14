#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Religion : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ReligionTypeHash{};
    std::string m_Color{};
    std::string m_IconString{};
    std::string m_Name{};
    std::string m_ReligionType{};
    bool m_Pantheon{};
    bool m_RequiresCustomName{};

    // Linux XP2 RVA 0x2289ea0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22463a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fb990
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22463b0
    void SetIsPantheon(bool pantheon) { m_Pantheon = pantheon; }
    // Linux XP2 RVA 0x22463c0
    void SetIsRequiresCustomName(bool requiresCustomName) { m_RequiresCustomName = requiresCustomName; }

    // Linux XP2 RVA 0x27673d0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x29074a0
    [[nodiscard]] const char* GetReligionType() const { return m_ReligionType.c_str(); }
    // Linux XP2 RVA 0x231dcc0
    [[nodiscard]] const char* GetTypeName() const { return m_ReligionType.c_str(); }
    // Linux XP2 RVA 0x217a4e0
    [[nodiscard]] bool IsRequiresCustomName() const { return m_RequiresCustomName; }

    // Linux XP2 RVA 0x217a490
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2907750
    [[nodiscard]] std::uint32_t GetReligionTypeHash() const { return m_ReligionTypeHash; }
    // Linux XP2 RVA 0x217a740
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ReligionTypeHash; }

    void SetColor(const char * color);
    void SetIconString(const char * iconString);
    void SetName(const char * name);
    void SetReligionType(const char * religionType);
    Religion();
    ~Religion() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
