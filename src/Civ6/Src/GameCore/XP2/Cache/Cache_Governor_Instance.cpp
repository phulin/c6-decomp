#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/GameCore/Cache/Governor/InstanceUpdate.cpp.h"

namespace GameCore::Cache::Governor {

// Linux XP2 RVA 0x276cca0
void Instance::Initialize(const GameCore::Governor::Instance* pkGovernor, bool) {
    Fill(pkGovernor, &m_kConstants);
    Fill(pkGovernor, &m_kVariants, false);
    FillPromotions(pkGovernor);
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

#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "au/GameCore/Cache/Governor/Instance.cpp.h"

namespace GameCore::Cache::Governor {
Instance::Instance() = default;
}

namespace GameCore::Cache::Governor {

// Linux XP2 RVA 0x276cf80
GameCore::Cache::City::Instance * Instance::GetAssignedCity() const {
    if (m_kVariants.m_AssignedCityID.GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
        auto& instance = GameCore::Cache::Player::Manager::GetInstance();
        auto& cities = instance.GetPlayer(m_kVariants.m_AssignedCityID.GetOwner()).GetCities();
        return cities.Find(m_kVariants.m_AssignedCityID.GetID());
    }
    return nullptr;
}

} // namespace GameCore::Cache::Governor

namespace GameCore::Cache::Governor {

// Linux XP2 RVA 0x276cfe0
bool Instance::HasPromotion(GameCore::HashID ePromotionHash) const {
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorPromotionTypes>(ePromotionHash);
    if (static_cast<int>(indexT) < m_abHasPromotion.size()) return m_abHasPromotion[static_cast<size_t>(indexT)];
    return false;
}

} // namespace GameCore::Cache::Governor
