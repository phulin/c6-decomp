#include "xp2/GameEffects/RequirementSystem.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x2337dd0
RequirementSystem::~RequirementSystem() {
    /* XP2 assembly
    0x2337dd0: push   r15
    0x2337dd2: push   r14
    0x2337dd4: push   rbx
    0x2337dd5: mov    rbx,rdi
    0x2337dd8: lea    r14,[rbx+0xb8]
    0x2337ddf: mov    esi,0x1
    0x2337de4: mov    rdi,r14
    0x2337de7: call   1f7c710 <void RequirementSystem_TrimWeakList<std::__1::weak_ptr<GameEffects::IRequirementSet> >(std::__1::vector<std::__1::weak_ptr<GameEffects::IRequirementSet>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IRequirementSet> > >&, bool)@plt>
    0x2337dec: lea    r15,[rbx+0xa0]
    0x2337df3: mov    esi,0x1
    0x2337df8: mov    rdi,r15
    0x2337dfb: call   1ea2ca0 <void RequirementSystem_TrimWeakList<std::__1::weak_ptr<GameEffects::IRequirement> >(std::__1::vector<std::__1::weak_ptr<GameEffects::IRequirement>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IRequirement> > >&, bool)@plt>
    0x2337e00: lea    rdi,[rbx+0xe8]
    0x2337e07: call   1faa7a0 <GameEffects::RequirementLibrary::~RequirementLibrary()@plt>
    0x2337e0c: lea    rdi,[rbx+0xd0]
    0x2337e13: call   1f8ebb0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirement>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirement> > >::~__vector_base()@plt>
    0x2337e18: mov    rdi,r14
    0x2337e1b: call   1e6acd0 <std::__1::__vector_base<std::__1::weak_ptr<GameEffects::IRequirementSet>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IRequirementSet> > >::~__vector_base()@plt>
    0x2337e20: mov    rdi,r15
    0x2337e23: call   1e8ce40 <std::__1::__vector_base<std::__1::weak_ptr<GameEffects::IRequirement>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IRequirement> > >::~__vector_base()@plt>
    0x2337e28: lea    rdi,[rbx+0x58]
    0x2337e2c: call   1f16730 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::shared_ptr<GameEffects::IRequirementSetDefinition> > >, false> >::~_Hash()@plt>
    0x2337e31: add    rbx,0x10
    0x2337e35: mov    rdi,rbx
    0x2337e38: pop    rbx
    0x2337e39: pop    r14
    0x2337e3b: pop    r15
    0x2337e3d: jmp    1e15a80 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::shared_ptr<GameEffects::IRequirementDefinition>, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::shared_ptr<GameEffects::IRequirementDefinition> > >, false> >::~_Hash()@plt>
    0x2337e42: mov    r15,rax
    0x2337e45: lea    rdi,[rbx+0xe8]
    0x2337e4c: call   1faa7a0 <GameEffects::RequirementLibrary::~RequirementLibrary()@plt>
    0x2337e51: lea    rdi,[rbx+0xd0]
    0x2337e58: call   1f8ebb0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirement>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirement> > >::~__vector_base()@plt>
    0x2337e5d: mov    rdi,r14
    0x2337e60: call   1e6acd0 <std::__1::__vector_base<std::__1::weak_ptr<GameEffects::IRequirementSet>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IRequirementSet> > >::~__vector_base()@plt>
    0x2337e65: lea    rdi,[rbx+0xa0]
    0x2337e6c: call   1e8ce40 <std::__1::__vector_base<std::__1::weak_ptr<GameEffects::IRequirement>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IRequirement> > >::~__vector_base()@plt>
    0x2337e71: lea    rdi,[rbx+0x58]
    0x2337e75: call   1f16730 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::shared_ptr<GameEffects::IRequirementSetDefinition> > >, false> >::~_Hash()@plt>
    0x2337e7a: add    rbx,0x10
    0x2337e7e: mov    rdi,rbx
    0x2337e81: call   1e15a80 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::shared_ptr<GameEffects::IRequirementDefinition>, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::shared_ptr<GameEffects::IRequirementDefinition> > >, false> >::~_Hash()@plt>
    0x2337e86: mov    rdi,r15
    0x2337e89: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2337dd0);
}

} // namespace xp2::GameEffects
