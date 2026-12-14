#include "xp2/GameCore/WorldBuilder/ChangedObjects.hpp"
#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore::WorldBuilder {

// XP2 pending 0x2d5a5e0
ChangedObjects::ChangedObjects() {
    /* XP2 assembly
    0x2d5a5e0: jmp    1ebbea0 <std::MSVC2012::unordered_map<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long>, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> > >::unordered_map()@plt>
    */
    xp2::unimplemented(0x2d5a5e0);
}

// XP2 pending 0x2d5a610
ChangedObjects::~ChangedObjects() {
    /* XP2 assembly
    0x2d5a610: jmp    1f3a060 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::~_Hash()@plt>
    */
    xp2::unimplemented(0x2d5a610);
}

// XP2 pending 0x2d74d20
GameCore::WorldBuilder::ChangedObjectEntry * ChangedObjects::Add(GameCore::Player::ComponentID kID) {
    /* XP2 assembly
    0x2d74d20: push   rbp
    0x2d74d21: push   r15
    0x2d74d23: push   r14
    0x2d74d25: push   rbx
    0x2d74d26: sub    rsp,0x58
    0x2d74d2a: mov    r15,rsi
    0x2d74d2d: mov    r14,rdi
    0x2d74d30: lea    rbx,[rsp+0x30]
    0x2d74d35: mov    rdi,rbx
    0x2d74d38: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2d74d3d: mov    rdi,r14
    0x2d74d40: mov    rsi,rbx
    0x2d74d43: call   1e4aeb0 <GameCore::WorldBuilder::ChangedObjects::Edit(GameCore::Player::ComponentID)@plt>
    0x2d74d48: mov    rbx,rax
    0x2d74d4b: test   rbx,rbx
    0x2d74d4e: jne    2d74dbe
    0x2d74d50: mov    rdi,r15
    0x2d74d53: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2d74d58: mov    rbx,rax
    0x2d74d5b: mov    rbp,rsp
    0x2d74d5e: mov    rdi,rbp
    0x2d74d61: mov    rsi,r15
    0x2d74d64: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2d74d69: lea    r15,[rsp+0x38]
    0x2d74d6e: mov    rdi,r15
    0x2d74d71: mov    rsi,rbp
    0x2d74d74: call   1e9c6e0 <GameCore::WorldBuilder::ChangedObjectEntry::ChangedObjectEntry(GameCore::Player::ComponentID)@plt>
    0x2d74d79: mov    QWORD PTR [rsp+0x8],rbx
    0x2d74d7e: lea    rdi,[rsp+0x10]
    0x2d74d83: mov    rsi,r15
    0x2d74d86: call   1e59a50 <GameCore::WorldBuilder::ChangedObjectEntry::ChangedObjectEntry(GameCore::WorldBuilder::ChangedObjectEntry&&)@plt>
    0x2d74d8b: lea    rsi,[rsp+0x8]
    0x2d74d90: mov    rdi,r14
    0x2d74d93: call   1e376a0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::insert(std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry>&&)@plt>
    0x2d74d98: mov    rbx,rax
    0x2d74d9b: mov    ebp,edx
    0x2d74d9d: lea    rdi,[rsp+0x8]
    0x2d74da2: call   1eae7f0 <std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry>::~pair()@plt>
    0x2d74da7: lea    rdi,[rsp+0x38]
    0x2d74dac: call   1e40cc0 <GameCore::WorldBuilder::ChangedObjectEntry::~ChangedObjectEntry()@plt>
    0x2d74db1: test   bpl,bpl
    0x2d74db4: je     2d74dbc
    0x2d74db6: add    rbx,0x18
    0x2d74dba: jmp    2d74dbe
    0x2d74dbc: xor    ebx,ebx
    0x2d74dbe: mov    rax,rbx
    0x2d74dc1: add    rsp,0x58
    0x2d74dc5: pop    rbx
    0x2d74dc6: pop    r14
    0x2d74dc8: pop    r15
    0x2d74dca: pop    rbp
    0x2d74dcb: ret
    0x2d74dcc: mov    rbx,rax
    0x2d74dcf: lea    rdi,[rsp+0x8]
    0x2d74dd4: call   1eae7f0 <std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry>::~pair()@plt>
    0x2d74dd9: lea    rdi,[rsp+0x38]
    0x2d74dde: call   1e40cc0 <GameCore::WorldBuilder::ChangedObjectEntry::~ChangedObjectEntry()@plt>
    0x2d74de3: mov    rdi,rbx
    0x2d74de6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d74d20);
}

// XP2 pending 0x2d75550
const GameCore::WorldBuilder::ChangedObjectEntry * ChangedObjects::Find(GameCore::Player::ComponentID kID) const {
    /* XP2 assembly
    0x2d75550: push   r14
    0x2d75552: push   rbx
    0x2d75553: push   rax
    0x2d75554: mov    r14,rdi
    0x2d75557: mov    rdi,rsi
    0x2d7555a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2d7555f: mov    QWORD PTR [rsp],rax
    0x2d75563: mov    rsi,rsp
    0x2d75566: mov    rdi,r14
    0x2d75569: call   1f794d0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::find(unsigned long const&) const@plt>
    0x2d7556e: mov    rbx,rax
    0x2d75571: mov    rdi,r14
    0x2d75574: call   1eb4e40 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::end() const@plt>
    0x2d75579: xor    ecx,ecx
    0x2d7557b: cmp    rbx,rax
    0x2d7557e: lea    rax,[rbx+0x18]
    0x2d75582: cmove  rax,rcx
    0x2d75586: add    rsp,0x8
    0x2d7558a: pop    rbx
    0x2d7558b: pop    r14
    0x2d7558d: ret
    */
    xp2::unimplemented(0x2d75550);
}

// XP2 pending 0x2d75590
GameCore::WorldBuilder::ChangedObjectEntry * ChangedObjects::Edit(GameCore::Player::ComponentID kID) {
    /* XP2 assembly
    0x2d75590: push   r14
    0x2d75592: push   rbx
    0x2d75593: push   rax
    0x2d75594: mov    r14,rdi
    0x2d75597: mov    rdi,rsi
    0x2d7559a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2d7559f: mov    QWORD PTR [rsp],rax
    0x2d755a3: mov    rsi,rsp
    0x2d755a6: mov    rdi,r14
    0x2d755a9: call   1eb6a00 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::find(unsigned long const&)@plt>
    0x2d755ae: mov    rbx,rax
    0x2d755b1: mov    rdi,r14
    0x2d755b4: call   1e062b0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::end()@plt>
    0x2d755b9: xor    ecx,ecx
    0x2d755bb: cmp    rbx,rax
    0x2d755be: lea    rax,[rbx+0x18]
    0x2d755c2: cmove  rax,rcx
    0x2d755c6: add    rsp,0x8
    0x2d755ca: pop    rbx
    0x2d755cb: pop    r14
    0x2d755cd: ret
    */
    xp2::unimplemented(0x2d75590);
}

// XP2 pending 0x2d755d0
void ChangedObjects::Remove(GameCore::Player::ComponentID kID) {
    /* XP2 assembly
    0x2d755d0: push   r14
    0x2d755d2: push   rbx
    0x2d755d3: push   rax
    0x2d755d4: mov    rbx,rdi
    0x2d755d7: mov    rdi,rsi
    0x2d755da: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2d755df: mov    QWORD PTR [rsp],rax
    0x2d755e3: mov    rsi,rsp
    0x2d755e6: mov    rdi,rbx
    0x2d755e9: call   1eb6a00 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::find(unsigned long const&)@plt>
    0x2d755ee: mov    r14,rax
    0x2d755f1: mov    rdi,rbx
    0x2d755f4: call   1e062b0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::end()@plt>
    0x2d755f9: cmp    r14,rax
    0x2d755fc: je     2d75609
    0x2d755fe: mov    rdi,rbx
    0x2d75601: mov    rsi,r14
    0x2d75604: call   1e83ae0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::erase(std::__1::__list_const_iterator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry>, void*>)@plt>
    0x2d75609: add    rsp,0x8
    0x2d7560d: pop    rbx
    0x2d7560e: pop    r14
    0x2d75610: ret
    */
    xp2::unimplemented(0x2d755d0);
}

// XP2 pending 0x2d75620
void ChangedObjects::Clear() {
    /* XP2 assembly
    0x2d75620: jmp    1f8a710 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::clear()@plt>
    */
    xp2::unimplemented(0x2d75620);
}

} // namespace xp2::GameCore::WorldBuilder
