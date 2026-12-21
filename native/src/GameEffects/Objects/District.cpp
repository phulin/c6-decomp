#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Objects/District.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

// Linux XP2 RVA 0x23ea8b0
bool GameEffects::Objects::District::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ea940
GameCore::Game::Instance * District::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23ea960
const GameCore::Game::Instance * District::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x23e9f80
// Linux XP2 RVA 0x23358c0
District::~District() = default;

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ea5b0
bool GameEffects::Objects::District::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23ea5c0
GameEffects::DistrictSubType GameEffects::Objects::District::GetDistrictSubType() const { return m_SubType; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e9fe0
const GameCore::District::Instance * District::GetDistrict() const {
    const auto* player = District::GetPlayer();
    return player ? player->GetDistricts().Find(m_District.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23ea5e0
GameCore::District::Instance * District::EditDistrict() {
    const auto* player = District::GetPlayer();
    return player ? player->GetDistricts().Find(m_District.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23ea630
const GameCore::Player::Instance * District::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(m_District.GetOwner());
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

// Linux XP2 RVA 0x23ea900
const GameCore::Player::List * District::GetTeamPlayers() const {
    const auto id = District::GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23e9fa0
GameEffects::ModifierObjectTypeId District::GetTypeId() const {
    return {0x8e47cb11, 0x6d4f, 0x4414, {0xab, 0xc2, 0x46, 0x6f, 0x31, 0x1d, 0xd3, 0xc2}};
}

// Linux XP2 RVA 0x23ea0d0
IModifierObjectInterface* District::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    constexpr ModifierObjectInterfaceTypeId cityId = {0xde7bb784, 0x1e7f, 0x4245, {0x95, 0xd5, 0x51, 0x72, 0x02, 0xf0, 0xcb, 0x64}};
    if (type == cityId)
        return static_cast<ICityInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId districtId = {0x3572089e, 0xa269, 0x461e, {0xbd, 0x1b, 0x80, 0x3e, 0xf6, 0xcd, 0x04, 0x4b}};
    if (type == districtId)
        return static_cast<IDistrictInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId playerId = {0x3bca4c49, 0xf422, 0x44ae, {0x8a, 0x10, 0x85, 0x7b, 0x3e, 0xce, 0xfd, 0x3a}};
    if (type == playerId)
        return static_cast<IPlayerInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId plotId = {0xb653a88b, 0x121d, 0x43af, {0x89, 0x17, 0x2e, 0xad, 0xa2, 0xd3, 0x9f, 0x84}};
    if (type == plotId)
        return static_cast<IPlotInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId teamId = {0x211ebd46, 0x7dba, 0x4f44, {0x83, 0xd8, 0x2c, 0xe4, 0xc7, 0x00, 0xd5, 0x69}};
    if (type == teamId)
        return static_cast<ITeamInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId gameId = {0x8c5f89f4, 0x5cf8, 0x4ded, {0xa5, 0xc4, 0xdc, 0xbc, 0x1c, 0x2f, 0x51, 0x4b}};
    if (type == gameId)
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(District::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23ea460
bool District::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == District::GetTypeId()))
        return rhs.GetTypeId() < District::GetTypeId();
    const auto& other = static_cast<const District&>(rhs);
    if (m_District < other.m_District) return true;
    if (other.m_District < m_District) return false;
    if (m_SubType < other.m_SubType) return true;
    if (other.m_SubType < m_SubType) return false;
    return m_SubValue < other.m_SubValue;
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

} // namespace GameEffects::Objects
