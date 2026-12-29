#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Signals; }
namespace GameEffects { class CombatProposals; }
namespace GameEffects { class ModifierSystem; }
namespace GameEffects { class PlotYields; }
namespace GameEffects { class RequirementSystem; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_GameEventHandler.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"

namespace GameEffects {

class Instance {
    std::unique_ptr<GameEffects::ModifierSystem, std::default_delete<GameEffects::ModifierSystem> > m_ModifierSystem;
    std::unique_ptr<GameEffects::RequirementSystem, std::default_delete<GameEffects::RequirementSystem> > m_RequirementSystem;
    GameEffects::DatabaseUtility m_DatabaseUtility;
    GameEffects::GameEventHandler m_GameEventHandler;
    GameEffects::MetaDataProvider m_MetaDataProvider;
    GameEffects::TextProvider m_TextProvider;
    std::unique_ptr<GameEffects::CombatProposals, std::default_delete<GameEffects::CombatProposals> > m_CombatProposals;
    std::unique_ptr<GameEffects::PlotYields, std::default_delete<GameEffects::PlotYields> > m_PlotYields;
public:
    // XP2 declaration 0x23282d0
    Instance();
    // XP2 declaration 0x23284e0
    ~Instance();
    Instance(const GameEffects::Instance &);
    Instance(GameEffects::Instance &&);
    GameEffects::Instance & operator=(const GameEffects::Instance &);
    GameEffects::Instance & operator=(GameEffects::Instance &&);
    // XP2 declaration 0x23291c0
    GameEffects::ModifierSystem & GetModifierSystem();
    // XP2 declaration 0x23291d0
    const GameEffects::ModifierSystem & GetModifierSystem() const;
    // XP2 declaration 0x23291e0
    GameEffects::RequirementSystem & GetRequirementSystem() noexcept;
    // XP2 declaration 0x23291f0
    const GameEffects::RequirementSystem & GetRequirementSystem() const;
    // XP2 declaration 0x2329200
    GameCore::Game::Signals & GetSignals();
    // XP2 declaration 0x2329210
    const GameCore::Game::Signals & GetSignals() const;
    // XP2 declaration 0x2329220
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
    // XP2 declaration 0x2329280
    GameEffects::DatabaseUtility & GetDatabaseUtility();
    // XP2 declaration 0x2329290
    const GameEffects::DatabaseUtility & GetDatabaseUtility() const;
    // XP2 declaration 0x23292a0
    GameEffects::CombatProposals & GetCombatProposals();
    // XP2 declaration 0x23292b0
    const GameEffects::CombatProposals & GetCombatProposals() const;
    // XP2 declaration 0x23292c0
    GameEffects::PlotYields & GetPlotYields();
    // XP2 declaration 0x23292d0
    const GameEffects::PlotYields & GetPlotYields() const;
protected:
    // XP2 declaration 0x2328480
    void Initialize();
};

} // namespace GameEffects

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
inline GameEffects::ModifierSystem & GameEffects::Instance::GetModifierSystem() {
    return *m_ModifierSystem;
}
inline const GameEffects::ModifierSystem & GameEffects::Instance::GetModifierSystem() const {
    return *m_ModifierSystem;
}
inline const GameEffects::RequirementSystem & GameEffects::Instance::GetRequirementSystem() const {
    return *m_RequirementSystem;
}
inline GameCore::Game::Signals& GameEffects::Instance::GetSignals() {
    return GameCore::Context::Globals::GetGame()->GetSignals();
}
inline GameEffects::GameEventHandler & GameEffects::Instance::GetGameEventHandler() { return m_GameEventHandler; }
