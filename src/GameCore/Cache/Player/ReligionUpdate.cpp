#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Cache/Player/Religion.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Localization/String.hpp"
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
