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
    virtual ~RandomEvent_Yield();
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
