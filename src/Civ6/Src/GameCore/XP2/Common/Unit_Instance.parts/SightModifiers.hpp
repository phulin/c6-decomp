#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit { class SightModifiers; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Unit::SightModifiers &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Unit::SightModifiers &);
}

namespace GameCore::Unit {

class SightModifiers {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Unit::SightModifiers &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Unit::SightModifiers &);
    int m_iSightRange;
    GameCore::HiddenVisibilityTypes m_eCanSeeHiddenType;
public:
    // XP2 declaration 0x20e1c00
    int GetSightRange() const;
    // XP2 declaration 0x2c2c100
    void SetSightRange(int iSightRange);
    // XP2 declaration 0x2c2c560
    void SetSeeHiddenType(GameCore::HiddenVisibilityTypes eType);
    // XP2 declaration 0x2c2c550
    GameCore::HiddenVisibilityTypes GetSeeHiddenType() const;
    // XP2 declaration 0x2c2c0a0
    void Reset();
    // XP2 declaration 0x2c2cb60
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
