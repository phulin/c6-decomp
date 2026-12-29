#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

namespace GameCore::Governor {

struct GrievenceScoreModifier {
    int m_iScore;
    int m_iTurns;
    AutoVariableString toString() const;
};

} // namespace GameCore::Governor

namespace GameCore::Governor { struct GrievenceScoreModifier; }

namespace GameCore::Governor {

using GrievenceScoreModifierList = eastl::vector<GameCore::Governor::GrievenceScoreModifier, eastl::allocator>;

} // namespace GameCore::Governor

namespace GameCore::Player { class CityID; }

namespace GameCore::Governor {

using EstablishedCityMap = eastl::map<GameCore::Player::CityID, int, eastl::less<GameCore::Player::CityID>, eastl::allocator>;

} // namespace GameCore::Governor

class AutoVariableString;
namespace GameCore::Cache::Governor { class Instance; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class GovernorID; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Governor { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Governor::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Governor::Instance &);
}

namespace GameCore::Governor {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Governor::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Governor::Instance &);
    friend class GameCore::Cache::Governor::Instance;
protected:
    int m_iGovernorID;
    GameCore::GovernorTypes m_eGovernorType;
    ::String::Basic m_sGovernorName;
    GameCore::Player::CityID m_AssignedCityID;
    GameCore::PlayerTypes m_eOwningPlayer;
    int m_iTurnsOnSite;
    int m_iCulturalPressure;
    int m_iDomesticIdentityPressure;
    int m_iForeignIdentityPressure;
    int m_iDomesticIdentityPressureOncePerCity;
    int m_iForeignIdentityPressureOncePerCity;
    bool m_bIsEstablished;
    GameCore::Governor::EstablishedCityMap m_EstablishedCities;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_abPromotionsEarned;
    uint m_uiPromotionArraySize;
    bool m_bGovernCityState;
    int m_iNeutralizedTurns;
    int m_iNeutralizedIndefinitely;
    int m_iIdentityPerTitle;
    int m_iAlliancePoints;
    bool m_bAssignToMajor;
    GameCore::Governor::GrievenceScoreModifierList m_aGrievanceScore;
    int m_iIgnoreIdentityPressure;
    int m_iFeatureNoImprovementAppealModifier;
    int m_iPreventStructuralDamage;
    int m_iResourcePowerProvidedChange;
    int m_iFaithPurchaseDistricts;
    int m_iExtraHeal;
public:
    // XP2 declaration 0x2a36b30
    Instance();
    // XP2 declaration 0x2a36c90
    ~Instance();
    // XP2 declaration 0x2a36c30
    void Initialize();
    // XP2 declaration 0x2a36cc0
    void Uninitialize();
    // XP2 declaration 0x276d070
    const int GetID() const;
    // XP2 declaration 0x2b0d770
    void SetID(int iID);
    // XP2 declaration 0x242fd90
    const GameCore::Player::GovernorID GetComponentID() const;
    // XP2 declaration 0x211e0d0
    const GameCore::GovernorTypes GetType() const;
    // XP2 declaration 0x2b0d790
    void SetType(GameCore::GovernorTypes eGovernor);
    // XP2 declaration 0x242fdd0
    const ::String::Basic GetName() const;
    // XP2 declaration 0x2b0d7a0
    void SetName(::String::Basic sName);
    // XP2 declaration 0x2a36cf0
    const GameCore::City::Instance * GetAssignedCity() const;
    // XP2 declaration 0x2a36d50
    GameCore::City::Instance * EditAssignedCity();
    // XP2 declaration 0x21d71f0
    const GameCore::Player::CityID GetAssignedCityID() const;
    // XP2 declaration 0x2b0da10
    void SetAssignedCityID(GameCore::Player::CityID cityID);
    // XP2 declaration 0x2b0da20
    void ClearAssignedCityID();
    // XP2 declaration 0x24294d0
    const GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2b0d780
    void SetOwner(GameCore::PlayerTypes eOwner);
    // XP2 declaration 0x2a370f0
    const int GetTurnsOnSite(const GameCore::Player::CityID cityID) const;
    // XP2 declaration 0x2a37160
    void EditTurnsOnSite(const GameCore::Player::CityID cityID, int iDelta);
    // XP2 declaration 0x2a37340
    void ResetTurnsOnSite(const GameCore::Player::CityID cityID);
    // XP2 declaration 0x2a36db0
    const int GetIdentityPressure() const;
    // XP2 declaration 0x2a37470
    void EditIdentityPressure(int iDelta);
    // XP2 declaration 0x2879490
    const int GetIdentityPressureDomestic() const;
    // XP2 declaration 0x2a374b0
    void EditIdentityPressureDomestic(int iDelta);
    // XP2 declaration 0x28794a0
    const int GetIdentityPressureForeign() const;
    // XP2 declaration 0x2a374f0
    void EditIdentityPressureForeign(int iDelta);
    // XP2 declaration 0x2879470
    const int GetIdentityPressureDomesticOncePerCity() const;
    // XP2 declaration 0x2a37530
    void EditIdentityPressureDomesticOncePerCity(int iDelta);
    // XP2 declaration 0x2879480
    const int GetIdentityPressureForeignOncePerCity() const;
    // XP2 declaration 0x2a37570
    void EditIdentityPressureForeignOncePerCity(int iDelta);
    // XP2 declaration 0x2429930
    const bool IsEstablished() const;
    // XP2 declaration 0x2a36e30
    void SetEstablished(bool bIsEstablished);
    // XP2 declaration 0x276d080
    const bool IsGovernCityState() const;
    // XP2 declaration 0x2b0d7b0
    void SetGovernCityState(bool bCanGovern);
    // XP2 declaration 0x276d090
    const bool CanAssignToMajorCiv() const;
    // XP2 declaration 0x2b0d830
    void SetAssignToMajorCiv(bool bCanAssign);
    // XP2 declaration 0x2a373d0
    const bool HasPromotion(GameCore::GovernorPromotionTypes ePromotion) const;
    // XP2 declaration 0x2b0d960
    void SetPromotion(GameCore::GovernorPromotionTypes ePromotion);
    // XP2 declaration 0x2a36de0
    const int GetNumTitles() const;
    // XP2 declaration 0x2a373f0
    void ChangeNeutralizedTurns(int iDelta);
    // XP2 declaration 0x2a37430
    const int GetNeutralizedTurns() const;
    bool GetNeutralizedIndefinitely() const;
    void ChangeNeutralizedIndefinitely(int);
    // XP2 declaration 0x2a375b0
    void ChangeIdentityPerTitle(int iDelta);
    // XP2 declaration 0x2a37ca0
    const int GetIdentityPerTitle() const;
    // XP2 declaration 0x242bbe0
    void ChangeAlliancePoints(int iDelta);
    // XP2 declaration 0x29887d0
    const int GetAlliancePoints() const;
    // XP2 declaration 0x2a375f0
    void AddModifiedGrievancePoints(int iDelta, int iTurns);
    // XP2 declaration 0x2a37610
    void RemoveModifiedGrievancePoints(int iDelta, int iTurns);
    // XP2 declaration 0x2a376b0
    int GetModifiedGrievancePointsCalculated() const;
    // XP2 declaration 0x2879160
    bool GetIgnoreIdentityPressure() const;
    // XP2 declaration 0x242bf00
    void ChangeIgnoreIdentityPressure(int iDelta);
    // XP2 declaration 0x2bd3e30
    int GetFeatureNoImprovementAppealModifier() const;
    // XP2 declaration 0x242b720
    void ChangeFeatureNoImprovementAppealModifier(int iDelta);
    // XP2 declaration 0x2a137d0
    bool GetPreventStructuralDamage() const;
    // XP2 declaration 0x242cb10
    void ChangePreventStructuralDamage(int iDelta);
    // XP2 declaration 0x2b74f40
    int GetResourcePowerProvidedChange() const;
    // XP2 declaration 0x242b250
    void ChangeResourcePowerProvidedChange(int iDelta);
    // XP2 declaration 0x2705c60
    bool GetCanFaithPurchaseDistricts() const;
    // XP2 declaration 0x242b230
    void ChangeFaithPurchaseDistricts(int iDelta);
    // XP2 declaration 0x2bf56b0
    int GetExtraHeal() const;
    // XP2 declaration 0x242b700
    void ChangeExtraHeal(int iDelta);
    // XP2 declaration 0x2a37320
    GameCore::Definition::GovernorReference GetDefinition() const;
    // XP2 declaration 0x2a37710
    AutoVariableString toString() const;
};

// Linux XP2 RVA 0x211e0d0
inline const GameCore::GovernorTypes Instance::GetType() const {
    return m_eGovernorType;
}

// Linux XP2 RVA 0x2429930
inline const bool Instance::IsEstablished() const {
    return m_bIsEstablished;
}

} // namespace GameCore::Governor

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
inline void GameCore::Governor::Instance::SetID(int value) { this->m_iGovernorID = value; }
inline void GameCore::Governor::Instance::SetType(GameCore::GovernorTypes value) { this->m_eGovernorType = value; }
inline void GameCore::Governor::Instance::SetOwner(GameCore::PlayerTypes value) { this->m_eOwningPlayer = value; }
inline void GameCore::Governor::Instance::SetGovernCityState(bool value) { this->m_bGovernCityState = value; }
inline void GameCore::Governor::Instance::SetAssignToMajorCiv(bool value) { this->m_bAssignToMajor = value; }
inline void GameCore::Governor::Instance::ChangeAlliancePoints(int value) { this->m_iAlliancePoints += value; }
inline void GameCore::Governor::Instance::ChangeIgnoreIdentityPressure(int value) { this->m_iIgnoreIdentityPressure += value; }
inline int GameCore::Governor::Instance::GetFeatureNoImprovementAppealModifier() const { return m_iFeatureNoImprovementAppealModifier; }
inline void GameCore::Governor::Instance::ChangeFeatureNoImprovementAppealModifier(int value) { this->m_iFeatureNoImprovementAppealModifier += value; }
inline void GameCore::Governor::Instance::ChangePreventStructuralDamage(int value) { this->m_iPreventStructuralDamage += value; }
inline int GameCore::Governor::Instance::GetResourcePowerProvidedChange() const { return m_iResourcePowerProvidedChange; }
inline void GameCore::Governor::Instance::ChangeResourcePowerProvidedChange(int value) { this->m_iResourcePowerProvidedChange += value; }
inline void GameCore::Governor::Instance::ChangeFaithPurchaseDistricts(int value) { this->m_iFaithPurchaseDistricts += value; }
inline int GameCore::Governor::Instance::GetExtraHeal() const { return m_iExtraHeal; }
inline void GameCore::Governor::Instance::ChangeExtraHeal(int value) { this->m_iExtraHeal += value; }
namespace GameCore::Governor {
inline const int Instance::GetID() const {
    return m_iGovernorID;
}
}
namespace GameCore::Governor {
inline const ::String::Basic Instance::GetName() const {
    return m_sGovernorName;
}
}
namespace GameCore::Governor {
inline void Instance::SetName(::String::Basic sName) {
    m_sGovernorName = sName;
}
}
namespace GameCore::Governor {
inline const GameCore::Player::CityID Instance::GetAssignedCityID() const {
    return m_AssignedCityID;
}
}
namespace GameCore::Governor {
inline void Instance::SetAssignedCityID(GameCore::Player::CityID cityID) {
    m_AssignedCityID = cityID;
}
}
namespace GameCore::Governor {
inline const GameCore::PlayerTypes Instance::GetOwner() const {
    return m_eOwningPlayer;
}
}
namespace GameCore::Governor {
inline const GameCore::Player::GovernorID Instance::GetComponentID() const {
    return Player::GovernorID(m_eOwningPlayer, m_iGovernorID);
}
}
namespace GameCore::Governor {
inline const bool Instance::IsGovernCityState() const {
    return m_bGovernCityState;
}
}
namespace GameCore::Governor {
inline const bool Instance::CanAssignToMajorCiv() const {
    return m_bAssignToMajor;
}
}
namespace GameCore::Governor {
inline void Instance::SetPromotion(GameCore::GovernorPromotionTypes ePromotion) {
    m_abPromotionsEarned[static_cast<int>(ePromotion)] = true;
}
}
namespace GameCore::Governor {
inline const int Instance::GetIdentityPressureDomestic() const {
    return m_iDomesticIdentityPressure;
}
}
namespace GameCore::Governor {
inline const int Instance::GetIdentityPressureForeign() const {
    return m_iForeignIdentityPressure;
}
}
namespace GameCore::Governor {
inline const int Instance::GetIdentityPressureDomesticOncePerCity() const {
    return m_iDomesticIdentityPressureOncePerCity;
}
}
namespace GameCore::Governor {
inline const int Instance::GetIdentityPressureForeignOncePerCity() const {
    return m_iForeignIdentityPressureOncePerCity;
}
}
namespace GameCore::Governor {
inline const int Instance::GetAlliancePoints() const {
    return m_iAlliancePoints;
}
}
namespace GameCore::Governor {
inline bool Instance::GetIgnoreIdentityPressure() const {
    return m_iIgnoreIdentityPressure > 0;
}
}
namespace GameCore::Governor {
inline bool Instance::GetPreventStructuralDamage() const {
    return m_iPreventStructuralDamage > 0;
}
}
namespace GameCore::Governor {
inline bool Instance::GetCanFaithPurchaseDistricts() const {
    return m_iFaithPurchaseDistricts > 0;
}
}
namespace GameCore::Governor {
inline void Instance::ClearAssignedCityID() {
    m_AssignedCityID.Reset();
}
}
namespace GameCore::Governor {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Instance::EditIdentityPressureDomesticOncePerCity(int delta) {
    m_iDomesticIdentityPressureOncePerCity += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}
}
namespace GameCore::Governor {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Instance::EditIdentityPressureForeignOncePerCity(int delta) {
    m_iForeignIdentityPressureOncePerCity += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}
}
namespace GameCore::Governor {
inline const int Instance::GetIdentityPerTitle() const {
    return m_iIdentityPerTitle;
}
}

namespace GameCore::Governor::Detail {

inline __attribute__((always_inline)) void RemoveGrievances(GrievenceScoreModifierList& scores, int iDelta, int iTurns) {
    auto original = scores;
    scores.clear();
    for (const auto& entry : original) {
        if (entry.m_iScore != iDelta || entry.m_iTurns != iTurns)
            scores.push_back(entry);
    }
}

} // namespace GameCore::Governor::Detail
