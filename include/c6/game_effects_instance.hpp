#pragma once

#if 0 // XP2 scaffold
// GameEffects::Instance
namespace GameEffects {
class Instance {
public:
    // XP2 declaration 0x23282d0  stock constructor
    Instance();
    // XP2 declaration 0x23284e0
    ~Instance();
    // No separate body
    Instance(const GameEffects::Instance &);
    // No separate body
    Instance(GameEffects::Instance &&);
    // No separate body
    GameEffects::Instance & operator=(const GameEffects::Instance &);
    // No separate body
    GameEffects::Instance & operator=(GameEffects::Instance &&);
    // XP2 declaration 0x23291c0  stock effect-adapter
    GameEffects::ModifierSystem & GetModifierSystem();
    // XP2 declaration 0x23291d0
    const GameEffects::ModifierSystem & GetModifierSystem() const;
    // XP2 declaration 0x23291e0  stock effect-adapter
    GameEffects::RequirementSystem & GetRequirementSystem();
    // XP2 declaration 0x23291f0
    const GameEffects::RequirementSystem & GetRequirementSystem() const;
    // XP2 declaration 0x2329200
    GameCore::Game::Signals & GetSignals();
    // XP2 declaration 0x2329210
    const GameCore::Game::Signals & GetSignals() const;
    // XP2 declaration 0x2329220  stock effect-adapter
    GameEffects::GameEventHandler & GetGameEventHandler();
    // XP2 declaration 0x2329230
    const GameEffects::GameEventHandler & GetGameEventHandler() const;
    // XP2 declaration 0x2329240
    GameEffects::MetaDataProvider & GetMetaDataProvider();
    // XP2 declaration 0x2329250
    const GameEffects::MetaDataProvider & GetMetaDataProvider() const;
    // XP2 declaration 0x2329260
    GameEffects::TextProvider & GetTextProvider();
    // XP2 declaration 0x2329270
    const GameEffects::TextProvider & GetTextProvider() const;
    // XP2 declaration 0x2329280  stock effect-adapter
    GameEffects::DatabaseUtility & GetDatabaseUtility();
    // XP2 declaration 0x2329290
    const GameEffects::DatabaseUtility & GetDatabaseUtility() const;
    // XP2 declaration 0x23292a0  stock effect-adapter
    GameEffects::CombatProposals & GetCombatProposals();
    // XP2 declaration 0x23292b0
    const GameEffects::CombatProposals & GetCombatProposals() const;
    // XP2 declaration 0x23292c0  stock effect-adapter
    GameEffects::PlotYields & GetPlotYields();
    // XP2 declaration 0x23292d0
    const GameEffects::PlotYields & GetPlotYields() const;
protected:
    // XP2 declaration 0x2328480  stock effect-adapter
    void Initialize();
private:
    std::__1::unique_ptr<GameEffects::ModifierSystem, std::__1::default_delete<GameEffects::ModifierSystem> > m_ModifierSystem;  // offset 0x0
    std::__1::unique_ptr<GameEffects::RequirementSystem, std::__1::default_delete<GameEffects::RequirementSystem> > m_RequirementSystem;  // offset 0x8
    GameEffects::DatabaseUtility m_DatabaseUtility;  // offset 0x10
    GameEffects::GameEventHandler m_GameEventHandler;  // offset 0x20
    GameEffects::MetaDataProvider m_MetaDataProvider;  // offset 0x90
    GameEffects::TextProvider m_TextProvider;  // offset 0x98
    std::__1::unique_ptr<GameEffects::CombatProposals, std::__1::default_delete<GameEffects::CombatProposals> > m_CombatProposals;  // offset 0xa0
    std::__1::unique_ptr<GameEffects::PlotYields, std::__1::default_delete<GameEffects::PlotYields> > m_PlotYields;  // offset 0xa8
};
}
#endif // XP2 scaffold
