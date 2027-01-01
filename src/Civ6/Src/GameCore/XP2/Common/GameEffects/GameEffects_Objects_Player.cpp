#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_ArtifactExtraction.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Belief.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_District.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PotentialTradeRoute.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Team.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_TradeRoute.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Unit.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"

#include <cstdint>

#include <memory>

#include <tuple>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Logging.h"

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasImprovement.h"

#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ed4c0
Player::Player(const GameCore::Player::Instance * player, GameEffects::PlayerSubType subType, int32_t subValue)
    : m_Player(player ? player->GetID() : GameCore::PlayerTypes(-1)),
      m_SubType(player ? subType : GameEffects::PlayerSubType(0)),
      m_SubValue(player ? subValue : 0) {}

// Linux XP2 RVA 0x23ed5b0
static const GameEffects::ModifierObjectTypeId Player_TypeId = {0x6b60bc36, 0x26ae, 0x423a, {0xbc, 0x40, 0x22, 0x8a, 0x8c, 0x7b, 0x0d, 0x4d}};

// Linux XP2 RVA 0x23ed5d0
GameEffects::ModifierObjectReference Player::GetPrimaryObject() {
    return GameEffects::MakeObject(GetPlayer());
}

// Linux XP2 RVA 0x23ed5f0
std::string Player::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_PLAYER";
}

// Linux XP2 RVA 0x23ed630
std::string Player::GetName() const {
    const auto * player = GetPlayer();
    return player ? player->GetName() : "Unknown Player";
}

GameEffects::ModifierObjectTypeId Player::GetTypeId() const {
    return Player_TypeId;
}

// Linux XP2 RVA 0x23ed690
IModifierObjectInterface* Player::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IPlayerInterface_TypeId)
        return static_cast<IPlayerInterface*>(this);
    if (type == ITeamInterface_TypeId)
        return static_cast<ITeamInterface*>(this);
    if (type == IGameInterface_TypeId)
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23ed780
bool Player::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == GetTypeId()))
        return rhs.GetTypeId() < GetTypeId();
    const auto& other = static_cast<const Player&>(rhs);
    return std::tie(m_Player, m_SubType, m_SubValue) < std::tie(other.m_Player, other.m_SubType, other.m_SubValue);
}

// Linux XP2 RVA 0x23ed840
bool Player::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == GetTypeId()))
        return false;
    const auto& other = static_cast<const Player&>(rhs);
    return m_Player == other.m_Player &&
           m_SubType == other.m_SubType &&
           m_SubValue == other.m_SubValue;
}

// Linux XP2 RVA 0x23ed8c0
std::string Player::ToString() const {
    std::stringstream text;
    text << "Player: " << static_cast<int>(m_Player);
    return text.str();
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23eda10
bool GameEffects::Objects::Player::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eda40
GameCore::Player::Instance * Player::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(m_Player);
}

// Linux XP2 RVA 0x23eda70
const GameCore::Player::Instance * Player::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(m_Player);
}

// Linux XP2 RVA 0x23edaa0
const GameCore::PlayerTypes Player::GetPlayerId() const {
    return m_Player;
}

// Linux XP2 RVA 0x23edac0
const GameCore::TeamTypes Player::GetTeam() const {
    const auto * player = GetPlayer();
    return player ? player->GetTeam() : GameCore::TeamTypes(-1);
}

// Linux XP2 RVA 0x23edaf0
const GameCore::Player::List * Player::GetTeamPlayers() const {
    const auto id = GetTeam();
    if (id != GameCore::TeamTypes(-1))
        return GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
    return nullptr;
}

// Linux XP2 RVA 0x23edb30
GameCore::Game::Instance * Player::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23edb50
const GameCore::Game::Instance * Player::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

static unsigned int GameEffects_Player_CurrentVersion = 2;

namespace Serialization {

// Linux XP2 RVA 0x23edb70
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Player>& readFrom) {
    saveTo << GameEffects_Player_CurrentVersion;
    saveTo << readFrom->GetPlayerId();
    saveTo << static_cast<int>(readFrom->GetPlayerSubType());
    saveTo << readFrom->GetPlayerSubValue();
    return saveTo;
}

// Linux XP2 RVA 0x23edbf0
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Player>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;

    GameCore::PlayerTypes playerId = static_cast<GameCore::PlayerTypes>(-1);
    int subType = 0;
    int subValue = 0;
    loadFrom >> playerId;
    if (version > 1) {
        loadFrom >> subType;
        loadFrom >> subValue;
    }

    GameCore::Player::Manager& playerManager = GameCore::Context::Globals::GetPlayerManager();
    if (playerManager.GetValidPlayer(playerId)) {
        writeTo = std::static_pointer_cast<GameEffects::Objects::Player>(
            GameEffects::MakeObject(&GameCore::Context::Globals::GetPlayer(playerId),
                static_cast<GameEffects::PlayerSubType>(subType), subValue));
    } else {
        writeTo.reset();
    }
    return loadFrom;
}

} // namespace Serialization

namespace GameEffects::Objects {

Player::~Player() {}

int32_t Player::GetPlayerSubValue() const {
    return m_SubValue;
}

} // namespace GameEffects::Objects

GameEffects::PlayerSubType GameEffects::Objects::Player::GetPlayerSubType() const { return m_SubType; }
