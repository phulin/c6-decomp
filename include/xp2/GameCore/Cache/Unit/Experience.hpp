#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Unit {

class Experience {
public:
    class Values;
    // XP2 declaration 0x27b09d0
    bool HasPromotion(GameCore::UnitPromotionTypes ePromotion) const;
    // XP2 declaration 0x27f4620
    ~Experience();
    // XP2 declaration 0x2801430
    Experience(GameCore::Cache::Unit::Instance * pkParent);
    // XP2 declaration 0x2801440
    void Initialize(const GameCore::Unit::Experience * pkUnitExperience, bool bInitailizeChildObjects);
    // XP2 declaration 0x2801450
    void Update(const GameCore::Unit::Experience * pkUnitExperience, bool bUpdateChildObjects, bool bSyncCheck);
protected:
    // XP2 declaration 0x2801480
    // DWARF: static void Check(const GameCore::Unit::Experience * pkUnitExperience, const GameCore::Cache::Unit::Experience::Values & kValues);
    static void Check(const GameCore::Unit::Experience * pkUnitExperience, const xp2::Type<"GameCore::Cache::Unit::Experience::Values"> & kValues);
    // XP2 declaration 0x28014d0
    // DWARF: static void Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::Cache::Unit::Experience::Values & kValues);
    static void Fill(const GameCore::Unit::Experience * pkUnitExperience, xp2::Type<"GameCore::Cache::Unit::Experience::Values"> & kValues);
public:
    // XP2 declaration 0x2801520
    void Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x2801550
    static void Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::UnitExperience::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x28015a0
    static void Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::UnitExperience::Reflection::Constants1 * pkBuffer);
    // XP2 declaration 0x28015b0
    int GetExperiencePoints() const;
    // XP2 declaration 0x28015c0
    int GetExperienceForNextLevel() const;
    // XP2 declaration 0x28015d0
    int GetLevel() const;
    // XP2 declaration 0x28015e0
    // DWARF: void GetPromotions(GameCore::Cache::Unit::Experience::PromotionTypeArray & kPromotions) const;
    void GetPromotions(xp2::Type<"GameCore::Cache::Unit::Experience::PromotionTypeArray"> & kPromotions) const;
    // XP2 declaration 0x2801650
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x2801660
    const char * GetVeteranName() const;
private:
    GameCore::Cache::Unit::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::Unit::Experience::Values"> m_kValues;  // 0x8
};

class Experience::Values {
public:
    // XP2 declaration 0x27f4660
    ~Values();
    // XP2 declaration 0x2801670
    Values();
private:
    xp2::Type<"GameCore::Cache::Unit::Experience::BoolArray"> m_abHasPromotion;  // 0x0
    xp2::Type<"GameCore::UnitExperience::Reflection::Variants1"> m_kVariants;  // 0x18
};

} // namespace xp2::GameCore::Cache::Unit
