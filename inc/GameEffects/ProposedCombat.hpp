#pragma once

#include "Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class UnitID; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/CombatTypes.hpp"
#include "GameCore/CombatVersusTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameEffects {

struct ProposedCombat {
    struct PostCombatYield;
    using PostCombatYieldList = eastl::vector<GameEffects::ProposedCombat::PostCombatYield, eastl::allocator>;
    struct PostCombatYield {
        GameCore::YieldTypes m_eYield;
        int m_iPercentDefeatedStrength;
        int m_bOnlyWhenDefeatedEarlierEraUnit;
        int m_bReligiousCombat;
        PostCombatYield();
        // XP2 declaration 0x242ab40
        PostCombatYield(GameCore::YieldTypes eYield, int iPercentDefeatedStrength, int iOnlyWhenDefeatedEarlierEraUnit, int iReligiousCombat);
    };
    const GameCore::Unit::Instance * AttackingUnit;
    const GameCore::District::Instance * AttackingDistrict;
    const GameCore::Unit::Instance * DefendingUnit;
    const GameCore::District::Instance * DefendingDistrict;
    const GameCore::Map::Plot::Instance * Plot;
    const GameCore::CombatTypes CombatType;
    int AttackerStrengthModifier;
    int DefenderStrengthModifier;
    bool bCanCaptureCombatUnits;
    GameCore::UnitTypes eCaptureUnitType;
    GameEffects::ProposedCombat::PostCombatYieldList AttackerPostCombatYields;
    GameEffects::ProposedCombat::PostCombatYieldList DefenderPostCombatYields;
    // XP2 declaration 0x23ca920
    ProposedCombat(const GameCore::Unit::Instance * attacker, const GameCore::Unit::Instance * defender, const GameCore::Map::Plot::Instance * plot, GameCore::CombatTypes combatType);
    // XP2 declaration 0x23ca990
    ProposedCombat(const GameCore::District::Instance * attacker, const GameCore::Unit::Instance * defender, const GameCore::Map::Plot::Instance * plot, GameCore::CombatTypes combatType);
    // XP2 declaration 0x23caa00
    ProposedCombat(const GameCore::Unit::Instance * attacker, const GameCore::District::Instance * defender, const GameCore::Map::Plot::Instance * plot, GameCore::CombatTypes combatType);
    // XP2 declaration 0x23caa70
    ProposedCombat(const GameCore::Unit::Instance * attacker, const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23caae0
    void AdjustOpponentStrengthModifier(GameCore::PlayerTypes ePlayer, int strength);
    // XP2 declaration 0x23508b0
    void AdjustPlayerStrengthModifier(GameCore::PlayerTypes ePlayer, int strength);
    // XP2 declaration 0x236d660
    bool PlayerIsAttacking(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2343720
    bool HasUnit(GameCore::Player::UnitID unitId) const;
    // XP2 declaration 0x23416d0
    bool HasPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x28e0600
    bool CanCaptureCombatUnits() const;
    // XP2 declaration 0x2428f00
    void SetCaptureCombatUnits(bool CanCapture);
    // XP2 declaration 0x28e0990
    GameCore::UnitTypes GetCaptureUnitType() const;
    // XP2 declaration 0x2428f10
    void SetCaptureUnitType(GameCore::UnitTypes eCaptureUnit);
    // XP2 declaration 0x23b4d70
    GameCore::CombatVersusTypes GetVersusType() const;
    // XP2 declaration 0x23cab00
    const GameEffects::ProposedCombat::PostCombatYieldList & GetPostCombatYields(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x23cab20
    void AddPostCombatYield(GameCore::PlayerTypes ePlayer, GameCore::YieldTypes eYield, int iPercentDefeatedStrength, bool bOnlyWhenDefeatedEarlierEraUnit, bool bReligiousCombat);
};

} // namespace GameEffects
