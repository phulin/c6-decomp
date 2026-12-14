#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerCulture1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerCulture1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::FixedPoint GetCultureYield() const = 0;
    virtual GameCore::FixedPoint GetLifetimeCulture() const = 0;
    virtual int GetStaycationers() const = 0;
    virtual int GetTouristsTo() const = 0;
    virtual int GetCurrentGovernment() const = 0;
    virtual bool IsInAnarchy() const = 0;
    virtual int GetNumPolicySlots() const = 0;
    virtual int GetNumPoliciesUnlocked() const = 0;
    virtual int GetSlotType(int iSlotIndex) const = 0;
    virtual int GetSlotPolicy(int iSlotIndex) const = 0;
    virtual bool IsPolicyUnlocked(GameCore::HashID ePolicyHash) const = 0;
    virtual bool IsPolicyObsolete(GameCore::HashID ePolicyHash) const = 0;
    virtual bool RequestEnactPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) = 0;
    virtual bool RequestClearSlot(int iSlotIndex) = 0;
    virtual int GetEnactPolicyCost(GameCore::HashID ePolicyHash) const = 0;
    virtual bool CanSlotPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) const = 0;
    virtual bool IsGovernmentUnlocked(GameCore::HashID governmentHash) const = 0;
    virtual int GetAnarchyTurns(GameCore::GovernmentTypes eGovernment) const = 0;
    virtual bool CanChangeGovernment(GameCore::HashID governmentHash) const = 0;
    virtual bool RequestChangeGovernment(GameCore::HashID governmentHash) = 0;
    virtual int GetProgressingCivic() const = 0;
    virtual int GetTurnsLeft(GameCore::CivicTypes eCivic) const = 0;
    virtual int GetCultureCost(GameCore::CivicTypes eCivic) const = 0;
    virtual bool CanProgress(GameCore::CivicTypes eCivic) const = 0;
    virtual bool HasCivic(GameCore::CivicTypes eCivic) const = 0;
    virtual void FillCache(GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer) const = 0;
    virtual unsigned int GetCivicListSize() const = 0;
    virtual void GetCivicList(bool * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual unsigned int GetBoostListSize() const = 0;
    virtual void GetBoostList(bool * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual void GetCanTriggerBoostList(bool * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual unsigned int GetCivicProgressListSize() const = 0;
    virtual void GetCivicProgressList(GameCore::FixedPoint * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual bool CivicCompletedThisTurn() const = 0;
    virtual bool PolicyChangeMade() const = 0;
    virtual bool GovernmentChangeMade() const = 0;
    virtual int GetCostToUnlockPolicies() const = 0;
};

} // namespace GameCore::Interfaces
