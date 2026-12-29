#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Logging.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ObjectPool.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

// Linux XP2 RVA 0x23282d0
GameEffects::Instance::Instance()
    : m_ModifierSystem(new GameEffects::ModifierSystem(*this)),
      m_RequirementSystem(new GameEffects::RequirementSystem(*this)),
      m_DatabaseUtility(*m_ModifierSystem, *m_RequirementSystem),
      m_GameEventHandler(*this),
      m_MetaDataProvider(*this),
      m_TextProvider(*this),
      m_CombatProposals(new GameEffects::CombatProposals(*this)),
      m_PlotYields(new GameEffects::PlotYields(*this)) {
    Initialize();
}

// Linux XP2 RVA 0x23284e0
GameEffects::Instance::~Instance() {
    m_ModifierSystem->DisableAllModifiers();
    m_CombatProposals->ForgetAllCombat();
    m_PlotYields->RemoveAllPlotYields();
    m_ModifierSystem->ClearAllModifiers();
    m_ModifierSystem->ClearAllModifierDefinitions();
    m_RequirementSystem->ClearAllRequirementSetDefinitions();
    m_RequirementSystem->ClearAllRequirementDefinitions();
    GameEffects::GetObjectPool()->ClearObjects();
}

// Linux XP2 RVA 0x2328480
void GameEffects::Instance::Initialize() {
    GameEffects::Logging::Initialize();
    GameEffects::Validation validation(*this);
    GameEffects::GetObjectPool()->ClearObjects();
    validation.PreInit_Database_CheckDynamicModifiers();
    m_ModifierSystem->Initialize();
    m_RequirementSystem->Initialize();
    m_DatabaseUtility.Initialize();
    validation.PostInit_CheckCachedModifierDefinitions();
}

// Linux XP2 RVA 0x23291e0
GameEffects::RequirementSystem & GameEffects::Instance::GetRequirementSystem() noexcept {
    return *m_RequirementSystem;
}

// Linux XP2 RVA 0x2329210
const GameCore::Game::Signals& GameEffects::Instance::GetSignals() const {
    return GameCore::Context::Globals::GetGame()->GetSignals();
}

// Linux XP2 RVA 0x2329230
const GameEffects::GameEventHandler & GameEffects::Instance::GetGameEventHandler() const { return m_GameEventHandler; }

// Linux XP2 RVA 0x2329240
GameEffects::MetaDataProvider & GameEffects::Instance::GetMetaDataProvider() { return m_MetaDataProvider; }

// Linux XP2 RVA 0x2329250
const GameEffects::MetaDataProvider & GameEffects::Instance::GetMetaDataProvider() const { return m_MetaDataProvider; }

// Linux XP2 RVA 0x2329260
GameEffects::TextProvider & GameEffects::Instance::GetTextProvider() { return m_TextProvider; }

// Linux XP2 RVA 0x2329270
const GameEffects::TextProvider & GameEffects::Instance::GetTextProvider() const { return m_TextProvider; }

// Linux XP2 RVA 0x2329280
GameEffects::DatabaseUtility & GameEffects::Instance::GetDatabaseUtility() { return m_DatabaseUtility; }

// Linux XP2 RVA 0x2329290
const GameEffects::DatabaseUtility & GameEffects::Instance::GetDatabaseUtility() const { return m_DatabaseUtility; }

// Linux XP2 RVA 0x23292a0
GameEffects::CombatProposals & GameEffects::Instance::GetCombatProposals() {
    return *m_CombatProposals;
}

// Linux XP2 RVA 0x23292b0
const GameEffects::CombatProposals & GameEffects::Instance::GetCombatProposals() const {
    return *m_CombatProposals;
}

// Linux XP2 RVA 0x23292c0
GameEffects::PlotYields & GameEffects::Instance::GetPlotYields() {
    return *m_PlotYields;
}

// Linux XP2 RVA 0x23292d0
const GameEffects::PlotYields & GameEffects::Instance::GetPlotYields() const {
    return *m_PlotYields;
}

GameEffects::ModifierSystem & GameEffects::Instance::GetModifierSystem() {
    return *m_ModifierSystem;
}

const GameEffects::ModifierSystem & GameEffects::Instance::GetModifierSystem() const {
    return *m_ModifierSystem;
}

const GameEffects::RequirementSystem & GameEffects::Instance::GetRequirementSystem() const {
    return *m_RequirementSystem;
}

GameCore::Game::Signals& GameEffects::Instance::GetSignals() {
    return GameCore::Context::Globals::GetGame()->GetSignals();
}

GameEffects::GameEventHandler & GameEffects::Instance::GetGameEventHandler() { return m_GameEventHandler; }
