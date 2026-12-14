#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DeforestationLevel : public IProperties {
public:
    std::string m_DeforestationType{};
    std::string m_Description{};
    std::string m_Name{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_DeforestationTypeHash{};

    // Linux XP2 RVA 0x222b7b0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22bcb50
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22bd080
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DeforestationTypeHash; }
    // Linux XP2 RVA 0x222b7c0
    void SetDeforestationPointsPerTurn(std::int32_t deforestationPointsPerTurn) { m_DeforestationPointsPerTurn = deforestationPointsPerTurn; }
    // Linux XP2 RVA 0x222b7d0
    void SetMaxDeforestationPercent(std::int32_t maxDeforestationPercent) { m_MaxDeforestationPercent = maxDeforestationPercent; }

    std::uint32_t m_CollectionIndex{};
    std::int32_t m_DeforestationPointsPerTurn{};
    std::int32_t m_MaxDeforestationPercent{};

    // Linux XP2 RVA 0x295e420
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2974510
    [[nodiscard]] std::int32_t GetDeforestationPointsPerTurn() const { return m_DeforestationPointsPerTurn; }
    // Linux XP2 RVA 0x2974500
    [[nodiscard]] std::int32_t GetMaxDeforestationPercent() const { return m_MaxDeforestationPercent; }

    void SetDeforestationType(const char * deforestationType);
    void SetDescription(const char * description);
    void SetName(const char * name);
    // XP2 declaration 0x222b730
    static void Construct();
    // XP2 declaration 0x227a580
    // XP2 declaration 0x227a5c0
    void Destruct();
    // XP2 declaration 0x231b720
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetName() const;
};
}
