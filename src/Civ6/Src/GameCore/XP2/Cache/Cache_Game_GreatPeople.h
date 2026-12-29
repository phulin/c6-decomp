#pragma once
namespace GameCore::Cache::Lua { class IGameGreatPeople; }

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class GreatPeople; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameGreatPeople_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Cache::Game {

class GreatPeople {
    friend class ::GameCore::Cache::Lua::IGameGreatPeople;
public:
    struct Values;
    using TimelineVector = eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>;
    struct Values {
        GameCore::Cache::Game::GreatPeople::TimelineVector m_vkPresentTimeline;
        GameCore::Cache::Game::GreatPeople::TimelineVector m_vkPastTimeline;
        // XP2 declaration 0x2757e90
        bool operator==(const GameCore::Cache::Game::GreatPeople::Values & rhs) const;
    };
protected:
    GameCore::Cache::Game::GreatPeople::Values m_kValues;
public:
    // XP2 declaration 0x2757bb0
    GreatPeople();
    // XP2 declaration 0x2757bc0
    ~GreatPeople();
    // XP2 declaration 0x2757bd0
    void Initialize(const GameCore::Game::GreatPeople * pkGameGreatPeople, bool bInitailizeChildObjects);
    // XP2 declaration 0x2757e00
    void Uninitialize();
    // XP2 declaration 0x2757e10
    void Update(const GameCore::Game::GreatPeople * pkGameGreatPeople, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2757f90
    void Update(const GameCore::Cache::Game::GreatPeople::TimelineVector & vkPresentTimeline, const GameCore::Cache::Game::GreatPeople::TimelineVector & vkPastTimeline);
    // XP2 declaration 0x2757fc0
    int GetRecruitCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x2757fe0
    bool CanRecruitPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x2758000
    int GetRejectCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x2758020
    bool CanRejectPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x2758040
    int GetPatronizeCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2758070
    bool CanPatronizePerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x27580a0
    ::String::Basic GetEarnConditionsText(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x27580f0
    int CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes eClass, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2758110
    void GetTimeline(GameCore::Cache::Game::GreatPeople::TimelineVector & kTimeline) const;
    // XP2 declaration 0x2758120
    void GetPastTimeline(GameCore::Cache::Game::GreatPeople::TimelineVector & kTimeline) const;
    // XP2 declaration 0x2757be0
    static void Fill(const GameCore::Game::GreatPeople * pkGameGreatPeople, GameCore::Cache::Game::GreatPeople::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x2757e40
    static void Check(const GameCore::Game::GreatPeople * pkGameGreatPeople, const GameCore::Cache::Game::GreatPeople::Values & kValues);
};

} // namespace GameCore::Cache::Game
