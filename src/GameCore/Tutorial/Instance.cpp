#include "GameCore/Tutorial/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Tutorial/Instance.cpp.h"

namespace GameCore::Tutorial {

// Linux XP2 RVA 0x2c11e00
Instance::Instance(GameCore::Context::Instance * m_pkParent) {
    m_bIsCombatWarned = false;
}

} // namespace GameCore::Tutorial

namespace GameCore::Tutorial {


} // namespace GameCore::Tutorial

// Linux XP2 RVA 0x2c11e20
GameCore::Tutorial::TutorialResults GameCore::Tutorial::Instance::OnUnitMoveTo(
    Unit::Instance*, const PlotCoord&) {
    return TUTORIAL_NO_ACTION;
}

namespace GameCore::Tutorial {
Instance::~Instance() = default;
}
