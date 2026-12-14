#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Era_XP2 : public IProperties {
public:
    std::string m_EraType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_TensionDecayRate{};

    // Linux XP2 RVA 0x2232f60
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c94d0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2232f70
    void SetEraScoreThresholdShift(const std::optional<std::int32_t>& eraScoreThresholdShift) { m_EraScoreThresholdShift = eraScoreThresholdShift; }
    // Linux XP2 RVA 0x2232f80
    void SetGrievanceDecayRate(std::int32_t grievanceDecayRate) { m_GrievanceDecayRate = grievanceDecayRate; }
    // Linux XP2 RVA 0x2232f90
    void SetTensionDecayRate(std::int32_t tensionDecayRate) { m_TensionDecayRate = tensionDecayRate; }
    // Linux XP2 RVA 0x2232fa0
    void SetTradeRouteMinimumEndTurnChange(const std::optional<std::int32_t>& tradeRouteMinimumEndTurnChange) { m_TradeRouteMinimumEndTurnChange = tradeRouteMinimumEndTurnChange; }

    std::optional<std::int32_t> m_EraScoreThresholdShift{};
    std::optional<std::int32_t> m_TradeRouteMinimumEndTurnChange{};

    // Linux XP2 RVA 0x299e430
    [[nodiscard]] std::optional<std::int32_t> GetEraScoreThresholdShift() const { return m_EraScoreThresholdShift; }
    // Linux XP2 RVA 0x2c0d800
    [[nodiscard]] std::optional<std::int32_t> GetTradeRouteMinimumEndTurnChange() const { return m_TradeRouteMinimumEndTurnChange; }

    std::uint32_t m_EraTypeHash{};
    std::int32_t m_GrievanceDecayRate{};

    // Linux XP2 RVA 0x29889e0
    [[nodiscard]] std::int32_t GetGrievanceDecayRate() const { return m_GrievanceDecayRate; }
    // Linux XP2 RVA 0x22c9a00
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EraTypeHash; }

    void SetEraType(const char * eraType);
    // XP2 declaration 0x2232f10
    static void Construct();
    // XP2 declaration 0x227bab0
    // XP2 declaration 0x227bae0
    void Destruct();
    // XP2 declaration 0x231be50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
