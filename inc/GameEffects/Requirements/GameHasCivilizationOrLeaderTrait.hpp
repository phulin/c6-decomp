#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class GameHasCivilizationOrLeaderTrait final : public GameEffects::Requirements::SimpleRequirement {
    const char * m_szTrait;
public:
    // XP2 declaration 0x23b5610
    virtual ~GameHasCivilizationOrLeaderTrait() = default;
    // XP2 declaration 0x23b5550
    static const char * GetTypeName();
    // XP2 declaration 0x23b5560
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b5570
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x23b5580
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b5630
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
