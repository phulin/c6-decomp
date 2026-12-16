#pragma once

#include "Simulation/Movement/Player.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "Simulation/Combat/Healing.hpp"
#include "Simulation/PlayerRoster.hpp"

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <vector>

namespace GameCore::Player { struct Stats; }

namespace Simulation::Initialization {

void RecordPromotion(GameCore::Unit::Instance&, Id promotion);

struct BasePromotion {
    Id type, promotion, count;
};

struct CitizenName {
    bool female, modern;
};

struct WeightedChoice {
    Id index, weight;
};

struct UnitManager;

struct GrantPlayer {
    GameCore::Player::Treasury treasury;
    GameCore::Player::Religion religion;
    GameCore::Player::Techs techs;
    GameCore::Player::Culture culture;
    Policies::PlayerPolicies policies;
    Research::ResearchEffects research_effects{};
    Policies::Observer policy_observer{};
    using List = PlayerRoster<GameCore::Unit::Instance, GameCore::Player::Units>;
    List units{};
    // Formations borrow both unit stores. Keep their owner at a stable address.
    Simulation::Movement::Player movement{.units = {}, .formations = GameCore::Player::Formations(*this)};
    ~GrantPlayer() = default; // Suppress implicit move construction of this aggregate.
    std::vector<Id> build_units{};
    std::vector<BasePromotion> base_promotions{};
    std::vector<CitizenName> names{};
    std::unique_ptr<GameCore::Player::NameManager> name_manager{};
    std::map<Hash, std::map<Hash, Hash>> on_district{};
    Id max_melee = 0, max_ranged = 0;
    std::uint32_t peak_units = 0;
    Combat::PlayerHealing healing{};
    Id dispersal_healing = 0;
    // Indexed by non-naval domain and corps rank respectively.
    Id formation_strength[2][2]{};
    GameCore::Player::Stats* statistics = nullptr;
    bool no_settling = false;
    Id embarked_modifier = 0, upgrade_cost_q8 = 0, album_sales_modifier = 0, wall_attack = 0;
    std::vector<Id> extra_build_by_type{}, wall_attack_by_class{};
    // Borrowed for slot construction and teardown, including stream loads.
    StartingGrants* grants = nullptr;
    UnitManager* unit_manager = nullptr; // Optional borrowed manager for the player lifetime.

    [[nodiscard]] const List& GetList() const;
    [[nodiscard]] List::iterator Begin();
    [[nodiscard]] List::iterator End();
    [[nodiscard]] List::const_iterator Begin() const;
    [[nodiscard]] List::const_iterator End() const;
    [[nodiscard]] Hash GetCount() const;
    [[nodiscard]] Hash GetPeakUnits() const;
    [[nodiscard]] Id GetNumUnitsOfType(Id type) const;
    Hash GetUnitIDs(std::vector<Hash>& out) const;
    void SetSettlingDisabled(bool value);
    [[nodiscard]] bool IsSettlingDisabled() const;
    void ChangeEmbarkedMovementModifier(Id delta);
    [[nodiscard]] Id GetEmbarkedMovementModifier() const;
    void ChangeRockBandAlbumSalesModifier(Id delta);
    [[nodiscard]] Id GetRockBandAlbumSalesModifier() const;
    void ChangeUpgradeCostModifier(Id percent);
    [[nodiscard]] Id GetUpgradeCostModifier() const;
    [[nodiscard]] int GetExtraBuildCharges(GameCore::UnitTypes type) const;
    void ChangeExtraBuildCharges(Id type, Id delta);
    void ChangeEnableWallAttackWholeGame(Id delta);
    void ChangeEnableWallAttackWholeGamePromotionClass(Id promotion_class, Id delta);

    void SetModifiedArmyCorpsStrength(bool non_naval, bool corps, Id delta);
    void RefreshFormationStrength(GameCore::Unit::Instance&) const;
    [[nodiscard]] Id GetModifiedArmyCorpsStrength(bool non_naval, bool corps) const;
    [[nodiscard]] bool HasBasePromotion(Id type, Id promotion) const;
    // Address order of the XP2 stack temporary relative to vector storage.
    // Keep the simulator independent of the allocator and ASLR of the current host.
    enum class PromotionCopyLocation { above_storage, below_storage };
    bool ChangeBasePromotionCount(Id type, Id promotion, Id delta,
        PromotionCopyLocation location = PromotionCopyLocation::above_storage);
    [[nodiscard]] Id GetHealingFromDispersal() const;

    [[nodiscard]] static bool MatchesType(const GameCore::Unit::Instance&, Id type);
    [[nodiscard]] const GameCore::Unit::Instance* Find(Id type) const;
    // Recycled container operations only. No placement, signals or promotion work.
    void ConstructUnitSlots();
    void DestroyUnitSlots();
    void ReleaseUnitSlots();
    [[nodiscard]] Hash UnitCapacity() const;
    [[nodiscard]] GameCore::Unit::Instance* FindUnitSlot(Hash id);
    [[nodiscard]] GameCore::Unit::Instance* AddUnitSlot();
    [[nodiscard]] GameCore::Unit::Instance* AddUnitSlotAt(Hash id);
    List::iterator RemoveUnitSlot(Hash id);
    List::iterator RemoveUnitSlot(List::iterator);
    [[nodiscard]] GameCore::Unit::Instance* FindByID(Simulation::Movement::Id id);
    [[nodiscard]] GameCore::Unit::Instance* CreateAt(Simulation::Movement::Id id);
    [[nodiscard]] Id GetBuildUnit(Id type) const;
    void ChangeAddOnDistrictFounding(Hash district, Hash unit, Id delta);
    [[nodiscard]] const std::map<Hash, Hash>* GetAddOnDistrictFounding(Hash district, Hash* matched,
        std::optional<Hash> replaces = {}) const;
    void UpdateMaxMeleeStrengthTrained(Id value);
    void UpdateMaxRangedStrengthTrained(Id value);
};

} // namespace Simulation::Initialization
