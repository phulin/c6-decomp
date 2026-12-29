#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Tutorial {

enum TutorialResults { TUTORIAL_NO_ACTION = 0, TUTORIAL_CANCEL_MOVEMENT = 1, };

} // namespace GameCore::Tutorial

namespace GameCore::Context { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Tutorial { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Tutorial::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Tutorial::Instance &);
}

namespace GameCore::Tutorial {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Tutorial::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Tutorial::Instance &);
protected:
    bool m_bIsCombatWarned;
public:
    // XP2 declaration 0x2c11e00
    Instance(GameCore::Context::Instance * m_pkParent);
    // XP2 declaration 0x2c11e10
    ~Instance();
    // XP2 declaration 0x2c11e20
    GameCore::Tutorial::TutorialResults OnUnitMoveTo(GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation);
    bool IsCombatWarned() const;
    void SetCombatWarned(bool);
};

} // namespace GameCore::Tutorial

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
namespace GameCore::Tutorial {
inline Instance::~Instance() = default;
}
