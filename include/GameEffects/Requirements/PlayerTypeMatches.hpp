#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Player.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2435360
class PlayerTypeMatches : public ConstRequirement {
public:
    explicit PlayerTypeMatches(Simulation::Requirements::PlayerQueries queries) : queries_(std::move(queries)) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
private:
    Simulation::Requirements::PlayerQueries queries_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2538220
    static void Construct();
};

} // namespace GameEffects::Requirements
