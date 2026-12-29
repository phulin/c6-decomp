#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Religion; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameReligion_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Game {

class Religion {
public:
    struct Values;
private:
    using ReligionList = eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>;
public:
    struct Values {
        GameCore::Cache::Game::Religion::ReligionList m_Religions;
    };
protected:
    GameCore::Cache::Game::Religion::Values m_kValues;
public:
    // XP2 declaration 0x2766ce0
    Religion();
    // XP2 declaration 0x2766cf0
    ~Religion();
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
    // XP2 declaration 0x2766d10
    static void Fill(const GameCore::Game::Religion * pkGameReligion, GameCore::Cache::Game::Religion::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x2766e30
    static void Check(const GameCore::Game::Religion * pkGameReligion, const GameCore::Cache::Game::Religion::Values & kValues);
};

} // namespace GameCore::Cache::Game
