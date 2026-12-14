#pragma once

#include "xp2/types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/UnitExperience/Reflection/Variants1.hpp"

namespace GameCore::Cache::Unit {

class Experience {
public:
    using BoolArray = Types::Vector<bool, Types::LinearAlloc::Default<1, 0>>;
    using PromotionTypeArray = Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1, 0>>;

    class Values {
    public:
        // XP2 declaration 0x27f4660
        ~Values();
        // XP2 declaration 0x2801670
        Values();
        BoolArray m_abHasPromotion;  // 0x0
        GameCore::UnitExperience::Reflection::Variants1 m_kVariants;  // 0x18
    };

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
    static void Check(const GameCore::Unit::Experience * pkUnitExperience, const Values & kValues);
    // XP2 declaration 0x28014d0
    // DWARF: static void Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::Cache::Unit::Experience::Values & kValues);
    static void Fill(const GameCore::Unit::Experience * pkUnitExperience, Values & kValues);
public:
    // XP2 declaration 0x2801520
    void Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x2801550
    static void Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::UnitExperience::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x28015a0
    static void Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::UnitExperience::Reflection::Constants1 * pkBuffer);
    int GetExperiencePoints() const;
    int GetExperienceForNextLevel() const;
    int GetLevel() const;
    // XP2 declaration 0x28015e0
    // DWARF: void GetPromotions(GameCore::Cache::Unit::Experience::PromotionTypeArray & kPromotions) const;
    void GetPromotions(PromotionTypeArray & kPromotions) const;
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x2801660
    const char * GetVeteranName() const;
private:
    GameCore::Cache::Unit::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};


static_assert(offsetof(Experience::Values, m_kVariants) == 0x18);

} // namespace GameCore::Cache::Unit
