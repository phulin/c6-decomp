#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Era_XP2 : public IProperties {
public:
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

public:
    // XP2 declaration 0x21f8110
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2232f10
    static void Construct();
    // XP2 declaration 0x2232f60
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2232f70
    // DWARF: void SetEraScoreThresholdShift(const GameCore::Optional<int> & eraScoreThresholdShift);
    void SetEraScoreThresholdShift(const ::xp2::Type<"GameCore::Optional<int>"> & eraScoreThresholdShift);
    // XP2 declaration 0x2232f80
    void SetGrievanceDecayRate(int32_t grievanceDecayRate);
    // XP2 declaration 0x2232f90
    void SetTensionDecayRate(int32_t tensionDecayRate);
    // XP2 declaration 0x2232fa0
    // DWARF: void SetTradeRouteMinimumEndTurnChange(const GameCore::Optional<int> & tradeRouteMinimumEndTurnChange);
    void SetTradeRouteMinimumEndTurnChange(const ::xp2::Type<"GameCore::Optional<int>"> & tradeRouteMinimumEndTurnChange);
    // XP2 declaration 0x227bab0
    // XP2 declaration 0x227bae0
    void Destruct();
    // XP2 declaration 0x22c94d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231be50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231be80
    const char * GetTypeName() const;
};
}
