#pragma once

#include "xp2/types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::Governor {

class Instance {
public:
    using GovernorPromotionTypeArray = Types::Vector<bool, Types::LinearAlloc::Default<1, 0>>;

    // XP2 declaration 0x276cc60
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
    // XP2 declaration 0x27974f0
    int GetID() const;
    // XP2 declaration 0x2797550
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x27975b0
    const char * GetName() const;
    // XP2 declaration 0x2797610
    GameCore::GovernorTypes GetType() const;
    // XP2 declaration 0x2797630
    int GetTurnsOnSite() const;
    // XP2 declaration 0x2797640
    int GetIdentityPressure() const;
    // XP2 declaration 0x27976a0
    bool IsEstablished() const;
    // XP2 declaration 0x27976b0
    bool IsGovernCityState() const;
    // XP2 declaration 0x27976c0
    int GetTurnsToEstablish() const;
    // XP2 declaration 0x27976d0
    int GetNeutralizedTurns() const;
    // XP2 declaration 0x27d80b0
    ~Instance();
    // XP2 declaration 0x27d8110
    const GameCore::Player::CityID GetAssignedCityID() const;
    // XP2 declaration 0x27d84e0
    GameCore::Cache::Governor::Instance & operator=(const GameCore::Cache::Governor::Instance &);
    // XP2 declaration 0x27d8660
    Instance(const GameCore::Cache::Governor::Instance &);
    // XP2 declaration 0x27d8850
    Instance(GameCore::Cache::Governor::Instance &&);
    // XP2 declaration 0x27d8a00
    GameCore::Cache::Governor::Instance & operator=(GameCore::Cache::Governor::Instance &&);
    // XP2 declaration 0x2813050
    bool CanAssignToMajorCiv() const;
private:
    GameCore::Governor::Reflection::Constants1 m_kConstants;  // 0x0
    xp2::Type<"GameCore::Governor::Reflection::Variants1"> m_kVariants;  // 0x10
    GovernorPromotionTypeArray m_abHasPromotion;  // 0x40
};

} // namespace GameCore::Cache::Governor
