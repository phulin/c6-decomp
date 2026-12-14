#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game {

class GreatPeople {
public:
    class Values;
    // XP2 declaration 0x2757bb0
    GreatPeople();
    // XP2 declaration 0x2757bc0
    ~GreatPeople();
    // XP2 declaration 0x2757bd0
    void Initialize(const GameCore::Game::GreatPeople * pkGameGreatPeople, bool bInitailizeChildObjects);
    // XP2 declaration 0x2757be0
    // DWARF: static void Fill(const GameCore::Game::GreatPeople * pkGameGreatPeople, GameCore::Cache::Game::GreatPeople::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Game::GreatPeople * pkGameGreatPeople, xp2::Type<"GameCore::Cache::Game::GreatPeople::Values"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x2757e00
    void Uninitialize();
    // XP2 declaration 0x2757e10
    void Update(const GameCore::Game::GreatPeople * pkGameGreatPeople, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2757e40
    // DWARF: static void Check(const GameCore::Game::GreatPeople * pkGameGreatPeople, const GameCore::Cache::Game::GreatPeople::Values & kValues);
    static void Check(const GameCore::Game::GreatPeople * pkGameGreatPeople, const xp2::Type<"GameCore::Cache::Game::GreatPeople::Values"> & kValues);
    // XP2 declaration 0x2757f90
    // DWARF: void Update(const GameCore::Cache::Game::GreatPeople::TimelineVector & vkPresentTimeline, const GameCore::Cache::Game::GreatPeople::TimelineVector & vkPastTimeline);
    void Update(const xp2::Type<"GameCore::Cache::Game::GreatPeople::TimelineVector"> & vkPresentTimeline, const xp2::Type<"GameCore::Cache::Game::GreatPeople::TimelineVector"> & vkPastTimeline);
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
    String::Basic GetEarnConditionsText(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x27580f0
    int CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes eClass, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2758110
    // DWARF: void GetTimeline(GameCore::Cache::Game::GreatPeople::TimelineVector & kTimeline) const;
    void GetTimeline(xp2::Type<"GameCore::Cache::Game::GreatPeople::TimelineVector"> & kTimeline) const;
    // XP2 declaration 0x2758120
    // DWARF: void GetPastTimeline(GameCore::Cache::Game::GreatPeople::TimelineVector & kTimeline) const;
    void GetPastTimeline(xp2::Type<"GameCore::Cache::Game::GreatPeople::TimelineVector"> & kTimeline) const;
private:
    xp2::Type<"GameCore::Cache::Game::GreatPeople::Values"> m_kValues;  // 0x0
};

class GreatPeople::Values {
public:
    // XP2 declaration 0x2757e90
    bool operator==(const GreatPeople::Values & rhs) const;
    // XP2 declaration 0x2758140
    Values();
    // XP2 declaration 0x2758170
    ~Values();
private:
    xp2::Type<"GameCore::Cache::Game::GreatPeople::TimelineVector"> m_vkPresentTimeline;  // 0x0
    xp2::Type<"GameCore::Cache::Game::GreatPeople::TimelineVector"> m_vkPastTimeline;  // 0x20
};

} // namespace xp2::GameCore::Cache::Game
