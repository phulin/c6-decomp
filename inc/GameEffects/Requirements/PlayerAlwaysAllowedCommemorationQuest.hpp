#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/CommemorationTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerAlwaysAllowedCommemorationQuest final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCommemorationBegun;
public:
    // XP2 declaration 0x23b7240
    // XP2 declaration 0x23b72a0
    virtual ~PlayerAlwaysAllowedCommemorationQuest();
    // XP2 declaration 0x23b7170
    static const char * GetTypeName();
    // XP2 declaration 0x23b7180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b7190
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b72c0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b7340
    void OnCommemorationBegun(GameCore::CommemorationTypes eCommemoration, GameCore::PlayerTypes ePlayer);
};

} // namespace GameEffects::Requirements
