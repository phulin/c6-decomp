#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion_EventStream.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameCore/Cache/Player/Religion.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e55e0
Religion::Religion(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer), m_FaithYield(true, 0, 0) {}

// Linux XP2 RVA 0x27e5880
void Religion::Update(const GameCore::Cache::PlayerReligion::EventStream::Entry & kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
    m_FaithYield = kEventData.m_FaithYield;
}

// Linux XP2 RVA 0x27e5920
GameCore::ReligionTypes Religion::GetReligionTypeCreated() const {
    return m_Variants.m_eReligion;
}

// Linux XP2 RVA 0x27e5930
GameCore::BeliefTypes Religion::GetPantheon() const {
    return m_Variants.m_ePantheonBelief;
}

// Linux XP2 RVA 0x27e5940
bool Religion::CanCreatePantheon() const {
    return m_Variants.m_bCanCreatePantheon;
}

// Linux XP2 RVA 0x27e5950
bool Religion::HasReligiousFoundingUnit() const {
    return m_Variants.m_bHasReligiousFoundingUnit;
}

// Linux XP2 RVA 0x27e5960
bool Religion::HasLaunchedInquisition() const {
    return m_Variants.m_bHasLaunchedInquisition;
}

// Linux XP2 RVA 0x27e5970
GameCore::ReligionTypes Religion::GetReligionInMajorityOfCities() const {
    return m_Variants.m_eReligionMajorityOfCities;
}

// Linux XP2 RVA 0x27e5980
int Religion::GetNumBeliefsEarned() const {
    return m_Variants.m_iGetNumBeliefsEarned;
}

// Linux XP2 RVA 0x27e5990
GameCore::Player::CityID Religion::GetHolyCityID() const {
    return m_Variants.m_iHolyCityID;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e58c0
GameCore::FixedPoint Religion::GetFaithYield() const {
    return m_FaithYield.Value();
}

// Linux XP2 RVA 0x27e5900
GameCore::FixedPoint Religion::GetFaithBalance() const {
    return m_Variants.m_xFaithBalance;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Religion::~Religion() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e58e0
std::string Religion::GetFaithYieldToolTip() const {
    return m_FaithYield.GenerateToolTip();
}

} // namespace GameCore::Cache::Player

void GameCore::Cache::Player::Religion::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e59b0
bool Religion::CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    GameCore::HashID hashID(eProductionHash);
    const auto indexT = GameCore::Types::GetIndexT<GameCore::BuildingTypes>(hashID);
    if (indexT != static_cast<GameCore::BuildingTypes>(-1)) {
        auto& religion = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetReligion();
        return religion.CanAffordBuilding(uiCityID, indexT);
    }
    const auto indexT2 = GameCore::Types::GetIndexT<GameCore::UnitTypes>(hashID);
    if (indexT2 != static_cast<GameCore::UnitTypes>(-1)) {
        auto& religion2 = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetReligion();
        return religion2.CanAffordUnit(uiCityID, indexT2, eMilitaryFormation);
    }
    const auto indexT3 = GameCore::Types::GetIndexT<GameCore::DistrictTypes>(hashID);
    if (indexT3 != static_cast<GameCore::DistrictTypes>(-1)) {
        auto& religion3 = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetReligion();
        return religion3.CanAffordDistrict(uiCityID, indexT3);
    }
    return false;
}

} // namespace GameCore::Cache::Player

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameCore/Cache/Player/ReligionUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e5670
void Religion::Initialize(const GameCore::Player::Religion* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27e5680
void Religion::Update(const GameCore::Player::Religion* pkReligion, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        const auto kFaithYield = pkReligion->CalculateFaithYield(true);
        const auto sOld = m_FaithYield.GenerateToolTip();
        const auto sNew = kFaithYield.GenerateToolTip();
        GameCore::PlayerReligion::Reflection::Variants1 kVariants;
        Fill(pkReligion, &kVariants);
    }
    Fill(pkReligion, &m_Variants);
    m_FaithYield = pkReligion->CalculateFaithYield(true);
}

// Linux XP2 RVA 0x27e5790
void Religion::Fill(const GameCore::Player::Religion* pkReligion, GameCore::PlayerReligion::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_xFaithYield = pkReligion->GetFaithYield();
    pkBuffer->m_xFaithBalance = pkReligion->GetFaithBalance();
    pkBuffer->m_eReligion = pkReligion->GetReligionTypeCreated();
    pkBuffer->m_ePantheonBelief = pkReligion->GetPantheon();
    pkBuffer->m_bHasReligiousFoundingUnit = pkReligion->HasReligiousFoundingUnit();
    pkBuffer->m_bHasLaunchedInquisition = pkReligion->HasLaunchedInquisition();
    pkBuffer->m_eReligionMajorityOfCities = pkReligion->GetReligionInMajorityOfCities();
    pkBuffer->m_iGetNumBeliefsEarned = pkReligion->GetNumBeliefsEarned();
    pkBuffer->m_bCanCreatePantheon = pkReligion->CanCreatePantheon(true);
    pkBuffer->m_iHolyCityID =
        pkReligion->GetHolyCity() ? pkReligion->GetHolyCity()->GetComponentID() : GameCore::Player::CityID();
}

} // namespace GameCore::Cache::Player
