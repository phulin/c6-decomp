#pragma once

#include "Simulation/Religion/Types.hpp"

#include <cstdint>
#include <span>

namespace Simulation { struct CityYields; }
namespace Simulation::World { struct Religion; }
namespace GameCore::City { struct Instance; struct Religion; }
namespace GameCore::Unit { struct Instance; }
namespace Simulation::Requirements { template<class... Args> class Signal; }

namespace Simulation::Religion {

struct FaithCity {
    std::uint32_t id;
    Q8 yield = 0;
    const Simulation::CityYields* rates = nullptr;
    // Borrowed owner record for queue eligibility and live Gold prices.
    const GameCore::City::Instance* record = nullptr;
};

struct FaithUnit {
    std::int32_t religious_strength;
    bool enabled_by_religion;
};

struct MajorDiplomacy {
    Id player;
    bool met;
    bool at_war_with_any_major;
};

// One player's inputs. Share the world turn manager's balance and pantheon
// state. City and major lists follow player and manager iteration order.
struct FaithInputs {
    World::Religion& world;
    bool is_human = false;
    bool accepts_notifications = false;
    bool in_anarchy = false;
    std::span<const FaithCity> cities{};
    std::span<const MajorDiplomacy> alive_majors{};
    // Indexed by definition ID.
    std::span<const FaithUnit> units{};
    std::span<const bool> buildings_enabled_by_religion{};
    Q8 tokens = 0;
    Q8 tributaries = 0;
    std::int32_t delegations = 0;
    std::int32_t embassies = 0;
    Q8 alliances = 0;
    Q8 unused_great_people_points = 0;
    Q8 tributaries_percent = 0;
    Q8 great_people_percent = 0;
};

struct FaithYield {
    Q8 base = 0;
    Q8 modifier_percent = 0;
};

enum class FaithItem { unit, building, district };
enum class FaithNotice : std::uint32_t {
    can_purchase = 0x0c0377c5, choose_pantheon = 0x9456ed4a,
    choose_religion = 0xa6fdd52e, choose_belief = 0x276cf66c
};
enum class FaithReport : std::uint32_t {
    balance = 0xbc4e7323, rate = 0x36053ec2
};

struct FaithEffects {
    virtual ~FaithEffects() = default;
    // Standalone cities without a bound record supply these queries. Costs are whole faith.
    virtual bool CanTrain(std::uint32_t city, Id unit) = 0;
    virtual bool CanConstruct(std::uint32_t city, Id building) = 0;
    virtual std::int32_t PurchaseCost(std::uint32_t city, FaithItem kind, Id type, Id formation) = 0;
    virtual void NotifyPurchase(Id player, FaithItem kind, Id type) = 0; // can_purchase
    virtual void Notify(Id player, FaithNotice) = 0;
    virtual void PurchaseSignal(Id player, Q8 projected, Q8 current) = 0;
    virtual void BalanceSignal(Id player, Q8 balance) = 0;
    virtual void Report(Id player, FaithReport) = 0; // Event group 0xb3495127
};

struct PantheonEffects : FaithEffects {
    virtual void BeliefAdded(Id player, Id religion, Id belief) = 0;
    virtual void CityPantheonChanged(GameCore::City::Religion&, Id previous, Id belief) = 0;
    virtual void ReportPantheon(Id player, Id belief) = 0; // 0x565abe26
    virtual void PantheonFounded(Id player, Id belief) = 0;
};

}
