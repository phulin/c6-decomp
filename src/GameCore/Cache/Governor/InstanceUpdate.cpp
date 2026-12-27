#include "Types/Vector.inl"
#include "GameCore/Cache/Governor/Instance.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/Cache/Governor/InstanceUpdate.cpp.h"

namespace GameCore::Cache::Governor {

// Linux XP2 RVA 0x276cca0
void Instance::Initialize(const GameCore::Governor::Instance* pkGovernor, bool) {
    Fill(pkGovernor, &m_kConstants);
    Fill(pkGovernor, &m_kVariants, false);
    FillPromotions(pkGovernor);
}

// Linux XP2 RVA 0x276cce0
void Instance::Fill(const GameCore::Governor::Instance* pkGovernor, GameCore::Governor::Reflection::Constants1* pkData) {
    pkData->m_id = pkGovernor->GetID();
    pkData->m_eTypeIndex = pkGovernor->GetType();
    pkData->m_eOriginalOwner = pkGovernor->GetOwner();
}

// Linux XP2 RVA 0x276cd20
void Instance::Fill(const GameCore::Governor::Instance* pkGovernor, GameCore::Governor::Reflection::Variants1* pkData, bool) {
    pkData->m_iGovernorID = pkGovernor->GetID();
    pkData->m_eGovernorType = pkGovernor->GetType();
    pkData->m_sGovernorName = pkGovernor->GetName();
    pkData->m_AssignedCityID = pkGovernor->GetAssignedCityID();
    pkData->m_eOwningPlayer = pkGovernor->GetOwner();
    pkData->m_iTurnsOnSite = pkGovernor->GetTurnsOnSite(pkGovernor->GetAssignedCityID());
    pkData->m_iCulturalPressure = pkGovernor->GetIdentityPressure();
    pkData->m_bIsEstablished = pkGovernor->IsEstablished();
    pkData->m_bGovernCityState = pkGovernor->IsGovernCityState();
    pkData->m_bAssignToMajor = pkGovernor->CanAssignToMajorCiv();
    pkData->m_iNeutralizedTurns = pkGovernor->GetNeutralizedTurns();
    pkData->m_iTurnsToEstablish =
        GameCore::Player::Governors::Get(GameCore::Player::Manager::GetInstance().GetPlayer(pkGovernor->GetOwner()))
            .GetTurnsToEstablish(HashID(pkGovernor->GetDefinition()->GetTypeHash()));
}

// Linux XP2 RVA 0x276ce60
void Instance::FillPromotions(const GameCore::Governor::Instance* pkGovernor) {
    m_abHasPromotion.resize(pkGovernor->m_uiPromotionArraySize);
    for (uint i = 0; i < m_abHasPromotion.size(); ++i) m_abHasPromotion[i] = pkGovernor->m_abPromotionsEarned[i];
}

} // namespace GameCore::Cache::Governor
