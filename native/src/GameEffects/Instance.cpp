#include "GameEffects/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"

// Linux XP2 RVA 0x2329200
GameCore::Game::Signals& GameEffects::Instance::GetSignals() {
    return GameCore::Context::Globals::GetGame()->GetSignals();
}

// Linux XP2 RVA 0x2329210
const GameCore::Game::Signals& GameEffects::Instance::GetSignals() const {
    return GameCore::Context::Globals::GetGame()->GetSignals();
}

// Linux XP2 RVA 0x2329220
GameEffects::GameEventHandler & GameEffects::Instance::GetGameEventHandler() { return m_GameEventHandler; }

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
