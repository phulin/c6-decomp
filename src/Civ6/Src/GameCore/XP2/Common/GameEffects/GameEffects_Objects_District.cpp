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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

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

// Linux XP2 RVA 0x23e9e40
District::District(const GameCore::District::Instance* district, GameEffects::DistrictSubType subType, int32_t subValue) {
    m_District = district ? district->GetComponentID() : GameCore::Player::DistrictID{};
    m_SubType = district ? subType : GameEffects::DistrictSubType::Base;
    m_SubValue = district ? subValue : 0;
}

// Linux XP2 RVA 0x23e9f80
District::~District() {}

// Linux XP2 RVA 0x23e9fa0
static const GameEffects::ModifierObjectTypeId District_TypeId = {0x8e47cb11, 0x6d4f, 0x4414, {0xab, 0xc2, 0x46, 0x6f, 0x31, 0x1d, 0xd3, 0xc2}};

// Linux XP2 RVA 0x23e9fc0
GameEffects::ModifierObjectReference District::GetPrimaryObject() {
    return GameEffects::MakeObject(District::GetDistrict());
}

// Linux XP2 RVA 0x23ea030
std::string District::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_DISTRICT";
}

// Linux XP2 RVA 0x23ea070
std::string District::GetName() const {
    const auto* district = District::GetDistrict();
    return district ? district->GetName() : "Unknown District";
}

GameEffects::ModifierObjectTypeId District::GetTypeId() const {
    return District_TypeId;
}

// Linux XP2 RVA 0x23ea0d0
IModifierObjectInterface* District::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == ICityInterface::GetInterfaceTypeId())
        return static_cast<ICityInterface*>(this);
    if (type == IDistrictInterface::GetInterfaceTypeId())
        return static_cast<IDistrictInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId())
        return static_cast<ITeamInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(District::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23ea460
bool District::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == District::GetTypeId()))
        return rhs.GetTypeId() < District::GetTypeId();
    const auto& other = static_cast<const District&>(rhs);
    return std::tie(m_District, m_SubType, m_SubValue) < std::tie(other.m_District, other.m_SubType, other.m_SubValue);
}

// Linux XP2 RVA 0x23ea530
bool District::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == District::GetTypeId()))
        return false;
    const auto& other = static_cast<const District&>(rhs);
    return m_District == other.m_District &&
           m_SubType == other.m_SubType &&
           m_SubValue == other.m_SubValue;
}

// Linux XP2 RVA 0x23ea250
std::string District::ToString() const {
    std::stringstream text;
    text << "District: " << m_District.GetID() << ", Owner: " << static_cast<int>(m_District.GetOwner())
         << ", SubType: " << static_cast<int>(m_SubType) << ", SubValue: " << m_SubValue;
    const auto* district = District::GetDistrict();
    if (district) {
        const auto* city = district->GetCity();
        text << ", City: ";
        if (city) {
            text << city->GetID();
        } else {
            text << "NULL";
        }
    }
    return text.str();
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ea5b0
bool GameEffects::Objects::District::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ea5e0
GameCore::District::Instance * District::EditDistrict() {
    const auto* player = District::GetPlayer();
    return player ? player->GetDistricts().Find(m_District.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23e9fe0
const GameCore::District::Instance * District::GetDistrict() const {
    const auto* player = District::GetPlayer();
    return player ? player->GetDistricts().Find(m_District.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23ea680
GameCore::Player::ComponentID District::GetDistrictComponentId() const {
    return m_District;
}

// Linux XP2 RVA 0x23ea6c0
GameCore::City::Instance * District::EditCity() {
    auto* district = District::EditDistrict();
    return district ? district->EditCity() : nullptr;
}

// Linux XP2 RVA 0x23ea6f0
const GameCore::City::Instance * District::GetCity() const {
    auto* district = District::GetDistrict();
    return district ? district->GetCity() : nullptr;
}

// Linux XP2 RVA 0x23ea720
GameCore::Player::ComponentID District::GetCityComponentId() const {
    const auto* district = District::GetDistrict();
    return district ? district->GetCity()->GetComponentID() : GameCore::Player::CityID{};
}

// Linux XP2 RVA 0x23ea790
GameCore::Player::Instance * District::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(m_District.GetOwner());
}

// Linux XP2 RVA 0x23ea630
const GameCore::Player::Instance * District::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(m_District.GetOwner());
}

// Linux XP2 RVA 0x23ea7e0
const GameCore::PlayerTypes District::GetPlayerId() const {
    return m_District.GetOwner();
}

// Linux XP2 RVA 0x23ea800
const GameEffects::PlotReference District::GetPlot() const {
    const auto* district = District::GetDistrict();
    return district ? const_cast<GameCore::Map::Plot::Instance*>(district->GetPlot()) : nullptr;
}

// Linux XP2 RVA 0x23ea830
const GameEffects::PlotIndex District::GetPlotIndex() const {
    const auto* plot = District::GetPlot();
    return plot ? plot->GetIndex() : -1;
}

// Linux XP2 RVA 0x23ea860
const GameCore::PlotCoord District::GetPlotLocation() const {
    const auto* plot = District::GetPlot();
    return plot ? plot->GetLocation() : GameCore::PlotCoord();
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ea8b0
bool GameEffects::Objects::District::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ea8d0
const GameCore::TeamTypes District::GetTeam() const {
    const auto* player = District::GetPlayer();
    return player ? player->GetTeam() : GameCore::TeamTypes(-1);
}

// Linux XP2 RVA 0x23ea900
const GameCore::Player::List * District::GetTeamPlayers() const {
    const auto id = District::GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23ea940
GameCore::Game::Instance * District::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23ea960
const GameCore::Game::Instance * District::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

static unsigned int GameEffects_District_CurrentVersion = 2;

namespace Serialization {

// Linux XP2 RVA 0x23ea980
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::District>& readFrom) {
    const auto componentId = readFrom->GameEffects::Objects::District::GetDistrictComponentId();
    (void)readFrom->GameEffects::Objects::District::GetDistrict();
    saveTo << GameEffects_District_CurrentVersion;
    saveTo << componentId.GetOwner();
    saveTo << componentId.GetID();
    saveTo << static_cast<int>(readFrom->GameEffects::Objects::District::GetDistrictSubType());
    saveTo << readFrom->GameEffects::Objects::District::GetDistrictSubValue();
    return saveTo;
}

// Linux XP2 RVA 0x23eaa30
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::District>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;

    GameCore::PlayerTypes owner = static_cast<GameCore::PlayerTypes>(-1);
    unsigned int id = 0;
    int subType = 0;
    int subValue = 0;
    loadFrom >> owner;
    loadFrom >> id;
    if (version >= 2) {
        loadFrom >> subType;
        loadFrom >> subValue;
    }

    const auto* player = GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(owner);
    if (player) {
        const auto* district = player->GetDistricts().Find(id);
        if (district) {
            writeTo = std::static_pointer_cast<GameEffects::Objects::District>(
                GameEffects::MakeObject(district,
                    static_cast<GameEffects::DistrictSubType>(subType), subValue));
            return loadFrom;
        }
    }
    writeTo.reset();
    return loadFrom;
}

} // namespace Serialization

namespace GameEffects::Objects {

int32_t District::GetDistrictSubValue() const {
    return m_SubValue;
}

} // namespace GameEffects::Objects

GameEffects::DistrictSubType GameEffects::Objects::District::GetDistrictSubType() const { return m_SubType; }
