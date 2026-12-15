#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2435360
class PlayerTypeMatches final : public ConstRequirement {
public:
    PlayerTypeMatches();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool OnInitialize(const RequirementParameters&) override;
};

} // namespace GameEffects::Requirements
