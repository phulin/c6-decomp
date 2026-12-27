#pragma once
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Barbarian/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Barbarian/Manager.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
inline ::Data::TypedVariantMap & GameCore::Barbarian::Instance::EditDynamicProperties() { return m_kProperties; }
inline void GameCore::Barbarian::Instance::SetAlive(bool value) { this->m_living = value; }
namespace GameCore::Barbarian {
inline PlotCoord Instance::GetCampLocation() const {
    return m_campLocation;
}
}
namespace GameCore::Barbarian {
inline const Instance::ClanPlayerStats & Instance::GetStats(PlayerTypes ePlayer) const {
    return m_aClanPlayerStats[uint(ePlayer)];
}
}
namespace GameCore::Barbarian {
inline Instance::ClanPlayerStats & Instance::EditStats(PlayerTypes ePlayer) {
    return m_aClanPlayerStats[uint(ePlayer)];
}
}
namespace GameCore::Barbarian {
inline void Instance::SetRampageTarget(PlayerTypes ePlayer) {
    if (m_rampageTarget != ePlayer) m_rampageTarget = ePlayer;
}
}
namespace GameCore::Barbarian {
inline bool Instance::HasClanTech(TechTypes eTech) const {
    for (auto tech : m_clanTechs)
        if (tech == eTech) return true;
    return false;
}
}
namespace GameCore::Barbarian {
inline void Instance::ChangeConversionPoints(int iDelta) {
    if (!IsConversionEnabled()) return;
    const int next = int(unsigned(m_iConversionPoints) + unsigned(iDelta));
    SetConversionPoints(next < 0 ? 0 : next);
}
}
namespace GameCore::Barbarian {
inline int Instance::GetConversionPercent() const {
    const auto& manager = Manager::Get();
    if (!manager.GetClansManager().IsActive()) return 0;
    const int threshold = manager.GetClansManager().GetConversionPointThreshold();
    return threshold > 0 ? int(unsigned(m_iConversionPoints) * 100u) / threshold : 0;
}
}
namespace GameCore::Barbarian {
inline int Instance::GetPlayerBribeTurnsRemaining(PlayerTypes ePlayer) const {
    const int index = int(ePlayer);
    if (index < 0 || index >= int(m_aPlayerBribeTurnsRemaining.size())) return 0;
    return m_aPlayerBribeTurnsRemaining[index];
}
}
namespace GameCore::Barbarian {
inline void Instance::ChangePlayerBribeTurnsRemaining(PlayerTypes ePlayer, int iDelta) {
    const int index = int(ePlayer);
    if (index < 0 || index >= int(m_aPlayerBribeTurnsRemaining.size())) return;
    const int next = int(unsigned(m_aPlayerBribeTurnsRemaining[index]) + unsigned(iDelta));
    SetPlayerBribeTurnsRemaining(ePlayer, next < 0 ? 0 : next);
}
}
namespace GameCore::Barbarian {
inline PlayerTypes Instance::SelectInciteTarget(PlayerTypes eByPlayer) const {
    const auto & kTargetsForPlayer = GetAvailableInciteTargetsForPlayer(eByPlayer);
    const auto first = kTargetsForPlayer.begin();
    if (first != kTargetsForPlayer.end()) return first->m_Element;
    return PlayerTypes::NO_PLAYER;
}
}
namespace GameCore::Barbarian {
inline const eastl::vector<TechTypes, eastl::allocator> Instance::GetStolenTechs() const {
    return m_clanTechs;
}
}
