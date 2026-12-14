#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityIsProducingProject : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23774e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23774f0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x23775c0
    // XP2 declaration 0x2377620
    virtual ~CityIsProducingProject();
private:
    // XP2 declaration 0x2377640
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23776b0
    void OnTurnBegins(const GameCore::PlayerTypes ePlayer);
    xp2::Type<"GameCore::Message::Handle"> m_OnTurnBeginsHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
