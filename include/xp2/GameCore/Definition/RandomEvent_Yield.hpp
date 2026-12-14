#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_Yield : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2209c80
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2209cc0
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2209d00
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2246190
    RandomEvent_Yield();
    // XP2 declaration 0x2246220
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2246230
    void SetAmount(int32_t amount);
    // XP2 declaration 0x2246240
    void SetPercentage(int32_t percentage);
    // XP2 declaration 0x2246250
    void SetIsReplaceFeature(bool replaceFeature);
    // XP2 declaration 0x2246260
    // DWARF: void SetTurn(const GameCore::Optional<int> & turn);
    void SetTurn(const xp2::Type<"GameCore::Optional<int>"> & turn);
    // XP2 declaration 0x227f8c0
    // XP2 declaration 0x227f900
    virtual ~RandomEvent_Yield();
    // XP2 declaration 0x229d6c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22fae40
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dc00
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_FeatureTypeHash;  // 0x18
    uint32_t m_RandomEventTypeHash;  // 0x1c
    uint32_t m_YieldTypeHash;  // 0x20
    int32_t m_Amount;  // 0x24
    int32_t m_Percentage;  // 0x28
    xp2::Type<"GameCore::Optional<int>"> m_Turn;  // 0x2c
    String::Basic m_FeatureType;  // 0x38
    String::Basic m_RandomEventType;  // 0x40
    String::Basic m_YieldType;  // 0x48
    bool m_ReplaceFeature;  // 0x50
};

} // namespace xp2::GameCore::Definition
