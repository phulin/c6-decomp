#pragma once

#include "Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/CollectionRequirement.hpp"

namespace GameEffects::Requirements {

class CollectionAnyMet final : public GameEffects::Requirements::CollectionRequirement {
public:
    // XP2 declaration 0x2338f50
    static const char * GetTypeName();
    // XP2 declaration 0x2338f60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2338f70
    virtual bool GetProgress(int & current, int & total) const;
private:
    // XP2 declaration 0x23390c0
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
