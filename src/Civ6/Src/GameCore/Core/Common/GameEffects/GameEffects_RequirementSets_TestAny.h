#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSets_SimpleRequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::RequirementSets {

class TestAny final : public GameEffects::RequirementSets::SimpleRequirementSet {
public:
    // XP2 declaration 0x244dab0
    TestAny() = default;
    // XP2 declaration 0x2430ac0
    virtual ~TestAny() = default;
    // XP2 declaration 0x23379f0
    static const char * GetTypeName();
    // XP2 declaration 0x2337a00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2337a20
    virtual bool GetProgress(int & current, int & total) const;
private:
    // XP2 declaration 0x2337b60
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::RequirementSets
