#include "GameCore/Cache/City/CulturalIdentity.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x27121b0
CulturalIdentity::CulturalIdentity(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27129c0
void CulturalIdentity::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kCulturalIdentity.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kCulturalIdentity.m_kValues;
}

// Linux XP2 RVA 0x27129e0
GameCore::Cache::City::Instance * CulturalIdentity::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2779510
const GameCore::IdentityConversionOutcome CulturalIdentity::GetConversionOutcome() const {
    return m_kValues.m_eConversionOutcome;
}

// Linux XP2 RVA 0x2779840
bool CulturalIdentity::IsAlwaysFullyLoyal() const {
    return m_kValues.m_bAlwaysFullyLoyal;
}

// Linux XP2 RVA 0x27799a0
GameCore::PlayerTypes CulturalIdentity::GetPotentialTransferPlayer() const {
    return m_kValues.m_ePotentialTransferPlayer;
}

// Linux XP2 RVA 0x2779a60
const int CulturalIdentity::GetTurnsToConversion() const {
    return m_kValues.m_iTurnsToConversion;
}

// Linux XP2 RVA 0x2779b20
GameCore::LoyaltyLevels CulturalIdentity::GetLoyaltyLevel() const {
    return m_kValues.m_eLoyaltyLevel;
}

} // namespace GameCore::Cache::City
