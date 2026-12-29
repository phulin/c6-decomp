#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_CollectionRequirement.h"

namespace GameEffects::Requirements {

class CollectionCountGreaterThan final : public GameEffects::Requirements::CollectionRequirement {
    int m_Count;
public:
    // XP2 declaration 0x23393e0
    static const char * GetTypeName();
    // XP2 declaration 0x23393f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2339400
    virtual bool CollectionRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2339490
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
