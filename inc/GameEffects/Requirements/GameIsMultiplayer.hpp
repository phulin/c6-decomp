#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class GameIsMultiplayer final : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237a350
    virtual ~GameIsMultiplayer() = default;
    // XP2 declaration 0x237a320
    static const char * GetTypeName();
    // XP2 declaration 0x237a330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237a340
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237a370
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
