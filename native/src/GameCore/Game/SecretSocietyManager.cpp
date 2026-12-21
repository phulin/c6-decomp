#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/SecretSociety.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2dcc690
void SecretSocietyManager::InitializeLogging() {
    ::String::Basic header("Turn, SecretSociety, Event");
    Context::Globals::GetLogging()->SetLogFileName(
        0x92bed9bcu, L"Game_SecretSocietyManager.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x92bed9bcu, true);
}

// Linux XP2 RVA 0x2dcc260
void SecretSocietyManager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    SecretSocietyManager::Reset();
    SubscribeToSignals();
    InitializeLogging();
}

// Linux XP2 RVA 0x2dcd970
void SecretSocietyManager::OnGovernorAppointed(const Governor::Instance* governor) {
    if (!governor) return;
    for (const auto* society : Definitions::GetSecretSocietyDefinitions()) {
        if (!society || !society->GetGovernorReference()) continue;
        const auto type = static_cast<SecretSocietyTypes>(society->GetCollectionIndex());
        const auto required = static_cast<GovernorTypes>(society->GetGovernorReference()->GetCollectionIndex());
        if (required == governor->GetType()) JoinSociety(governor->GetOwner(), type);
    }
}

uint SecretSocietyManager::ms_uiComponentIndex = ~0u;
uint SecretSocietyManager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2dcc720
void SecretSocietyManager::Uninitialize() {
    SecretSocietyManager::Reset();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x2dcbd00
const GameCore::Game::SecretSocietyManager & SecretSocietyManager::Get() {
    return *static_cast<const SecretSocietyManager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dcbd20
GameCore::Game::SecretSocietyManager & SecretSocietyManager::Edit() {
    return *static_cast<SecretSocietyManager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dcbd40
void SecretSocietyManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2dcc7a0
const GameCore::Game::Instance * SecretSocietyManager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2dcc7b0
GameCore::Game::Instance * SecretSocietyManager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2dcd950
bool SecretSocietyManager::IsActive() const {
    return Capabilities::Manager::Get().HasCapability(0x3d643d2eu);
}

} // namespace GameCore::Game
