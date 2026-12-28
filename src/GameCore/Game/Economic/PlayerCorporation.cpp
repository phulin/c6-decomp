#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Economic/PlayerCorporation.hpp"
#include "au/GameCore/Game/Economic/PlayerCorporation.cpp.h"


namespace GameCore::Game::Economic {





} // namespace GameCore::Game::Economic

// Linux XP2 RVA 0x264be20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerCorporation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
