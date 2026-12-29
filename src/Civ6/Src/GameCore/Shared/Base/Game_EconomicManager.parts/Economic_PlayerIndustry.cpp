#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "au/GameCore/Game/Economic/PlayerIndustry.cpp.h"

namespace GameCore::Game::Economic {

} // namespace GameCore::Game::Economic

// Linux XP2 RVA 0x264bdd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerIndustry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
