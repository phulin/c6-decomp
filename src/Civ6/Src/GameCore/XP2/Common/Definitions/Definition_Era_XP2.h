#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era_XP2; }

namespace GameCore::Definition {

class Era_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f8150
    static GameCore::Definition::Era_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f82d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f82e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Era_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Era_XP2::SetGrievanceDecayRate(int32 grievanceDecayRate) {
    this->m_GrievanceDecayRate = grievanceDecayRate;
}
inline void GameCore::Definition::Era_XP2::SetTensionDecayRate(int32 tensionDecayRate) {
    this->m_TensionDecayRate = tensionDecayRate;
}
inline void GameCore::Definition::Era_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Era_XP2::GetTypeHash() const {
    return m_EraTypeHash;
}

namespace GameCore::Definition {
inline void Era_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Era_XP2::GetEraScoreThresholdShift() const {
    return m_EraScoreThresholdShift;
}
}
namespace GameCore::Definition {
inline void Era_XP2::SetEraScoreThresholdShift(const GameCore::Optional<int> & eraScoreThresholdShift) {
    m_EraScoreThresholdShift = eraScoreThresholdShift;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Era_XP2::GetTradeRouteMinimumEndTurnChange() const {
    return m_TradeRouteMinimumEndTurnChange;
}
}
namespace GameCore::Definition {
inline void Era_XP2::SetTradeRouteMinimumEndTurnChange(const GameCore::Optional<int> & tradeRouteMinimumEndTurnChange) {
    m_TradeRouteMinimumEndTurnChange = tradeRouteMinimumEndTurnChange;
}
}

// Linux XP2 RVA 0x29889e0
inline int32 GameCore::Definition::Era_XP2::GetGrievanceDecayRate() const {
    return m_GrievanceDecayRate;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231be80
inline const char * Era_XP2::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition
