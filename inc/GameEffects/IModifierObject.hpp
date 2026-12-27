#pragma once

#include "Libraries.hpp"

namespace GameEffects { class IModifierObjectInterface; }

#include "GameEffects/ModifierId.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/ModifierObjectTypeId.hpp"
#include "GameEffects/RequirementId.hpp"
#include "GameEffects/RequirementReference.hpp"
#include "GameEffects/RequirementSetId.hpp"
#include "GameEffects/RequirementSetReference.hpp"
#include "GameEffects/SignalWithObject.hpp"

namespace GameEffects {

class IModifierObject : public std::enable_shared_from_this<GameEffects::IModifierObject> {
public:
    // XP2 declaration 0x2439e10
    // XP2 declaration 0x2439e20
    virtual ~IModifierObject() = default;
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const = 0;
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectInterfaceTypeId &, bool) = 0;
    virtual GameEffects::ModifierObjectReference GetPrimaryObject() = 0;
    virtual int GetInstanceId() const = 0;
    virtual void SetInstanceId(int) = 0;
    virtual std::string GetName() const = 0;
    virtual std::string GetTypeName() const = 0;
    virtual std::string ToString() const = 0;
    virtual bool IsTemporary() const = 0;
    virtual void MarkAsOwner(int) = 0;
    virtual void ClearOwner(int) = 0;
    virtual const std::vector<int, std::allocator<int> > & GetOwnedModifiers() const = 0;
    virtual void MarkAsAffected(const GameEffects::ModifierId &, int) = 0;
    virtual void ClearAffected(int) = 0;
    virtual void GetModifiersAffecting(const GameEffects::ModifierId &, std::vector<int, std::allocator<int> > &) const = 0;
    virtual void GetModifiersAffecting(std::vector<int, std::allocator<int> > &) const = 0;
    virtual GameEffects::RequirementReference GetRequirement(const GameEffects::RequirementId &, int) const = 0;
    virtual GameEffects::RequirementSetReference GetRequirementSet(const GameEffects::RequirementSetId &, int) const = 0;
    virtual void CacheRequirement(GameEffects::RequirementReference) = 0;
    virtual void CacheRequirementSet(GameEffects::RequirementSetReference) = 0;
    virtual bool Equals(const GameEffects::IModifierObject &) const = 0;
    virtual bool operator<(const GameEffects::IModifierObject &) const = 0;
    virtual bool operator==(const GameEffects::IModifierObject &) const = 0;
    virtual GameEffects::SignalWithObject & GetOnDestroyed() = 0;
    // XP2 declaration 0x241f180
    // XP2 declaration 0x241f270
    // XP2 declaration 0x241f3a0
    // XP2 declaration 0x241f420
    // XP2 declaration 0x241f4a0
    // XP2 declaration 0x241f640
    // XP2 declaration 0x241f680
    // XP2 declaration 0x2421a20
    // XP2 declaration 0x2423440
    // XP2 declaration 0x2423a20
    // XP2 declaration 0x2424fb0
    // XP2 declaration 0x2426330
    // XP2 declaration 0x2427380
    // XP2 declaration 0x2427880
    // XP2 declaration 0x2427cf0
    // XP2 declaration 0x2427ef0
    // XP2 declaration 0x2429510
    // XP2 declaration 0x24296b0
    template<class MethodT0>
    MethodT0 * QueryInterface();
    // XP2 declaration 0x241ee30
    // XP2 declaration 0x241ee70
    // XP2 declaration 0x241eeb0
    // XP2 declaration 0x241eef0
    // XP2 declaration 0x2424af0
    // XP2 declaration 0x2424c50
    // XP2 declaration 0x2426cc0
    // XP2 declaration 0x2426d20
    // XP2 declaration 0x2427810
    // XP2 declaration 0x2429290
    // XP2 declaration 0x242acf0
    // XP2 declaration 0x2be2280
    template<class MethodT0>
    MethodT0 * TryQueryInterface();
};

} // namespace GameEffects

namespace GameEffects {

template<class Interface>
Interface* IModifierObject::QueryInterface() {
    return static_cast<Interface*>(QueryInterface(Interface::GetInterfaceTypeId(), true));
}

template<class Interface>
Interface* IModifierObject::TryQueryInterface() {
    return static_cast<Interface*>(QueryInterface(Interface::GetInterfaceTypeId(), false));
}

} // namespace GameEffects
