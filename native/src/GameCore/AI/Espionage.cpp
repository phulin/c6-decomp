#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20b1c40
bool Espionage::Initialize(GameCore::Player::Instance * player) {
    if (m_Initialized) return true;
    m_player = player;
    m_doneOffTurn.edit() = false;
    InitArchive();
    InitializeSignals();
    m_citySpyMemoryCityId.edit().clear();
    m_citySpyMemoryCaptures.edit().clear();
    m_citySpyMemoryTurn.edit().clear();
    m_spyMissionsAgainstMe.edit().assign(static_cast<unsigned>(EspionageAct::NUM_ESPIONAGE_ACTIONS), 0);
    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x20b9ef0
FAutoArchive & Espionage::GetAutoArchive() {
    return m_syncArchive;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20b1b30
Espionage::~Espionage() = default;

} // namespace GameCore::AI
