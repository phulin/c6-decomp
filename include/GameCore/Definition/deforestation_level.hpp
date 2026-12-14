#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DeforestationLevel : public IProperties {
public:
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

    // XP2 declaration 0x21f20e0
    void SetDeforestationType(const char * deforestationType);
    // XP2 declaration 0x21f2120
    void SetDescription(const char * description);
    // XP2 declaration 0x21f2140
    void SetName(const char * name);
    // XP2 declaration 0x222b730
    static void Construct();
    // XP2 declaration 0x227a580
    // XP2 declaration 0x227a5c0
    void Destruct();
    // XP2 declaration 0x231b720
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b750
    const char * GetTypeName() const;
    // XP2 declaration 0x295e590
    const char * GetName() const;
};
}
