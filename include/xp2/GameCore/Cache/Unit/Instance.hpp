#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Unit {

class Instance {
public:
    // XP2 declaration 0x2728790
    bool IsDelayedDeath() const;
    // XP2 declaration 0x27287a0
    GameCore::DomainTypes GetDomain() const;
    // XP2 declaration 0x2728800
    GameCore::Player::UnitID GetComponentID() const;
    // XP2 declaration 0x278a480
    GameCore::PlotCoord GetLocation() const;
    // XP2 declaration 0x278a580
    unsigned int GetID() const;
    // XP2 declaration 0x278a6a0
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x27ae420
    const GameCore::Cache::Unit::Archaeology & GetArchaeology() const;
    // XP2 declaration 0x27ae6a0
    const GameCore::Cache::Unit::Experience & GetExperience() const;
    // XP2 declaration 0x27ae920
    const GameCore::Cache::Unit::Ability & GetAbility() const;
    // XP2 declaration 0x27aeba0
    const GameCore::Cache::Unit::GreatPerson & GetGreatPerson() const;
    // XP2 declaration 0x27aee20
    const GameCore::Cache::Unit::Trade & GetTrade() const;
    // XP2 declaration 0x27aee30
    // DWARF: const Data::TypedVariantMap & GetProperties() const;
    const xp2::Type<"Data::TypedVariantMap"> & GetProperties() const;
    // XP2 declaration 0x27aef90
    int GetX() const;
    // XP2 declaration 0x27aefa0
    int GetY() const;
    // XP2 declaration 0x27af0a0
    GameCore::UnitTypes GetUnitType() const;
    // XP2 declaration 0x27af0c0
    GameCore::PlayerTypes GetOriginalOwner() const;
    // XP2 declaration 0x27af120
    bool IsAutomated() const;
    // XP2 declaration 0x27af130
    bool IsDead() const;
    // XP2 declaration 0x27af160
    int GetDamage() const;
    // XP2 declaration 0x27af170
    int GetMaxDamage() const;
    // XP2 declaration 0x27af180
    bool IsReadyToAutomate() const;
    // XP2 declaration 0x27af190
    bool IsReadyToSelect() const;
    // XP2 declaration 0x27af1a0
    bool IsReadyToMove() const;
    // XP2 declaration 0x27af1b0
    bool IsCannotAttack() const;
    // XP2 declaration 0x27af1c0
    bool IsEmbarked() const;
    // XP2 declaration 0x27af1d0
    bool HasPendingOperations() const;
    // XP2 declaration 0x27af1e0
    bool HasMovedIntoZOC() const;
    // XP2 declaration 0x27af1f0
    bool HasHiddenVisibility() const;
    // XP2 declaration 0x27af200
    bool IgnoresZOC() const;
    // XP2 declaration 0x27af210
    int GetCombat() const;
    // XP2 declaration 0x27af220
    int GetRangedCombat() const;
    // XP2 declaration 0x27af230
    int GetBombardCombat() const;
    // XP2 declaration 0x27af240
    int GetAntiAirCombat() const;
    // XP2 declaration 0x27af250
    int GetRange() const;
    // XP2 declaration 0x27af260
    int GetMaxMoves() const;
    // XP2 declaration 0x27af2d0
    GameCore::FixedPoint GetMovesRemaining() const;
    // XP2 declaration 0x27af2f0
    GameCore::FixedPoint GetMovementMovesRemaining() const;
    // XP2 declaration 0x27af310
    GameCore::FixedPoint GetFormationMovesRemaining() const;
    // XP2 declaration 0x27af330
    int GetAttacksRemaining() const;
    // XP2 declaration 0x27af340
    int GetFormationMaxMoves() const;
    // XP2 declaration 0x27af350
    int GetBuildCharges() const;
    // XP2 declaration 0x27af360
    int GetDisasterCharges() const;
    // XP2 declaration 0x27af370
    int GetParkCharges() const;
    // XP2 declaration 0x27af380
    int GetSpreadCharges() const;
    // XP2 declaration 0x27af390
    int GetReligiousHealCharges() const;
    // XP2 declaration 0x27af3a0
    int GetActionCharges() const;
    // XP2 declaration 0x27af3b0
    int GetReligiousStrength() const;
    // XP2 declaration 0x27af410
    GameCore::ReligionTypes GetReligionType() const;
    // XP2 declaration 0x27af420
    int GetFortifyTurns() const;
    // XP2 declaration 0x27af4d0
    const char * GetName() const;
    // XP2 declaration 0x27af530
    GameCore::MilitaryFormationTypes GetMilitaryFormation() const;
    // XP2 declaration 0x27af5a0
    GameCore::FormationClassTypes GetFormationClass() const;
    // XP2 declaration 0x27af5c0
    int GetUpgradeCost() const;
    // XP2 declaration 0x27af5d0
    int GetGreatWorkIndex() const;
    // XP2 declaration 0x27af5e0
    // DWARF: GameCore::Player::ComponentID::IDType GetArchaeologyHomeCity() const;
    xp2::Type<"GameCore::Player::ComponentID::IDType"> GetArchaeologyHomeCity() const;
    // XP2 declaration 0x27af640
    GameCore::UnitOperationTypes GetSpyOperation() const;
    // XP2 declaration 0x27af660
    int GetSpyOperationEndTurn() const;
    // XP2 declaration 0x27af670
    int GetAirSlots() const;
    // XP2 declaration 0x27af680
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
    // XP2 declaration 0x28058d0
    GameCore::HeroClassTypes GetHeroClassType() const;
    // XP2 declaration 0x28058e0
    // DWARF: Localization::String GetLootName() const;
    xp2::Type<"Localization::String"> GetLootName() const;
    // XP2 declaration 0x2805930
    // DWARF: Localization::String GetPursuingSpyName() const;
    xp2::Type<"Localization::String"> GetPursuingSpyName() const;
    // XP2 declaration 0x2805980
    int GetBarbarianTribeIndex() const;
    // XP2 declaration 0x28059d0
    // DWARF: bool GetAirUnits(eastl::vector<const GameCore::Cache::Unit::Instance *, eastl::allocator> * pkUnitList) const;
    bool GetAirUnits(xp2::Type<"eastl::vector<const GameCore::Cache::Unit::Instance *, eastl::allocator>"> * pkUnitList) const;
    // XP2 declaration 0x2805ab0
    GameCore::Definition::UnitReference GetDefinition() const;
    // XP2 declaration 0x2814960
    const GameCore::Cache::Unit::RockBand & GetRockBand() const;
    // XP2 declaration 0x2814970
    GameCore::ResourceTypes GetUpgradeResource() const;
    // XP2 declaration 0x2814980
    int GetUpgradeResourceCost() const;
    // XP2 declaration 0x2c93d70
    GameCore::UnitTypes GetType() const;
    // XP2 declaration 0x2c93d80
    bool IsCombat() const;
private:
    xp2::Type<"GameCore::Cache::Unit::Archaeology"> m_kArchaeology;  // 0x0
    xp2::Type<"GameCore::Cache::Unit::Experience"> m_kExperience;  // 0x20
    xp2::Type<"GameCore::Cache::Unit::GreatPerson"> m_kGreatPerson;  // 0x58
    xp2::Type<"GameCore::Cache::Unit::RockBand"> m_kRockBand;  // 0x80
    xp2::Type<"GameCore::Cache::Unit::Trade"> m_kTrade;  // 0x98
    xp2::Type<"GameCore::Cache::Unit::Ability"> m_kAbility;  // 0xb0
    GameCore::Unit::Reflection::Constants1 m_kConstants;  // 0xd0
    xp2::Type<"GameCore::Unit::Reflection::Variants1"> m_kVariants;  // 0xe0
    xp2::Type<"Data::TypedVariantMap"> m_kProperties;  // 0x198
};

} // namespace xp2::GameCore::Cache::Unit
