#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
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
#include "Reconstruction/inc/GameEffects/Functions.hpp"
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

#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eaba0
Emergency::Emergency(const GameEffects::EmergencyReference& emergency) {
    m_Emergency = emergency;
}

// Linux XP2 RVA 0x23eaca0
std::string Emergency::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_EMERGENCY";
}

// Linux XP2 RVA 0x23eace0
std::string Emergency::GetName() const {
    const auto* player = GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(std::get<0>(m_Emergency));
    if (player) {
        std::stringstream stream;
        stream << "Emergency Targeting " << player->GetName();
        return stream.str();
    }
    return "Unknown Emergency";
}

// Linux XP2 RVA 0x23eb280
GameCore::Game::Instance * Emergency::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23eb2a0
const GameCore::Game::Instance * Emergency::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23eb110
bool GameEffects::Objects::Emergency::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eb260
const GameEffects::EmergencyReference Emergency::GetEmergency() const {
    return m_Emergency;
}

// Linux XP2 RVA 0x23eb2c0
GameCore::Player::Instance * Emergency::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(std::get<0>(m_Emergency));
}

// Linux XP2 RVA 0x23eb2f0
const GameCore::Player::Instance * Emergency::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(std::get<0>(m_Emergency));
}

// Linux XP2 RVA 0x23eb320
const GameCore::PlayerTypes Emergency::GetPlayerId() const {
    return std::get<0>(m_Emergency);
}

// Linux XP2 RVA 0x23eb340
GameCore::City::Instance * Emergency::EditCity() {
    const auto* event = GameCore::Emergency::Manager::Get().GetEmergency(m_Emergency);
    if (!event) return nullptr;
    const auto city = GameCore::Emergency::Instance::CITY_ID;
    if (event->GetData(city) == event->GetDataEnd()) return nullptr;
    return GameCore::City::CManager::EditCityAt(*event->GetData(city));
}

// Linux XP2 RVA 0x23eb3c0
const GameCore::City::Instance * Emergency::GetCity() const {
    const auto* event = GameCore::Emergency::Manager::Get().GetEmergency(m_Emergency);
    if (!event) return nullptr;
    const auto city = GameCore::Emergency::Instance::CITY_ID;
    if (event->GetData(city) == event->GetDataEnd()) return nullptr;
    return GameCore::City::CManager::GetCityAt(*event->GetData(city));
}

// Linux XP2 RVA 0x23eb440
GameCore::Player::ComponentID Emergency::GetCityComponentId() const {
    if (const auto* city = Emergency::GetCity()) return city->GetComponentID();
    return {};
}

// Linux XP2 RVA 0x23eac80
static const GameEffects::ModifierObjectTypeId Emergency_TypeId = {0xa832001b, 0x7211, 0x4518, {0x89, 0x93, 0xbd, 0xd8, 0xa0, 0xb4, 0xd5, 0x45}};
GameEffects::ModifierObjectTypeId Emergency::GetTypeId() const {
    return Emergency_TypeId;
}

// Linux XP2 RVA 0x23eae80
IModifierObjectInterface* Emergency::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IEmergencyInterface::GetInterfaceTypeId())
        return static_cast<IEmergencyInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (type == ICityInterface::GetInterfaceTypeId())
        return static_cast<ICityInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(Emergency::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23eb120
bool Emergency::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Emergency::GetTypeId()))
        return rhs.GetTypeId() < Emergency::GetTypeId();
    const auto& other = static_cast<const Emergency&>(rhs);
    return m_Emergency < other.m_Emergency;
}

// Linux XP2 RVA 0x23eb1e0
bool Emergency::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Emergency::GetTypeId()))
        return false;
    const auto& other = static_cast<const Emergency&>(rhs);
    return m_Emergency == other.m_Emergency;
}

// Linux XP2 RVA 0x23eafa0
std::string Emergency::ToString() const {
    std::stringstream text;
    text << "Emergency Targeting " << static_cast<int>(std::get<0>(m_Emergency)) << " of type "
         << static_cast<int>(std::get<1>(m_Emergency));
    return text.str();
}

} // namespace GameEffects::Objects

static unsigned int Serialization_Emergency_CurrentVersion = 1;

namespace Serialization {

// Linux XP2 RVA 0x23eb4b0
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Emergency>& readFrom) {
    saveTo << Serialization_Emergency_CurrentVersion;
    const auto emergency = readFrom->GameEffects::Objects::Emergency::GetEmergency();
    saveTo << std::get<0>(emergency);
    saveTo << std::get<1>(emergency);
    saveTo << std::get<2>(emergency);
    return saveTo;
}

// Linux XP2 RVA 0x23eb510
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Emergency>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    GameCore::PlayerTypes player = static_cast<GameCore::PlayerTypes>(-1);
    GameCore::EmergencyTypes type = static_cast<GameCore::EmergencyTypes>(-1);
    int start = -1;
    loadFrom >> player;
    loadFrom >> type;
    loadFrom >> start;
    const GameEffects::EmergencyReference reference{player, type, start};
    writeTo = std::static_pointer_cast<GameEffects::Objects::Emergency>(
        GameEffects::MakeObject(reference));
    return loadFrom;
}

} // namespace Serialization
