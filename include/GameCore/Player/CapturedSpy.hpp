#pragma once

#include "AutoVariableString.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class CapturedSpy {
public:
    CapturedSpy();
    ~CapturedSpy();
    CapturedSpy(CapturedSpy&&) noexcept;
    CapturedSpy& operator=(CapturedSpy&&) noexcept;
    CapturedSpy& operator=(const CapturedSpy&);
    CapturedSpy(const CapturedSpy&);

    PlayerTypes m_eOwningPlayer;
    unsigned int m_eUnitTypeHash;
    int m_iNameIndex;
    int m_iLevel;
    UnitPromotionTypes m_ePromotion;
    ::Types::Vector<UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0>> m_ePromotions;

    // XP2 declaration 0x2af5290
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
