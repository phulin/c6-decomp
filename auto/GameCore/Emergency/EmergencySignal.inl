#pragma once
#include "GameCore/Emergency/EmergencySignal.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Emergency/Instance.hpp"
namespace GameCore::Emergency {
inline EmergencySignal::EmergencySignal() = default;
}
namespace GameCore::Emergency {
inline EmergencySignal::EmergencySignal(const PlayerTypes ePlayer, const Instance * pInstance, const Events::EventTypes eEvent) {
    this->ePlayer = ePlayer;
    eEmergency = pInstance->GetType();
    iStartingTurn = pInstance->GetStartingTurn();
    eTarget = pInstance->GetTarget();
    this->eEvent = eEvent;
}
}
