#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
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
