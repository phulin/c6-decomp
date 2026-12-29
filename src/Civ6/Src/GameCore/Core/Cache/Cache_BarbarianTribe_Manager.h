#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Barbarian { class Manager; }
namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Barbarian {

class Manager {
    struct Values;
    struct Values {
        // XP2 declaration 0x2708a00
        bool operator==(const GameCore::Cache::Barbarian::Manager::Values & rhs) const;
    };
    GameCore::Cache::Barbarian::Manager::Values m_kValues;
public:
    // XP2 declaration 0x2708980
    Manager() = default;
    // XP2 declaration 0x2708990
    ~Manager() = default;
    // XP2 declaration 0x27089a0
    void Initialize(const GameCore::Barbarian::Manager * pkBarbarianManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x27089c0
    void Uninitialize();
    // XP2 declaration 0x27089d0
    void Update(const GameCore::Barbarian::Manager * pkBarbarianManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27089f0
    void Update(const GameCore::Cache::Barbarian::Manager::Values & kValues);
    // XP2 declaration 0x2708a10
    int GetTribeIndexAtLocation(int iX, int iY) const;
    // XP2 declaration 0x2708a60
    GameCore::BarbarianTribeTypes GetTribeType(int iIndex) const;
    // XP2 declaration 0x2708a90
    GameCore::BarbarianNameTypes GetTribeNameType(int iIndex) const;
    // XP2 declaration 0x2708ac0
    GameCore::PlotCoord GetTribeCampLocation(int iIndex) const;
    // XP2 declaration 0x2708b00
    int GetTribeConversionPointsRequired(int iIndex) const;
    // XP2 declaration 0x2708b30
    int GetTribeConversionPoints(int iIndex) const;
    // XP2 declaration 0x2708b60
    int GetTribeConversionPercent(int iIndex) const;
    // XP2 declaration 0x2708b90
    Localization::String GetTribeConversionDisabledHelp(int iIndex) const;
    // XP2 declaration 0x2708c30
    int GetTribeBribeTurnsRemaining(int iIndex, GameCore::PlayerTypes ePlayerType) const;
    // XP2 declaration 0x2708c70
    const GameCore::Cache::Unit::Instance * GetTribeRansomUnit(int iIndex, GameCore::PlayerTypes ePlayerType) const;
    // XP2 declaration 0x2708cc0
    GameCore::PlayerTypes GetTribeInciteTargetPlayer(int iIndex) const;
    // XP2 declaration 0x2708d10
    GameCore::PlayerTypes GetTribeInciteSourcePlayer(int iIndex) const;
    // XP2 declaration 0x2708d60
    int GetTribeInciteCost(int iIndex, GameCore::PlayerTypes eByPlayer, GameCore::PlayerTypes eAgainstPlayer) const;
    // XP2 declaration 0x2708db0
    eastl::vector<GameCore::PlayerTypes, eastl::allocator> GetTribeInciteTargets(int iIndex, GameCore::PlayerTypes eForPlayerType) const;
    // XP2 declaration 0x2708f10
    bool IsClanExcludeUnitType(GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x27089b0
    static void Fill(const GameCore::Barbarian::Manager * pkBarbarianManager, GameCore::Cache::Barbarian::Manager::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x27089e0
    static void Check(const GameCore::Barbarian::Manager * pkBarbarianManager, const GameCore::Cache::Barbarian::Manager::Values & kValues);
};

} // namespace GameCore::Cache::Barbarian
