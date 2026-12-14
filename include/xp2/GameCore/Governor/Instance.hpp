#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Governor {

class Instance {
public:
    // XP2 declaration 0x2a37710
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int m_iGovernorID;  // 0x0
    GameCore::GovernorTypes m_eGovernorType;  // 0x4
    String::Basic m_sGovernorName;  // 0x8
    xp2::Type<"GameCore::Player::CityID"> m_AssignedCityID;  // 0x10
    GameCore::PlayerTypes m_eOwningPlayer;  // 0x18
    int m_iTurnsOnSite;  // 0x1c
    int m_iCulturalPressure;  // 0x20
    int m_iDomesticIdentityPressure;  // 0x24
    int m_iForeignIdentityPressure;  // 0x28
    int m_iDomesticIdentityPressureOncePerCity;  // 0x2c
    int m_iForeignIdentityPressureOncePerCity;  // 0x30
    bool m_bIsEstablished;  // 0x34
    GameCore::Governor::EstablishedCityMap m_EstablishedCities;  // 0x38
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_abPromotionsEarned;  // 0x68
    unsigned int m_uiPromotionArraySize;  // 0x80
    bool m_bGovernCityState;  // 0x84
    int m_iNeutralizedTurns;  // 0x88
    int m_iNeutralizedIndefinitely;  // 0x8c
    int m_iIdentityPerTitle;  // 0x90
    int m_iAlliancePoints;  // 0x94
    bool m_bAssignToMajor;  // 0x98
    GameCore::Governor::GrievenceScoreModifierList m_aGrievanceScore;  // 0xa0
    int m_iIgnoreIdentityPressure;  // 0xc0
    int m_iFeatureNoImprovementAppealModifier;  // 0xc4
    int m_iPreventStructuralDamage;  // 0xc8
    int m_iResourcePowerProvidedChange;  // 0xcc
    int m_iFaithPurchaseDistricts;  // 0xd0
    int m_iExtraHeal;  // 0xd4
};

} // namespace xp2::GameCore::Governor
