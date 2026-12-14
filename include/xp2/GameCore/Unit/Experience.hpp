#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class Experience {
public:
    // XP2 declaration 0x2c180e0
    ~Experience();
    // XP2 declaration 0x2c18dd0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2c3b410
    GameCore::Unit::Experience & operator=(const GameCore::Unit::Experience &);
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::Unit::Instance>"> m_pUnit;  // 0x0
    bool m_bCanPromote;  // 0x8
    bool m_bCanPromoteNotifyNeeded;  // 0x9
    bool m_bExperienceLocked;  // 0xa
    int m_iExperience;  // 0xc
    int m_iLevel;  // 0x10
    int m_iStoredPromotions;  // 0x14
    int m_iPromoteNoFinishMoves;  // 0x18
    xp2::Type<"GameCore::Unit::Experience::NameString"> m_sVeteranName;  // 0x20
    GameCore::FixedPoint m_xGeneralExperienceModifier;  // 0x28
    GameCore::FixedPoint m_xAttackingExperienceModifierPercent;  // 0x2c
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_abPromotionsEarned;  // 0x30
    unsigned int m_uiPromotionArraySize;  // 0x48
};

} // namespace xp2::GameCore::Unit
