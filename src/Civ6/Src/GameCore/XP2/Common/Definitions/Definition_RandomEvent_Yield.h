#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_Yield final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_FeatureTypeHash;
    uint32 m_RandomEventTypeHash;
    uint32 m_YieldTypeHash;
    int32 m_Amount;
    int32 m_Percentage;
    GameCore::Optional<int> m_Turn;
    ::String::Basic m_FeatureType;
    ::String::Basic m_RandomEventType;
    ::String::Basic m_YieldType;
    bool m_ReplaceFeature : 1;
public:
    // XP2 declaration 0x2246190
    RandomEvent_Yield() = default;
    // XP2 declaration 0x227f8c0
    // XP2 declaration 0x227f900
    RandomEvent_Yield(const GameCore::Definition::RandomEvent_Yield &);
    RandomEvent_Yield(GameCore::Definition::RandomEvent_Yield &&);
    GameCore::Definition::RandomEvent_Yield & operator=(const GameCore::Definition::RandomEvent_Yield &);
    GameCore::Definition::RandomEvent_Yield & operator=(GameCore::Definition::RandomEvent_Yield &&);
    // XP2 declaration 0x229d6c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2246220
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fae40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2974b20
    int32 GetAmount() const;
    // XP2 declaration 0x2246230
    void SetAmount(int32 amount);
    const char * GetFeatureType() const;
    // XP2 declaration 0x2974e00
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x2209c80
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2974b00
    int32 GetPercentage() const;
    // XP2 declaration 0x2246240
    void SetPercentage(int32 percentage);
    const char * GetRandomEventType() const;
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2209cc0
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2974df0
    bool IsReplaceFeature() const;
    // XP2 declaration 0x2246250
    void SetIsReplaceFeature(bool replaceFeature);
    // XP2 declaration 0x2974dd0
    GameCore::Optional<int> GetTurn() const;
    // XP2 declaration 0x2246260
    void SetTurn(const GameCore::Optional<int> & turn);
    const char * GetYieldType() const;
    // XP2 declaration 0x2974b10
    uint32 GetYieldTypeHash() const;
    // XP2 declaration 0x2209d00
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x231dc00
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_Yield; }

namespace GameCore::Definition {

class RandomEvent_YieldCollectionBuilder {
public:
    // XP2 declaration 0x2209d40
    static GameCore::Definition::RandomEvent_Yield * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209ed0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209ee0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

// Linux XP2 RVA 0x2974b00
inline int32 GameCore::Definition::RandomEvent_Yield::GetPercentage() const {
    return m_Percentage;
}

// Linux XP2 RVA 0x2974df0
inline bool GameCore::Definition::RandomEvent_Yield::IsReplaceFeature() const {
    return m_ReplaceFeature;
}

// Linux XP2 RVA 0x2974b20
inline int32 GameCore::Definition::RandomEvent_Yield::GetAmount() const {
    return m_Amount;
}

// Linux XP2 RVA 0x2974b10
inline uint32 GameCore::Definition::RandomEvent_Yield::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

// Linux XP2 RVA 0x2974e00
inline uint32 GameCore::Definition::RandomEvent_Yield::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}

// Linux XP2 RVA 0x2974dd0
inline GameCore::Optional<int> GameCore::Definition::RandomEvent_Yield::GetTurn() const {
    return m_Turn;
}

inline void GameCore::Definition::RandomEvent_Yield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_Yield::SetAmount(int32 amount) {
    this->m_Amount = amount;
}
inline void GameCore::Definition::RandomEvent_Yield::SetPercentage(int32 percentage) {
    this->m_Percentage = percentage;
}
inline void GameCore::Definition::RandomEvent_Yield::SetIsReplaceFeature(bool replaceFeature) {
    this->m_ReplaceFeature = replaceFeature;
}
inline int32 GameCore::Definition::RandomEvent_Yield::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomEvent_Yield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void RandomEvent_Yield::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void RandomEvent_Yield::SetTurn(const GameCore::Optional<int> & turn) {
    m_Turn = turn;
}
}
