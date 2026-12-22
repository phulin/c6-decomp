#include "GameCore/Player/ComponentID.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Quests.hpp"

// Linux XP2 RVA 0x2b5cdb0
const GameCore::Player::Instance & GameCore::Player::Quests::GetPlayer() const {
    return *m_pPlayer;
}

#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Logic/ClearBarbarianCamp.inl"
#include "GameCore/Quests/Logic/ConvertCapitalToReligion.inl"
#include "GameCore/Quests/Logic/RecruitGreatPersonClass.inl"
#include "GameCore/Quests/Logic/SendTradeRoute.inl"
#include "GameCore/Quests/Logic/TrainUnitType.inl"
#include "GameCore/Quests/Logic/TriggerCivicBoost.inl"
#include "GameCore/Quests/Logic/TriggerTechBoost.inl"
#include "GameCore/Quests/Logic/ZoneDistrictType.inl"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

// Linux XP2 RVA 0x2b5cd20
void GameCore::Player::Quests::Reset() {
}

// Linux XP2 RVA 0x2b5cd40
void GameCore::Player::Quests::DoTurn() {
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b5ccc0
Quests::Quests()
    : m_syncArchive(*this, "Player::Quests", AutoVariable::GetSyncManager()),
      m_pPlayer(nullptr) {}

// Linux XP2 RVA 0x2b5cd30
void Quests::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
}

// Linux XP2 RVA 0x2b5cd50
bool Quests::CanProposeQuests() const {
    return GetPlayer().GetInfluence().CanReceiveInfluence();
}

// Linux XP2 RVA 0x2b5cd70
bool Quests::CanCompleteQuests() const {
    return GetPlayer().GetInfluence().CanGiveInfluence();
}

// Linux XP2 RVA 0x2b5cc30
void Quests::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    if (pPlayer->IsParticipant()) {
        const ComponentID id(GetPlayer().GetID(), 0, ComponentID::PLAYER_QUESTS);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(0xffffffffu);
    }
}

} // namespace GameCore::Player
