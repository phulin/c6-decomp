#pragma once

#include "xp2/types.hpp"
#include "GameCore/Governor/Reflection/Constants1.hpp"
#include "GameCore/Governor/Reflection/Variants1.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::Governor {

// Implicit special members.
// Linux XP2 RVA 0x27d80b0 0x27d84e0 0x27d8660 0x27d8850 0x27d8a00
class Instance {
public:
    using GovernorPromotionTypeArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>;

    Instance();
    // XP2 declaration 0x276cca0
    void Initialize(const GameCore::Governor::Instance * pkGovernor, bool bInitailizeChildObjects);
    // XP2 declaration 0x276cce0
    static void Fill(const GameCore::Governor::Instance * pkGovernor, GameCore::Governor::Reflection::Constants1 * pkData);
    // XP2 declaration 0x276cd20
    static void Fill(const GameCore::Governor::Instance * pkGovernor, GameCore::Governor::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x276ce60
    void FillPromotions(const GameCore::Governor::Instance * pkGovernor);
    // XP2 declaration 0x276cee0
    void Update(const GameCore::Governor::Instance * pkGovernor, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x276cf80
    GameCore::Cache::City::Instance * GetAssignedCity() const;
    // XP2 declaration 0x276cfe0
    bool HasPromotion(GameCore::HashID ePromotionHash) const;
    // XP2 declaration 0x2797460
    GameCore::Player::GovernorID GetComponentID() const;
    int GetID() const;
    GameCore::PlayerTypes GetOwner() const;
    const char * GetName() const;
    GameCore::GovernorTypes GetType() const;
    int GetTurnsOnSite() const;
    int GetIdentityPressure() const;
    bool IsEstablished() const;
    bool IsGovernCityState() const;
    int GetTurnsToEstablish() const;
    int GetNeutralizedTurns() const;
    const GameCore::Player::CityID GetAssignedCityID() const;
    bool CanAssignToMajorCiv() const;
    GameCore::Governor::Reflection::Constants1 m_kConstants;  // 0x0
    GameCore::Governor::Reflection::Variants1 m_kVariants;  // 0x10
    GovernorPromotionTypeArray m_abHasPromotion;  // 0x40
};

} // namespace GameCore::Cache::Governor
