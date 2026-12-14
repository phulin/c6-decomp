#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_Damage : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2208ca0
    void SetDamageType(const char * damageType);
    // XP2 declaration 0x2208ce0
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2245b00
    RandomEvent_Damage();
    // XP2 declaration 0x2245b80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2245b90
    // DWARF: void SetCoastalLowlandPercentage(const GameCore::Optional<int> & coastalLowlandPercentage);
    void SetCoastalLowlandPercentage(const xp2::Type<"GameCore::Optional<int>"> & coastalLowlandPercentage);
    // XP2 declaration 0x2245ba0
    void SetExtraRangePercentage(int32_t extraRangePercentage);
    // XP2 declaration 0x2245bb0
    void SetFalloutDuration(int32_t falloutDuration);
    // XP2 declaration 0x2245bc0
    void SetMaxHP(int32_t maxHP);
    // XP2 declaration 0x2245bd0
    // DWARF: void SetMaxTurn(const GameCore::Optional<int> & maxTurn);
    void SetMaxTurn(const xp2::Type<"GameCore::Optional<int>"> & maxTurn);
    // XP2 declaration 0x2245be0
    void SetMinHP(int32_t minHP);
    // XP2 declaration 0x2245bf0
    // DWARF: void SetMinTurn(const GameCore::Optional<int> & minTurn);
    void SetMinTurn(const xp2::Type<"GameCore::Optional<int>"> & minTurn);
    // XP2 declaration 0x2245c00
    void SetPercentage(int32_t percentage);
    // XP2 declaration 0x227f590
    // XP2 declaration 0x227f5c0
    virtual ~RandomEvent_Damage();
    // XP2 declaration 0x229c890
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229da30
    void SetRandomEventReference(const GameCore::Definition::RandomEvent * randomEventReference);
    // XP2 declaration 0x22f9040
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231da20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DamageTypeHash;  // 0x18
    uint32_t m_RandomEventTypeHash;  // 0x1c
    int32_t m_ExtraRangePercentage;  // 0x20
    int32_t m_FalloutDuration;  // 0x24
    int32_t m_MaxHP;  // 0x28
    int32_t m_MinHP;  // 0x2c
    int32_t m_Percentage;  // 0x30
    xp2::Type<"GameCore::Optional<int>"> m_CoastalLowlandPercentage;  // 0x34
    xp2::Type<"GameCore::Optional<int>"> m_MaxTurn;  // 0x3c
    xp2::Type<"GameCore::Optional<int>"> m_MinTurn;  // 0x44
    String::Basic m_DamageType;  // 0x50
    String::Basic m_RandomEventType;  // 0x58
    const GameCore::Definition::RandomEvent * m_RandomEventReference;  // 0x60
};

} // namespace xp2::GameCore::Definition
