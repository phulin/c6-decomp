#pragma once

#include "Libraries.hpp"

#include "GameCore/WorldBuilder/ValueEntry.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder {

class ValueChangedEntry {
    uint m_kType;
    GameCore::WorldBuilder::ValueEntry m_kOriginal;
    GameCore::WorldBuilder::ValueEntry m_kChanged;
public:
    // XP2 declaration 0x2d74be0
    ValueChangedEntry(uint uiType);
    // XP2 declaration 0x2d74c20
    ValueChangedEntry(GameCore::WorldBuilder::ValueChangedEntry && rhs);
    // XP2 declaration 0x2d66f80
    uint GetType() const;
    // XP2 declaration 0x2d66f90
    const GameCore::WorldBuilder::ValueEntry & GetOriginal() const;
    // XP2 declaration 0x2d75630
    GameCore::WorldBuilder::ValueEntry & EditOriginal();
    // XP2 declaration 0x2d5cbf0
    const GameCore::WorldBuilder::ValueEntry & GetChanged() const;
    // XP2 declaration 0x2d75670
    GameCore::WorldBuilder::ValueEntry & EditChanged();
    // XP2 declaration 0x2d75640
    const GameCore::WorldBuilder::ValueEntry & GetCurrent() const;
private:
    ValueChangedEntry(const GameCore::WorldBuilder::ValueChangedEntry &);
};

} // namespace GameCore::WorldBuilder
