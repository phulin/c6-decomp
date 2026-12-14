#include "xp2/GameCore/Trade/Graph.hpp"

namespace xp2::GameCore::Trade {

// XP2 pending 0x2bf9940
Graph::~Graph() {
    /* XP2 assembly
    0x2bf9940: push   rbx
    0x2bf9941: mov    rbx,rdi
    0x2bf9944: lea    rdi,[rbx+0x148]
    0x2bf994b: call   1e11760 <Platform::JobSet::~JobSet()@plt>
    0x2bf9950: lea    rdi,[rbx+0x120]
    0x2bf9957: call   1f6b760 <eastl::hashtable<GameCore::Trade::Vertex, eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> > >, eastl::equal_to<GameCore::Trade::Vertex>, eastl::hash<GameCore::Trade::Vertex>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    0x2bf995c: lea    rdi,[rbx+0xf8]
    0x2bf9963: call   1f6b760 <eastl::hashtable<GameCore::Trade::Vertex, eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> > >, eastl::equal_to<GameCore::Trade::Vertex>, eastl::hash<GameCore::Trade::Vertex>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    0x2bf9968: lea    rdi,[rbx+0xd0]
    0x2bf996f: call   1e88860 <Types::HashTable<GameCore::Trade::Edge*, 51u, 0u>::~HashTable()@plt>
    0x2bf9974: lea    rdi,[rbx+0xb0]
    0x2bf997b: call   1e73770 <Types::CustomBlockAllocator<Types::DefaultBlockAllocatorElement<GameCore::Trade::Edge>, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::~CustomBlockAllocator()@plt>
    0x2bf9980: lea    rdi,[rbx+0x98]
    0x2bf9987: call   1e6c7d0 <FAutoVariable<int, GameCore::Trade::Graph>::~FAutoVariable()@plt>
    0x2bf998c: mov    rdi,rbx
    0x2bf998f: pop    rbx
    0x2bf9990: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2bf9940);
}

// XP2 pending 0x2bfbc80
xp2::Type<"FAutoArchive"> * Graph::CreateEdge(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x2bfbc80: push   r15
    0x2bfbc82: push   r14
    0x2bfbc84: push   r12
    0x2bfbc86: push   rbx
    0x2bfbc87: sub    rsp,0x238
    0x2bfbc8e: mov    rbx,rdx
    0x2bfbc91: mov    r12,rdi
    0x2bfbc94: lea    r14,[rsp+0x20]
    0x2bfbc99: mov    rdi,r14
    0x2bfbc9c: call   1ed3320 <GameCore::Trade::Edge::Edge()@plt>
    0x2bfbca1: mov    rdi,r14
    0x2bfbca4: call   1f814d0 <GameCore::Trade::Edge::GetAutoArchive()@plt>
    0x2bfbca9: mov    rdi,rax
    0x2bfbcac: mov    rsi,rbx
    0x2bfbcaf: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x2bfbcb4: mov    eax,DWORD PTR [rsp+0x210]
    0x2bfbcbb: mov    DWORD PTR [rsp+0x18],eax
    0x2bfbcbf: mov    rax,QWORD PTR [rsp+0x208]
    0x2bfbcc7: mov    QWORD PTR [rsp+0x10],rax
    0x2bfbccc: mov    eax,DWORD PTR [rsp+0x230]
    0x2bfbcd3: mov    DWORD PTR [rsp+0x8],eax
    0x2bfbcd7: mov    rax,QWORD PTR [rsp+0x228]
    0x2bfbcdf: mov    QWORD PTR [rsp],rax
    0x2bfbce3: lea    rdi,[r12+0xf8]
    0x2bfbceb: lea    rsi,[rsp+0x10]
    0x2bfbcf0: call   1e27e70 <eastl::hash_map<GameCore::Trade::Vertex, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>, eastl::hash<GameCore::Trade::Vertex>, eastl::equal_to<GameCore::Trade::Vertex>, eastl::allocator, false>::operator[](GameCore::Trade::Vertex const&)@plt>
    0x2bfbcf5: mov    r14,rax
    0x2bfbcf8: lea    rdi,[r12+0x120]
    0x2bfbd00: mov    rsi,rsp
    0x2bfbd03: call   1e27e70 <eastl::hash_map<GameCore::Trade::Vertex, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>, eastl::hash<GameCore::Trade::Vertex>, eastl::equal_to<GameCore::Trade::Vertex>, eastl::allocator, false>::operator[](GameCore::Trade::Vertex const&)@plt>
    0x2bfbd08: mov    r15,rax
    0x2bfbd0b: mov    rsi,rsp
    0x2bfbd0e: mov    rdi,r14
    0x2bfbd11: call   1ef11b0 <Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>::Find(GameCore::Trade::Vertex const&) const@plt>
    0x2bfbd16: lea    rsi,[rsp+0x10]
    0x2bfbd1b: mov    rdi,r15
    0x2bfbd1e: call   1ef11b0 <Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>::Find(GameCore::Trade::Vertex const&) const@plt>
    0x2bfbd23: lea    rdi,[r12+0xb0]
    0x2bfbd2b: call   1eda740 <Types::BlockAllocator<GameCore::Trade::Edge, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::Alloc()@plt>
    0x2bfbd30: mov    rbx,rax
    0x2bfbd33: lea    rsi,[rsp+0x20]
    0x2bfbd38: mov    rdi,rbx
    0x2bfbd3b: call   1e6e9b0 <GameCore::Trade::Edge::Assign(GameCore::Trade::Edge const&)@plt>
    0x2bfbd40: mov    rsi,rsp
    0x2bfbd43: mov    rdi,r14
    0x2bfbd46: mov    rdx,rbx
    0x2bfbd49: call   1f4f6f0 <Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>::Set(GameCore::Trade::Vertex const&, GameCore::Trade::Edge*)@plt>
    0x2bfbd4e: lea    rsi,[rsp+0x10]
    0x2bfbd53: mov    rdi,r15
    0x2bfbd56: mov    rdx,rbx
    0x2bfbd59: call   1f4f6f0 <Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>::Set(GameCore::Trade::Vertex const&, GameCore::Trade::Edge*)@plt>
    0x2bfbd5e: mov    rdi,rbx
    0x2bfbd61: call   1e9a600 <GameCore::Trade::Edge::GetID()@plt>
    0x2bfbd66: add    r12,0xd0
    0x2bfbd6d: mov    rdi,r12
    0x2bfbd70: mov    esi,eax
    0x2bfbd72: mov    rdx,rbx
    0x2bfbd75: call   1e85660 <Types::HashTable<GameCore::Trade::Edge*, 51u, 0u>::Set(unsigned int, GameCore::Trade::Edge*)@plt>
    0x2bfbd7a: mov    rdi,rbx
    0x2bfbd7d: call   1f814d0 <GameCore::Trade::Edge::GetAutoArchive()@plt>
    0x2bfbd82: mov    rbx,rax
    0x2bfbd85: lea    rdi,[rsp+0x20]
    0x2bfbd8a: call   1f8e820 <GameCore::Trade::Edge::~Edge()@plt>
    0x2bfbd8f: mov    rax,rbx
    0x2bfbd92: add    rsp,0x238
    0x2bfbd99: pop    rbx
    0x2bfbd9a: pop    r12
    0x2bfbd9c: pop    r14
    0x2bfbd9e: pop    r15
    0x2bfbda0: ret
    0x2bfbda1: jmp    2bfbda7
    0x2bfbda3: jmp    2bfbda7
    0x2bfbda5: jmp    2bfbda7
    0x2bfbda7: mov    rbx,rax
    0x2bfbdaa: lea    rdi,[rsp+0x20]
    0x2bfbdaf: call   1f8e820 <GameCore::Trade::Edge::~Edge()@plt>
    0x2bfbdb4: mov    rdi,rbx
    0x2bfbdb7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bfbc80);
}

// XP2 pending 0x2bfbdc0
bool Graph::DestroyEdge(xp2::Type<"FAutoArchiveHeader"> & destroyArchive) {
    /* XP2 assembly
    0x2bfbdc0: push   r14
    0x2bfbdc2: push   rbx
    0x2bfbdc3: push   rax
    0x2bfbdc4: mov    r14,rdi
    0x2bfbdc7: mov    rdi,rsi
    0x2bfbdca: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x2bfbdcf: mov    rbx,rsp
    0x2bfbdd2: mov    rdi,rbx
    0x2bfbdd5: mov    rsi,rax
    0x2bfbdd8: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x2bfbddd: mov    rdi,rbx
    0x2bfbde0: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2bfbde5: mov    rdi,r14
    0x2bfbde8: mov    esi,eax
    0x2bfbdea: call   1e91300 <GameCore::Trade::Graph::RemoveEdgeByID(int)@plt>
    0x2bfbdef: add    rsp,0x8
    0x2bfbdf3: pop    rbx
    0x2bfbdf4: pop    r14
    0x2bfbdf6: ret
    */
    xp2::unimplemented(0x2bfbdc0);
}

// XP2 pending 0x2bfbec0
void Graph::EdgeVertexesChanged(xp2::Type<"FAutoVariableBase"> * desyncedVariableBase) {
    /* XP2 assembly
    0x2bfbec0: push   rbp
    0x2bfbec1: push   r15
    0x2bfbec3: push   r14
    0x2bfbec5: push   r13
    0x2bfbec7: push   r12
    0x2bfbec9: push   rbx
    0x2bfbeca: sub    rsp,0x258
    0x2bfbed1: mov    rbx,rdi
    0x2bfbed4: mov    rax,QWORD PTR [rsi]
    0x2bfbed7: mov    rdi,rsi
    0x2bfbeda: call   QWORD PTR [rax+0x58]
    0x2bfbedd: mov    rdi,rsp
    0x2bfbee0: mov    rsi,rax
    0x2bfbee3: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x2bfbee8: lea    r14,[rbx+0xf8]
    0x2bfbeef: mov    rdi,r14
    0x2bfbef2: call   1ebdc80 <eastl::hashtable<GameCore::Trade::Vertex, eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> > >, eastl::equal_to<GameCore::Trade::Vertex>, eastl::hash<GameCore::Trade::Vertex>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    0x2bfbef7: lea    r15,[rbx+0x120]
    0x2bfbefe: mov    rdi,r15
    0x2bfbf01: call   1ebdc80 <eastl::hashtable<GameCore::Trade::Vertex, eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> > >, eastl::equal_to<GameCore::Trade::Vertex>, eastl::hash<GameCore::Trade::Vertex>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    0x2bfbf06: add    rbx,0xd0
    0x2bfbf0d: lea    r12,[rsp+0x30]
    0x2bfbf12: mov    rdi,r12
    0x2bfbf15: mov    rsi,rbx
    0x2bfbf18: call   1f5bc80 <Types::HashTable_Base<GameCore::Trade::Edge*>::begin()@plt>
    0x2bfbf1d: lea    r13,[rsp+0x150]
    0x2bfbf25: mov    rdi,r13
    0x2bfbf28: mov    rsi,rbx
    0x2bfbf2b: call   1e0ada0 <Types::HashTable_Base<GameCore::Trade::Edge*>::end()@plt>
    0x2bfbf30: mov    rdi,r12
    0x2bfbf33: mov    rsi,r13
    0x2bfbf36: call   1ed47f0 <Types::HashTableForwardIterator<GameCore::Trade::Edge*>::operator!=(Types::HashTableForwardIterator<GameCore::Trade::Edge*> const&) const@plt>
    0x2bfbf3b: test   al,al
    0x2bfbf3d: je     2bfbfb7
    0x2bfbf3f: lea    r13,[rsp+0x30]
    0x2bfbf44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2bfbf50: mov    rdi,r13
    0x2bfbf53: call   1effba0 <Types::HashTableForwardIterator<GameCore::Trade::Edge*>::operator*() const@plt>
    0x2bfbf58: mov    rbx,QWORD PTR [rax]
    0x2bfbf5b: lea    rbp,[rbx+0x1e8]
    0x2bfbf62: mov    rdi,r14
    0x2bfbf65: mov    rsi,rbp
    0x2bfbf68: call   1e27e70 <eastl::hash_map<GameCore::Trade::Vertex, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>, eastl::hash<GameCore::Trade::Vertex>, eastl::equal_to<GameCore::Trade::Vertex>, eastl::allocator, false>::operator[](GameCore::Trade::Vertex const&)@plt>
    0x2bfbf6d: lea    r12,[rbx+0x208]
    0x2bfbf74: mov    rdi,rax
    0x2bfbf77: mov    rsi,r12
    0x2bfbf7a: mov    rdx,rbx
    0x2bfbf7d: call   1f4f6f0 <Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>::Set(GameCore::Trade::Vertex const&, GameCore::Trade::Edge*)@plt>
    0x2bfbf82: mov    rdi,r15
    0x2bfbf85: mov    rsi,r12
    0x2bfbf88: call   1e27e70 <eastl::hash_map<GameCore::Trade::Vertex, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>, eastl::hash<GameCore::Trade::Vertex>, eastl::equal_to<GameCore::Trade::Vertex>, eastl::allocator, false>::operator[](GameCore::Trade::Vertex const&)@plt>
    0x2bfbf8d: mov    rdi,rax
    0x2bfbf90: mov    rsi,rbp
    0x2bfbf93: mov    rdx,rbx
    0x2bfbf96: call   1f4f6f0 <Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>::Set(GameCore::Trade::Vertex const&, GameCore::Trade::Edge*)@plt>
    0x2bfbf9b: mov    rdi,r13
    0x2bfbf9e: call   1fa99e0 <Types::HashTableForwardIterator<GameCore::Trade::Edge*>::operator++()@plt>
    0x2bfbfa3: mov    rdi,r13
    0x2bfbfa6: lea    rsi,[rsp+0x150]
    0x2bfbfae: call   1ed47f0 <Types::HashTableForwardIterator<GameCore::Trade::Edge*>::operator!=(Types::HashTableForwardIterator<GameCore::Trade::Edge*> const&) const@plt>
    0x2bfbfb3: test   al,al
    0x2bfbfb5: jne    2bfbf50
    0x2bfbfb7: mov    QWORD PTR [rsp+0x8],0x1
    0x2bfbfc0: mov    QWORD PTR [rsp+0x28],0x1
    0x2bfbfc9: lea    rdi,[rsp+0x8]
    0x2bfbfce: lea    rsi,[rsp+0x28]
    0x2bfbfd3: call   1e786c0 <Platform::GetLoggingOptions(unsigned long&, unsigned long&)@plt>
    0x2bfbfd8: cmp    QWORD PTR [rsp+0x8],0x0
    0x2bfbfde: je     2bfc12b
    0x2bfbfe4: call   1f3f790 <Platform::GetSecondsSinceEpoch()@plt>
    0x2bfbfe9: lea    rdi,[rsp+0x10]
    0x2bfbfee: mov    rsi,rax
    0x2bfbff1: call   1e78190 <Platform::LocalTimeFromEpoch(Platform::DateTime*, long)@plt>
    0x2bfbff6: mov    rdi,rsp
    0x2bfbff9: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2bfbffe: mov    rcx,rax
    0x2bfc001: lea    rdi,[rip+0x372fab]        # 2f6efb3 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x123>
    0x2bfc008: xor    eax,eax
    0x2bfc00a: mov    rsi,rcx
    0x2bfc00d: call   1e4df20 <Platform::vscprintf_dargs(char const*, ...)@plt>
    0x2bfc012: mov    r15d,eax
    0x2bfc015: mov    ecx,DWORD PTR [rsp+0x10]
    0x2bfc019: mov    r8d,DWORD PTR [rsp+0x14]
    0x2bfc01e: mov    r9d,DWORD PTR [rsp+0x18]
    0x2bfc023: mov    r10d,DWORD PTR [rsp+0x1c]
    0x2bfc028: mov    ebx,DWORD PTR [rsp+0x20]
    0x2bfc02c: mov    ebp,DWORD PTR [rsp+0x24]
    0x2bfc030: sub    rsp,0x8
    0x2bfc034: lea    rdx,[rip+0x200cf7]        # 2dfcd32 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x562>
    0x2bfc03b: lea    rdi,[rsp+0x38]
    0x2bfc040: mov    esi,0x17
    0x2bfc045: mov    eax,0x0
    0x2bfc04a: push   rbp
    0x2bfc04b: push   rbx
    0x2bfc04c: push   r10
    0x2bfc04e: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2bfc053: add    rsp,0x20
    0x2bfc057: mov    ebx,eax
    0x2bfc059: add    r15d,ebx
    0x2bfc05c: cmp    r15d,0x118
    0x2bfc063: jb     2bfc15f
    0x2bfc069: lea    ebx,[r15+0x1]
    0x2bfc06d: lea    rbp,[rip+0x372f6f]        # 2f6efe3 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x153>
    0x2bfc074: mov    edx,0x3e3
    0x2bfc079: mov    ecx,0x3
    0x2bfc07e: xor    r8d,r8d
    0x2bfc081: mov    rdi,rbx
    0x2bfc084: mov    rsi,rbp
    0x2bfc087: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2bfc08c: mov    r14,rax
    0x2bfc08f: mov    edx,0x3e3
    0x2bfc094: mov    ecx,0x3
    0x2bfc099: xor    r8d,r8d
    0x2bfc09c: mov    rdi,rbx
    0x2bfc09f: mov    rsi,rbp
    0x2bfc0a2: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2bfc0a7: mov    r12,rax
    0x2bfc0aa: xor    esi,esi
    0x2bfc0ac: mov    rdi,r14
    0x2bfc0af: mov    rdx,rbx
    0x2bfc0b2: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2bfc0b7: xor    esi,esi
    0x2bfc0b9: mov    rdi,r12
    0x2bfc0bc: mov    rdx,rbx
    0x2bfc0bf: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2bfc0c4: mov    ebx,r15d
    0x2bfc0c7: mov    rdi,rsp
    0x2bfc0ca: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2bfc0cf: mov    rcx,rax
    0x2bfc0d2: lea    rdx,[rip+0x372eda]        # 2f6efb3 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x123>
    0x2bfc0d9: xor    eax,eax
    0x2bfc0db: mov    rdi,r14
    0x2bfc0de: mov    rsi,rbx
    0x2bfc0e1: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2bfc0e6: lea    rsi,[rsp+0x30]
    0x2bfc0eb: mov    rdi,r12
    0x2bfc0ee: mov    rdx,rbx
    0x2bfc0f1: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2bfc0f6: mov    rdi,r12
    0x2bfc0f9: mov    rsi,r14
    0x2bfc0fc: mov    rdx,rbx
    0x2bfc0ff: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2bfc104: lea    rdi,[rip+0x200ce1]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2bfc10b: mov    rsi,r12
    0x2bfc10e: mov    edx,r15d
    0x2bfc111: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2bfc116: mov    rdi,r14
    0x2bfc119: call   1ecaec0 <Platform::Free(void*)@plt>
    0x2bfc11e: mov    rdi,r12
    0x2bfc121: call   1ecaec0 <Platform::Free(void*)@plt>
    0x2bfc126: jmp    2bfc1b1
    0x2bfc12b: mov    rdi,rsp
    0x2bfc12e: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2bfc133: mov    rcx,rax
    0x2bfc136: lea    rdx,[rip+0x372e76]        # 2f6efb3 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x123>
    0x2bfc13d: lea    rbx,[rsp+0x30]
    0x2bfc142: mov    esi,0x117
    0x2bfc147: xor    eax,eax
    0x2bfc149: mov    rdi,rbx
    0x2bfc14c: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2bfc151: lea    rdi,[rip+0x200c94]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2bfc158: mov    rsi,rbx
    0x2bfc15b: mov    edx,eax
    0x2bfc15d: jmp    2bfc1ac
    0x2bfc15f: mov    rdi,rsp
    0x2bfc162: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2bfc167: mov    rcx,rax
    0x2bfc16a: lea    rdx,[rip+0x372e42]        # 2f6efb3 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x123>
    0x2bfc171: lea    rbp,[rsp+0x150]
    0x2bfc179: mov    esi,0x100
    0x2bfc17e: xor    eax,eax
    0x2bfc180: mov    rdi,rbp
    0x2bfc183: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2bfc188: mov    edx,0x117
    0x2bfc18d: sub    edx,ebx
    0x2bfc18f: lea    rbx,[rsp+0x30]
    0x2bfc194: mov    rdi,rbx
    0x2bfc197: mov    rsi,rbp
    0x2bfc19a: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2bfc19f: lea    rdi,[rip+0x200c46]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2bfc1a6: mov    rsi,rbx
    0x2bfc1a9: mov    edx,r15d
    0x2bfc1ac: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2bfc1b1: add    rsp,0x258
    0x2bfc1b8: pop    rbx
    0x2bfc1b9: pop    r12
    0x2bfc1bb: pop    r13
    0x2bfc1bd: pop    r14
    0x2bfc1bf: pop    r15
    0x2bfc1c1: pop    rbp
    0x2bfc1c2: ret
    */
    xp2::unimplemented(0x2bfbec0);
}

} // namespace xp2::GameCore::Trade
