#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Combat {

class Manager {
public:
    // XP2 declaration 0x28c9780
    static void Uninitialize();
    // XP2 declaration 0x28cca90
    static bool RangedAttackInto(GameCore::District::Instance * pkDistrict, int iX, int iY);
    // XP2 declaration 0x28ccac0
    static bool RangedAttackInto(GameCore::District::Instance * pkDistrict, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28cd070
    static bool TestRangedAttackInto(const GameCore::Unit::Instance * pkUnit, int iX, int iY);
    // XP2 declaration 0x28cd0a0
    static bool TestRangedAttackInto(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28cd0e0
    static bool TestRangedAttackInto(const GameCore::District::Instance * pkDistrict, int iX, int iY);
    // XP2 declaration 0x28cd110
    static bool TestRangedAttackInto(const GameCore::District::Instance * pkDistrict, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28ce400
    static bool WMDStrikeInto(GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce4f0
    static bool WMDStrikeInto(GameCore::District::Instance * pkDistrict, const GameCore::PlotCoord & kSourceLocation, const GameCore::PlotCoord & kTargetLocation, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce5f0
    static GameCore::Unit::Instance * GetBestAntiAir(const GameCore::PlotCoord & kLocation, const GameCore::Unit::Instance * pkDefender, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, const GameCore::District::Instance * pkAttacker, unsigned int uiOptions);
    // XP2 declaration 0x28ce960
    static bool WMDStrikeInto(GameCore::Unit::Instance * pkUnit, int iX, int iY, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce990
    static bool WMDStrikeInto(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28cea90
    static bool IsEnemyAt(const GameCore::Unit::Instance * pkUnit, int iX, int iY);
    // XP2 declaration 0x28ceac0
    static bool IsEnemyAt(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28cedf0
    static bool HasReligiousDefender(const GameCore::Map::ComponentIDFixedVector & kPlotUnits, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, unsigned int uiOptions);
    // XP2 declaration 0x28cf0e0
    static GameCore::District::Instance * GetDefensibleDistrict(const GameCore::PlotCoord & kLocation);
protected:
    // XP2 declaration 0x28cf370
    static bool GenerateICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d4a40
    static bool GenerateUnitICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d4d70
    static bool GenerateCityICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d5660
    static void ResolveICBMCombat(const GameCore::Combat::Results & kResults, unsigned int uiParentEventID);
    // XP2 declaration 0x28dc990
    static bool DetonateWMD(GameCore::PlayerTypes eAttackingPlayer, GameCore::WMDTypes eWMD, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28dd7e0
    static void ResolveUnitICBMCombat(const GameCore::Combat::Results & kResults, unsigned int uiPArentEventID);
    // XP2 declaration 0x28dd980
    static void ResolveDistrictICBMCombat(const GameCore::Combat::Results & kResults, unsigned int uiPArentEventID);
private:
    xp2::Type<"const uint"> COMBAT_LOGGING;
};

} // namespace xp2::GameCore::Combat
