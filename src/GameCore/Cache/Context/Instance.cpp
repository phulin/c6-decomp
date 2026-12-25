#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Cache::Context {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x27220b0
Instance::Instance() : m_pkGame(nullptr) { ms_pkInstance = this; }

// Linux XP2 RVA 0x27220d0
// Linux XP2 RVA 0x2722100
Instance::~Instance() {
    Uninitialize();
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2722120
void Instance::Initialize(const GameCore::Context::Instance*) {
    if (m_pkGame) return;
    m_pkGame = CreateGame();
    m_pkGame->RegisterComponents();
    m_pkGame->CreateComponents();
}

// Linux XP2 RVA 0x2722160
void Instance::Uninitialize() {
    if (m_pkGame) {
        m_pkGame->Uninitialize();
        delete m_pkGame;
        m_pkGame = nullptr;
    }
}

// Linux XP2 RVA 0x2722190
bool Instance::IsInitialized() const { return m_pkGame != nullptr; }

// Linux XP2 RVA 0x27221d0
const GameCore::Cache::Game::Instance& Instance::GetGame() const { return *m_pkGame; }

// Linux XP2 RVA 0x27223c0
GameCore::Cache::Game::Instance& Instance::EditGame() { return *m_pkGame; }

// Linux XP2 RVA 0x2722670
void Instance::RegisterComponents(uint uiParentComponentType) {
    return;
}

// Linux XP2 RVA 0x2722680
const Instance& GetInstance() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2722690
Instance& EditInstance() { return *ms_pkInstance; }

// Linux XP2 RVA 0x27226a0
bool HasInstance() { return ms_pkInstance != nullptr; }

} // namespace GameCore::Cache::Context
