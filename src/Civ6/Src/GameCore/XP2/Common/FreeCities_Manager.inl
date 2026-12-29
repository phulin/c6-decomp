#pragma once

#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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
