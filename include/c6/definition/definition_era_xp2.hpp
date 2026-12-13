#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Definition::Era_XP2
    // XP2 declaration 0x2232f10
    Era_XP2();
    // XP2 declaration 0x227bab0
    // XP2 declaration 0x227bae0
    virtual ~Era_XP2();  // virtual slot 0
    // No separate body
    Era_XP2(const GameCore::Definition::Era_XP2 &);
    // No separate body
    Era_XP2(GameCore::Definition::Era_XP2 &&);
    // No separate body
    GameCore::Definition::Era_XP2 & operator=(const GameCore::Definition::Era_XP2 &);
    // No separate body
    GameCore::Definition::Era_XP2 & operator=(GameCore::Definition::Era_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2232f60
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c94d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231be80
    const char * GetTypeName() const;
    // XP2 declaration 0x2232f70
    void SetEraScoreThresholdShift(const GameCore::Optional<int> & eraScoreThresholdShift);
    // No separate body
    const char * GetEraType() const;
    // No separate body
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x21f8110
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2232f80
    void SetGrievanceDecayRate(int32 grievanceDecayRate);
    // No separate body
    int32 GetTensionDecayRate() const;
    // XP2 declaration 0x2232f90
    void SetTensionDecayRate(int32 tensionDecayRate);
    // XP2 declaration 0x2232fa0
    void SetTradeRouteMinimumEndTurnChange(const GameCore::Optional<int> & tradeRouteMinimumEndTurnChange);
    // XP2 declaration 0x231be50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_TensionDecayRate;  // offset 0x20
    String::Basic m_EraType;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Era_XP2CollectionBuilder
namespace GameCore::Definition {
class Era_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f8150
    static GameCore::Definition::Era_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f82d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f82e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
