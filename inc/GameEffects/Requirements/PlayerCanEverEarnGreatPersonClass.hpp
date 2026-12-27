#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Requirements {

class PlayerCanEverEarnGreatPersonClass final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
    GameCore::Message::Handle m_OnGreatPersonCreated;
public:
    // XP2 declaration 0x23b8350
    // XP2 declaration 0x23b83b0
    virtual ~PlayerCanEverEarnGreatPersonClass();
    // XP2 declaration 0x23b8220
    static const char * GetTypeName();
    // XP2 declaration 0x23b8230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b8240
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b83d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b8460
    void OnGreatPersonCreated(const GameEffects::UnitReference a, GameCore::GreatPersonIndividualTypes b);
};

} // namespace GameEffects::Requirements
