#include "FAutoVariableAccess.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/Units.hpp"
#include "au/GameCore/Player/Units/Passes.cpp.h"

namespace GameCore::Player {







// Linux XP2 RVA 0x2ba5890
void Units::RemoveFreePass(UnitTypes eUnit) {
    ::Types::Vector<UnitTypes, ::Types::LinearAlloc::Default<1, 0> > remaining;
    const auto& current = m_aUnitFreePass.get();
    auto it = current.begin();
    for (; it != current.end(); ++it) {
        const UnitTypes currentUnit = *it;
        if (currentUnit != eUnit) remaining.push_back(currentUnit);
    }
    m_aUnitFreePass.edit() = remaining;
    SetCanEverTrain();
}



} // namespace GameCore::Player
