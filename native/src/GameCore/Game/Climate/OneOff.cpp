#include "GameCore/Game/Climate/OneOff.hpp"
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

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2732430
GameCore::Game::Climate::OneOff & OneOff::operator=(GameCore::Game::Climate::OneOff && rhs) {
    // Both member calls take const references even for the rvalue overload.
    return *this = rhs;
}

// Linux XP2 RVA 0x2974dc0
GameCore::RandomEventTypes OneOff::GetType() const {
    return m_eEventType;
}

// Linux XP2 RVA 0x29740e0
const GameCore::Game::Climate::PlotIndexVector & OneOff::GetPlots() const {
    return m_vPlots;
}

// Linux XP2 RVA 0x2974680
const char * OneOff::GetName() const {
    return m_szName.c_str();
}

} // namespace GameCore::Game::Climate
