#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class ObjectPool {
public:
    // XP2 declaration 0x2335090
    ~ObjectPool();
private:
    int m_NextInstanceId;  // 0x0
    xp2::Type<"std::__1::map<Types::guid_t, std::__1::vector<std::__1::weak_ptr<GameEffects::IModifierObject>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IModifierObject> > >, std::__1::less<Types::guid_t>, std::__1::allocator<std::__1::pair<const Types::guid_t, std::__1::vector<std::__1::weak_ptr<GameEffects::IModifierObject>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IModifierObject> > > > > >"> m_ReferencesByType;  // 0x8
    xp2::Type<"std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierObject> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierObject> > > >"> m_ReferencesById;  // 0x20
    int m_NextTemporaryInstanceId;  // 0x38
    xp2::Type<"std::__1::map<Types::guid_t, std::__1::vector<std::__1::weak_ptr<GameEffects::IModifierObject>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IModifierObject> > >, std::__1::less<Types::guid_t>, std::__1::allocator<std::__1::pair<const Types::guid_t, std::__1::vector<std::__1::weak_ptr<GameEffects::IModifierObject>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IModifierObject> > > > > >"> m_TemporaryReferencesByType;  // 0x40
    xp2::Type<"std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierObject> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierObject> > > >"> m_TemporaryReferencesById;  // 0x58
};

} // namespace xp2::GameEffects
