#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/WarTypes.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "uint.hpp"

namespace GameEffects::Requirements {

class PlayerAtWarAndHaveMet final : public GameEffects::Requirements::SimpleRequirement {
    static const int HAS_MET_AND_BEEN_TO_WAR;
    uint m_modifierId;
    GameCore::Message::Handle m_OnPlayersMetHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
    GameCore::Message::Handle m_OnWarDeclaredHandle;
public:
    // XP2 declaration 0x23b7590
    // XP2 declaration 0x23b7640
    virtual ~PlayerAtWarAndHaveMet();
    // XP2 declaration 0x23b7390
    static const char * GetTypeName();
    // XP2 declaration 0x23b73a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b73b0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b7660
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b77a0
    void OnPlayerMet(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b);
    // XP2 declaration 0x23b7820
    void OnWarDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b, GameCore::WarTypes warType);
    // XP2 declaration 0x23b7870
    void OnPeaceDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b);
};

} // namespace GameEffects::Requirements
