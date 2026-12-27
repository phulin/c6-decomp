#include "GameCore/Emergency/EmergencySignal.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameEffects/ProposedCombat.hpp"

namespace GameCore::Emergency {

// Linux XP2 RVA 0x293a520
EmergencySignal::EmergencySignal() = default;

// Linux XP2 RVA 0x2939020
EmergencySignal::EmergencySignal(const PlayerTypes ePlayer, const Instance * pInstance, const Events::EventTypes eEvent) {
    this->ePlayer = ePlayer;
    eEmergency = pInstance->GetType();
    iStartingTurn = pInstance->GetStartingTurn();
    eTarget = pInstance->GetTarget();
    this->eEvent = eEvent;
}

} // namespace GameCore::Emergency
