#pragma once

#include "Reconstruction/inc/Libraries.hpp"
#include "Reconstruction/inc/MSVC2012.hpp"

namespace GameEffects { class IRequirement; }
namespace GameEffects { class IRequirementSet; }

#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Objects {

class ModifierObject : public GameEffects::IModifierObject {
    struct LookupKeyHasher;
    using LookupKey = std::tuple<int, unsigned int, std::basic_string<char> >;
    int m_InstanceId;
    std::vector<int, std::allocator<int> > m_ModifiersOwnedByThis;
    std::vector<std::tuple<std::basic_string<char>, int>, std::allocator<std::tuple<std::basic_string<char>, int> > > m_ModifiersAffectingThis;
    struct LookupKeyHasher {
        // XP2 declaration 0x2336110
        size_t operator()(const GameEffects::Objects::ModifierObject::LookupKey & k) const;
    };
    std::MSVC2012::unordered_map<std::tuple<int, unsigned int, std::basic_string<char> >, std::weak_ptr<GameEffects::IRequirement>, GameEffects::Objects::ModifierObject::LookupKeyHasher, std::equal_to<std::tuple<int, unsigned int, std::basic_string<char> > >, std::allocator<std::pair<const std::tuple<int, unsigned int, std::basic_string<char> >, std::weak_ptr<GameEffects::IRequirement> > > > m_Requirements;
    std::MSVC2012::unordered_map<std::tuple<int, unsigned int, std::basic_string<char> >, std::weak_ptr<GameEffects::IRequirementSet>, GameEffects::Objects::ModifierObject::LookupKeyHasher, std::equal_to<std::tuple<int, unsigned int, std::basic_string<char> > >, std::allocator<std::pair<const std::tuple<int, unsigned int, std::basic_string<char> >, std::weak_ptr<GameEffects::IRequirementSet> > > > m_RequirementSets;
    GameEffects::SignalWithObject m_OnDestroyedEvent;
public:
    // XP2 declaration 0x23357f0
    ModifierObject();
    // XP2 declaration 0x23358c0
    // XP2 declaration 0x2335910
    virtual ~ModifierObject() = default;
    // XP2 declaration 0x2335920
    virtual GameEffects::ModifierObjectReference GetPrimaryObject();
    // XP2 declaration 0x2335940
    virtual int GetInstanceId() const;
    // XP2 declaration 0x2335950
    virtual void SetInstanceId(int id);
    // XP2 declaration 0x2335960
    virtual bool Equals(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x2335970
    virtual void MarkAsOwner(int instanceId);
    // XP2 declaration 0x23359c0
    virtual void ClearOwner(int instanceId);
    // XP2 declaration 0x2335a20
    virtual const std::vector<int, std::allocator<int> > & GetOwnedModifiers() const;
    // XP2 declaration 0x2335a30
    virtual void MarkAsAffected(const GameEffects::ModifierId & modifierId, int instanceId);
    // XP2 declaration 0x2335ac0
    virtual void ClearAffected(int instanceId);
    // XP2 declaration 0x2335c10
    virtual void GetModifiersAffecting(const GameEffects::ModifierId & modifierId, std::vector<int, std::allocator<int> > & modifiers) const;
    // XP2 declaration 0x2335cd0
    virtual void GetModifiersAffecting(std::vector<int, std::allocator<int> > & modifiers) const;
    // XP2 declaration 0x2335fb0
    virtual GameEffects::RequirementReference GetRequirement(const GameEffects::RequirementId & id, int context_id) const;
    // XP2 declaration 0x2336060
    virtual GameEffects::RequirementSetReference GetRequirementSet(const GameEffects::RequirementSetId & id, int context_id) const;
    // XP2 declaration 0x2335d50
    virtual void CacheRequirement(GameEffects::RequirementReference requirement);
    // XP2 declaration 0x2335e80
    virtual void CacheRequirementSet(GameEffects::RequirementSetReference requirementSet);
    // XP2 declaration 0x2430a90
    virtual GameEffects::SignalWithObject & GetOnDestroyed();
};

} // namespace GameEffects::Objects
