#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Religion
namespace GameCore::Cache::Game {
class Religion {
public:
    // XP2 declaration 0x2766ce0
    Religion();
    // XP2 declaration 0x2766cf0
    ~Religion();
private:
    using ReligionList = eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>;
public:
    // XP2 declaration 0x2766d00
    void Initialize(const GameCore::Game::Religion * pkGameReligion, bool bInitailizeChildObjects);
    // XP2 declaration 0x2766df0
    void Uninitialize();
    // XP2 declaration 0x2766e00
    void Update(const GameCore::Game::Religion * pkGameReligion, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2766e80
    void Update(const GameCore::Cache::Game::Religion::ReligionList & kReligions);
    // XP2 declaration 0x2766e90
    void GetReligions(GameCore::Cache::Game::Religion::ReligionList & kReligions) const;
    // XP2 declaration 0x2766ea0
    Localization::String GetName(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2766f60
    bool HasBeenFounded(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2766f80
    bool HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2766fa0
    bool IsInSomePantheon(GameCore::BeliefTypes eBelief) const;
    // XP2 declaration 0x2766fc0
    bool IsInSomeReligion(GameCore::BeliefTypes eBelief) const;
    // XP2 declaration 0x2767050
    bool IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2767070
    bool IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2767090
    int GetMinimumFaithNextPantheon() const;
private:
    struct Values;
public:
    // XP2 declaration 0x2766d10
    static void Fill(const GameCore::Game::Religion * pkGameReligion, GameCore::Cache::Game::Religion::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x2766e30
    static void Check(const GameCore::Game::Religion * pkGameReligion, const GameCore::Cache::Game::Religion::Values & kValues);
protected:
    GameCore::Cache::Game::Religion::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Religion::Values
namespace GameCore::Cache::Game {
struct Religion::Values {
public:
    // XP2 declaration 0x27670a0
    Values();
    // XP2 declaration 0x27670b0
    ~Values();
    GameCore::Cache::Game::Religion::ReligionList m_Religions;  // offset 0x0
};
}
#endif // XP2 scaffold
