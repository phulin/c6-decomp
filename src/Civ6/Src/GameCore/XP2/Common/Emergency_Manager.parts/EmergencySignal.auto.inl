#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
namespace GameCore::Emergency {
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
