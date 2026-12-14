#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

// XP2 pending 0x23358c0
// XP2 pending 0x2335910
ModifierObject::~ModifierObject() {
    /* XP2 assembly
    0x23358c0: push   rbx
    0x23358c1: mov    rbx,rdi
    0x23358c4: mov    rax,QWORD PTR [rip+0x17d17ed]        # 3b070b8 <vtable for GameEffects::Objects::ModifierObject+0xde9d8>
    0x23358cb: add    rax,0x10
    0x23358cf: mov    QWORD PTR [rbx],rax
    0x23358d2: lea    rdi,[rbx+0xe0]
    0x23358d9: call   1e5f820 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject>&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x23358de: lea    rdi,[rbx+0x98]
    0x23358e5: call   1f47400 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::weak_ptr<GameEffects::IRequirementSet>, std::MSVC2012::Detail::_Uhash_compare<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, GameEffects::Objects::ModifierObject::LookupKeyHasher, std::__1::equal_to<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > >, std::__1::allocator<std::__1::pair<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > const, std::__1::weak_ptr<GameEffects::IRequirementSet> > >, false> >::~_Hash()@plt>
    0x23358ea: lea    rdi,[rbx+0x50]
    0x23358ee: call   1ee9ea0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::weak_ptr<GameEffects::IRequirement>, std::MSVC2012::Detail::_Uhash_compare<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, GameEffects::Objects::ModifierObject::LookupKeyHasher, std::__1::equal_to<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > >, std::__1::allocator<std::__1::pair<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > const, std::__1::weak_ptr<GameEffects::IRequirement> > >, false> >::~_Hash()@plt>
    0x23358f3: lea    rdi,[rbx+0x38]
    0x23358f7: call   1e08ec0 <std::__1::__vector_base<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, int>, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, int> > >::~__vector_base()@plt>
    0x23358fc: lea    rdi,[rbx+0x20]
    0x2335900: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2335905: mov    rdi,rbx
    0x2335908: pop    rbx
    0x2335909: jmp    1e2e090 <GameEffects::IModifierObject::~IModifierObject()@plt>
    */
    /* XP2 assembly
    0x2335910: ud2
    */
    xp2::unimplemented(0x23358c0);
}

// XP2 pending 0x2336110
size_t ModifierObject::LookupKeyHasher::operator()(const xp2::Type<"GameEffects::Objects::ModifierObject::LookupKey"> & k) const {
    /* XP2 assembly
    0x2336110: push   rax
    0x2336111: mov    QWORD PTR [rsp],0x0
    0x2336119: mov    edx,DWORD PTR [rsi+0x4]
    0x233611c: mov    rdi,rsp
    0x233611f: call   1eee550 <void GameEffects::MakeHash<int, unsigned int>(unsigned long&, int const&, unsigned int)@plt>
    0x2336124: mov    rax,QWORD PTR [rsp]
    0x2336128: pop    rcx
    0x2336129: ret
    */
    xp2::unimplemented(0x2336110);
}

} // namespace xp2::GameEffects::Objects
