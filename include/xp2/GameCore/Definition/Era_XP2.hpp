#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Era_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f8110
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2232f10
    Era_XP2();
    // XP2 declaration 0x2232f60
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2232f70
    // DWARF: void SetEraScoreThresholdShift(const GameCore::Optional<int> & eraScoreThresholdShift);
    void SetEraScoreThresholdShift(const xp2::Type<"GameCore::Optional<int>"> & eraScoreThresholdShift);
    // XP2 declaration 0x2232f80
    void SetGrievanceDecayRate(int32_t grievanceDecayRate);
    // XP2 declaration 0x2232f90
    void SetTensionDecayRate(int32_t tensionDecayRate);
    // XP2 declaration 0x2232fa0
    // DWARF: void SetTradeRouteMinimumEndTurnChange(const GameCore::Optional<int> & tradeRouteMinimumEndTurnChange);
    void SetTradeRouteMinimumEndTurnChange(const xp2::Type<"GameCore::Optional<int>"> & tradeRouteMinimumEndTurnChange);
    // XP2 declaration 0x227bab0
    // XP2 declaration 0x227bae0
    virtual ~Era_XP2();
    // XP2 declaration 0x22c94d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231be50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231be80
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_EraTypeHash;  // 0x18
    int32_t m_GrievanceDecayRate;  // 0x1c
    int32_t m_TensionDecayRate;  // 0x20
    xp2::Type<"GameCore::Optional<int>"> m_EraScoreThresholdShift;  // 0x24
    xp2::Type<"GameCore::Optional<int>"> m_TradeRouteMinimumEndTurnChange;  // 0x2c
    String::Basic m_EraType;  // 0x38
};

} // namespace xp2::GameCore::Definition
