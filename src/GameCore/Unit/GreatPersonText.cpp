#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "au/GameCore/Unit/GreatPersonText.cpp.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c196f0
void GreatPerson::GetPassiveNameText(String::Basic& sText) const {
    sText = "";
    if (Context::Globals::GetGame()) Game::GreatPeople::Get().GetPassiveNameText(GetIndividual(), sText);
}

// Linux XP2 RVA 0x2c19740
void GreatPerson::GetPassiveEffectText(String::Basic& sText) const {
    sText = "";
    if (Context::Globals::GetGame()) Game::GreatPeople::Get().GetPassiveEffectText(GetIndividual(), sText);
}

} // namespace GameCore::Unit
