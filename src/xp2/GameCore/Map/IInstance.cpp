#include "xp2/GameCore/Map/IInstance.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2a443f0
IInstance::~IInstance() {
    /* XP2 assembly
    0x2a443f0: ud2
    */
    xp2::unimplemented(0x2a443f0);
}

// XP2 pending 0x2a45bd0
IInstance::ComponentEntry::ComponentEntry() {
    /* XP2 assembly
    0x2a45bd0: push   rbx
    0x2a45bd1: mov    rbx,rdi
    0x2a45bd4: lea    rdi,[rbx+0x8]
    0x2a45bd8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2a45bdd: mov    QWORD PTR [rbx+0x30],0x0
    0x2a45be5: pop    rbx
    0x2a45be6: ret
    */
    xp2::unimplemented(0x2a45bd0);
}

// XP2 pending 0x2a45bf0
IInstance::ComponentEntry::~ComponentEntry() {
    /* XP2 assembly
    0x2a45bf0: push   rbx
    0x2a45bf1: mov    rbx,rdi
    0x2a45bf4: lea    rdi,[rbx+0x10]
    0x2a45bf8: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2a45bfd: add    rbx,0x8
    0x2a45c01: mov    rdi,rbx
    0x2a45c04: pop    rbx
    0x2a45c05: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2a45bf0);
}

// XP2 pending 0x2a46620
IInstance::ComponentEntry::ComponentEntry(IInstance::ComponentEntry &&) {
    /* XP2 assembly
    0x2a46620: push   r14
    0x2a46622: push   rbx
    0x2a46623: push   rax
    0x2a46624: mov    r14,rsi
    0x2a46627: mov    rbx,rdi
    0x2a4662a: mov    eax,DWORD PTR [r14]
    0x2a4662d: mov    DWORD PTR [rbx],eax
    0x2a4662f: lea    rdi,[rbx+0x8]
    0x2a46633: lea    rsi,[r14+0x8]
    0x2a46637: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2a4663c: add    rbx,0x10
    0x2a46640: add    r14,0x10
    0x2a46644: mov    rdi,rbx
    0x2a46647: mov    rsi,r14
    0x2a4664a: add    rsp,0x8
    0x2a4664e: pop    rbx
    0x2a4664f: pop    r14
    0x2a46651: jmp    1f698d0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function(std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>&&)@plt>
    */
    xp2::unimplemented(0x2a46620);
}

} // namespace xp2::GameCore::Map
