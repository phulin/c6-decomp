#pragma once

#include "GameAttribute.hpp"
#include "GameCore/Analysis/Civic.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/PlayerCulture/Reflection/Variants1.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::Player {

class Culture {
public:
    struct Values {
        using GovernmentSlots = ::Types::Vector<GameCore::Player::GovernmentSlot, ::Types::LinearAlloc::Default<1, 0>>;
        using FixedPointArray = ::Types::Vector<c6::FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>;
        using BoolArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>;

        Values();
        ~Values();
        // XP2 declaration 0x27cb360
        Values& operator=(const Values&);
        BoolArray m_abHasCivic;  // 0x0
        BoolArray m_abCivicRevealed;  // 0x18
        BoolArray m_abBoostTriggered;  // 0x30
        BoolArray m_abCanTriggerBoost;  // 0x48
        FixedPointArray m_axCulturalProgress;  // 0x60
        ::GameAttribute m_CultureYield;  // 0x78
        GameCore::Analysis::Civic::CivicPath m_kCivicsQueue;  // 0xd8
        GovernmentSlots m_aActivePolicies;  // 0xf8
        GameCore::PlayerCulture::Reflection::Variants1 m_Variants;  // 0x110
    };

    // XP2 declaration 0x27a1050
    int GetTurnsLeft() const;
    bool HasCivic(GameCore::CivicTypes eCivic) const;
    const GameCore::Analysis::Civic::CivicPath & GetResearchQueue() const;
    // XP2 declaration 0x27a12e0
    int GetExtraTradeRouteTourismModifier() const;
    c6::FixedPointT<8> GetCulturalProgress(GameCore::CivicTypes eCivic) const;
    bool CanTriggerBoost(GameCore::CivicTypes eCivic) const;
    bool HasBoostBeenTriggered(GameCore::TechTypes eCivic) const;
    bool IsCivicRevealed(GameCore::CivicTypes eCivic) const;
    explicit Culture(Instance * pkPlayer);
    ~Culture();
    // XP2 declaration 0x27ca0d0
    void Initialize(const GameCore::Player::Culture * pkCulture, bool bInitailizeChildObjects);
    // XP2 declaration 0x27ca0e0
    void Update(const GameCore::Player::Culture * pkCulture, bool bUpdateChildObjects, bool bSyncCheck);
    void Uninitialize();
    // XP2 declaration 0x27ca150
    // DWARF: static void Check(const GameCore::Player::Culture * pkCulture, const GameCore::Cache::Player::Culture::Values & kValues);
    static void Check(const GameCore::Player::Culture * pkCulture, const Values & kValues);
    // XP2 declaration 0x27ca1f0
    // DWARF: static void Fill(const GameCore::Player::Culture * pkCulture, GameCore::Cache::Player::Culture::Values & kValues);
    static void Fill(const GameCore::Player::Culture * pkCulture, Values & kValues);
    // XP2 declaration 0x27ca3f0
    // DWARF: static void GetTurnsLeftForCivics(const GameCore::Player::Culture * pkCulture, std::__1::vector<int, std::__1::allocator<int> > & rTurnsLeftForCivic, GameCore::FixedPoint xCultureYield);
    static void GetTurnsLeftForCivics(const GameCore::Player::Culture * pkCulture, std::vector<int> & rTurnsLeftForCivic, GameCore::FixedPoint xCultureYield);
    // XP2 declaration 0x27ca470
    void Update(const GameCore::Cache::PlayerCulture::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27ca4d0
    static void Fill(const GameCore::Player::Culture * pkCulture, GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x27ca580
    GameCore::FixedPoint GetCultureYield() const;
    // XP2 declaration 0x27ca5a0
    // DWARF: std::__1::string GetCultureYieldToolTip() const;
    std::string GetCultureYieldToolTip() const;
    // XP2 declaration 0x27ca5c0
    GameCore::FixedPoint GetLifetimeCulture() const;
    // XP2 declaration 0x27ca5e0
    int GetStaycationers() const;
    // XP2 declaration 0x27ca5f0
    int GetTouristsTo() const;
    // XP2 declaration 0x27ca600
    int GetTouristsFrom(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ca630
    // DWARF: Localization::String GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const;
    Localization::String GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ca670
    int GetTurnsUntilDominant(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ca6a0
    int GetTurnsUntilVictory() const;
    // XP2 declaration 0x27ca6d0
    int GetCurrentGovernment() const;
    // XP2 declaration 0x27ca6e0
    bool IsInAnarchy() const;
    // XP2 declaration 0x27ca6f0
    int GetNumPolicySlots() const;
    // XP2 declaration 0x27ca700
    int GetNumPolicySlotsOpen() const;
    // XP2 declaration 0x27ca710
    int GetNumPoliciesUnlocked() const;
    // XP2 declaration 0x27ca720
    bool IsPolicyUnlocked(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca780
    bool CanPolicyBeSlotted(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca840
    bool IsPolicyActive(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca890
    bool IsPolicyBanned(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca8e0
    GameCore::GovernmentSlotTypes GetSlotType(int iSlotIndex) const;
    // XP2 declaration 0x27ca920
    GameCore::PolicyTypes GetSlotPolicy(int iSlotIndex) const;
    // XP2 declaration 0x27caaf0
    int GetEnactPolicyCost(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27cab90
    bool IsGovernmentUnlocked(GameCore::HashID governmentHash) const;
    // XP2 declaration 0x27cac50
    int GetPolicyToUnlock(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x27cada0
    int GetProgressingCivic() const;
    int GetTurnsLeft(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27cade0
    int GetCultureCost(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27cafd0
    int GetFlatBonus(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27caff0
    int GetIncrementingBonus(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27cb000
    int GetIncrementingBonusInterval(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27cb010
    int GetIncrementingBonusIncrement(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27cb020
    int GetIncrementingBonusTurnsUntilNext(GameCore::GovernmentBonusTypes eBonus) const;
    bool DoesLockExist(GameCore::PolicyTypes ePolicy) const;
    bool DoesLockExist(GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x27cb050
    int GetTouristsAt(int iPlotIndex) const;
    // XP2 declaration 0x27cb080
    // DWARF: Localization::String GetTourismTooltipAt(int iPlotIndex) const;
    Localization::String GetTourismTooltipAt(int iPlotIndex) const;
    // XP2 declaration 0x27cb0c0
    int GetTourismAt(int iPlotIndex) const;
    // XP2 declaration 0x27cb0f0
    bool IsDominantOver(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27cb120
    GameCore::BuildingTypes GetAutoThemedBuilding() const;
    // XP2 declaration 0x27cb150
    bool IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x27cb180
    // DWARF: void GetGreatWorksInCity(uint cityID, GameCore::Player::Culture::GreatWorkList & kList);
    void GetGreatWorksInCity(unsigned int cityID, ::xp2::Type<"GameCore::Player::Culture::GreatWorkList"> & kList);

private:
    Instance * m_pkPlayer;  // 0x0
    Values m_kValues;  // 0x8
    std::vector<int> m_TurnsLeftForCivic;  // 0x148
};

} // namespace GameCore::Cache::Player
