#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/TeamTypes.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class TeamDiplomaticVictory final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::TeamTypes m_Team;
    GameCore::Message::Handle m_OnDiplomaticVPEarnedEventHandle;
public:
    // XP2 declaration 0x23f4070
    // XP2 declaration 0x23f40d0
    virtual ~TeamDiplomaticVictory();
    // XP2 declaration 0x23f3e40
    static const char * GetTypeName();
    // XP2 declaration 0x23f3e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f3e80
    virtual bool GetProgress(int & current, int & total) const;
    // XP2 declaration 0x23f4230
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x23f3f80
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23f40f0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23f41e0
    void OnDiplomaticVPEarned(GameCore::PlayerTypes ePlayer);
};

} // namespace GameEffects::Requirements
