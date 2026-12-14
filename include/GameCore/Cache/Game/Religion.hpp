#pragma once

#include "Localization/String.hpp"

#include "xp2/types.hpp"

namespace GameCore::Cache::Game {

class Religion {
public:
    class Values;
    // XP2 declaration 0x2766ce0
    Religion();
    // XP2 declaration 0x2766cf0
    ~Religion();
    // XP2 declaration 0x2766d00
    void Initialize(const GameCore::Game::Religion * pkGameReligion, bool bInitailizeChildObjects);
    // XP2 declaration 0x2766d10
    // DWARF: static void Fill(const GameCore::Game::Religion * pkGameReligion, GameCore::Cache::Game::Religion::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Game::Religion * pkGameReligion, xp2::Type<"GameCore::Cache::Game::Religion::Values"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x2766df0
    void Uninitialize();
    // XP2 declaration 0x2766e00
    void Update(const GameCore::Game::Religion * pkGameReligion, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2766e30
    // DWARF: static void Check(const GameCore::Game::Religion * pkGameReligion, const GameCore::Cache::Game::Religion::Values & kValues);
    static void Check(const GameCore::Game::Religion * pkGameReligion, const xp2::Type<"GameCore::Cache::Game::Religion::Values"> & kValues);
    // XP2 declaration 0x2766e80
    // DWARF: void Update(const GameCore::Cache::Game::Religion::ReligionList & kReligions);
    void Update(const xp2::Type<"GameCore::Cache::Game::Religion::ReligionList"> & kReligions);
    // XP2 declaration 0x2766e90
    // DWARF: void GetReligions(GameCore::Cache::Game::Religion::ReligionList & kReligions) const;
    void GetReligions(xp2::Type<"GameCore::Cache::Game::Religion::ReligionList"> & kReligions) const;
    // XP2 declaration 0x2766ea0
    // DWARF: Localization::String GetName(GameCore::ReligionTypes eReligion) const;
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
    xp2::Type<"GameCore::Cache::Game::Religion::Values"> m_kValues;  // 0x0
};

class Religion::Values {
public:
    // XP2 declaration 0x27670a0
    Values();
    // XP2 declaration 0x27670b0
    ~Values();
private:
    xp2::Type<"GameCore::Cache::Game::Religion::ReligionList"> m_Religions;  // 0x0
};

} // namespace GameCore::Cache::Game
