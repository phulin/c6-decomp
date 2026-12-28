#include "String/BasicT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "au/GameCore/Game/Climate/Storm.cpp.h"

namespace GameCore::Game::Climate {















} // namespace GameCore::Game::Climate

// Linux XP2 RVA 0x2972a40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::Storm & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
