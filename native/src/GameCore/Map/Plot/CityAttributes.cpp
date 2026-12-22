#include "GameCore/City/CManager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Validation.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x27bbbf0
CityAttributes::CityAttributes() { Initialize(); }

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc8030
bool Plot::CityAttributes::Write(::Serialization::OStream & saveTo) const {
    saveTo << m_kValues.m_idWorkingCity;
    saveTo << m_kValues.m_idOwningCity;
    saveTo << m_kValues.m_idDistrict;
    saveTo << m_kValues.m_ePlayer;
    Serialization::operator<<(saveTo, static_cast<BuildingTypes>(m_kValues.m_eWonderType));
    return true;
}

// Linux XP2 RVA 0x2bc8090
bool Plot::CityAttributes::Read(::Serialization::IStream & loadFrom, int) {
    loadFrom >> m_kValues.m_idWorkingCity;
    loadFrom >> m_kValues.m_idOwningCity;
    loadFrom >> m_kValues.m_idDistrict;
    loadFrom >> m_kValues.m_ePlayer;
    BuildingTypes wonderType;
    Serialization::operator>>(loadFrom, wonderType);
    m_kValues.m_eWonderType = static_cast<PackedBuildingType>(wonderType);
    return true;
}

// Linux XP2 RVA 0x2bc8100
bool Plot::CityAttributes::IsWonderComplete() const {
    if (GetWonderType() == BuildingTypes::NO_BUILDING) return false;
    const auto * city = GetCity(GetOwningCity());
    return city && city->GetBuildings().HasBuilding(GetWonderType());
}

// Linux XP2 RVA 0x2bc8170
bool Plot::CityAttributes::IsCity() const {
    const auto district = GetDistrictType();
    if (district == DistrictTypes::NO_DISTRICT) return false;
    return Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(district))->GetTypeHash() == 0x8a32007d;
}

// Linux XP2 RVA 0x2bc81b0
GameCore::DistrictTypes Plot::CityAttributes::GetDistrictType() const {
    const auto * district = GetDistrict(GetDistrict());
    return district ? district->GetType() : GameCore::DistrictTypes::NO_DISTRICT;
}

// Linux XP2 RVA 0x2bc8200
bool Plot::CityAttributes::IsDistrictComplete() const {
    const auto * district = GetDistrict(GetDistrict());
    return district && district->IsComplete();
}

// Linux XP2 RVA 0x2bc8250
bool Plot::CityAttributes::IsDistrictPillaged() const {
    const auto * district = GetDistrict(GetDistrict());
    return district && district->IsPillaged();
}

// Linux XP2 RVA 0x2bc82a0
bool Plot::CityAttributes::IsInternalOnlyDistrict() const {
    const auto * district = GetDistrict(GetDistrict());
    if (!district) return false;
    return Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(district->GetType()))->IsInternalOnly();
}

// Linux XP2 RVA 0x2bc80f0
void Plot::CityAttributes::Update(const GameCore::Map::Plot::Reflection::CityAttributes1 & kValues) {
    m_kValues = kValues;
}

// Linux XP2 RVA 0x27f8c40
bool Plot::CityAttributes::IsValid() const {
    return m_kValues.m_ePlayer != -1;
}

// Linux XP2 RVA 0x2004120
GameCore::PlayerTypes Plot::CityAttributes::GetPlayer() const {
    return static_cast<GameCore::PlayerTypes>(m_kValues.m_ePlayer);
}

// Linux XP2 RVA 0x27c41c0
void Plot::CityAttributes::SetPlayer(GameCore::PlayerTypes ePlayer) {
    m_kValues.m_ePlayer = static_cast<PackedPlayerType>(ePlayer);
}

// Linux XP2 RVA 0x27c41e0
void Plot::CityAttributes::SetDistrict(GameCore::Player::ComponentID::IDType idValue) {
    m_kValues.m_idDistrict = idValue;
}

// Linux XP2 RVA 0x2bc8340
bool Plot::CityAttributes::AreAllDomainsValid(GameCore::DomainMask eDomainMask) const {
    const auto mask = static_cast<int>(eDomainMask);
    return (m_kValues.m_validDomains & mask) == mask;
}

// Linux XP2 RVA 0x2bc8390
void Plot::CityAttributes::SetDomainValid(GameCore::DomainMask eDomainMask, bool bValid) {
    const auto mask = static_cast<int>(eDomainMask);
    if (bValid) m_kValues.m_validDomains |= mask;
    else m_kValues.m_validDomains &= ~mask;
}

// Linux XP2 RVA 0x2d67050
void Plot::CityAttributes::SetWorkingCity(GameCore::Player::ComponentID::IDType idValue) {
    m_kValues.m_idWorkingCity = idValue;
}

// Linux XP2 RVA 0x2a42630
void Plot::CityAttributes::SetWorkingCity(GameCore::PlayerTypes ePlayer, GameCore::Player::ComponentID::IDType idValue) {
    m_kValues.m_idWorkingCity = idValue;
}

// Linux XP2 RVA 0x2a42640
void Plot::CityAttributes::SetWorkingCity(const GameCore::Player::ComponentID & kID) {
    m_kValues.m_idWorkingCity = kID.GetID();
}

// Linux XP2 RVA 0x27c41d0
void Plot::CityAttributes::SetOwningCity(GameCore::Player::ComponentID::IDType idValue) {
    m_kValues.m_idOwningCity = idValue;
}

// Linux XP2 RVA 0x2a42610
uint32 Plot::CityAttributes::GetPlotYieldEffect() const {
    return m_kValues.m_uiPlotYieldEffect;
}

// Linux XP2 RVA 0x2a42620
void Plot::CityAttributes::SetPlotYieldEffect(uint32 uiPlotYieldEffect) {
    m_kValues.m_uiPlotYieldEffect = uiPlotYieldEffect;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x27bbc20
void Plot::CityAttributes::Initialize() {
    m_kValues.m_ePlayer = -1;
    m_kValues.m_eWonderType = -1;
    m_kValues.m_idDistrict = -1;
    m_kValues.m_idWorkingCity = -1;
    m_kValues.m_idOwningCity = -1;
    m_kValues.m_uiPlotYieldEffect = 0;
    m_kValues.m_validDomains = 0;
}

// Linux XP2 RVA 0x1fe25f0
GameCore::BuildingTypes Plot::CityAttributes::GetWonderType() const {
    return static_cast<BuildingTypes>(m_kValues.m_eWonderType);
}

// Linux XP2 RVA 0x2a3e320
void Plot::CityAttributes::SetWonderType(GameCore::BuildingTypes eBuilding) {
    m_kValues.m_eWonderType = static_cast<PackedBuildingType>(eBuilding);
}

// Linux XP2 RVA 0x2bc8330
bool Plot::CityAttributes::IsDomainValid(GameCore::DomainMask eDomainMask) const {
    return (m_kValues.m_validDomains & static_cast<int>(eDomainMask)) != 0;
}

// Linux XP2 RVA 0x2bc8350
bool Plot::CityAttributes::IsDomainValid(GameCore::DomainTypes eDomain) const {
    return IsDomainValid(GetDomainMask(eDomain));
}

// Linux XP2 RVA 0x2bc8370
GameCore::DomainMask Plot::CityAttributes::GetDomainMask(GameCore::DomainTypes eDomain) const {
    switch (eDomain) {
        case GameCore::DomainTypes::DOMAIN_SEA: return GameCore::DomainMask::DOMAIN_MASK_SEA;
        case GameCore::DomainTypes::DOMAIN_AIR: return GameCore::DomainMask::DOMAIN_MASK_AIR;
        case GameCore::DomainTypes::DOMAIN_LAND: return GameCore::DomainMask::DOMAIN_MASK_LAND;
        case GameCore::DomainTypes::DOMAIN_IMMOBILE: return GameCore::DomainMask::DOMAIN_MASK_IMMOBILE;
        case GameCore::DomainTypes::DOMAIN_HOVER: return GameCore::DomainMask::DOMAIN_MASK_HOVER;
        default: return GameCore::DomainMask::DOMAIN_MASK_IMMOBILE;
    }
}

// Linux XP2 RVA 0x2bc8310
const GameCore::City::Instance * Plot::CityAttributes::GetCity(GameCore::Player::CityID kID) const {
    return City::CManager::GetCity(kID);
}

// Linux XP2 RVA 0x2bc8320
const GameCore::District::Instance * Plot::CityAttributes::GetDistrict(GameCore::Player::DistrictID kID) const {
    return City::CManager::GetDistrict(kID);
}

// Linux XP2 RVA 0x2bc83b0
void Plot::CityAttributes::SetDomainValid(GameCore::DomainTypes eDomain, bool bValid) {
    SetDomainValid(GetDomainMask(eDomain), bValid);
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x1fe2460
GameCore::Player::CityID CityAttributes::GetOwningCity() const {
    return GameCore::Player::CityID(static_cast<PlayerTypes>(m_kValues.m_ePlayer), m_kValues.m_idOwningCity);
}

// Linux XP2 RVA 0x2143460
GameCore::Player::CityID CityAttributes::GetWorkingCity() const {
    return GameCore::Player::CityID(static_cast<PlayerTypes>(m_kValues.m_ePlayer), m_kValues.m_idWorkingCity);
}

// Linux XP2 RVA 0x21674b0
GameCore::Player::DistrictID CityAttributes::GetDistrict() const {
    return GameCore::Player::DistrictID(static_cast<PlayerTypes>(m_kValues.m_ePlayer), m_kValues.m_idDistrict);
}

// Linux XP2 RVA 0x2bcac40
void CityAttributes::SetOwningCity(const GameCore::Player::ComponentID& kID) {
    SetPlayer(kID.GetPlayer());
    m_kValues.m_idOwningCity = kID.GetID();
}

} // namespace GameCore::Map::Plot
