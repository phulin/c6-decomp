#pragma once

#include "c6/player_requirements.hpp"

namespace c6::requirements {

class PlayerTypeMatches : public ConstRequirement {
public:
    explicit PlayerTypeMatches(PlayerQueries queries) : queries_(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
private:
    PlayerQueries queries_;
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerTypeMatches
namespace GameEffects::Requirements {
class PlayerTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2435360
    virtual ~PlayerTypeMatches();  // virtual slot 0
    // XP2 declaration 0x2538220
    PlayerTypeMatches();
    // XP2 declaration 0x2389470
    static const char * GetTypeName();
    // XP2 declaration 0x2389480
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
};
}
#endif // XP2 scaffold
