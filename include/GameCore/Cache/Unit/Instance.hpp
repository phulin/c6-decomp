#pragma once

#include "Localization/String.hpp"

#include "xp2/types.hpp"
#include "GameCore/Cache/Unit/Ability.hpp"
#include "GameCore/Cache/Unit/Archaeology.hpp"
#include "GameCore/Cache/Unit/Experience.hpp"
#include "GameCore/Cache/Unit/GreatPerson.hpp"
#include "GameCore/Cache/Unit/RockBand.hpp"
#include "GameCore/Cache/Unit/Trade.hpp"
#include "GameCore/Unit/Reflection/Constants1.hpp"
#include "GameCore/Unit/Reflection/Variants1.hpp"
#include "Data/typed_variant.hpp"

#include <EASTL/vector.h>

namespace GameCore::Cache::Unit {

class Instance {
public:
    bool IsDelayedDeath() const;
    GameCore::DomainTypes GetDomain() const;
    // XP2 declaration 0x2728800
    GameCore::Player::UnitID GetComponentID() const;
    // XP2 declaration 0x278a480
    GameCore::PlotCoord GetLocation() const;
    unsigned int GetID() const;
    GameCore::PlayerTypes GetOwner() const;
    const GameCore::Cache::Unit::Archaeology & GetArchaeology() const;
    const GameCore::Cache::Unit::Experience & GetExperience() const;
    const GameCore::Cache::Unit::Ability & GetAbility() const;
    const GameCore::Cache::Unit::GreatPerson & GetGreatPerson() const;
    const GameCore::Cache::Unit::Trade & GetTrade() const;
    // DWARF: const Data::TypedVariantMap & GetProperties() const;
    const ::Data::TypedVariantMap & GetProperties() const;
    // XP2 declaration 0x27aef90
    int GetX() const;
    // XP2 declaration 0x27aefa0
    int GetY() const;
    GameCore::UnitTypes GetUnitType() const;
    GameCore::PlayerTypes GetOriginalOwner() const;
    // XP2 declaration 0x27af120
    bool IsAutomated() const;
    // XP2 declaration 0x27af130
    bool IsDead() const;
    int GetDamage() const;
    int GetMaxDamage() const;
    bool IsReadyToAutomate() const;
    bool IsReadyToSelect() const;
    bool IsReadyToMove() const;
    bool IsCannotAttack() const;
    bool IsEmbarked() const;
    bool HasPendingOperations() const;
    bool HasMovedIntoZOC() const;
    bool HasHiddenVisibility() const;
    bool IgnoresZOC() const;
    int GetCombat() const;
    int GetRangedCombat() const;
    int GetBombardCombat() const;
    int GetAntiAirCombat() const;
    int GetRange() const;
    int GetMaxMoves() const;
    // XP2 declaration 0x27af2d0
    GameCore::FixedPoint GetMovesRemaining() const;
    // XP2 declaration 0x27af2f0
    GameCore::FixedPoint GetMovementMovesRemaining() const;
    // XP2 declaration 0x27af310
    GameCore::FixedPoint GetFormationMovesRemaining() const;
    int GetAttacksRemaining() const;
    int GetFormationMaxMoves() const;
    int GetBuildCharges() const;
    int GetDisasterCharges() const;
    int GetParkCharges() const;
    int GetSpreadCharges() const;
    int GetReligiousHealCharges() const;
    int GetActionCharges() const;
    int GetReligiousStrength() const;
    GameCore::ReligionTypes GetReligionType() const;
    int GetFortifyTurns() const;
    // XP2 declaration 0x27af4d0
    const char * GetName() const;
    GameCore::MilitaryFormationTypes GetMilitaryFormation() const;
    GameCore::FormationClassTypes GetFormationClass() const;
    int GetUpgradeCost() const;
    int GetGreatWorkIndex() const;
    // XP2 declaration 0x27af5e0
    // DWARF: GameCore::Player::ComponentID::IDType GetArchaeologyHomeCity() const;
    unsigned int GetArchaeologyHomeCity() const;
    GameCore::UnitOperationTypes GetSpyOperation() const;
    int GetSpyOperationEndTurn() const;
    int GetAirSlots() const;
    GameCore::PlayerTypes GetBarbarianTargetPlayer() const;
    // XP2 declaration 0x27b3a60
    int GetActivityType() const;
    // XP2 declaration 0x27f45b0
    ~Instance();
    // XP2 declaration 0x2804f10
    Instance();
    // XP2 declaration 0x2804fe0
    void Initialize(const GameCore::Unit::Instance * pkUnit, bool bInitailizeChildObjects);
    // XP2 declaration 0x28050e0
    static void Fill(const GameCore::Unit::Instance * pkUnit, GameCore::Unit::Reflection::Constants1 * pkData);
    // XP2 declaration 0x2805100
    static void Fill(const GameCore::Unit::Instance * pkUnit, GameCore::Unit::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x2805530
    void Update(const GameCore::Unit::Instance * pkUnit, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x28056c0
    void Update(const GameCore::Cache::Unit::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x2805720
    void Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x2805730
    void Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x2805740
    void Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x2805750
    void Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x2805760
    void Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x2805780
    void Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x28057a0
    void Update(const GameCore::Cache::Game::EventStream::GamePauseEntry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x2805820
    bool IsHuman() const;
    // XP2 declaration 0x2805850
    int GetFormationUnitCount() const;
    // XP2 declaration 0x2805890
    int GetFormationID() const;
    GameCore::HeroClassTypes GetHeroClassType() const;
    // XP2 declaration 0x28058e0
    // DWARF: Localization::String GetLootName() const;
    Localization::String GetLootName() const;
    // XP2 declaration 0x2805930
    // DWARF: Localization::String GetPursuingSpyName() const;
    Localization::String GetPursuingSpyName() const;
    // XP2 declaration 0x2805980
    int GetBarbarianTribeIndex() const;
    // XP2 declaration 0x28059d0
    // DWARF: bool GetAirUnits(eastl::vector<const GameCore::Cache::Unit::Instance *, eastl::allocator> * pkUnitList) const;
    bool GetAirUnits(eastl::vector<const GameCore::Cache::Unit::Instance *> * pkUnitList) const;
    // XP2 declaration 0x2805ab0
    GameCore::Definition::UnitReference GetDefinition() const;
    const GameCore::Cache::Unit::RockBand & GetRockBand() const;
    GameCore::ResourceTypes GetUpgradeResource() const;
    int GetUpgradeResourceCost() const;
    GameCore::UnitTypes GetType() const;
    // XP2 declaration 0x2c93d80
    bool IsCombat() const;
private:
    GameCore::Cache::Unit::Archaeology m_kArchaeology{this};  // 0x0
    GameCore::Cache::Unit::Experience m_kExperience{this};  // 0x20
    GameCore::Cache::Unit::GreatPerson m_kGreatPerson{this};  // 0x58
    GameCore::Cache::Unit::RockBand m_kRockBand{this};  // 0x80
    GameCore::Cache::Unit::Trade m_kTrade{this};  // 0x98
    GameCore::Cache::Unit::Ability m_kAbility{this};  // 0xb0
    GameCore::Unit::Reflection::Constants1 m_kConstants;  // 0xd0
    GameCore::Unit::Reflection::Variants1 m_kVariants;  // 0xe0
    ::Data::TypedVariantMap m_kProperties;  // 0x198
};

} // namespace GameCore::Cache::Unit
