#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects::Requirements {

enum EraAgeTypes { NONE = -1, DARK = -2, GOLDEN = -3, };

} // namespace GameEffects::Requirements

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_ConstRequirement.h"

namespace GameEffects::Requirements {

class OpponentEraAgeMatches final : public GameEffects::Requirements::ConstRequirement {
    int m_Type;
public:
    // XP2 declaration 0x23b6220
    static const char * GetTypeName();
    // XP2 declaration 0x23b6230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b62b0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
