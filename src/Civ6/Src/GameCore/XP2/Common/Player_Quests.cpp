#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Quests.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Player/Quests.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2b5cbe0
IStream& operator>>(IStream& stream, GameCore::Player::Quests& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player = GameCore::PlayerTypes::NO_PLAYER;
    EnumFromStream(stream, player);
    value.Initialize(&GameCore::Context::Globals::GetPlayer(player));
    return stream;
}

static const int CurrentVersion_Player_Quests = 1;

// Linux XP2 RVA 0x2b5cb40
OStream& operator<<(OStream& stream, const GameCore::Player::Quests& value) {
    stream << CurrentVersion_Player_Quests;
    const auto player = value.m_pPlayer != nullptr
        ? value.m_pPlayer->GetID() : GameCore::PlayerTypes::NO_PLAYER;
    EnumToStream(stream, player);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "au/GameCore/Player/Quests.cpp.h"

#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ClearBarbarianCamp.parts/ClearBarbarianCamp.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ConvertCapitalToReligion.parts/ConvertCapitalToReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_RecruitGreatPersonClass.parts/RecruitGreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_SendTradeRoute.parts/SendTradeRoute.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TrainUnitType.parts/TrainUnitType.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerCivicBoost.parts/TriggerCivicBoost.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerTechBoost.parts/TriggerTechBoost.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ZoneDistrictType.parts/ZoneDistrictType.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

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
