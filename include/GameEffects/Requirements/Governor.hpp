#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Objects/Governor.hpp"

#include <string_view>

namespace GameEffects { class RequirementSystem; }

namespace Simulation::Governors {

struct GovernorSignals {
    Requirements::Signal<const Site&> established, assigned, removed;
    Requirements::Signal<const GameCore::Governor::Instance&, Int> promoted;
    void Dispatch(Signal event, const GameCore::Governor::Instance& governor, Site* city, Int promotion);
};

struct GovernorArguments {
    std::optional<bool> established{};
    std::optional<Int> amount_q8{};
    Int promotion = -1;
};

// A disengaged optional means the object has no city interface. An engaged
// null pointer is a city interface with no current city, e.g. an idle governor.
struct GovernorQueries {
    GovernorSignals& signals;
    std::function<std::optional<const Site*>(const Requirements::Object&)> city;
    std::function<const GameCore::Player::Governors*(Int)> player;
    // Resolve distinct definitions sharing the same requirement type during initialization.
    std::function<GovernorArguments(const Requirements::Parameters&)> arguments{};

    bool Register(GameEffects::RequirementSystem&, Hash type, std::string_view name) const;
};

class GovernorRequirement : public GameEffects::Requirements::SimpleRequirement {
public:
    explicit GovernorRequirement(GovernorQueries queries, std::optional<bool> established = {})
        : queries_(std::move(queries)), require_established_(established.value_or(true)) {}
    ~GovernorRequirement() override;
protected:
    const GameCore::Governor::Instance* Assigned() const;
    void CheckCity(const Site& site);
    void Unsubscribe();
    GovernorQueries queries_;
    bool require_established_;
    Requirements::Unsubscribe first_, second_, third_;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b1360
// Linux XP2 RVA 0x23b1410
class CityHasGovernor final : public Simulation::Governors::GovernorRequirement {
public:
    // Linux XP2 RVA 0x25a8530
    CityHasGovernor(Simulation::Governors::GovernorQueries queries, std::optional<bool> established = {})
        : Simulation::Governors::GovernorRequirement(std::move(queries), established) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnGovernorEstablished(const Simulation::Governors::Site&);
    void OnGovernorAssigned(const Simulation::Governors::Site&);
    void OnGovernorRemoved(const Simulation::Governors::Site&);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b18e0
// Linux XP2 RVA 0x23b1990
class CityHasGovernorWithXTitles final : public Simulation::Governors::GovernorRequirement {
public:
    // Linux XP2 RVA 0x25a8fa0
    CityHasGovernorWithXTitles(Simulation::Governors::GovernorQueries queries, std::optional<Simulation::Governors::Int> amount_q8 = {},
                               std::optional<bool> established = {});
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnGovernorEstablished(const Simulation::Governors::Site&);
    void OnGovernorRemoved(const Simulation::Governors::Site&);
    void OnGovernorPromoted(const GameCore::Governor::Instance&, Simulation::Governors::Int);
private:
    std::optional<Simulation::Governors::Int> amount_q8_;
    Simulation::Governors::Int titles_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b2190
// Linux XP2 RVA 0x23b2210
class CityHasSpecificGovernorPromotion final : public Simulation::Governors::GovernorRequirement {
public:
    // Linux XP2 RVA 0x25aa220
    CityHasSpecificGovernorPromotion(Simulation::Governors::GovernorQueries queries, Simulation::Governors::Int promotion,
                                     std::optional<bool> established = {});
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnGovernorEstablished(const Simulation::Governors::Site&);
    void OnGovernorRemoved(const Simulation::Governors::Site&);
private:
    Simulation::Governors::Int promotion_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
