#include "GameCore/Game/Climate/OneOff.hpp"
#include "GameCore/Game/Climate/OneOff.inl"
#include "String/BasicT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/StormID.hpp"
#include "au/GameCore/Game/Climate/OneOff.cpp.h"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x27322c0
OneOff::OneOff()
    : m_eEventType(static_cast<GameCore::RandomEventTypes>(-1)), m_iStartTurn(0), m_vPlots(),
      m_eSeverity(static_cast<GameCore::RandomEventSeverityTypes>(-1)), m_szName() {}

// Linux XP2 RVA 0x273bf50
OneOff::OneOff(const OneOff&) = default;

// Linux XP2 RVA 0x2732250
OneOff::OneOff(OneOff&&) = default;







// Linux XP2 RVA 0x29751d0
AutoVariableString OneOff::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eEventType=%i, m_iStartTurn=%i, m_eSeverity=%i, m_szName=%s",
        m_eEventType, m_iStartTurn, m_eSeverity, m_szName.c_str());
    return text;
}

} // namespace GameCore::Game::Climate

// Linux XP2 RVA 0x2972ae0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::OneOff & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
