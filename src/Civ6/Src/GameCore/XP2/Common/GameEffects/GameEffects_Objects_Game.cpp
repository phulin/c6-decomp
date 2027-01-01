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

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

namespace GameEffects::Objects {

Game::Game(GameEffects::GameSubType subType, int32_t subValue)
    : m_SubType(subType), m_SubValue(subValue) {}

// Linux XP2 RVA 0x23eb660
Game::~Game() {}

// Linux XP2 RVA 0x23eb680
static const GameEffects::ModifierObjectTypeId Game_TypeId = {0xc7d95be2, 0x48e2, 0x443a, {0x87, 0x49, 0x6d, 0x91, 0xf9, 0x29, 0xce, 0xed}};

// Linux XP2 RVA 0x23eb6a0
GameEffects::ModifierObjectReference Game::GetPrimaryObject() {
    return GameEffects::MakeGameObject(GameEffects::GameSubType::Base, 0);
}

// Linux XP2 RVA 0x23eb6c0
std::string Game::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_GAME";
}

// Linux XP2 RVA 0x23eb700
std::string Game::GetName() const {
    return "Game";
}

GameEffects::ModifierObjectTypeId Game::GetTypeId() const {
    return Game_TypeId;
}

// Linux XP2 RVA 0x23eb740
IModifierObjectInterface* Game::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(Game::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23eb810
bool Game::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Game::GetTypeId()))
        return rhs.GetTypeId() < Game::GetTypeId();
    const auto& other = static_cast<const Game&>(rhs);
    return std::tie(m_SubType, m_SubValue) < std::tie(other.m_SubType, other.m_SubValue);
}

// Linux XP2 RVA 0x23eb8b0
bool Game::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Game::GetTypeId()))
        return false;
    const auto& other = static_cast<const Game&>(rhs);
    return m_SubType == other.m_SubType &&
           m_SubValue == other.m_SubValue;
}

// Linux XP2 RVA 0x23eb7d0
std::string GameEffects::Objects::Game::ToString() const { return "Game"; }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23eb920
bool GameEffects::Objects::Game::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eb950
GameCore::Game::Instance * Game::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23eb970
const GameCore::Game::Instance * Game::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

static unsigned int GameEffects_Game_CurrentVersion = 2;

namespace Serialization {

// Linux XP2 RVA 0x23eb990
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Game>& readFrom) {
    saveTo << GameEffects_Game_CurrentVersion;
    saveTo << static_cast<int>(readFrom->GetGameSubType());
    saveTo << readFrom->GetGameSubValue();
    return saveTo;
}

// Linux XP2 RVA 0x23eb9e0
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Game>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;

    int subType = 0;
    int subValue = 0;
    if (version > 1) {
        loadFrom >> subType;
        loadFrom >> subValue;
    }
    writeTo = std::static_pointer_cast<GameEffects::Objects::Game>(
        GameEffects::MakeGameObject(static_cast<GameEffects::GameSubType>(subType), subValue));
    return loadFrom;
}

} // namespace Serialization

namespace GameEffects::Objects {

int32_t Game::GetGameSubValue() const {
    return m_SubValue;
}

} // namespace GameEffects::Objects

GameEffects::GameSubType GameEffects::Objects::Game::GetGameSubType() const { return m_SubType; }
