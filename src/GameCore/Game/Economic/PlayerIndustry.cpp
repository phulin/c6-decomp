#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Economic/PlayerIndustry.hpp"
#include "au/GameCore/Game/Economic/PlayerIndustry.cpp.h"

namespace GameCore::Game::Economic {





} // namespace GameCore::Game::Economic

// Linux XP2 RVA 0x264bdd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerIndustry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
