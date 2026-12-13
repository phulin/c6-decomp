#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerCulture
namespace GameCore::Exports {
class PlayerCulture : public GameCore::Interfaces::IPlayerCulture1 {
public:
    // XP2 declaration 0x2c8e200
    PlayerCulture(GameCore::Player::Culture * pkCulture);
    // XP2 declaration 0x2c8e240
    PlayerCulture(const GameCore::Cache::Player::Culture * pkCulture);
    // XP2 declaration 0x2c8e280
    ~PlayerCulture();
    // XP2 declaration 0x2c8e290
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8e300
    virtual GameCore::FixedPoint GetCultureYield() const;  // virtual slot 2
    // XP2 declaration 0x2c8e330
    virtual GameCore::FixedPoint GetLifetimeCulture() const;  // virtual slot 3
    // XP2 declaration 0x2c8e360
    virtual int GetStaycationers() const;  // virtual slot 4
    // XP2 declaration 0x2c8e380
    virtual int GetTouristsTo() const;  // virtual slot 5
    // XP2 declaration 0x2c8e3a0
    virtual int GetCurrentGovernment() const;  // virtual slot 6
    // XP2 declaration 0x2c8e3c0
    virtual bool IsInAnarchy() const;  // virtual slot 7
    // XP2 declaration 0x2c8e3e0
    virtual bool IsGovernmentUnlocked(GameCore::HashID governmentHash) const;  // virtual slot 18
    // XP2 declaration 0x2c8e490
    virtual int GetAnarchyTurns(GameCore::GovernmentTypes eGovernment) const;  // virtual slot 19
    // XP2 declaration 0x2c8e4b0
    virtual bool CanChangeGovernment(GameCore::HashID governmentHash) const;  // virtual slot 20
    // XP2 declaration 0x2c8e530
    virtual bool RequestChangeGovernment(GameCore::HashID governmentHash);  // virtual slot 21
    // XP2 declaration 0x2c8e5a0
    virtual int GetNumPolicySlots() const;  // virtual slot 8
    // XP2 declaration 0x2c8e5c0
    virtual int GetNumPoliciesUnlocked() const;  // virtual slot 9
    // XP2 declaration 0x2c8e5e0
    virtual int GetSlotType(int iSlotIndex) const;  // virtual slot 10
    // XP2 declaration 0x2c8e600
    virtual int GetSlotPolicy(int iSlotIndex) const;  // virtual slot 11
    // XP2 declaration 0x2c8e620
    virtual bool IsPolicyUnlocked(GameCore::HashID ePolicyHash) const;  // virtual slot 12
    // XP2 declaration 0x2c8e6d0
    virtual bool IsPolicyObsolete(GameCore::HashID ePolicyHash) const;  // virtual slot 13
    // XP2 declaration 0x2c8e810
    virtual int GetEnactPolicyCost(GameCore::HashID ePolicyHash) const;  // virtual slot 16
    // XP2 declaration 0x2c8e720
    virtual bool CanSlotPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) const;  // virtual slot 17
    // XP2 declaration 0x2c8e780
    virtual bool RequestEnactPolicy(GameCore::HashID ePolicyHash, int iSlotIndex);  // virtual slot 14
    // XP2 declaration 0x2c8e7f0
    virtual bool RequestClearSlot(int iSlotIndex);  // virtual slot 15
    // XP2 declaration 0x2c8e890
    virtual int GetProgressingCivic() const;  // virtual slot 22
    // XP2 declaration 0x2c8e8b0
    virtual int GetTurnsLeft(GameCore::CivicTypes eCivic) const;  // virtual slot 23
    // XP2 declaration 0x2c8ead0
    virtual int GetCultureCost(GameCore::CivicTypes eCivic) const;  // virtual slot 24
    // XP2 declaration 0x2c8eb40
    virtual bool CanProgress(GameCore::CivicTypes eCivic) const;  // virtual slot 25
    // XP2 declaration 0x2c8eb60
    virtual bool HasCivic(GameCore::CivicTypes eCivic) const;  // virtual slot 26
    // XP2 declaration 0x2c8eb80
    virtual void FillCache(GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer) const;  // virtual slot 27
    // XP2 declaration 0x2c8e8d0
    virtual uint GetCivicListSize() const;  // virtual slot 28
    // XP2 declaration 0x2c8e8f0
    virtual void GetCivicList(bool * pkBuffer, uint uiBufferSize) const;  // virtual slot 29
    // XP2 declaration 0x2c8e950
    virtual uint GetCivicProgressListSize() const;  // virtual slot 33
    // XP2 declaration 0x2c8e970
    virtual void GetCivicProgressList(GameCore::FixedPoint * pkBuffer, uint uiBufferSize) const;  // virtual slot 34
    // XP2 declaration 0x2c8e9d0
    virtual uint GetBoostListSize() const;  // virtual slot 30
    // XP2 declaration 0x2c8e9f0
    virtual void GetBoostList(bool * pkBuffer, uint uiBufferSize) const;  // virtual slot 31
    // XP2 declaration 0x2c8ea50
    virtual void GetCanTriggerBoostList(bool * pkBuffer, uint uiBufferSize) const;  // virtual slot 32
    // XP2 declaration 0x2c8eb90
    virtual bool CivicCompletedThisTurn() const;  // virtual slot 35
    // XP2 declaration 0x2c8ebb0
    virtual bool PolicyChangeMade() const;  // virtual slot 36
    // XP2 declaration 0x2c8ebd0
    virtual bool GovernmentChangeMade() const;  // virtual slot 37
    // XP2 declaration 0x2c8ebf0
    virtual int GetCostToUnlockPolicies() const;  // virtual slot 38
protected:
    GameCore::Player::Culture * m_pkPlayerCulture;  // offset 0x8
    const GameCore::Cache::Player::Culture * m_pkCachePlayerCulture;  // offset 0x10
    // XP2 declaration 0x2c8e2f0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8ec50
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8ec60
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8e1e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8e1f0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
