#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_CollectionRequirement.h"

namespace GameEffects::Requirements {

class CollectionCountAtLeast final : public GameEffects::Requirements::CollectionRequirement {
    int m_Count;
public:
    // XP2 declaration 0x2339110
    static const char * GetTypeName();
    // XP2 declaration 0x2339120
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2339130
    virtual bool CollectionRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23391c0
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
