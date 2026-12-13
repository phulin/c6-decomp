#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerCulture1
namespace GameCore::Interfaces {
class IPlayerCulture1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8ec10
    IPlayerCulture1();
    // XP2 declaration 0x2c8ec30
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::FixedPoint GetCultureYield() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::FixedPoint GetLifetimeCulture() const = 0;  // virtual slot 3
    // No separate body
    virtual int GetStaycationers() const = 0;  // virtual slot 4
    // No separate body
    virtual int GetTouristsTo() const = 0;  // virtual slot 5
    // No separate body
    virtual int GetCurrentGovernment() const = 0;  // virtual slot 6
    // No separate body
    virtual bool IsInAnarchy() const = 0;  // virtual slot 7
    // No separate body
    virtual int GetNumPolicySlots() const = 0;  // virtual slot 8
    // No separate body
    virtual int GetNumPoliciesUnlocked() const = 0;  // virtual slot 9
    // No separate body
    virtual int GetSlotType(int) const = 0;  // virtual slot 10
    // No separate body
    virtual int GetSlotPolicy(int) const = 0;  // virtual slot 11
    // No separate body
    virtual bool IsPolicyUnlocked(GameCore::HashID) const = 0;  // virtual slot 12
    // No separate body
    virtual bool IsPolicyObsolete(GameCore::HashID) const = 0;  // virtual slot 13
    // No separate body
    virtual bool RequestEnactPolicy(GameCore::HashID, int) = 0;  // virtual slot 14
    // No separate body
    virtual bool RequestClearSlot(int) = 0;  // virtual slot 15
    // No separate body
    virtual int GetEnactPolicyCost(GameCore::HashID) const = 0;  // virtual slot 16
    // No separate body
    virtual bool CanSlotPolicy(GameCore::HashID, int) const = 0;  // virtual slot 17
    // No separate body
    virtual bool IsGovernmentUnlocked(GameCore::HashID) const = 0;  // virtual slot 18
    // No separate body
    virtual int GetAnarchyTurns(GameCore::GovernmentTypes) const = 0;  // virtual slot 19
    // No separate body
    virtual bool CanChangeGovernment(GameCore::HashID) const = 0;  // virtual slot 20
    // No separate body
    virtual bool RequestChangeGovernment(GameCore::HashID) = 0;  // virtual slot 21
    // No separate body
    virtual int GetProgressingCivic() const = 0;  // virtual slot 22
    // No separate body
    virtual int GetTurnsLeft(GameCore::CivicTypes) const = 0;  // virtual slot 23
    // No separate body
    virtual int GetCultureCost(GameCore::CivicTypes) const = 0;  // virtual slot 24
    // No separate body
    virtual bool CanProgress(GameCore::CivicTypes) const = 0;  // virtual slot 25
    // No separate body
    virtual bool HasCivic(GameCore::CivicTypes) const = 0;  // virtual slot 26
    // No separate body
    virtual void FillCache(GameCore::PlayerCulture::Reflection::Variants1 *) const = 0;  // virtual slot 27
    // No separate body
    virtual uint GetCivicListSize() const = 0;  // virtual slot 28
    // No separate body
    virtual void GetCivicList(bool *, uint) const = 0;  // virtual slot 29
    // No separate body
    virtual uint GetBoostListSize() const = 0;  // virtual slot 30
    // No separate body
    virtual void GetBoostList(bool *, uint) const = 0;  // virtual slot 31
    // No separate body
    virtual void GetCanTriggerBoostList(bool *, uint) const = 0;  // virtual slot 32
    // No separate body
    virtual uint GetCivicProgressListSize() const = 0;  // virtual slot 33
    // No separate body
    virtual void GetCivicProgressList(GameCore::FixedPoint *, uint) const = 0;  // virtual slot 34
    // No separate body
    virtual bool CivicCompletedThisTurn() const = 0;  // virtual slot 35
    // No separate body
    virtual bool PolicyChangeMade() const = 0;  // virtual slot 36
    // No separate body
    virtual bool GovernmentChangeMade() const = 0;  // virtual slot 37
    // No separate body
    virtual int GetCostToUnlockPolicies() const = 0;  // virtual slot 38
};
}
#endif // XP2 scaffold
