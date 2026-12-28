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















} // namespace GameCore::Game::Climate

// Linux XP2 RVA 0x2972ae0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::OneOff & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
