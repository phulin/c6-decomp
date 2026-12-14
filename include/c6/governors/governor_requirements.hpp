#pragma once

#include "xp2/types.hpp"

#include "c6/governors/governor_effects.hpp"

#include <string_view>

namespace c6::modifiers { class RequirementSystem; }

namespace c6::governors {

struct GovernorSignals {
    requirements::Signal<const Site&> established, assigned, removed;
    requirements::Signal<const Instance&, Int> promoted;
    void Dispatch(Signal event, const Instance& governor, Site* city, Int promotion);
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
    std::function<std::optional<const Site*>(const requirements::Object&)> city;
    std::function<const Governors*(Int)> player;
    // Resolve distinct definitions sharing the same requirement type during initialization.
    std::function<GovernorArguments(const requirements::Parameters&)> arguments{};

    bool Register(modifiers::RequirementSystem&, Hash type, std::string_view name) const;
};

class GovernorRequirement : public requirements::SimpleRequirement {
public:
    explicit GovernorRequirement(GovernorQueries queries, std::optional<bool> established = {})
        : queries_(std::move(queries)), require_established_(established.value_or(true)) {}
    ~GovernorRequirement() override;
protected:
    const Instance* Assigned() const;
    void CheckCity(const Site& site);
    void Unsubscribe();
    GovernorQueries queries_;
    bool require_established_;
    requirements::Unsubscribe first_, second_, third_;
};

class CityHasGovernor final : public GovernorRequirement {
public:
    // Linux XP2 RVA 0x25a8530
    CityHasGovernor(GovernorQueries queries, std::optional<bool> established = {})
        : GovernorRequirement(std::move(queries), established) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;
    requirements::State Test() override;
    void OnGovernorEstablished(const Site&);
    void OnGovernorAssigned(const Site&);
    void OnGovernorRemoved(const Site&);

public:
    // XP2 declaration 0x23b1140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b1360
    // XP2 declaration 0x23b1410
    void Destruct();
};

class CityHasGovernorWithXTitles final : public GovernorRequirement {
public:
    // Linux XP2 RVA 0x25a8fa0
    CityHasGovernorWithXTitles(GovernorQueries queries, std::optional<Int> amount_q8 = {},
                               std::optional<bool> established = {});
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;
    requirements::State Test() override;
    void OnGovernorEstablished(const Site&);
    void OnGovernorRemoved(const Site&);
    void OnGovernorPromoted(const Instance&, Int);
private:
    std::optional<Int> amount_q8_;
    Int titles_ = 0;

public:
    // XP2 declaration 0x23b1650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b18e0
    // XP2 declaration 0x23b1990
    void Destruct();
};

class CityHasSpecificGovernorPromotion final : public GovernorRequirement {
public:
    // Linux XP2 RVA 0x25aa220
    CityHasSpecificGovernorPromotion(GovernorQueries queries, Int promotion,
                                     std::optional<bool> established = {});
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;
    requirements::State Test() override;
    void OnGovernorEstablished(const Site&);
    void OnGovernorRemoved(const Site&);
private:
    Int promotion_;

public:
    // XP2 declaration 0x23b1fb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b2190
    // XP2 declaration 0x23b2210
    void Destruct();
};

} // namespace c6::governors
