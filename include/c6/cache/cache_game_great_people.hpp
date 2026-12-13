#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::GreatPeople
namespace GameCore::Cache::Game {
class GreatPeople {
public:
    // XP2 declaration 0x2757bb0
    GreatPeople();
    // XP2 declaration 0x2757bc0
    ~GreatPeople();
private:
    using TimelineVector = eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>;
public:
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
    String::Basic GetEarnConditionsText(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x27580f0
    int CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes eClass, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2758110
    void GetTimeline(GameCore::Cache::Game::GreatPeople::TimelineVector & kTimeline) const;
    // XP2 declaration 0x2758120
    void GetPastTimeline(GameCore::Cache::Game::GreatPeople::TimelineVector & kTimeline) const;
private:
    struct Values;
public:
    // XP2 declaration 0x2757be0
    static void Fill(const GameCore::Game::GreatPeople * pkGameGreatPeople, GameCore::Cache::Game::GreatPeople::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x2757e40
    static void Check(const GameCore::Game::GreatPeople * pkGameGreatPeople, const GameCore::Cache::Game::GreatPeople::Values & kValues);
protected:
    GameCore::Cache::Game::GreatPeople::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::GreatPeople::Values
namespace GameCore::Cache::Game {
struct GreatPeople::Values {
public:
    // XP2 declaration 0x2758140
    Values();
    // XP2 declaration 0x2758170
    ~Values();
    GameCore::Cache::Game::GreatPeople::TimelineVector m_vkPresentTimeline;  // offset 0x0
    GameCore::Cache::Game::GreatPeople::TimelineVector m_vkPastTimeline;  // offset 0x20
    // XP2 declaration 0x2757e90
    bool operator==(const GameCore::Cache::Game::GreatPeople::Values & rhs) const;
};
}
#endif // XP2 scaffold
