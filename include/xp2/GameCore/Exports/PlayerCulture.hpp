#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerCulture1.hpp"

namespace xp2::GameCore::Exports {

class PlayerCulture : public GameCore::Interfaces::IPlayerCulture1 {
public:
    // XP2 declaration 0x2c8e1e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8e1f0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8e200
    PlayerCulture(GameCore::Player::Culture * pkCulture);
    // XP2 declaration 0x2c8e240
    PlayerCulture(const GameCore::Cache::Player::Culture * pkCulture);
    // XP2 declaration 0x2c8e280
    ~PlayerCulture();
    // XP2 declaration 0x2c8e290
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8e2f0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8e300
    virtual GameCore::FixedPoint GetCultureYield() const;
    // XP2 declaration 0x2c8e330
    virtual GameCore::FixedPoint GetLifetimeCulture() const;
    // XP2 declaration 0x2c8e360
    virtual int GetStaycationers() const;
    // XP2 declaration 0x2c8e380
    virtual int GetTouristsTo() const;
    // XP2 declaration 0x2c8e3a0
    virtual int GetCurrentGovernment() const;
    // XP2 declaration 0x2c8e3c0
    virtual bool IsInAnarchy() const;
    // XP2 declaration 0x2c8e3e0
    virtual bool IsGovernmentUnlocked(GameCore::HashID governmentHash) const;
    // XP2 declaration 0x2c8e490
    virtual int GetAnarchyTurns(GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x2c8e4b0
    virtual bool CanChangeGovernment(GameCore::HashID governmentHash) const;
    // XP2 declaration 0x2c8e530
    virtual bool RequestChangeGovernment(GameCore::HashID governmentHash);
    // XP2 declaration 0x2c8e5a0
    virtual int GetNumPolicySlots() const;
    // XP2 declaration 0x2c8e5c0
    virtual int GetNumPoliciesUnlocked() const;
    // XP2 declaration 0x2c8e5e0
    virtual int GetSlotType(int iSlotIndex) const;
    // XP2 declaration 0x2c8e600
    virtual int GetSlotPolicy(int iSlotIndex) const;
    // XP2 declaration 0x2c8e620
    virtual bool IsPolicyUnlocked(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x2c8e6d0
    virtual bool IsPolicyObsolete(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x2c8e720
    virtual bool CanSlotPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) const;
    // XP2 declaration 0x2c8e780
    virtual bool RequestEnactPolicy(GameCore::HashID ePolicyHash, int iSlotIndex);
    // XP2 declaration 0x2c8e7f0
    virtual bool RequestClearSlot(int iSlotIndex);
    // XP2 declaration 0x2c8e810
    virtual int GetEnactPolicyCost(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x2c8e890
    virtual int GetProgressingCivic() const;
    // XP2 declaration 0x2c8e8b0
    virtual int GetTurnsLeft(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2c8e8d0
    virtual unsigned int GetCivicListSize() const;
    // XP2 declaration 0x2c8e8f0
    virtual void GetCivicList(bool * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c8e950
    virtual unsigned int GetCivicProgressListSize() const;
    // XP2 declaration 0x2c8e970
    virtual void GetCivicProgressList(GameCore::FixedPoint * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c8e9d0
    virtual unsigned int GetBoostListSize() const;
    // XP2 declaration 0x2c8e9f0
    virtual void GetBoostList(bool * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c8ea50
    virtual void GetCanTriggerBoostList(bool * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c8ead0
    virtual int GetCultureCost(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2c8eb40
    virtual bool CanProgress(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2c8eb60
    virtual bool HasCivic(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2c8eb80
    virtual void FillCache(GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer) const;
    // XP2 declaration 0x2c8eb90
    virtual bool CivicCompletedThisTurn() const;
    // XP2 declaration 0x2c8ebb0
    virtual bool PolicyChangeMade() const;
    // XP2 declaration 0x2c8ebd0
    virtual bool GovernmentChangeMade() const;
    // XP2 declaration 0x2c8ebf0
    virtual int GetCostToUnlockPolicies() const;
protected:
    // XP2 declaration 0x2c8ec50
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8ec60
    unsigned int DecrementReference();
private:
    GameCore::Player::Culture * m_pkPlayerCulture;  // 0x8
    const GameCore::Cache::Player::Culture * m_pkCachePlayerCulture;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
