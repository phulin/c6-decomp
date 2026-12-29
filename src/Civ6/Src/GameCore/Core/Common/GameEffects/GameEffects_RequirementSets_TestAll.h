#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSets_SimpleRequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::RequirementSets {

class TestAll final : public GameEffects::RequirementSets::SimpleRequirementSet {
public:
    // XP2 declaration 0x244d4a0
    TestAll() = default;
    // XP2 declaration 0x2430aa0
    virtual ~TestAll() = default;
    // XP2 declaration 0x23376c0
    static const char * GetTypeName();
    // XP2 declaration 0x23376d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2337720
    virtual bool GetProgress(int & current, int & total) const;
private:
    // XP2 declaration 0x2337850
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::RequirementSets
