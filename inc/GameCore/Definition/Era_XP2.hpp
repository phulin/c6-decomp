#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Era_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EraTypeHash;
    int32 m_GrievanceDecayRate;
    int32 m_TensionDecayRate;
    GameCore::Optional<int> m_EraScoreThresholdShift;
    GameCore::Optional<int> m_TradeRouteMinimumEndTurnChange;
    ::String::Basic m_EraType;
public:
    // XP2 declaration 0x2232f10
    Era_XP2() = default;
    // XP2 declaration 0x227bab0
    // XP2 declaration 0x227bae0
    virtual ~Era_XP2();
    Era_XP2(const GameCore::Definition::Era_XP2 &);
    Era_XP2(GameCore::Definition::Era_XP2 &&);
    GameCore::Definition::Era_XP2 & operator=(const GameCore::Definition::Era_XP2 &);
    GameCore::Definition::Era_XP2 & operator=(GameCore::Definition::Era_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2232f60
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c94d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22c9a00
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231be80
    const char * GetTypeName() const;
    // XP2 declaration 0x299e430
    GameCore::Optional<int> GetEraScoreThresholdShift() const;
    // XP2 declaration 0x2232f70
    void SetEraScoreThresholdShift(const GameCore::Optional<int> & eraScoreThresholdShift);
    const char * GetEraType() const;
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x21f8110
    void SetEraType(const char * eraType);
    // XP2 declaration 0x29889e0
    int32 GetGrievanceDecayRate() const;
    // XP2 declaration 0x2232f80
    void SetGrievanceDecayRate(int32 grievanceDecayRate);
    int32 GetTensionDecayRate() const;
    // XP2 declaration 0x2232f90
    void SetTensionDecayRate(int32 tensionDecayRate);
    // XP2 declaration 0x2c0d800
    GameCore::Optional<int> GetTradeRouteMinimumEndTurnChange() const;
    // XP2 declaration 0x2232fa0
    void SetTradeRouteMinimumEndTurnChange(const GameCore::Optional<int> & tradeRouteMinimumEndTurnChange);
    // XP2 declaration 0x231be50
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
