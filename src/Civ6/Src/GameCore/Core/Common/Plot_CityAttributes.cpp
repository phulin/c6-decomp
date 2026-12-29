#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/Map/Plot/CityAttributes.cpp.h"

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
    if (city) return city->GetBuildings().HasBuilding(GetWonderType());
    return false;
}

// Linux XP2 RVA 0x2bc8170
bool Plot::CityAttributes::IsCity() const {
    const auto district = GetDistrictType();
    return district != DistrictTypes::NO_DISTRICT ? Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(district))->GetTypeHash() == 0x8a32007d : false;
}

// Linux XP2 RVA 0x2bc81b0
GameCore::DistrictTypes Plot::CityAttributes::GetDistrictType() const {
    const auto * district = GetDistrict(GetDistrict());
    return district ? district->GetType() : GameCore::DistrictTypes::NO_DISTRICT;
}

// Linux XP2 RVA 0x2bc8200
bool Plot::CityAttributes::IsDistrictComplete() const {
    const auto * district = GetDistrict(GetDistrict());
    if (district) return district->IsComplete();
    return false;
}

// Linux XP2 RVA 0x2bc8250
bool Plot::CityAttributes::IsDistrictPillaged() const {
    const auto * district = GetDistrict(GetDistrict());
    if (district) return district->IsPillaged();
    return false;
}

// Linux XP2 RVA 0x2bc82a0
bool Plot::CityAttributes::IsInternalOnlyDistrict() const {
    const auto * district = GetDistrict(GetDistrict());
    if (district) return Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(district->GetType()))->IsInternalOnly();
    return false;
}

// Linux XP2 RVA 0x2bc80f0
void Plot::CityAttributes::Update(const GameCore::Map::Plot::Reflection::CityAttributes1 & kValues) {
    m_kValues = kValues;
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

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc8330
bool Plot::CityAttributes::IsDomainValid(GameCore::DomainMask eDomainMask) const {
    return (m_kValues.m_validDomains & static_cast<int>(eDomainMask)) != 0;
}

// Linux XP2 RVA 0x2bc8350
bool Plot::CityAttributes::IsDomainValid(GameCore::DomainTypes eDomain) const {
    return IsDomainValid(GetDomainMask(eDomain));
}

// Linux XP2 RVA 0x2bc8310
const GameCore::City::Instance * Plot::CityAttributes::GetCity(GameCore::Player::CityID kID) const {
    return City::CManager::GetCity(kID);
}

// Linux XP2 RVA 0x2bc8320
const GameCore::District::Instance * Plot::CityAttributes::GetDistrict(GameCore::Player::DistrictID kID) const {
    return City::CManager::GetDistrict(kID);
}

} // namespace GameCore::Map
