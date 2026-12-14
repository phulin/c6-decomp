#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class RequirementLibrary {
public:
    // XP2 declaration 0x23362c0
    void Initialize();
    // XP2 declaration 0x241dd80
    // XP2 declaration 0x2438de0
    virtual ~RequirementLibrary();
private:
    xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> m_RequirementFactoryIndex;  // 0x8
    xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> m_RequirementSetFactoryIndex;  // 0x20
    xp2::Type<"std::__1::vector<std::__1::tuple<unsigned int, std::__1::unique_ptr<GameEffects::IRequirementFactory, std::__1::default_delete<GameEffects::IRequirementFactory> > >, std::__1::allocator<std::__1::tuple<unsigned int, std::__1::unique_ptr<GameEffects::IRequirementFactory, std::__1::default_delete<GameEffects::IRequirementFactory> > > > >"> m_RequirementFactories;  // 0x38
    xp2::Type<"std::__1::vector<std::__1::tuple<unsigned int, std::__1::unique_ptr<GameEffects::IRequirementSetFactory, std::__1::default_delete<GameEffects::IRequirementSetFactory> > >, std::__1::allocator<std::__1::tuple<unsigned int, std::__1::unique_ptr<GameEffects::IRequirementSetFactory, std::__1::default_delete<GameEffects::IRequirementSetFactory> > > > >"> m_RequirementSetFactories;  // 0x50
};

} // namespace xp2::GameEffects
