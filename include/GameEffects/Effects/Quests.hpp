#pragma once

#include "GameCore/Quests/Manager.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2435f90
struct AdjustPlayerAlwaysAllowCommemorationQuestCount {
    Simulation::Quests::Id amount = 0;
    bool Initialize(Simulation::Quests::Id amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Quests::Id player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Quests::Id player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2586010
    static void Construct();
};

} // namespace GameEffects::Effects
