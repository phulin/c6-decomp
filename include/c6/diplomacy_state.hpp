#pragma once

#include "c6/contact.hpp"
#include "c6/city_transfer.hpp"
#include "c6/diplomacy_messages.hpp"
#include "c6/treaty_terms.hpp"

namespace c6::congress { struct EmergencyStore; }
namespace c6::found_city { struct World; }
namespace c6::stats { struct Stats; }
namespace c6::tourism { struct Player; }

namespace c6::diplomacy {

struct TerritoryFilter {
    Int territory, reason;
    bool operator()(const movement::Plot*, const movement::Unit*, const movement::UnitDefinition*) const;
};

struct Expulsion {
    movement::Player* units = nullptr;
    std::vector<Id> order{};
    std::function<PlotCoord(Id)> location{};
    std::function<const movement::Plot*(PlotCoord)> plot{};
    std::function<movement::UnitPlacement(Id)> validator{};
    std::function<void(Id unit, PlotCoord, Id flags, Id options)> set{};
    std::function<skip_turn::Manager&(Id)> operations{};
};

struct DiplomacyState {
    contact::Manager& contacts;
    ProposalEffects& proposals;
    PlayerDiplomacy scratch{};
    WarPlayer scratch_war{};
    city_transfer::Diplomacy scratch_occupation{};
    std::size_t unit_count = 0, yield_count = 6, discussion_count = 0;
    std::array<CityWarWeariness*, 65> city_weariness{};
    std::array<tourism::Player*, 65> tourism{};
    Int science = 3, culture = 4, gold = 2;
    Int incursion_distance = 0;
    Int defensive = 0, ally = 0, friend_share = 0, final_city = 0;
    Int city_state_conquest = 0, raze_percent = 0, city_percent = 0, refund_percent = 0;
    Int liberation_points = 0, liberate_major = 0, liberate_minor = 0, revive = 0;
    Int suzerain_grievances = 0, envoy_grievances = 0;
    std::array<std::vector<Int>, 64> primary_regions{};
    std::function<Int(const found_city::Record&)> region{};
    std::array<found_city::Player*, 64> cities{};
    std::array<stats::Stats*, 64> stats{};
    std::array<Expulsion, 64> units{};
    const found_city::World* city_world = nullptr;
    const congress::EmergencyStore* emergencies = nullptr;
    std::function<std::vector<std::pair<Int, Id>>(PlotCoord)> occupants{};
    std::function<void(Id event, Int owner, Int value)> report{};
    std::function<void(Id notice, Int recipient, Int other, PlotCoord)> notify{};
    std::function<void(Int observer, Int aggressor, Int target, Int amount)> grievance_notice{};
    std::function<Int(Int target, Int observer)> tokens{};
    std::function<const char*(Int)> short_name{};

    void Bind();
    [[nodiscard]] Int turn() const;
    [[nodiscard]] bool major(Int id) const;
    [[nodiscard]] found_city::Record* find(WorkerCityID city) const;
    [[nodiscard]] Int GetDiplomaticCombatBonus(const combat::MeleeUnit*, combat::CombatType) const;
    void BindCombat(combat::MeleeContext&) const;
    void BindPlacement(movement::Placement&) const;
};

const initialization::Player& GetPlayer(const PlayerDiplomacy&);
initialization::Player& EditPlayer(PlayerDiplomacy&);
void SetLastWarmongerPenalty(found_city::Record&, Int player, Int amount);
Int GetLastWarmongerPenalty(const found_city::Record&, Int player);
Int NameToDiplomaticSourceType(Id hash);

struct AddDiploVisibility {
    Int amount = 0, source = -1, origin = -1;
    bool Initialize(Int amount_q8 = 0, Int source_index = -1, const char* source_type = "");
    bool Apply(PlayerDiplomacy&, const contact::Manager&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AddDiploVisibility
public:
    // XP2 declaration 0x2430e70
    virtual ~AddDiploVisibility();  // virtual slot 0
    // XP2 declaration 0x2469550
    AddDiploVisibility();
    // XP2 declaration 0x2343bc0
    static const char * GetTypeName();
    // XP2 declaration 0x2343bd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AddDiploCombatModifier {
    Int source = 0, turns = 0, amount = 0;
    bool religious = false;
    bool Initialize(std::string_view name = "LIBERATION", Int turns_q8 = 0, Int amount_q8 = 0, bool only = false);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AddDiploCombatModifier
public:
    // XP2 declaration 0x2435770
    virtual ~AddDiploCombatModifier();  // virtual slot 0
    // XP2 declaration 0x2572160
    AddDiploCombatModifier();
    // XP2 declaration 0x23a0b40
    static const char * GetTypeName();
    // XP2 declaration 0x23a0b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AddDiploMovementModifier {
    Int source = 0, turns = 0, amount = 0;
    bool Initialize(std::string_view name = "LIBERATION", Int turns_q8 = 0, Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AddDiploMovementModifier
public:
    // XP2 declaration 0x2435790
    virtual ~AddDiploMovementModifier();  // virtual slot 0
    // XP2 declaration 0x25726c0
    AddDiploMovementModifier();
    // XP2 declaration 0x23a0e50
    static const char * GetTypeName();
    // XP2 declaration 0x23a0e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AddDiploYieldModifier {
    Int source = 0, turns = 0, yield = -1, amount = 0;
    bool stack = false;
    bool Initialize(std::string_view name = "LIBERATION", Int yield_index = -1, Int turns_q8 = 0,
                    Int amount_q8 = 0, bool stacking = false);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AddDiploYieldModifier
public:
    // XP2 declaration 0x24357b0
    virtual ~AddDiploYieldModifier();  // virtual slot 0
    // XP2 declaration 0x2572c10
    AddDiploYieldModifier();
    // XP2 declaration 0x23a1130
    static const char * GetTypeName();
    // XP2 declaration 0x23a1140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::diplomacy
