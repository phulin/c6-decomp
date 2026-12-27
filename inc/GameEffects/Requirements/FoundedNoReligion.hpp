#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class FoundedNoReligion final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnReligionFoundedHandle;
public:
    // XP2 declaration 0x2379ce0
    // XP2 declaration 0x2379d40
    virtual ~FoundedNoReligion();
    // XP2 declaration 0x2379c10
    static const char * GetTypeName();
    // XP2 declaration 0x2379c20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2379c30
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2379d60
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2379db0
    void OnReligionFounded(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion);
};

} // namespace GameEffects::Requirements
