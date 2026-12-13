#pragma once

#include "c6/governor_effects.hpp"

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
    using GovernorRequirement::GovernorRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;
    requirements::State Test() override;
    void OnGovernorEstablished(const Site&);
    void OnGovernorAssigned(const Site&);
    void OnGovernorRemoved(const Site&);

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasGovernor
public:
    // XP2 declaration 0x25a8530
    CityHasGovernor();
    // XP2 declaration 0x23b1360
    // XP2 declaration 0x23b1410
    virtual ~CityHasGovernor();  // virtual slot 0
    // XP2 declaration 0x23b1140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class CityHasGovernorWithXTitles final : public GovernorRequirement {
public:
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasGovernorWithXTitles
public:
    // XP2 declaration 0x25a8fa0
    CityHasGovernorWithXTitles();
    // XP2 declaration 0x23b18e0
    // XP2 declaration 0x23b1990
    virtual ~CityHasGovernorWithXTitles();  // virtual slot 0
    // XP2 declaration 0x23b1650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class CityHasSpecificGovernorPromotion final : public GovernorRequirement {
public:
    CityHasSpecificGovernorPromotion(GovernorQueries queries, Int promotion,
                                     std::optional<bool> established = {});
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;
    requirements::State Test() override;
    void OnGovernorEstablished(const Site&);
    void OnGovernorRemoved(const Site&);
private:
    Int promotion_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasSpecificGovernorPromotion
public:
    // XP2 declaration 0x25aa220
    CityHasSpecificGovernorPromotion();
    // XP2 declaration 0x23b2190
    // XP2 declaration 0x23b2210
    virtual ~CityHasSpecificGovernorPromotion();  // virtual slot 0
    // XP2 declaration 0x23b1fb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::governors
