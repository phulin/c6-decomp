#pragma once

#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"

// Linux XP2 RVA 0x2003a10
inline GameCore::PlayerTypes GameCore::AI::CityKnowledge::GetOwner() const {
    return PlayerTypes(m_id.GetOwner());
}

// Linux XP2 RVA 0x2004110
inline bool GameCore::AI::CityKnowledge::OwnedBy(GameCore::PlayerTypes player) const {
    return m_id.GetPlayer() == player;
}
