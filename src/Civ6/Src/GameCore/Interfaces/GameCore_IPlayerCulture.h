#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { class HashID; }
namespace GameCore::PlayerCulture::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IPlayerCulture1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8ec30
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::FixedPoint GetCultureYield() const = 0;
    virtual GameCore::FixedPoint GetLifetimeCulture() const = 0;
    virtual int GetStaycationers() const = 0;
    virtual int GetTouristsTo() const = 0;
    virtual int GetCurrentGovernment() const = 0;
    virtual bool IsInAnarchy() const = 0;
    virtual int GetNumPolicySlots() const = 0;
    virtual int GetNumPoliciesUnlocked() const = 0;
    virtual int GetSlotType(int) const = 0;
    virtual int GetSlotPolicy(int) const = 0;
    virtual bool IsPolicyUnlocked(GameCore::HashID) const = 0;
    virtual bool IsPolicyObsolete(GameCore::HashID) const = 0;
    virtual bool RequestEnactPolicy(GameCore::HashID, int) = 0;
    virtual bool RequestClearSlot(int) = 0;
    virtual int GetEnactPolicyCost(GameCore::HashID) const = 0;
    virtual bool CanSlotPolicy(GameCore::HashID, int) const = 0;
    virtual bool IsGovernmentUnlocked(GameCore::HashID) const = 0;
    virtual int GetAnarchyTurns(GameCore::GovernmentTypes) const = 0;
    virtual bool CanChangeGovernment(GameCore::HashID) const = 0;
    virtual bool RequestChangeGovernment(GameCore::HashID) = 0;
    virtual int GetProgressingCivic() const = 0;
    virtual int GetTurnsLeft(GameCore::CivicTypes) const = 0;
    virtual int GetCultureCost(GameCore::CivicTypes) const = 0;
    virtual bool CanProgress(GameCore::CivicTypes) const = 0;
    virtual bool HasCivic(GameCore::CivicTypes) const = 0;
    virtual void FillCache(GameCore::PlayerCulture::Reflection::Variants1 *) const = 0;
    virtual uint GetCivicListSize() const = 0;
    virtual void GetCivicList(bool *, uint) const = 0;
    virtual uint GetBoostListSize() const = 0;
    virtual void GetBoostList(bool *, uint) const = 0;
    virtual void GetCanTriggerBoostList(bool *, uint) const = 0;
    virtual uint GetCivicProgressListSize() const = 0;
    virtual void GetCivicProgressList(GameCore::FixedPoint *, uint) const = 0;
    virtual bool CivicCompletedThisTurn() const = 0;
    virtual bool PolicyChangeMade() const = 0;
    virtual bool GovernmentChangeMade() const = 0;
    virtual int GetCostToUnlockPolicies() const = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerCulture1::GetInterfaceId() {
    static const ::Types::GUID id = {0x3ace51f4, 0x13a5, 0x405e,
            {0xb5, 0xa1, 0x6f, 0xe6, 0x94, 0xf0, 0x62, 0xc3}};
    return id;
}
}
