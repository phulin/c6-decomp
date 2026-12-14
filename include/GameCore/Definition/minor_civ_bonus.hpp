#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class MinorCivBonus : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_MinorCivBonusTypeHash{};
    std::string m_MinorCivBonusType{};
    std::string m_Name{};

    // Linux XP2 RVA 0x223ed20
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e5c80
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2c606f0
    [[nodiscard]] const char* GetMinorCivBonusType() const { return m_MinorCivBonusType.c_str(); }
    // Linux XP2 RVA 0x231cf30
    [[nodiscard]] const char* GetTypeName() const { return m_MinorCivBonusType.c_str(); }

    // Linux XP2 RVA 0x20e9ef0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2c607a0
    [[nodiscard]] std::uint32_t GetMinorCivBonusTypeHash() const { return m_MinorCivBonusTypeHash; }
    // Linux XP2 RVA 0x20e95c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MinorCivBonusTypeHash; }

    void SetMinorCivBonusType(const char * minorCivBonusType);
    void SetName(const char * name);
    MinorCivBonus();
    ~MinorCivBonus() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;
};
}
