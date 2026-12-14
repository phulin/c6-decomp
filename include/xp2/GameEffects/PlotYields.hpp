#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class PlotYields {
public:
    // XP2 declaration 0x23f1810
    ~PlotYields();
    // XP2 declaration 0x23f1b40
    // DWARF: GameEffects::ModifierReferenceList GetModifiers(GameEffects::PlotYields::Handle handle);
    GameEffects::ModifierReferenceList GetModifiers(xp2::Type<"GameEffects::PlotYields::Handle"> handle);
private:
    xp2::Type<"GameEffects::Instance &"> m_GameEffects;  // 0x0
    unsigned int m_Counter;  // 0x8
    GameEffects::SignalWithObject m_CollectionItemAddedEvent;  // 0x10
    xp2::Type<"std::__1::vector<unsigned int, GameEffects::Memory::Allocator<unsigned int> >"> m_ObjectHandles;  // 0x28
    GameEffects::ModifierObjectReferenceList m_Objects;  // 0x40
};

} // namespace xp2::GameEffects
