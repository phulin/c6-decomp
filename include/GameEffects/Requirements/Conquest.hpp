#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects { class RequirementSystem; }

namespace Simulation::Requirements {

struct ConquestQueries {
    using Id = std::int32_t;
    using Lookup = std::function<std::optional<Id>(const Object&)>;
    CityTransfer::World& world;
    std::function<bool(const Object&)> game_context;
    Lookup player, team;
    std::function<GameEffects::ArgumentProcessor(const Parameters&)> arguments;

    bool Register(GameEffects::RequirementSystem&, std::uint32_t, std::string_view);
};

}

namespace GameEffects::Requirements {

class PlayerConqueredXCityStates final : public SimpleRequirement {
public:
    using Id = std::int32_t;
    explicit PlayerConqueredXCityStates(Simulation::Requirements::ConquestQueries&);
    ~PlayerConqueredXCityStates() override;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityConquered(Id, const GameCore::City::Instance*);
private:
    Simulation::Requirements::ConquestQueries& queries_;
    Id threshold_q8_ = 0;
    Simulation::Requirements::Unsubscribe handle_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237cc70
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

class TeamConqueredXCityStates final : public SimpleRequirement {
public:
    using Id = std::int32_t;
    explicit TeamConqueredXCityStates(Simulation::Requirements::ConquestQueries&);
    ~TeamConqueredXCityStates() override;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityConquered(Id, const GameCore::City::Instance*);
    void OnCityCeded(Id, const GameCore::City::Instance*);
    void OnCityReturned(Id, const GameCore::City::Instance*);
private:
    Simulation::Requirements::ConquestQueries& queries_;
    Id threshold_q8_ = 0;
    std::array<Simulation::Requirements::Unsubscribe, 3> handles_{};
    void changed(Id, const GameCore::City::Instance*);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2391a80
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

} // namespace GameEffects::Requirements
