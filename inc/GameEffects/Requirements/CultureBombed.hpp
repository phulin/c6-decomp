#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CultureBombed final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCultureBombedHandle;
public:
    // XP2 declaration 0x2378240
    // XP2 declaration 0x23782a0
    virtual ~CultureBombed();
    // XP2 declaration 0x2378170
    static const char * GetTypeName();
    // XP2 declaration 0x2378180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2378190
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23782c0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2378330
    void OnCultureBombed(GameCore::PlayerTypes eConqueror, GameCore::PlayerTypes eFormerOwner);
};

} // namespace GameEffects::Requirements
