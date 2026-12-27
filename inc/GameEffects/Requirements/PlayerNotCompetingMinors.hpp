#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerNotCompetingMinors final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerGaveInfluenceToken;
public:
    // XP2 declaration 0x23c17d0
    // XP2 declaration 0x23c1830
    virtual ~PlayerNotCompetingMinors();
    // XP2 declaration 0x23c1700
    static const char * GetTypeName();
    // XP2 declaration 0x23c1710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c1720
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c1850
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c1980
    void OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b, int iTokensReceived);
};

} // namespace GameEffects::Requirements
