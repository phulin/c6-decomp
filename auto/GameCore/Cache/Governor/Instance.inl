#pragma once
#include "GameCore/Cache/Governor/Instance.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Player/CityID.hpp"
namespace GameCore::Cache::Governor {
inline int Instance::GetID() const {
    return m_kVariants.m_iGovernorID;
}
}
namespace GameCore::Cache::Governor {
inline GameCore::PlayerTypes Instance::GetOwner() const {
    return m_kVariants.m_eOwningPlayer;
}
}
namespace GameCore::Cache::Governor {
inline const char * Instance::GetName() const {
    return m_kVariants.m_sGovernorName.c_str();
}
}
namespace GameCore::Cache::Governor {
inline GameCore::GovernorTypes Instance::GetType() const {
    return m_kVariants.m_eGovernorType;
}
}
namespace GameCore::Cache::Governor {
inline int Instance::GetTurnsOnSite() const {
    return m_kVariants.m_iTurnsOnSite;
}
}
namespace GameCore::Cache::Governor {
inline int Instance::GetIdentityPressure() const {
    return m_kVariants.m_iCulturalPressure;
}
}
namespace GameCore::Cache::Governor {
inline bool Instance::IsEstablished() const {
    return m_kVariants.m_bIsEstablished;
}
}
namespace GameCore::Cache::Governor {
inline bool Instance::IsGovernCityState() const {
    return m_kVariants.m_bGovernCityState;
}
}
namespace GameCore::Cache::Governor {
inline int Instance::GetTurnsToEstablish() const {
    return m_kVariants.m_iTurnsToEstablish;
}
}
namespace GameCore::Cache::Governor {
inline int Instance::GetNeutralizedTurns() const {
    return m_kVariants.m_iNeutralizedTurns;
}
}
namespace GameCore::Cache::Governor {
inline const GameCore::Player::CityID Instance::GetAssignedCityID() const {
    return m_kVariants.m_AssignedCityID;
}
}
namespace GameCore::Cache::Governor {
inline bool Instance::CanAssignToMajorCiv() const {
    return m_kVariants.m_bAssignToMajor;
}
}
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Cache::Governor {
inline void Instance::Fill(const GameCore::Governor::Instance* pkGovernor, GameCore::Governor::Reflection::Constants1* pkData) {
    pkData->m_id = pkGovernor->GetID();
    pkData->m_eTypeIndex = pkGovernor->GetType();
    pkData->m_eOriginalOwner = pkGovernor->GetOwner();
}
}
