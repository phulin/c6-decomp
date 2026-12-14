#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class ModifierObject : public GameEffects::IModifierObject {
public:
    class LookupKeyHasher;
    // XP2 declaration 0x23358c0
    // XP2 declaration 0x2335910
    virtual ~ModifierObject();
private:
    int m_InstanceId;  // 0x18
    xp2::Type<"std::__1::vector<int, std::__1::allocator<int> >"> m_ModifiersOwnedByThis;  // 0x20
    xp2::Type<"std::__1::vector<std::__1::tuple<std::__1::basic_string<char>, int>, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char>, int> > >"> m_ModifiersAffectingThis;  // 0x38
    xp2::Type<"std::MSVC2012::unordered_map<std::__1::tuple<int, unsigned int, std::__1::basic_string<char> >, std::__1::weak_ptr<GameEffects::IRequirement>, GameEffects::Objects::ModifierObject::LookupKeyHasher, std::__1::equal_to<std::__1::tuple<int, unsigned int, std::__1::basic_string<char> > >, std::__1::allocator<std::__1::pair<const std::__1::tuple<int, unsigned int, std::__1::basic_string<char> >, std::__1::weak_ptr<GameEffects::IRequirement> > > >"> m_Requirements;  // 0x50
    xp2::Type<"std::MSVC2012::unordered_map<std::__1::tuple<int, unsigned int, std::__1::basic_string<char> >, std::__1::weak_ptr<GameEffects::IRequirementSet>, GameEffects::Objects::ModifierObject::LookupKeyHasher, std::__1::equal_to<std::__1::tuple<int, unsigned int, std::__1::basic_string<char> > >, std::__1::allocator<std::__1::pair<const std::__1::tuple<int, unsigned int, std::__1::basic_string<char> >, std::__1::weak_ptr<GameEffects::IRequirementSet> > > >"> m_RequirementSets;  // 0x98
    GameEffects::SignalWithObject m_OnDestroyedEvent;  // 0xe0
};

class ModifierObject::LookupKeyHasher {
public:
    // XP2 declaration 0x2336110
    // DWARF: size_t operator()(const GameEffects::Objects::ModifierObject::LookupKey & k) const;
    size_t operator()(const xp2::Type<"GameEffects::Objects::ModifierObject::LookupKey"> & k) const;
};

} // namespace xp2::GameEffects::Objects
