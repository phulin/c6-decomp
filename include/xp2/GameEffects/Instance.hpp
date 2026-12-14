#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class Instance {
public:
    // XP2 declaration 0x23284e0
    ~Instance();
    // XP2 declaration 0x2329200
    GameCore::Game::Signals & GetSignals();
    // XP2 declaration 0x2329210
    const GameCore::Game::Signals & GetSignals() const;
private:
    xp2::Type<"std::__1::unique_ptr<GameEffects::ModifierSystem, std::__1::default_delete<GameEffects::ModifierSystem> >"> m_ModifierSystem;  // 0x0
    xp2::Type<"std::__1::unique_ptr<GameEffects::RequirementSystem, std::__1::default_delete<GameEffects::RequirementSystem> >"> m_RequirementSystem;  // 0x8
    xp2::Type<"GameEffects::DatabaseUtility"> m_DatabaseUtility;  // 0x10
    GameEffects::GameEventHandler m_GameEventHandler;  // 0x20
    xp2::Type<"GameEffects::MetaDataProvider"> m_MetaDataProvider;  // 0x90
    xp2::Type<"GameEffects::TextProvider"> m_TextProvider;  // 0x98
    xp2::Type<"std::__1::unique_ptr<GameEffects::CombatProposals, std::__1::default_delete<GameEffects::CombatProposals> >"> m_CombatProposals;  // 0xa0
    xp2::Type<"std::__1::unique_ptr<GameEffects::PlotYields, std::__1::default_delete<GameEffects::PlotYields> >"> m_PlotYields;  // 0xa8
};

} // namespace xp2::GameEffects
