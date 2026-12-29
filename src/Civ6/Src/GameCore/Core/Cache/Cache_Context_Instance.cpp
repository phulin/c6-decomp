#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "au/GameCore/Cache/Context/Instance.cpp.h"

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

// Linux XP2 RVA 0x2722680
const Instance& GetInstance() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2722690
Instance& EditInstance() { return *ms_pkInstance; }

// Linux XP2 RVA 0x27226a0
bool HasInstance() { return ms_pkInstance != nullptr; }

// Linux XP2 RVA 0x27221a0
void Instance::Update(const GameCore::Context::Instance * pkContext, bool bSyncCheck) {
    m_pkGame->Update(pkContext->GetGame(), true, bSyncCheck);
}

// Linux XP2 RVA 0x27221e0
const GameCore::Cache::Map::Instance & Instance::GetMap() const { return GetGame().GetMap(); }

// Linux XP2 RVA 0x2722200
const GameCore::Cache::Player::Instance & Instance::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    return GetGame().GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2722220
const GameCore::Cache::Player::Instance * Instance::GetValidPlayer(GameCore::PlayerTypes ePlayer) const {
    if (IsInitialized()) return GetGame().GetPlayerManager().GetValidPlayer(ePlayer);
    return nullptr;
}

// Linux XP2 RVA 0x2722260
const GameCore::Cache::Map::Player::Visibility::Instance & Instance::GetLocalObserverVisibility() const {
    return GetGame().GetMap().GetPlayerVisibility(GetLocalObserver());
}

// Linux XP2 RVA 0x27222a0
const GameCore::Cache::Map::Player::Visibility::Instance & Instance::GetLocalPlayerVisibility() const {
    GameCore::PlayerTypes ePlayer = GetLocalPlayer();
    if (ePlayer == PlayerTypes::NO_PLAYER) ePlayer = GetLocalObserver();
    return GetGame().GetMap().GetPlayerVisibility(ePlayer);
}

// Linux XP2 RVA 0x27222e0
const GameCore::Cache::Map::Player::Visibility::Instance & Instance::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const {
    return GetGame().GetMap().GetPlayerVisibility(ePlayer);
}

// Linux XP2 RVA 0x2722300
const GameCore::Cache::Map::Player::Visibility::Manager & Instance::GetPlayerVisibility() const {
    return GetGame().GetMap().GetPlayerVisibility();
}

// Linux XP2 RVA 0x2722320
GameCore::PlayerTypes Instance::GetLocalPlayer() const {
    if (IsInitialized()) return GetGame().GetLocalPlayer();
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2722350
GameCore::PlayerTypes Instance::GetLocalObserver() const {
    if (IsInitialized()) return GetGame().GetLocalObserver();
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2722380
bool Instance::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return IsInitialized() && GetGame().ObserverCanSeePlayer(ePlayer);
}

// Linux XP2 RVA 0x27223d0
GameCore::Cache::Map::Instance & Instance::EditMap() { return EditGame().EditMap(); }

// Linux XP2 RVA 0x27223f0
GameCore::Cache::Player::Instance & Instance::EditPlayer(GameCore::PlayerTypes ePlayer) {
    return EditGame().EditPlayer(ePlayer);
}

// Linux XP2 RVA 0x2722410
GameCore::Cache::Map::Player::Visibility::Instance & Instance::EditPlayerVisibility(GameCore::PlayerTypes ePlayer) {
    return EditGame().EditMap().EditPlayerVisibility(ePlayer);
}

// Linux XP2 RVA 0x2722430
GameCore::Cache::Map::Player::Visibility::Manager & Instance::EditPlayerVisibility() {
    return EditGame().EditMap().EditPlayerVisibility();
}

// Linux XP2 RVA 0x2722450
void Instance::UpdateCache(const GameCore::Player::ComponentID & kID, bool bUpdateChildren) {
    if (kID.GetType() == GameCore::Player::ComponentID::GAME) {
        EditGame().Update(&GameCore::Game::GetInstance(), bUpdateChildren, false);
    } else if (kID.GetType() == GameCore::Player::ComponentID::PLAYER_MANAGER) {
        EditGame().EditPlayerManager().Update(&GameCore::Game::GetInstance().GetPlayerManager(), bUpdateChildren, false);
    } else if (kID.GetType() == GameCore::Player::ComponentID::PLAYER_VISIBILITY) {
        const GameCore::PlayerTypes ePlayer = kID.GetPlayer();
        if (ePlayer == PlayerTypes::NO_PLAYER) {
            EditPlayerVisibility().Update(GameCore::Map::GetInstance().GetPlayerVisibility(), bUpdateChildren);
        } else {
            if (EditPlayerVisibility().IsValid(kID.GetPlayer())
                && GameCore::Map::GetInstance().GetPlayerVisibility().IsValid(kID.GetPlayer())) {
                EditPlayerVisibility().EditVisibility(kID.GetPlayer()).Update(
                    &GameCore::Map::GetInstance().GetPlayerVisibility().GetVisibility(kID.GetPlayer()), bUpdateChildren);
            }
        }
    }
}

// Linux XP2 RVA 0x27225f0
GameCore::Cache::Game::Instance * Instance::CreateGame() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_CACHE("Cache_Context_Instance.cpp"),
        227, 51, 0) GameCore::Cache::Game::Instance(this);
}

} // namespace GameCore::Cache::Context
