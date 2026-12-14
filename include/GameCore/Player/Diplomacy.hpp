#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

namespace Simulation::Congress { struct EmergencyStore; }
namespace GameCore::City { struct Placement; }
namespace GameCore::Player { struct Stats; }
namespace Simulation::Tourism { struct Player; }

namespace Simulation::Diplomacy {

struct TerritoryFilter {
    Int territory, reason;
    bool operator()(const Simulation::Movement::Plot*, const Simulation::Movement::Unit*, const Simulation::Movement::UnitDefinition*) const;
};

struct Expulsion {
    Simulation::Movement::Player* units = nullptr;
    std::vector<Id> order{};
    std::function<PlotCoord(Id)> location{};
    std::function<const Simulation::Movement::Plot*(PlotCoord)> plot{};
    std::function<Simulation::Movement::UnitPlacement(Id)> validator{};
    std::function<void(Id unit, PlotCoord, Id flags, Id options)> set{};
    std::function<GameCore::Unit::Operations::Manager&(Id)> operations{};
};

struct DiplomacyState {
    Contact::Manager& contacts;
    ProposalEffects& proposals;
    GameCore::Player::Diplomacy scratch{};
    WarPlayer scratch_war{};
    GameCore::AI::Diplomatic scratch_occupation{};
    std::size_t unit_count = 0, yield_count = 6, discussion_count = 0;
    std::array<CityWarWeariness*, 65> city_weariness{};
    std::array<Tourism::Player*, 65> tourism{};
    Int science = 3, culture = 4, gold = 2;
    Int incursion_distance = 0;
    Int defensive = 0, ally = 0, friend_share = 0, final_city = 0;
    Int city_state_conquest = 0, raze_percent = 0, city_percent = 0, refund_percent = 0;
    Int liberation_points = 0, liberate_major = 0, liberate_minor = 0, revive = 0;
    Int suzerain_grievances = 0, envoy_grievances = 0;
    std::array<std::vector<Int>, 64> primary_regions{};
    std::function<Int(const GameCore::City::Instance&)> region{};
    std::array<FoundCity::Player*, 64> cities{};
    std::array<GameCore::Player::Stats*, 64> stats{};
    std::array<Expulsion, 64> units{};
    const GameCore::City::Placement* city_world = nullptr;
    const Congress::EmergencyStore* emergencies = nullptr;
    std::function<std::vector<std::pair<Int, Id>>(PlotCoord)> occupants{};
    std::function<void(Id event, Int owner, Int value)> report{};
    std::function<void(Id notice, Int recipient, Int other, PlotCoord)> notify{};
    std::function<void(Int observer, Int aggressor, Int target, Int amount)> grievance_notice{};
    std::function<Int(Int target, Int observer)> tokens{};
    std::function<const char*(Int)> short_name{};

    void Bind();
    [[nodiscard]] Int turn() const;
    [[nodiscard]] bool major(Int id) const;
    [[nodiscard]] GameCore::City::Instance* find(WorkerCityID city) const;
    [[nodiscard]] Int GetDiplomaticCombatBonus(const Combat::MeleeUnit*, Combat::CombatType) const;
    void BindCombat(Combat::MeleeContext&) const;
    void BindPlacement(GameCore::Rules::Players::Shared::Instance&) const;
};

const GameCore::Player::Instance& GetPlayer(const GameCore::Player::Diplomacy&);
GameCore::Player::Instance& EditPlayer(GameCore::Player::Diplomacy&);
void SetLastWarmongerPenalty(GameCore::City::Instance&, Int player, Int amount);
Int GetLastWarmongerPenalty(const GameCore::City::Instance&, Int player);
Int NameToDiplomaticSourceType(Id hash);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2430e70
struct AddDiploVisibility {
    Simulation::Diplomacy::Int amount = 0, source = -1, origin = -1;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, Simulation::Diplomacy::Int source_index = -1, const char* source_type = "");
    bool Apply(GameCore::Player::Diplomacy&, const Simulation::Contact::Manager&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2469550
    static void Construct();
};

// Linux XP2 RVA 0x2435770
struct AddDiploCombatModifier {
    Simulation::Diplomacy::Int source = 0, turns = 0, amount = 0;
    bool religious = false;
    bool Initialize(std::string_view name = "LIBERATION", Simulation::Diplomacy::Int turns_q8 = 0, Simulation::Diplomacy::Int amount_q8 = 0, bool only = false);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2572160
    static void Construct();
};

// Linux XP2 RVA 0x2435790
struct AddDiploMovementModifier {
    Simulation::Diplomacy::Int source = 0, turns = 0, amount = 0;
    bool Initialize(std::string_view name = "LIBERATION", Simulation::Diplomacy::Int turns_q8 = 0, Simulation::Diplomacy::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25726c0
    static void Construct();
};

// Linux XP2 RVA 0x24357b0
struct AddDiploYieldModifier {
    Simulation::Diplomacy::Int source = 0, turns = 0, yield = -1, amount = 0;
    bool stack = false;
    bool Initialize(std::string_view name = "LIBERATION", Simulation::Diplomacy::Int yield_index = -1, Simulation::Diplomacy::Int turns_q8 = 0,
                    Simulation::Diplomacy::Int amount_q8 = 0, bool stacking = false);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2572c10
    static void Construct();
};

} // namespace GameEffects::Effects
