#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_CollectionRequirement.h"

namespace GameEffects::Requirements {

class CollectionAllMet final : public GameEffects::Requirements::CollectionRequirement {
    unsigned int m_MinimumCount;
public:
    // XP2 declaration 0x2338d00
    static const char * GetTypeName();
    // XP2 declaration 0x2338d10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2338d20
    virtual bool GetProgress(int & current, int & total) const;
private:
    // XP2 declaration 0x2338e50
    virtual bool CollectionRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2338ee0
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
