#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/EraTypes.hpp"
#include "GameEffects/Requirements/ConstRequirement.hpp"

namespace GameEffects::Requirements {

class OpponentEraAtLeast final : public GameEffects::Requirements::ConstRequirement {
    GameCore::EraTypes m_MinimumEra;
public:
    // XP2 declaration 0x23b65c0
    static const char * GetTypeName();
    // XP2 declaration 0x23b65d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b6640
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
