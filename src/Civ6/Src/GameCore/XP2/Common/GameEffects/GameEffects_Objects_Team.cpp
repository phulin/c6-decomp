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

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasImprovement.h"

#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ef820
static const GameEffects::ModifierObjectTypeId Team_TypeId = {0xce553169, 0x1abc, 0x4193, {0x97, 0x12, 0x00, 0xe1, 0x79, 0x54, 0x8d, 0xea}};

// Linux XP2 RVA 0x23ef840
std::string Team::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_TEAM";
}

// Linux XP2 RVA 0x23ef880
std::string Team::GetName() const {
    auto name = GameCore::Context::Globals::GetConfiguration()->GetTeamName(m_Team);
    return name.toUTF8();
}

GameEffects::ModifierObjectTypeId Team::GetTypeId() const {
    return Team_TypeId;
}

// Linux XP2 RVA 0x23ef910
IModifierObjectInterface* Team::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == ITeamInterface::GetInterfaceTypeId())
        return static_cast<ITeamInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23efa00
bool Team::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == GetTypeId()))
        return rhs.GetTypeId() < GetTypeId();
    const auto& other = static_cast<const Team&>(rhs);
    return m_Team < other.m_Team;
}

// Linux XP2 RVA 0x23efa90
bool Team::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == GetTypeId()))
        return false;
    const auto& other = static_cast<const Team&>(rhs);
    return m_Team == other.m_Team;
}

// Linux XP2 RVA 0x23efaf0
std::string Team::ToString() const {
    std::stringstream text;
    text << "Team: " << static_cast<int>(m_Team);
    return text.str();
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23efc40
bool GameEffects::Objects::Team::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23efc50
GameCore::Player::Instance * Team::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(GetPlayerId());
}

// Linux XP2 RVA 0x23efc90
const GameCore::Player::Instance * Team::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(GetPlayerId());
}

// Linux XP2 RVA 0x23efcd0
const GameCore::PlayerTypes Team::GetPlayerId() const {
    const auto& players = GameCore::Context::Globals::GetPlayerManager().GetWasEverAlive();
    auto player = players.begin();
    const auto end = players.end();
    for (; player != end; ++player) {
        if ((*player)->GetTeam() == m_Team) return (*player)->GetID();
    }
    return GameCore::PlayerTypes(-1);
}

// Linux XP2 RVA 0x23efd60
GameCore::Game::Instance * Team::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23efd80
const GameCore::Game::Instance * Team::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x23efda0
const GameCore::TeamTypes Team::GetTeam() const {
    return m_Team;
}

// Linux XP2 RVA 0x23efdc0
const GameCore::Player::List * Team::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

} // namespace GameEffects::Objects

static unsigned int GameEffects_Team_CurrentVersion = 1;

namespace Serialization {

// Linux XP2 RVA 0x23efe00
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Team>& readFrom) {
    saveTo << GameEffects_Team_CurrentVersion;
    const int team = static_cast<int>(readFrom->GetTeam());
    saveTo << team;
    return saveTo;
}

// Linux XP2 RVA 0x23efe40
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Team>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    int team = -1;
    loadFrom >> team;
    bool valid = false;
    auto& pManager = GameCore::Context::Globals::GetPlayerManager();
    for (const auto* pPlayer : pManager.GetWasEverAlive()) {
        if (pPlayer->GetTeam() == static_cast<GameCore::TeamTypes>(team)) {
            valid = true;
            break;
        }
    }
    if (team != -1 && valid) {
        writeTo = std::static_pointer_cast<GameEffects::Objects::Team>(
            GameEffects::MakeObject(static_cast<GameCore::TeamTypes>(team)));
    } else {
        writeTo.reset();
    }
    return loadFrom;
}

} // namespace Serialization

namespace GameEffects::Objects {

Team::~Team() {}

Team::Team(GameCore::TeamTypes team) : m_Team(team) {}

} // namespace GameEffects::Objects
