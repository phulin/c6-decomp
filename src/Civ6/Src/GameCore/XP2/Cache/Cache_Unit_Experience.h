#pragma once
namespace GameCore::Cache::UnitExperience::EventStream { class Manager; }

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Cache::UnitExperience::EventStream { class Entry; }
namespace GameCore::Unit { class Experience; }
namespace GameCore::UnitExperience::Reflection { struct Constants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitExperience_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Unit {

class Experience {
    friend class ::GameCore::Cache::UnitExperience::EventStream::Manager;
public:
    struct Values;
private:
    using PromotionTypeArray = ::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> >;
    using BoolArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;
public:
    struct Values {
        GameCore::Cache::Unit::Experience::BoolArray m_abHasPromotion;
        GameCore::UnitExperience::Reflection::Variants1 m_kVariants;
    };
protected:
    GameCore::Cache::Unit::Experience::Values m_kValues;
public:
    // XP2 declaration 0x2801430
    Experience(GameCore::Cache::Unit::Instance * pkParent);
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
    // XP2 declaration 0x28014d0
    static void Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::Cache::Unit::Experience::Values & kValues);
    // XP2 declaration 0x2801480
    static void Check(const GameCore::Unit::Experience * pkUnitExperience, const GameCore::Cache::Unit::Experience::Values & kValues);
};

} // namespace GameCore::Cache::Unit

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
namespace GameCore::Cache::Unit {
inline bool Experience::HasPromotion(GameCore::UnitPromotionTypes ePromotion) const {
    const int index = static_cast<int>(ePromotion);
    return index < m_kValues.m_abHasPromotion.size() ? m_kValues.m_abHasPromotion[index] : false;
}
}
namespace GameCore::Cache::Unit {
inline void Experience::Fill(const GameCore::Unit::Experience*, GameCore::UnitExperience::Reflection::Constants1*) {}
}
