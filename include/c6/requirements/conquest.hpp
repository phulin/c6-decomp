#pragma once

#include "xp2/types.hpp"

#include "c6/city_transfer/city_transfer.hpp"
#include "c6/modifiers/modifier_arguments.hpp"

namespace c6::modifiers { class RequirementSystem; }

namespace c6::requirements {

struct ConquestQueries {
    using Id = std::int32_t;
    using Lookup = std::function<std::optional<Id>(const Object&)>;
    city_transfer::World& world;
    std::function<bool(const Object&)> game_context;
    Lookup player, team;
    std::function<modifiers::ArgumentProcessor(const Parameters&)> arguments;

    bool Register(modifiers::RequirementSystem&, std::uint32_t, std::string_view);
};

class PlayerConqueredXCityStates final : public SimpleRequirement {
public:
    using Id = std::int32_t;
    explicit PlayerConqueredXCityStates(ConquestQueries&);
    ~PlayerConqueredXCityStates() override;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityConquered(Id, const found_city::Record*);
private:
    ConquestQueries& queries_;
    Id threshold_q8_ = 0;
    Unsubscribe handle_;

public:
    // XP2 declaration 0x237cc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237cc70
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x237cf30
    void Destruct();
};

class TeamConqueredXCityStates final : public SimpleRequirement {
public:
    using Id = std::int32_t;
    explicit TeamConqueredXCityStates(ConquestQueries&);
    ~TeamConqueredXCityStates() override;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityConquered(Id, const found_city::Record*);
    void OnCityCeded(Id, const found_city::Record*);
    void OnCityReturned(Id, const found_city::Record*);
private:
    ConquestQueries& queries_;
    Id threshold_q8_ = 0;
    std::array<Unsubscribe, 3> handles_{};
    void changed(Id, const found_city::Record*);

public:
    // XP2 declaration 0x2391a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2391a80
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x2391f20
    void Destruct();
};

} // namespace c6::requirements
