#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class Citizens {
public:
    // XP2 declaration 0x286fd20
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::City::Instance>"> m_pCity;  // 0x0
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiWorkingPlot;  // 0x8
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiForcedWorkingPlot;  // 0x20
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_favoredYields;  // 0x38
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_disfavoredYields;  // 0x50
    int m_iNumUnassignedCitizens;  // 0x68
    int m_iNumCitizensWorkingPlots;  // 0x6c
    bool m_forceUpdatePlotAppeal;  // 0x70
};

} // namespace xp2::GameCore::City
