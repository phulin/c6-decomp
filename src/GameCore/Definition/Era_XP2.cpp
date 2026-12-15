#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8110
void Era_XP2::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x2232f10
Era_XP2::Era_XP2() = default;

// Linux XP2 RVA 0x227bab0
// Linux XP2 RVA 0x227bae0
Era_XP2::~Era_XP2() = default;

// Linux XP2 RVA 0x231be50
void Era_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231be80
const char* Era_XP2::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2232f60
    void Era_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c94d0
    void Era_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2232f70
    void Era_XP2::SetEraScoreThresholdShift(const std::optional<std::int32_t>& eraScoreThresholdShift) { m_EraScoreThresholdShift = eraScoreThresholdShift; }

    // Linux XP2 RVA 0x2232f80
    void Era_XP2::SetGrievanceDecayRate(std::int32_t grievanceDecayRate) { m_GrievanceDecayRate = grievanceDecayRate; }

    // Linux XP2 RVA 0x2232f90
    void Era_XP2::SetTensionDecayRate(std::int32_t tensionDecayRate) { m_TensionDecayRate = tensionDecayRate; }

    // Linux XP2 RVA 0x2232fa0
    void Era_XP2::SetTradeRouteMinimumEndTurnChange(const std::optional<std::int32_t>& tradeRouteMinimumEndTurnChange) { m_TradeRouteMinimumEndTurnChange = tradeRouteMinimumEndTurnChange; }

    // Linux XP2 RVA 0x299e430
    [[nodiscard]] std::optional<std::int32_t> Era_XP2::GetEraScoreThresholdShift() const { return m_EraScoreThresholdShift; }

    // Linux XP2 RVA 0x2c0d800
    [[nodiscard]] std::optional<std::int32_t> Era_XP2::GetTradeRouteMinimumEndTurnChange() const { return m_TradeRouteMinimumEndTurnChange; }

    // Linux XP2 RVA 0x29889e0
    [[nodiscard]] std::int32_t Era_XP2::GetGrievanceDecayRate() const { return m_GrievanceDecayRate; }

    // Linux XP2 RVA 0x22c9a00
    [[nodiscard]] std::uint32_t Era_XP2::GetTypeHash() const { return m_EraTypeHash; }

}
