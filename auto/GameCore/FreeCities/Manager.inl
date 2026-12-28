#pragma once
#include "GameCore/FreeCities/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
namespace GameCore::FreeCities {
inline const GameCore::Player::Instance& Manager::GetPlayer() const {
    return *m_player;
}
}
namespace GameCore::FreeCities {
inline void Manager::UninitializeSignals() {
    m_cityTransferredHandle.Unsubscribe();
    m_improvementPillagedHandle.Unsubscribe();
    m_buildingPillagedHandle.Unsubscribe();
    m_districtPillagedHandle.Unsubscribe();
    m_combatOccurredHandle.Unsubscribe();
    m_cityLocationHandle.Unsubscribe();
}
}
