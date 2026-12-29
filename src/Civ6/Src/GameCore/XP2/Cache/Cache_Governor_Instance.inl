#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Cache::Governor {
inline void Instance::Fill(const GameCore::Governor::Instance* pkGovernor, GameCore::Governor::Reflection::Constants1* pkData) {
    pkData->m_id = pkGovernor->GetID();
    pkData->m_eTypeIndex = pkGovernor->GetType();
    pkData->m_eOriginalOwner = pkGovernor->GetOwner();
}
}
