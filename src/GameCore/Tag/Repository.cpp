#include "GameCore/Tag/Repository.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Tag {

// XP2 pending 0x290dfa0
void Repository::Destruct() {
    /* XP2 assembly
    0x290dfa0: push   rbx
    0x290dfa1: mov    rbx,rdi
    0x290dfa4: lea    rdi,[rbx+0x78]
    0x290dfa8: call   1e96750 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int> > >::~__vector_base()@plt>
    0x290dfad: lea    rdi,[rbx+0x60]
    0x290dfb1: call   1e96750 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int> > >::~__vector_base()@plt>
    0x290dfb6: lea    rdi,[rbx+0x48]
    0x290dfba: call   1e72400 <std::__1::__vector_base<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int>, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int> > >::~__vector_base()@plt>
    0x290dfbf: lea    rdi,[rbx+0x30]
    0x290dfc3: call   1e97120 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x290dfc8: lea    rdi,[rbx+0x18]
    0x290dfcc: call   1e96750 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int> > >::~__vector_base()@plt>
    0x290dfd1: mov    rdi,rbx
    0x290dfd4: pop    rbx
    0x290dfd5: jmp    1f316b0 <std::__1::__vector_base<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > >::~__vector_base()@plt>
    */
    ::xp2::unimplemented(0x290dfa0);
}

} // namespace GameCore::Tag
