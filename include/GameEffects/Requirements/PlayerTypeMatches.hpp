#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Player.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x2435360
class PlayerTypeMatches : public ConstRequirement {
public:
    explicit PlayerTypeMatches(PlayerQueries queries) : queries_(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
private:
    PlayerQueries queries_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2538220
    static void Construct();
};

} // namespace c6::requirements
