#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/player.hpp"

namespace c6::requirements {

class PlayerTypeMatches : public ConstRequirement {
public:
    explicit PlayerTypeMatches(PlayerQueries queries) : queries_(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
private:
    PlayerQueries queries_;

public:
    // XP2 declaration 0x2389470
    static const char * GetTypeName();
    // XP2 declaration 0x2389480
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435360
    void Destruct();
    // XP2 declaration 0x2538220
    static void Construct();
};

} // namespace c6::requirements
