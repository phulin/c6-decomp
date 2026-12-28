#include "GameCore/Player/ComponentID.inl"
#include "Types/Vector.inl"
#include "GameCore/Cache/Governor/Instance.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/GovernorID.hpp"
#include "au/GameCore/Cache/Governor/Instance.cpp.h"

namespace GameCore::Cache::Governor {

// Linux XP2 RVA 0x27974f0
int Instance::GetID() const {
    return m_kVariants.m_iGovernorID;
}

// Linux XP2 RVA 0x2797550
GameCore::PlayerTypes Instance::GetOwner() const {
    return m_kVariants.m_eOwningPlayer;
}

// Linux XP2 RVA 0x27975b0
const char * Instance::GetName() const {
    return m_kVariants.m_sGovernorName.c_str();
}

// Linux XP2 RVA 0x2797610
GameCore::GovernorTypes Instance::GetType() const {
    return m_kVariants.m_eGovernorType;
}

// Linux XP2 RVA 0x2797630
int Instance::GetTurnsOnSite() const {
    return m_kVariants.m_iTurnsOnSite;
}

// Linux XP2 RVA 0x2797640
int Instance::GetIdentityPressure() const {
    return m_kVariants.m_iCulturalPressure;
}

// Linux XP2 RVA 0x27976a0
bool Instance::IsEstablished() const {
    return m_kVariants.m_bIsEstablished;
}

// Linux XP2 RVA 0x27976b0
bool Instance::IsGovernCityState() const {
    return m_kVariants.m_bGovernCityState;
}

// Linux XP2 RVA 0x27976c0
int Instance::GetTurnsToEstablish() const {
    return m_kVariants.m_iTurnsToEstablish;
}

// Linux XP2 RVA 0x27976d0
int Instance::GetNeutralizedTurns() const {
    return m_kVariants.m_iNeutralizedTurns;
}

// Linux XP2 RVA 0x27d8110
const GameCore::Player::CityID Instance::GetAssignedCityID() const {
    return m_kVariants.m_AssignedCityID;
}

// Linux XP2 RVA 0x2813050
bool Instance::CanAssignToMajorCiv() const {
    return m_kVariants.m_bAssignToMajor;
}

} // namespace GameCore::Cache::Governor

namespace GameCore::Cache::Governor {


} // namespace GameCore::Cache::Governor

namespace GameCore::Cache::Governor {
Instance::Instance() = default;
}
