#pragma once
namespace GameCore::Exports { class UnitExperience; }

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Cache::Unit { class Experience; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Unit { class Experience; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Unit::Experience &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Unit::Experience &);
}

namespace GameCore::Unit {

class Experience {
    friend class ::GameCore::Exports::UnitExperience;
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Unit::Experience &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Unit::Experience &);
    friend class GameCore::Cache::Unit::Experience;
public:
    using NameString = ::String::BasicU8;
private:
    GameCore::ParentPtr<GameCore::Unit::Instance> m_pUnit;
    bool m_bCanPromote;
    bool m_bCanPromoteNotifyNeeded;
    bool m_bExperienceLocked;
    int m_iExperience;
    int m_iLevel;
    int m_iStoredPromotions;
    int m_iPromoteNoFinishMoves;
    GameCore::Unit::Experience::NameString m_sVeteranName;
    GameCore::FixedPoint m_xGeneralExperienceModifier;
    GameCore::FixedPoint m_xAttackingExperienceModifierPercent;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_abPromotionsEarned;
    uint m_uiPromotionArraySize;
public:
    // XP2 declaration 0x2c17fe0
    Experience();
    // XP2 declaration 0x2c180e0
    ~Experience();
    // XP2 declaration 0x2c18100
    void Initialize(GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2c18060
    void Reset();
    // XP2 declaration 0x2c18140
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2c18180
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2c181c0
    bool CanPromote() const;
    // XP2 declaration 0x2c181d0
    bool CanEarnPromotion(GameCore::UnitPromotionTypes ePromotion, bool bIgnoreRandomPromotionCheck) const;
    // XP2 declaration 0x2c18330
    bool HasPromotion(GameCore::UnitPromotionTypes ePromotion) const;
    // XP2 declaration 0x2c18350
    ::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> > GetPromotions() const;
    // XP2 declaration 0x2c184c0
    void Promote(GameCore::UnitPromotionTypes ePromotion);
    // XP2 declaration 0x2c183d0
    void SetPromotion(GameCore::UnitPromotionTypes ePromotion);
    // XP2 declaration 0x2c18460
    void GrantPromotion(GameCore::UnitPromotionTypes ePromotion, bool bIgnoreRandomPromotionCheck);
    // XP2 declaration 0x2c189e0
    int GetLevel() const;
    // XP2 declaration 0x2c189f0
    void SetLevel(int iLevel);
    int GetStoredPromotions() const;
    // XP2 declaration 0x28bcd50
    void ChangeStoredPromotions(int iDelta);
    // XP2 declaration 0x26b0c40
    void ResetCanPromote(bool bPromote);
    // XP2 declaration 0x2c18a40
    void CheckPromoteNotification();
    // XP2 declaration 0x2d90160
    bool GetPromoteNoFinishMoves() const;
    // XP2 declaration 0x2422fe0
    void ChangePromoteNoFinishMoves(int iModifier);
    // XP2 declaration 0x2c18b60
    bool CanEarnExperience(const GameCore::Unit::Instance * pkOpponent) const;
    // XP2 declaration 0x2ce4520
    void SetExperienceLocked(bool bExpLocked);
    // XP2 declaration 0x2c18730
    int GetExperiencePoints() const;
    // XP2 declaration 0x2c186f0
    int GetExperienceForNextLevel() const;
    // XP2 declaration 0x2c18d80
    static int GetExperienceForLevel(int curLevel);
    // XP2 declaration 0x2c18740
    void ChangeExperience(int iExperience);
    // XP2 declaration 0x2c18db0
    void SetLevelAndExperience(int iLevel, int iExperience);
    int CalculateNonCombatExperience();
    // XP2 declaration 0x2c18be0
    GameCore::FixedPoint GetExperienceModifier(bool bIsUnitAttacking) const;
    // XP2 declaration 0x2c18cc0
    void ChangeGeneralExperienceModifier(int iDelta);
    // XP2 declaration 0x2c18d00
    void ChangeAttackingExperienceModifier(int iDelta);
    // XP2 declaration 0x213cfe0
    const GameCore::Unit::Experience::NameString & GetVeteranName() const;
    // XP2 declaration 0x2c18d30
    void SetVeteranName(GameCore::Unit::Experience::NameString sName);
    // XP2 declaration 0x2c18dd0
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
namespace GameCore::Unit {
inline void Experience::ChangePromoteNoFinishMoves(int iModifier) {
    // XP2 increments once regardless of the supplied modifier.
    ++m_iPromoteNoFinishMoves;
}
}
namespace GameCore::Unit {
inline void Experience::SetExperienceLocked(bool bExpLocked) {
    m_bExperienceLocked = bExpLocked;
}
}
namespace GameCore::Unit {
inline bool Experience::GetPromoteNoFinishMoves() const {
    return m_iPromoteNoFinishMoves > 0;
}
}
inline void GameCore::Unit::Experience::ChangeStoredPromotions(int value) { this->m_iStoredPromotions += value; }
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x26b0c40
inline void Experience::ResetCanPromote(bool bPromote) {
    m_bCanPromote = bPromote;
    m_bExperienceLocked = bPromote;
}

// Linux XP2 RVA 0x213cfe0
inline const Experience::NameString& Experience::GetVeteranName() const {
    return m_sVeteranName;
}

} // namespace GameCore::Unit
