#pragma once
#include "GameEffects/Collections/PlayerCapturedCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
namespace GameEffects::Collections {
inline PlayerCapturedCities::~PlayerCapturedCities() {
    m_OnCityConqueredEventHandle.Unsubscribe();
    m_OnCityOccupiedEventHandle.Unsubscribe();
    m_OnLastCityOccupiedEventHandle.Unsubscribe();
}
}
namespace GameEffects::Collections {
inline void PlayerCapturedCities::OnCityOccupied(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance* pCity) {
    const auto id = pCity->GetOwner();
    if (pCity && id == m_PlayerId && !GameCore::Context::Globals::GetPlayer(ePlayer).IsFreeCities())
        SimpleCollection::RemoveItem(MakeObject(pCity));
}
}
