#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IPlayerCulture1.hpp"

namespace GameCore::Exports {

class PlayerCulture : public GameCore::Interfaces::IPlayerCulture1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerCulture(GameCore::Player::Culture * pkCulture);
    PlayerCulture(const GameCore::Cache::Player::Culture * pkCulture);
    ~PlayerCulture();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c8e300
    GameCore::FixedPoint GetCultureYield() const override;
    // XP2 declaration 0x2c8e330
    GameCore::FixedPoint GetLifetimeCulture() const override;
    // XP2 declaration 0x2c8e360
    int GetStaycationers() const override;
    // XP2 declaration 0x2c8e380
    int GetTouristsTo() const override;
    // XP2 declaration 0x2c8e3a0
    int GetCurrentGovernment() const override;
    // XP2 declaration 0x2c8e3c0
    bool IsInAnarchy() const override;
    // XP2 declaration 0x2c8e3e0
    bool IsGovernmentUnlocked(GameCore::HashID governmentHash) const override;
    // XP2 declaration 0x2c8e490
    int GetAnarchyTurns(GameCore::GovernmentTypes eGovernment) const override;
    // XP2 declaration 0x2c8e4b0
    bool CanChangeGovernment(GameCore::HashID governmentHash) const override;
    // XP2 declaration 0x2c8e530
    bool RequestChangeGovernment(GameCore::HashID governmentHash) override;
    // XP2 declaration 0x2c8e5a0
    int GetNumPolicySlots() const override;
    // XP2 declaration 0x2c8e5c0
    int GetNumPoliciesUnlocked() const override;
    // XP2 declaration 0x2c8e5e0
    int GetSlotType(int iSlotIndex) const override;
    // XP2 declaration 0x2c8e600
    int GetSlotPolicy(int iSlotIndex) const override;
    // XP2 declaration 0x2c8e620
    bool IsPolicyUnlocked(GameCore::HashID ePolicyHash) const override;
    // XP2 declaration 0x2c8e6d0
    bool IsPolicyObsolete(GameCore::HashID ePolicyHash) const override;
    // XP2 declaration 0x2c8e720
    bool CanSlotPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) const override;
    // XP2 declaration 0x2c8e780
    bool RequestEnactPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) override;
    // XP2 declaration 0x2c8e7f0
    bool RequestClearSlot(int iSlotIndex) override;
    // XP2 declaration 0x2c8e810
    int GetEnactPolicyCost(GameCore::HashID ePolicyHash) const override;
    // XP2 declaration 0x2c8e890
    int GetProgressingCivic() const override;
    // XP2 declaration 0x2c8e8b0
    int GetTurnsLeft(GameCore::CivicTypes eCivic) const override;
    // XP2 declaration 0x2c8e8d0
    unsigned int GetCivicListSize() const override;
    // XP2 declaration 0x2c8e8f0
    void GetCivicList(bool * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c8e950
    unsigned int GetCivicProgressListSize() const override;
    // XP2 declaration 0x2c8e970
    void GetCivicProgressList(GameCore::FixedPoint * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c8e9d0
    unsigned int GetBoostListSize() const override;
    // XP2 declaration 0x2c8e9f0
    void GetBoostList(bool * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c8ea50
    void GetCanTriggerBoostList(bool * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c8ead0
    int GetCultureCost(GameCore::CivicTypes eCivic) const override;
    // XP2 declaration 0x2c8eb40
    bool CanProgress(GameCore::CivicTypes eCivic) const override;
    // XP2 declaration 0x2c8eb60
    bool HasCivic(GameCore::CivicTypes eCivic) const override;
    // XP2 declaration 0x2c8eb80
    void FillCache(GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer) const override;
    // XP2 declaration 0x2c8eb90
    bool CivicCompletedThisTurn() const override;
    // XP2 declaration 0x2c8ebb0
    bool PolicyChangeMade() const override;
    // XP2 declaration 0x2c8ebd0
    bool GovernmentChangeMade() const override;
    // XP2 declaration 0x2c8ebf0
    int GetCostToUnlockPolicies() const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Player::Culture * m_pkPlayerCulture;  // 0x8
    const GameCore::Cache::Player::Culture * m_pkCachePlayerCulture;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
