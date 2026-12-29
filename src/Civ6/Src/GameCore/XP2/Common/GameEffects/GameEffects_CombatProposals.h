#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <utility>
#include <vector>
#include <EASTL/vector.h>

namespace GameCore::Player { class ComponentID; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class Instance; }
namespace GameEffects { struct ProposedCombat; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameEffects {

class CombatProposals {
public:
    using Handle = uint32_t;
private:
    using CombatProposedEvent = GameCore::Message::Signal<void (const std::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >;
    GameEffects::Instance & m_GameEffects;
    uint m_Counter;
    GameEffects::CombatProposals::CombatProposedEvent m_CombatProposedEvent;
    std::map<GameCore::PlayerTypes, GameCore::Message::Signal<void (const std::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::less<GameCore::PlayerTypes>, std::allocator<std::pair<const GameCore::PlayerTypes, GameCore::Message::Signal<void (const std::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > > > > m_PlayerCombatProposedSignals;
    std::map<GameCore::Player::ComponentID, GameCore::Message::Signal<void (const std::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::less<GameCore::Player::ComponentID>, std::allocator<std::pair<const GameCore::Player::ComponentID, GameCore::Message::Signal<void (const std::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > > > > m_UnitCombatProposedSignals;
    GameCore::Message::Handle m_PlayerCombatProposedRouterHandle;
    GameCore::Message::Handle m_UnitCombatProposedRouterHandle;
    std::vector<unsigned int, std::allocator<unsigned int> > m_Handles;
    GameEffects::ModifierObjectReferenceList m_Objects;
public:
    // XP2 declaration 0x23ca1a0
    CombatProposals(GameEffects::Instance & gameEffects);
    // XP2 declaration 0x23ca3a0
    ~CombatProposals();
    CombatProposals(const GameEffects::CombatProposals &);
    CombatProposals(GameEffects::CombatProposals &&);
    GameEffects::CombatProposals & operator=(const GameEffects::CombatProposals &);
    GameEffects::CombatProposals & operator=(GameEffects::CombatProposals &&);
    // XP2 declaration 0x23ca480
    GameEffects::CombatProposals::Handle ProposeCombat(const GameEffects::ProposedCombat & combatToCopy);
    // XP2 declaration 0x23ca5d0
    void ForgetCombat(GameEffects::CombatProposals::Handle handle);
    // XP2 declaration 0x2328730
    void ForgetAllCombat();
    // XP2 declaration 0x23ca7c0
    GameEffects::ModifierReferenceList GetModifiers(GameEffects::CombatProposals::Handle handle) const;
    // XP2 declaration 0x23ca8a0
    const GameEffects::ProposedCombat * GetCombatInfo(GameEffects::CombatProposals::Handle handle) const;
    // XP2 declaration 0x2341480
    const GameEffects::ModifierObjectReferenceList & GetCollection() const;
    // XP2 declaration 0x2399890
    GameEffects::CombatProposals::CombatProposedEvent & GetCombatProposedEvent();
    // XP2 declaration 0x2341590
    GameCore::Message::Handle WhenPlayerCombatProposed(GameCore::PlayerTypes ePlayer, std::function<void (const std::shared_ptr<GameEffects::IModifierObject> &)> func);
    // XP2 declaration 0x2343600
    GameCore::Message::Handle WhenUnitCombatProposed(GameCore::Player::ComponentID unitId, std::function<void (const std::shared_ptr<GameEffects::IModifierObject> &)> func);
};

} // namespace GameEffects

namespace GameCore::District { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class UnitID; }
namespace GameCore::Unit { class Instance; }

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

// Linux XP2 RVA 0x28e0600
inline bool GameEffects::ProposedCombat::CanCaptureCombatUnits() const {
    return bCanCaptureCombatUnits;
}

inline void GameEffects::ProposedCombat::SetCaptureCombatUnits(bool CanCapture) {
    this->bCanCaptureCombatUnits = CanCapture;
}

inline GameCore::UnitTypes GameEffects::ProposedCombat::GetCaptureUnitType() const { return eCaptureUnitType; }

inline void GameEffects::ProposedCombat::SetCaptureUnitType(GameCore::UnitTypes value) { this->eCaptureUnitType = value; }

// Linux XP2 RVA 0x242ab40
inline GameEffects::ProposedCombat::PostCombatYield::PostCombatYield(
    GameCore::YieldTypes eYield, int iPercentDefeatedStrength,
    int iOnlyWhenDefeatedEarlierEraUnit, int iReligiousCombat)
    : m_eYield(eYield),
      m_iPercentDefeatedStrength(iPercentDefeatedStrength),
      m_bOnlyWhenDefeatedEarlierEraUnit(iOnlyWhenDefeatedEarlierEraUnit),
      m_bReligiousCombat(iReligiousCombat) {}
