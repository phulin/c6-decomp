#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class MinorCivBonus : public IProperties {
public:
    std::string m_Name{};

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x223ed20
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e5c80
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::string m_MinorCivBonusType{};

    // Linux XP2 RVA 0x2c606f0
    [[nodiscard]] const char* GetMinorCivBonusType() const { return m_MinorCivBonusType.c_str(); }
    // Linux XP2 RVA 0x231cf30
    [[nodiscard]] const char* GetTypeName() const { return m_MinorCivBonusType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_MinorCivBonusTypeHash{};

    // Linux XP2 RVA 0x20e9ef0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2c607a0
    [[nodiscard]] std::uint32_t GetMinorCivBonusTypeHash() const { return m_MinorCivBonusTypeHash; }
    // Linux XP2 RVA 0x20e95c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MinorCivBonusTypeHash; }

    void SetMinorCivBonusType(const char * minorCivBonusType);
    void SetName(const char * name);
    // XP2 declaration 0x223ecc0
    static void Construct();
    // XP2 declaration 0x227df30
    // XP2 declaration 0x227df60
    void Destruct();
    // XP2 declaration 0x231cf00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;
};
}
