#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "au/GameCore/Game/Climate/Storm.cpp.h"

namespace GameCore::Game::Climate {

} // namespace GameCore::Game::Climate

// Linux XP2 RVA 0x2972a40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::Storm & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
