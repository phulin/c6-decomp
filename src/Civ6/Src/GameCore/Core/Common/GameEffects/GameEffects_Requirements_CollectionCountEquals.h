#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_CollectionRequirement.h"

namespace GameEffects::Requirements {

class CollectionCountEquals final : public GameEffects::Requirements::CollectionRequirement {
    int m_Count;
public:
    // XP2 declaration 0x2339270
    static const char * GetTypeName();
    // XP2 declaration 0x2339280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23393d0
    virtual bool GetProgress(int & current, int & total) const;
private:
    // XP2 declaration 0x2339290
    virtual bool CollectionRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2339320
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
