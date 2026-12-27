#pragma once
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Emergency/Instance.inl"
#include "GameCore/Game/Instance.hpp"
namespace GameCore::Emergency {
inline void Manager::CheckBackstabStart(Player::Instance * pTarget, Player::Instance * pDefender,
        const Definition::EmergencyAllianceReference & kEmergency, WarTypes eWar) {
    if (!pTarget) return;
    if (!pDefender) return;
    switch (eWar) {
    case static_cast<WarTypes>(0xfb189687):
    case static_cast<WarTypes>(0x1f4de45):
    case static_cast<WarTypes>(0x114b1c94):
        return;
    default:
        break;
    }
    const PlayerTypes target = pTarget->GetID();
    StartEmergency(target, kEmergency, [pDefender](Instance * emergency) {
        emergency->m_Data.resize(1);
        emergency->m_Data[0] = static_cast<uint>(pDefender->GetID());
        emergency->m_DataType = static_cast<Instance::DataTypes>(1);
        emergency->m_sStringData.resize(3);
        emergency->m_sStringData[0] = "";
        emergency->m_sStringData[1] = "";
        emergency->m_sStringData[2] = pDefender->GetName();
    });
}
}
