#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Operations {

class CustomParameters {
public:
    // XP2 declaration 0x2a50150
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int iData1;  // 0x0
    int iData2;  // 0x4
    int iData3;  // 0x8
    int iData4;  // 0xc
    unsigned int uiModifiers;  // 0x10
    GameCore::PlotCoord kLocation;  // 0x14
};

} // namespace xp2::GameCore::Operations
