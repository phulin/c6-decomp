#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/ValueEntry.hpp"

namespace GameCore::WorldBuilder {

class ValueChangedEntry {
public:
    // XP2 declaration 0x2d5ae50
    ~ValueChangedEntry();
    // XP2 declaration 0x2d5cbf0
    const GameCore::WorldBuilder::ValueEntry & GetChanged() const;
    // XP2 declaration 0x2d66f80
    unsigned int GetType() const;
    // XP2 declaration 0x2d66f90
    const GameCore::WorldBuilder::ValueEntry & GetOriginal() const;
    // XP2 declaration 0x2d74be0
    ValueChangedEntry(unsigned int uiType);
    // XP2 declaration 0x2d74c20
    ValueChangedEntry(GameCore::WorldBuilder::ValueChangedEntry && rhs);
    // XP2 declaration 0x2d75630
    GameCore::WorldBuilder::ValueEntry & EditOriginal();
    // XP2 declaration 0x2d75640
    const GameCore::WorldBuilder::ValueEntry & GetCurrent() const;
    // XP2 declaration 0x2d75670
    GameCore::WorldBuilder::ValueEntry & EditChanged();
private:
    unsigned int m_kType;  // 0x0
    GameCore::WorldBuilder::ValueEntry m_kOriginal;  // 0x8
    GameCore::WorldBuilder::ValueEntry m_kChanged;  // 0x30
};

} // namespace GameCore::WorldBuilder
