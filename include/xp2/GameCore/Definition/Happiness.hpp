#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Happiness : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fe3b0
    void SetHappinessType(const char * happinessType);
    // XP2 declaration 0x21fe3f0
    void SetName(const char * name);
    // XP2 declaration 0x22397c0
    Happiness();
    // XP2 declaration 0x2239840
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2239850
    // DWARF: void SetGrowthModifier(const GameCore::Optional<float> & growthModifier);
    void SetGrowthModifier(const xp2::Type<"GameCore::Optional<float>"> & growthModifier);
    // XP2 declaration 0x2239880
    // DWARF: void SetMaximumAmenityScore(const GameCore::Optional<int> & maximumAmenityScore);
    void SetMaximumAmenityScore(const xp2::Type<"GameCore::Optional<int>"> & maximumAmenityScore);
    // XP2 declaration 0x2239890
    // DWARF: void SetMinimumAmenityScore(const GameCore::Optional<int> & minimumAmenityScore);
    void SetMinimumAmenityScore(const xp2::Type<"GameCore::Optional<int>"> & minimumAmenityScore);
    // XP2 declaration 0x22398a0
    // DWARF: void SetNonFoodYieldModifier(const GameCore::Optional<float> & nonFoodYieldModifier);
    void SetNonFoodYieldModifier(const xp2::Type<"GameCore::Optional<float>"> & nonFoodYieldModifier);
    // XP2 declaration 0x22398b0
    void SetRebellionPoints(int32_t rebellionPoints);
    // XP2 declaration 0x227d0f0
    // XP2 declaration 0x227d120
    virtual ~Happiness();
    // XP2 declaration 0x22dba10
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c940
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2907630
    const char * GetHappinessType() const;
    // XP2 declaration 0x295d400
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_HappinessTypeHash;  // 0x18
    int32_t m_RebellionPoints;  // 0x1c
    xp2::Type<"GameCore::Optional<int>"> m_MaximumAmenityScore;  // 0x20
    xp2::Type<"GameCore::Optional<int>"> m_MinimumAmenityScore;  // 0x28
    xp2::Type<"GameCore::Optional<float>"> m_GrowthModifier;  // 0x30
    xp2::Type<"GameCore::Optional<float>"> m_NonFoodYieldModifier;  // 0x38
    String::Basic m_HappinessType;  // 0x40
    String::Basic m_Name;  // 0x48
};

} // namespace xp2::GameCore::Definition
