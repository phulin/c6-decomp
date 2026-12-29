#include "Civ6/Src/GameCore/XP2/Common/Tutorial_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Tutorial.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c11de0
OStream& operator<<(OStream& stream, const GameCore::Tutorial::Instance& value) {
    stream << value.m_bIsCombatWarned;
    return stream;
}

// Linux XP2 RVA 0x2c11df0
IStream& operator>>(IStream& stream, GameCore::Tutorial::Instance& value) {
    stream >> value.m_bIsCombatWarned;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/Tutorial/Instance.cpp.h"

namespace GameCore::Tutorial {

// Linux XP2 RVA 0x2c11e00
Instance::Instance(GameCore::Context::Instance * m_pkParent) {
    m_bIsCombatWarned = false;
}

} // namespace GameCore::Tutorial

// Linux XP2 RVA 0x2c11e20
GameCore::Tutorial::TutorialResults GameCore::Tutorial::Instance::OnUnitMoveTo(
    Unit::Instance*, const PlotCoord&) {
    return TUTORIAL_NO_ACTION;
}
