#pragma once

#include "c6/diplomacy.hpp"
#include "c6/eras.hpp"
#include "c6/movement.hpp"
#include "c6/research.hpp"

#include <set>

namespace c6::city_transfer { struct Diplomacy; }
namespace c6::found_city { struct Player; }
namespace c6::governors { struct Governors; }
namespace c6::trade { struct Manager; }
namespace c6::visibility { struct Manager; }

namespace c6::diplomacy {

struct Relationship {
    bool friendship = false, defensive_pact = false;
    Int met_turn = -1, friendship_turn = -1, alliance_turn = -1, permanent_turn = -1, pact_turn = -1;
    Int grievance = 0, holder = -1, grievance_turn = -1;
    Int tension = 0, tension_turn = -1;
    Int research_tech = -1, research_turn = -1;
    Int joint_target = -1, joint_turn = -1;
    Int war_turn = -1, aggressor = -1, aggressor_turn = -1;
    bool shares_suzerain = false;
    Int shared_turn = -1;
};

struct GovernorModifiers {
    Int alliance_points = 0;
    std::vector<std::pair<Int, Int>> grievances{}; // Amount and turn interval.
    [[nodiscard]] Int GetModifiedGrievancePointsCalculated(Int turn) const;
};

struct RelationSources {
    const found_city::Player* cities = nullptr;
    const initialization::Player* roster = nullptr; // Live city iteration order.
    const city_transfer::Diplomacy* occupation = nullptr;
    const governors::Governors* governors = nullptr;
    std::map<Id, GovernorModifiers> modifiers{}; // Full recycled governor ID.
    research::PlayerTechs* techs = nullptr;
    research::ResearchEffects research_effects{};
    [[nodiscard]] bool IsOccupyingOriginalCapital(Int other) const;
};

enum class RelationSignal {
    friendship, pact, alliance_started, alliance_ended, alliance_level, borders, research_started, research_ended, peace
};

struct RelationEffects {
    // Signals and reports run synchronously, after the corresponding write.
    std::function<void(RelationSignal, Int first, Int second, Int value)> signal{};
    std::function<void(Id event, Int first, Int second, Int value)> report{};
    std::function<void(Id type, Int recipient, Int other)> notify{};
    std::function<void(Int first, Int second, bool add)> visibility{};
    std::function<void(Int owner, Int other)> expel{}, recheck_visibility{};
    std::function<void(WorkerCityID city, Int other)> displace_spies{};
    std::function<Int(Int first, Int second)> same_society{}; // -1 if none.
    visibility::Manager* sight = nullptr;
};

struct DiplomaticRelations : movement::Relations {
    explicit DiplomaticRelations(Int slots = 64);
    std::array<PlayerDiplomacy*, 64> players{};
    std::array<RelationSources, 64> sources{};
    std::vector<Int> ever_alive_majors{};
    std::vector<Relationship> pairs{}; // Same reverse triangular order as movement.
    RelationEffects effects{};
    eras::Speed speed{};
    Int friendship_limit = 0, alliance_limit = 0;
    Int level_two = 0, level_three = 0;
    Int points_multiplier = 0, points_trade = 0, points_society = 0;
    Int grievance_decay_rate = 0, possess_capital = 0, possess_city = 0;
    bool allies_share_visibility = false;
    const trade::Manager* trade = nullptr;
    std::optional<Int> research_alliance{}; // Collection index of hash 0xd22c5d65.
    const research::GameTechs* technologies = nullptr;
    std::set<Int> critical_techs{};

    [[nodiscard]] std::size_t index(Int a, Int b) const;
    [[nodiscard]] bool valid(Int id) const;
    [[nodiscard]] PlayerDiplomacy& player(Int id) const;
    [[nodiscard]] bool HasMet(Int a, Int b) const;
    void SetHasMet(Int a, Int b, Int turn);
    [[nodiscard]] Int GetMetTurn(Int a, Int b) const;
    [[nodiscard]] bool HasDeclaredFriendship(Int a, Int b) const;
    [[nodiscard]] Int GetDeclaredFriendshipTurn(Int a, Int b) const;
    void SetHasDeclaredFriendship(Int a, Int b, bool value, Int turn);
    [[nodiscard]] bool IsInDefensivePact(Int a, Int b) const;
    void SetIsInDefensivePact(Int a, Int b, bool value, Int turn);
    void SetResearchAgreementTech(Int a, Int b, Int tech, Int turn);
    [[nodiscard]] Int GetResearchAgreementTech(Int a, Int b) const;
    void SetJointWarTarget(Int a, Int b, Int target, Int turn);
    [[nodiscard]] Int GetJointWarTarget(Int a, Int b) const;
    [[nodiscard]] bool StartedWarWith(Int a, Int b) const;
    [[nodiscard]] Int GetWarType(Int a, Int b) const;
    [[nodiscard]] Int GetWarChangedTurn(Int a, Int b) const;
    void SetSharesSuzerain(Int a, Int b, bool value, Int turn);
    [[nodiscard]] bool SharesSuzerain(Int a, Int b) const;
    [[nodiscard]] Int GetSharesSuzerainTurn(Int a, Int b) const;
    [[nodiscard]] Int GetAllianceType(Int a, Int b) const;
    [[nodiscard]] Int GetDeclaredAllianceTurn(Int a, Int b) const;
    void SetIsAllied(Int a, Int b, Int type, Int turn);
    void SetPermanentAlliance(Int a, Int b, Int turn);
    void ResetAllianceDuration(Int a, Int b, Int turn);
    [[nodiscard]] Int GetAlliancePointsPerTurn(Int a, Int b, std::span<const Int> living) const;
    [[nodiscard]] Int FindBestTechtoStealFromPlayer(Int owner, Int other) const;

    [[nodiscard]] Int GetGrievanceScore(Int a, Int b) const;
    [[nodiscard]] Int GetTensionScore(Int a, Int b) const;
    [[nodiscard]] Int GetLastTensionIncreaseTurn(Int a, Int b) const;
    void ChangeGrievanceScore(Int a, Int b, Int delta, Int turn);
    void ChangeTensionScore(Int a, Int b, Int delta, Int turn);
    void ChangeGrievanceAndTension(Int a, Int b, Int delta, Int turn);
    [[nodiscard]] Int ComputeGrievanceChangePerTurn(Int a, Int b, Int turn) const;
    void DecayGrievanceScore(Int a, Int b, Int turn);
    void DoTurn(Int turn, std::span<const Int> living);
};

[[nodiscard]] Int CountOutgoingRoutesTo(const trade::Manager&, Int owner, Int other);

} // namespace c6::diplomacy
