#pragma once
#include "GameCore/AI/Religious.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/Instance.inl"
#include "FAutoArchive.hpp"
#include "GameCore/Player/ComponentID.hpp"
namespace GameCore::AI {
inline GameCore::FixedPoint Religious::YieldBonus(GameCore::YieldTypes yield) const {
    return m_yieldPriorityBoost.get()[static_cast<int>(yield)];
}
}
namespace GameCore::AI {
inline bool Religious::ClaimedHeroes(GameCore::UnitTypes unit) {
    const Game::HeroesManager& heroes = Game::HeroesManager::Get();
    const GameCore::HeroClassTypes heroType =
        static_cast<GameCore::HeroClassTypes>(Game::HeroesManager::GetUnitHeroClassType(unit));
    if (heroType != static_cast<GameCore::HeroClassTypes>(-1)) {
        if (heroes.GetHeroClaimPlayer(heroType) == m_player->GetID()) return true;
    }
    return false;
}
}
namespace GameCore::AI {
inline void Religious::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    InitializeArchive();
    m_player = owner;
}
}
namespace GameCore::AI {
inline FAutoArchive & Religious::GetAutoArchive() {
    return m_syncArchive;
}
}
namespace GameCore::AI {
inline void Religious::ChoosePantheon() {
    m_mustFoundPantheon = true;
}
}
inline bool GameCore::AI::Religious::IsReligionComplete() const { return m_isReligionComplete.get(); }
inline GameCore::ReligionTypes GameCore::AI::Religious::GetFavoredReligion() const { return m_favoredReligion.get(); }
namespace GameCore::AI {
inline void Religious::InitializeArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_RELIGION}.GetBits()
        : UINT32_MAX);
}
}
namespace GameCore::AI {
inline void Religious::SetFavoredReligion(GameCore::ReligionTypes rel) {
    m_favoredReligion = rel;
}
}
