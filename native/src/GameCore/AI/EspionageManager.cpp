#include "GameCore/AI/EspionageManager.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Serialization/IStream.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20b98c0
void EspionageManager::Destroy() {
    for (const auto& ai : m_aPlayerEspionage) ai->Uninitialize();
    m_aPlayerEspionage.clear();
}

// Linux XP2 RVA 0x20b9bd0
void EspionageManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes{-1}) AddEspionageAi(ePlayer);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20b9440
EspionageManager::EspionageManager() = default;

// Linux XP2 RVA 0x20b9450
EspionageManager::~EspionageManager() = default;

} // namespace GameCore::AI
