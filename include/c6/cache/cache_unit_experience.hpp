#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::Experience
namespace GameCore::Cache::Unit {
class Experience {
public:
    // XP2 declaration 0x27f4620
    ~Experience();
    // XP2 declaration 0x2801430
    Experience(GameCore::Cache::Unit::Instance * pkParent);
private:
    using PromotionTypeArray = Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1, 0> >;
public:
    // XP2 declaration 0x2801440
    void Initialize(const GameCore::Unit::Experience * pkUnitExperience, bool bInitailizeChildObjects);
    // XP2 declaration 0x2801450
    void Update(const GameCore::Unit::Experience * pkUnitExperience, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2801520
    void Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x28015b0
    int GetExperiencePoints() const;
    // XP2 declaration 0x28015c0
    int GetExperienceForNextLevel() const;
    // XP2 declaration 0x28015d0
    int GetLevel() const;
    // XP2 declaration 0x27b09d0
    bool HasPromotion(GameCore::UnitPromotionTypes ePromotion) const;
    // XP2 declaration 0x28015e0
    void GetPromotions(GameCore::Cache::Unit::Experience::PromotionTypeArray & kPromotions) const;
    // XP2 declaration 0x2801660
    const char * GetVeteranName() const;
    // XP2 declaration 0x2801650
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x28015a0
    static void Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::UnitExperience::Reflection::Constants1 * pkBuffer);
    // XP2 declaration 0x2801550
    static void Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::UnitExperience::Reflection::Variants1 * pkBuffer);
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;  // offset 0x0
private:
    using BoolArray = Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >;
    struct Values;
protected:
    GameCore::Cache::Unit::Experience::Values m_kValues;  // offset 0x8
    // XP2 declaration 0x28014d0
    static void Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::Cache::Unit::Experience::Values & kValues);
    // XP2 declaration 0x2801480
    static void Check(const GameCore::Unit::Experience * pkUnitExperience, const GameCore::Cache::Unit::Experience::Values & kValues);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::Experience::Values
namespace GameCore::Cache::Unit {
struct Experience::Values {
public:
    // XP2 declaration 0x27f4660
    ~Values();
    // XP2 declaration 0x2801670
    Values();
    GameCore::Cache::Unit::Experience::BoolArray m_abHasPromotion;  // offset 0x0
    GameCore::UnitExperience::Reflection::Variants1 m_kVariants;  // offset 0x18
};
}
#endif // XP2 scaffold
