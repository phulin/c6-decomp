#pragma once
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_PlayerCapturedCities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
namespace GameEffects::Collections {
inline void PlayerCapturedCities::OnCityOccupied(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance* pCity) {
    const auto id = pCity->GetOwner();
    if (pCity && id == m_PlayerId && !GameCore::Context::Globals::GetPlayer(ePlayer).IsFreeCities())
        SimpleCollection::RemoveItem(MakeObject(pCity));
}
}
