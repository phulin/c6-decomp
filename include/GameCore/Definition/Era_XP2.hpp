#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Era_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EraTypeHash{};
    std::int32_t m_GrievanceDecayRate{};
    std::int32_t m_TensionDecayRate{};
    std::optional<std::int32_t> m_EraScoreThresholdShift{};
    std::optional<std::int32_t> m_TradeRouteMinimumEndTurnChange{};
    std::string m_EraType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetEraScoreThresholdShift(const std::optional<std::int32_t>& eraScoreThresholdShift);
    void SetGrievanceDecayRate(std::int32_t grievanceDecayRate);
    void SetTensionDecayRate(std::int32_t tensionDecayRate);
    void SetTradeRouteMinimumEndTurnChange(const std::optional<std::int32_t>& tradeRouteMinimumEndTurnChange);

    [[nodiscard]] std::optional<std::int32_t> GetEraScoreThresholdShift() const;
    [[nodiscard]] std::optional<std::int32_t> GetTradeRouteMinimumEndTurnChange() const;

    [[nodiscard]] std::int32_t GetGrievanceDecayRate() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetEraType(const char * eraType);
    Era_XP2();
    ~Era_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
