#include "String/BasicT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Climate/Drought.hpp"
#include "au/GameCore/Game/Climate/Drought.cpp.h"

namespace GameCore::Game::Climate {



















} // namespace GameCore::Game::Climate

// Linux XP2 RVA 0x2972a90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::Drought & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
