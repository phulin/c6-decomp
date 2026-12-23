#include "FAutoVariableDestructor.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "Types/Vector.inl"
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

// Linux XP2 RVA 0x20b1dc0
GameCore::PlayerTypes Espionage::GetOwner() const {
    return m_player->GetID();
}

// Linux XP2 RVA 0x20aff30
void Espionage::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_ESPIONAGE}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x20b2ef0
void Espionage::OnSpyMissionCompleted(GameCore::AI::EspionageAct spyMission, GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
    if (!detected || city->GetOwner() != m_player->GetID()) return;
    auto& count = m_spyMissionsAgainstMe.edit()[static_cast<unsigned>(spyMission)];
    count = int(unsigned(count) + 1u);
}

} // namespace GameCore::AI
