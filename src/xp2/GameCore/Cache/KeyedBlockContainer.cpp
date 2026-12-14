#include "xp2/GameCore/Cache/KeyedBlockContainer.hpp"

namespace xp2::GameCore::Cache {

// XP2 pending 0x2706d00
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2706d00: push   r15
    0x2706d02: push   r14
    0x2706d04: push   rbx
    0x2706d05: sub    rsp,0x10
    0x2706d09: mov    rbx,rdi
    0x2706d0c: call   1e7a110 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x2706d11: lea    r14,[rbx+0x20]
    0x2706d15: lea    rsi,[rip+0x6f4f0c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2706d1c: mov    r15,rsp
    0x2706d1f: mov    rdi,r15
    0x2706d22: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2706d27: lea    rsi,[rsp+0x8]
    0x2706d2c: mov    rdi,r14
    0x2706d2f: mov    rdx,r15
    0x2706d32: call   1e848f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2706d37: mov    QWORD PTR [rbx+0x48],0x0
    0x2706d3f: add    rsp,0x10
    0x2706d43: pop    rbx
    0x2706d44: pop    r14
    0x2706d46: pop    r15
    0x2706d48: ret
    0x2706d49: mov    r14,rax
    0x2706d4c: mov    rdi,rbx
    0x2706d4f: call   1e45fd0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2706d54: mov    rdi,r14
    0x2706d57: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2706d00);
}

// XP2 pending 0x2706d60
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2706d60: push   rbx
    0x2706d61: mov    rbx,rdi
    0x2706d64: lea    rdi,[rbx+0x20]
    0x2706d68: call   1eb4d80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2706d6d: mov    rdi,rbx
    0x2706d70: pop    rbx
    0x2706d71: jmp    1e45fd0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2706d60);
}

// XP2 pending 0x2706da0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::destroy() {
    /* XP2 assembly
    0x2706da0: jmp    1e6bc60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::clear()@plt>
    */
    xp2::unimplemented(0x2706da0);
}

// XP2 pending 0x2706de0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::size() const {
    /* XP2 assembly
    0x2706de0: jmp    1ec8ad0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x2706de0);
}

// XP2 pending 0x2706df0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::capacity() const {
    /* XP2 assembly
    0x2706df0: jmp    1e43a90 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x2706df0);
}

// XP2 pending 0x2706e00
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::entry_size() const {
    /* XP2 assembly
    0x2706e00: mov    eax,0xa8
    0x2706e05: ret
    */
    xp2::unimplemented(0x2706e00);
}

// XP2 pending 0x2706e10
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::max_allocated() const {
    /* XP2 assembly
    0x2706e10: mov    eax,DWORD PTR [rdi+0x4c]
    0x2706e13: ret
    */
    xp2::unimplemented(0x2706e10);
}

// XP2 pending 0x2706e20
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::Alloc() {
    /* XP2 assembly
    0x2706e20: push   r14
    0x2706e22: push   rbx
    0x2706e23: push   rax
    0x2706e24: mov    rbx,rdi
    0x2706e27: call   1e7bf20 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x2706e2c: mov    r14,rax
    0x2706e2f: test   r14,r14
    0x2706e32: je     2706e59
    0x2706e34: lea    rdi,[rbx+0x20]
    0x2706e38: lea    rsi,[rbx+0x48]
    0x2706e3c: call   1f7db40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2706e41: mov    QWORD PTR [rax],r14
    0x2706e44: mov    r14d,DWORD PTR [rbx+0x48]
    0x2706e48: lea    eax,[r14+0x1]
    0x2706e4c: mov    DWORD PTR [rbx+0x48],eax
    0x2706e4f: mov    rdi,rbx
    0x2706e52: call   1f7d020 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::UpdateMaxAllocated()@plt>
    0x2706e57: jmp    2706e5f
    0x2706e59: mov    r14d,0xffffffff
    0x2706e5f: mov    eax,r14d
    0x2706e62: add    rsp,0x8
    0x2706e66: pop    rbx
    0x2706e67: pop    r14
    0x2706e69: ret
    */
    xp2::unimplemented(0x2706e20);
}

// XP2 pending 0x2706e70
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2706e70: push   rax
    0x2706e71: mov    DWORD PTR [rsp+0x4],esi
    0x2706e75: add    rdi,0x20
    0x2706e79: lea    rsi,[rsp+0x4]
    0x2706e7e: call   1e007c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2706e83: mov    rax,QWORD PTR [rax+0x8]
    0x2706e87: pop    rcx
    0x2706e88: ret
    */
    xp2::unimplemented(0x2706e70);
}

// XP2 pending 0x2706e90
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2706e90: push   r14
    0x2706e92: push   rbx
    0x2706e93: push   rax
    0x2706e94: mov    rbx,rdi
    0x2706e97: mov    DWORD PTR [rsp+0x4],esi
    0x2706e9b: add    rbx,0x20
    0x2706e9f: lea    rsi,[rsp+0x4]
    0x2706ea4: mov    rdi,rbx
    0x2706ea7: call   1e8aca0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x2706eac: mov    r14,rax
    0x2706eaf: mov    rdi,rbx
    0x2706eb2: call   1ee9680 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2706eb7: cmp    r14,rax
    0x2706eba: setne  al
    0x2706ebd: add    rsp,0x8
    0x2706ec1: pop    rbx
    0x2706ec2: pop    r14
    0x2706ec4: ret
    */
    xp2::unimplemented(0x2706e90);
}

// XP2 pending 0x2706f20
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::clear() {
    /* XP2 assembly
    0x2706f20: push   r15
    0x2706f22: push   r14
    0x2706f24: push   r12
    0x2706f26: push   rbx
    0x2706f27: sub    rsp,0x38
    0x2706f2b: mov    r14,rdi
    0x2706f2e: call   1fac530 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2706f33: lea    rbx,[r14+0x20]
    0x2706f37: mov    rdi,rbx
    0x2706f3a: call   1f66500 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x2706f3f: lea    rsi,[rip+0x6f4ce2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2706f46: mov    r15,rsp
    0x2706f49: mov    rdi,r15
    0x2706f4c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2706f51: lea    r12,[rsp+0x10]
    0x2706f56: lea    rsi,[rsp+0x8]
    0x2706f5b: mov    rdi,r12
    0x2706f5e: mov    rdx,r15
    0x2706f61: call   1e848f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2706f66: mov    rdi,rbx
    0x2706f69: mov    rsi,r12
    0x2706f6c: call   1f3e560 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2706f71: lea    rdi,[rsp+0x10]
    0x2706f76: call   1eb4d80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2706f7b: mov    QWORD PTR [r14+0x48],0x0
    0x2706f83: add    rsp,0x38
    0x2706f87: pop    rbx
    0x2706f88: pop    r12
    0x2706f8a: pop    r14
    0x2706f8c: pop    r15
    0x2706f8e: ret
    0x2706f8f: mov    rbx,rax
    0x2706f92: lea    rdi,[rsp+0x10]
    0x2706f97: call   1eb4d80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2706f9c: mov    rdi,rbx
    0x2706f9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2706f20);
}

// XP2 pending 0x27072a0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27072a0: push   rbx
    0x27072a1: mov    rbx,rdi
    0x27072a4: call   1dffbe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::size() const@plt>
    0x27072a9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27072ac: jbe    27072b1
    0x27072ae: mov    DWORD PTR [rbx+0x4c],eax
    0x27072b1: pop    rbx
    0x27072b2: ret
    */
    xp2::unimplemented(0x27072a0);
}

// XP2 pending 0x2707c20
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2707c20: push   rbx
    0x2707c21: mov    rbx,rdi
    0x2707c24: call   1ee3270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::FindAndRemove(unsigned int)@plt>
    0x2707c29: test   rax,rax
    0x2707c2c: je     2707c3a
    0x2707c2e: mov    rdi,rbx
    0x2707c31: mov    rsi,rax
    0x2707c34: pop    rbx
    0x2707c35: jmp    1e9c3d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*)@plt>
    0x2707c3a: pop    rbx
    0x2707c3b: ret
    */
    xp2::unimplemented(0x2707c20);
}

// XP2 pending 0x2707c40
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2707c40: push   rbp
    0x2707c41: push   rbx
    0x2707c42: push   rax
    0x2707c43: mov    ebp,esi
    0x2707c45: mov    rbx,rdi
    0x2707c48: call   1dffbe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::size() const@plt>
    0x2707c4d: test   eax,eax
    0x2707c4f: je     2707c58
    0x2707c51: add    rsp,0x8
    0x2707c55: pop    rbx
    0x2707c56: pop    rbp
    0x2707c57: ret
    0x2707c58: mov    rdi,rbx
    0x2707c5b: add    rsp,0x8
    0x2707c5f: test   ebp,ebp
    0x2707c61: je     2707c6a
    0x2707c63: pop    rbx
    0x2707c64: pop    rbp
    0x2707c65: jmp    1e1fab0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::capacity() const@plt>
    0x2707c6a: pop    rbx
    0x2707c6b: pop    rbp
    0x2707c6c: jmp    1ecb2f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::destroy()@plt>
    */
    xp2::unimplemented(0x2707c40);
}

// XP2 pending 0x2707c80
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2707c80: push   r15
    0x2707c82: push   r14
    0x2707c84: push   rbx
    0x2707c85: sub    rsp,0x10
    0x2707c89: mov    rbx,rdi
    0x2707c8c: mov    DWORD PTR [rsp+0xc],esi
    0x2707c90: add    rbx,0x20
    0x2707c94: lea    rsi,[rsp+0xc]
    0x2707c99: mov    rdi,rbx
    0x2707c9c: call   1e007c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2707ca1: mov    r14,rax
    0x2707ca4: mov    rdi,rbx
    0x2707ca7: call   1ede1f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x2707cac: cmp    r14,rax
    0x2707caf: je     2707cc2
    0x2707cb1: mov    r15,QWORD PTR [r14+0x8]
    0x2707cb5: mov    rdi,rbx
    0x2707cb8: mov    rsi,r14
    0x2707cbb: call   1e120e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>*>*)@plt>
    0x2707cc0: jmp    2707cc5
    0x2707cc2: xor    r15d,r15d
    0x2707cc5: mov    rax,r15
    0x2707cc8: add    rsp,0x10
    0x2707ccc: pop    rbx
    0x2707ccd: pop    r14
    0x2707ccf: pop    r15
    0x2707cd1: ret
    */
    xp2::unimplemented(0x2707c80);
}

// XP2 pending 0x27177d0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27177d0: push   r15
    0x27177d2: push   r14
    0x27177d4: push   rbx
    0x27177d5: sub    rsp,0x10
    0x27177d9: mov    rbx,rdi
    0x27177dc: call   1f8cc20 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21512, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27177e1: lea    r14,[rbx+0x20]
    0x27177e5: lea    rsi,[rip+0x6e443c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27177ec: mov    r15,rsp
    0x27177ef: mov    rdi,r15
    0x27177f2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27177f7: lea    rsi,[rsp+0x8]
    0x27177fc: mov    rdi,r14
    0x27177ff: mov    rdx,r15
    0x2717802: call   1e04d70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2717807: mov    QWORD PTR [rbx+0x48],0x0
    0x271780f: add    rsp,0x10
    0x2717813: pop    rbx
    0x2717814: pop    r14
    0x2717816: pop    r15
    0x2717818: ret
    0x2717819: mov    r14,rax
    0x271781c: mov    rdi,rbx
    0x271781f: call   1eac3c0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21512, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2717824: mov    rdi,r14
    0x2717827: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27177d0);
}

// XP2 pending 0x2717830
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2717830: push   rbx
    0x2717831: mov    rbx,rdi
    0x2717834: lea    rdi,[rbx+0x20]
    0x2717838: call   1e29aa0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x271783d: mov    rdi,rbx
    0x2717840: pop    rbx
    0x2717841: jmp    1eac3c0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21512, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2717830);
}

// XP2 pending 0x2717870
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::destroy() {
    /* XP2 assembly
    0x2717870: jmp    1eb5f70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::clear()@plt>
    */
    xp2::unimplemented(0x2717870);
}

// XP2 pending 0x2717880
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::size() const {
    /* XP2 assembly
    0x2717880: jmp    1eec800 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21512, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x2717880);
}

// XP2 pending 0x2717890
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::capacity() const {
    /* XP2 assembly
    0x2717890: jmp    1f32b60 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21512, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x2717890);
}

// XP2 pending 0x27178a0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::entry_size() const {
    /* XP2 assembly
    0x27178a0: mov    eax,0x540
    0x27178a5: ret
    */
    xp2::unimplemented(0x27178a0);
}

// XP2 pending 0x27178b0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::max_allocated() const {
    /* XP2 assembly
    0x27178b0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27178b3: ret
    */
    xp2::unimplemented(0x27178b0);
}

// XP2 pending 0x27178c0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::Alloc() {
    /* XP2 assembly
    0x27178c0: push   r14
    0x27178c2: push   rbx
    0x27178c3: push   rax
    0x27178c4: mov    rbx,rdi
    0x27178c7: call   1e55d30 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21512, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27178cc: mov    r14,rax
    0x27178cf: test   r14,r14
    0x27178d2: je     27178f9
    0x27178d4: lea    rdi,[rbx+0x20]
    0x27178d8: lea    rsi,[rbx+0x48]
    0x27178dc: call   1f7f600 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27178e1: mov    QWORD PTR [rax],r14
    0x27178e4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27178e8: lea    eax,[r14+0x1]
    0x27178ec: mov    DWORD PTR [rbx+0x48],eax
    0x27178ef: mov    rdi,rbx
    0x27178f2: call   1f62110 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::UpdateMaxAllocated()@plt>
    0x27178f7: jmp    27178ff
    0x27178f9: mov    r14d,0xffffffff
    0x27178ff: mov    eax,r14d
    0x2717902: add    rsp,0x8
    0x2717906: pop    rbx
    0x2717907: pop    r14
    0x2717909: ret
    */
    xp2::unimplemented(0x27178c0);
}

// XP2 pending 0x2717910
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2717910: push   rax
    0x2717911: mov    DWORD PTR [rsp+0x4],esi
    0x2717915: add    rdi,0x20
    0x2717919: lea    rsi,[rsp+0x4]
    0x271791e: call   1f1a420 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2717923: mov    rax,QWORD PTR [rax+0x8]
    0x2717927: pop    rcx
    0x2717928: ret
    */
    xp2::unimplemented(0x2717910);
}

// XP2 pending 0x2717940
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2717940: push   r14
    0x2717942: push   rbx
    0x2717943: push   rax
    0x2717944: mov    rbx,rdi
    0x2717947: mov    DWORD PTR [rsp+0x4],esi
    0x271794b: add    rbx,0x20
    0x271794f: lea    rsi,[rsp+0x4]
    0x2717954: mov    rdi,rbx
    0x2717957: call   1f6eac0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x271795c: mov    r14,rax
    0x271795f: mov    rdi,rbx
    0x2717962: call   1e9e4e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2717967: cmp    r14,rax
    0x271796a: setne  al
    0x271796d: add    rsp,0x8
    0x2717971: pop    rbx
    0x2717972: pop    r14
    0x2717974: ret
    */
    xp2::unimplemented(0x2717940);
}

// XP2 pending 0x27179d0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::clear() {
    /* XP2 assembly
    0x27179d0: push   r15
    0x27179d2: push   r14
    0x27179d4: push   r12
    0x27179d6: push   rbx
    0x27179d7: sub    rsp,0x38
    0x27179db: mov    r14,rdi
    0x27179de: call   1ed1810 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21512, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27179e3: lea    rbx,[r14+0x20]
    0x27179e7: mov    rdi,rbx
    0x27179ea: call   1e28820 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27179ef: lea    rsi,[rip+0x6e4232]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27179f6: mov    r15,rsp
    0x27179f9: mov    rdi,r15
    0x27179fc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2717a01: lea    r12,[rsp+0x10]
    0x2717a06: lea    rsi,[rsp+0x8]
    0x2717a0b: mov    rdi,r12
    0x2717a0e: mov    rdx,r15
    0x2717a11: call   1e04d70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2717a16: mov    rdi,rbx
    0x2717a19: mov    rsi,r12
    0x2717a1c: call   1f93860 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2717a21: lea    rdi,[rsp+0x10]
    0x2717a26: call   1e29aa0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2717a2b: mov    QWORD PTR [r14+0x48],0x0
    0x2717a33: add    rsp,0x38
    0x2717a37: pop    rbx
    0x2717a38: pop    r12
    0x2717a3a: pop    r14
    0x2717a3c: pop    r15
    0x2717a3e: ret
    0x2717a3f: mov    rbx,rax
    0x2717a42: lea    rdi,[rsp+0x10]
    0x2717a47: call   1e29aa0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2717a4c: mov    rdi,rbx
    0x2717a4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27179d0);
}

// XP2 pending 0x2717c70
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2717c70: push   rbx
    0x2717c71: mov    rbx,rdi
    0x2717c74: call   1ee5fe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::size() const@plt>
    0x2717c79: cmp    eax,DWORD PTR [rbx+0x4c]
    0x2717c7c: jbe    2717c81
    0x2717c7e: mov    DWORD PTR [rbx+0x4c],eax
    0x2717c81: pop    rbx
    0x2717c82: ret
    */
    xp2::unimplemented(0x2717c70);
}

// XP2 pending 0x2718f30
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2718f30: push   rbx
    0x2718f31: mov    rbx,rdi
    0x2718f34: call   1e23830 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::FindAndRemove(unsigned int)@plt>
    0x2718f39: test   rax,rax
    0x2718f3c: je     2718f4a
    0x2718f3e: mov    rdi,rbx
    0x2718f41: mov    rsi,rax
    0x2718f44: pop    rbx
    0x2718f45: jmp    1e12200 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21512, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*)@plt>
    0x2718f4a: pop    rbx
    0x2718f4b: ret
    */
    xp2::unimplemented(0x2718f30);
}

// XP2 pending 0x2718f50
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2718f50: push   rbp
    0x2718f51: push   rbx
    0x2718f52: push   rax
    0x2718f53: mov    ebp,esi
    0x2718f55: mov    rbx,rdi
    0x2718f58: call   1ee5fe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::size() const@plt>
    0x2718f5d: test   eax,eax
    0x2718f5f: je     2718f68
    0x2718f61: add    rsp,0x8
    0x2718f65: pop    rbx
    0x2718f66: pop    rbp
    0x2718f67: ret
    0x2718f68: mov    rdi,rbx
    0x2718f6b: add    rsp,0x8
    0x2718f6f: test   ebp,ebp
    0x2718f71: je     2718f7a
    0x2718f73: pop    rbx
    0x2718f74: pop    rbp
    0x2718f75: jmp    1f9b080 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::capacity() const@plt>
    0x2718f7a: pop    rbx
    0x2718f7b: pop    rbp
    0x2718f7c: jmp    1f4a910 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::destroy()@plt>
    */
    xp2::unimplemented(0x2718f50);
}

// XP2 pending 0x2718f90
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2718f90: push   r15
    0x2718f92: push   r14
    0x2718f94: push   rbx
    0x2718f95: sub    rsp,0x10
    0x2718f99: mov    rbx,rdi
    0x2718f9c: mov    DWORD PTR [rsp+0xc],esi
    0x2718fa0: add    rbx,0x20
    0x2718fa4: lea    rsi,[rsp+0xc]
    0x2718fa9: mov    rdi,rbx
    0x2718fac: call   1f1a420 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2718fb1: mov    r14,rax
    0x2718fb4: mov    rdi,rbx
    0x2718fb7: call   1e32f80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x2718fbc: cmp    r14,rax
    0x2718fbf: je     2718fd2
    0x2718fc1: mov    r15,QWORD PTR [r14+0x8]
    0x2718fc5: mov    rdi,rbx
    0x2718fc8: mov    rsi,r14
    0x2718fcb: call   1edad00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>*>*)@plt>
    0x2718fd0: jmp    2718fd5
    0x2718fd2: xor    r15d,r15d
    0x2718fd5: mov    rax,r15
    0x2718fd8: add    rsp,0x10
    0x2718fdc: pop    rbx
    0x2718fdd: pop    r14
    0x2718fdf: pop    r15
    0x2718fe1: ret
    */
    xp2::unimplemented(0x2718f90);
}

// XP2 pending 0x270c500
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x270c500: push   r15
    0x270c502: push   r14
    0x270c504: push   rbx
    0x270c505: sub    rsp,0x10
    0x270c509: mov    rbx,rdi
    0x270c50c: call   1fa87c0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x270c511: lea    r14,[rbx+0x20]
    0x270c515: lea    rsi,[rip+0x6ef70c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x270c51c: mov    r15,rsp
    0x270c51f: mov    rdi,r15
    0x270c522: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x270c527: lea    rsi,[rsp+0x8]
    0x270c52c: mov    rdi,r14
    0x270c52f: mov    rdx,r15
    0x270c532: call   1e14f70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x270c537: mov    QWORD PTR [rbx+0x48],0x0
    0x270c53f: add    rsp,0x10
    0x270c543: pop    rbx
    0x270c544: pop    r14
    0x270c546: pop    r15
    0x270c548: ret
    0x270c549: mov    r14,rax
    0x270c54c: mov    rdi,rbx
    0x270c54f: call   1f2f880 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x270c554: mov    rdi,r14
    0x270c557: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x270c500);
}

// XP2 pending 0x270c560
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x270c560: push   rbx
    0x270c561: mov    rbx,rdi
    0x270c564: lea    rdi,[rbx+0x20]
    0x270c568: call   1ea1f00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x270c56d: mov    rdi,rbx
    0x270c570: pop    rbx
    0x270c571: jmp    1f2f880 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x270c560);
}

// XP2 pending 0x270c5a0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::destroy() {
    /* XP2 assembly
    0x270c5a0: jmp    1e9ffe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::clear()@plt>
    */
    xp2::unimplemented(0x270c5a0);
}

// XP2 pending 0x270c5b0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::size() const {
    /* XP2 assembly
    0x270c5b0: jmp    1edf870 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x270c5b0);
}

// XP2 pending 0x270c5c0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::capacity() const {
    /* XP2 assembly
    0x270c5c0: jmp    1f11d90 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x270c5c0);
}

// XP2 pending 0x270c5d0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::entry_size() const {
    /* XP2 assembly
    0x270c5d0: mov    eax,0x380
    0x270c5d5: ret
    */
    xp2::unimplemented(0x270c5d0);
}

// XP2 pending 0x270c5e0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::max_allocated() const {
    /* XP2 assembly
    0x270c5e0: mov    eax,DWORD PTR [rdi+0x4c]
    0x270c5e3: ret
    */
    xp2::unimplemented(0x270c5e0);
}

// XP2 pending 0x270c5f0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::Alloc() {
    /* XP2 assembly
    0x270c5f0: push   r14
    0x270c5f2: push   rbx
    0x270c5f3: push   rax
    0x270c5f4: mov    rbx,rdi
    0x270c5f7: call   1f30850 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x270c5fc: mov    r14,rax
    0x270c5ff: test   r14,r14
    0x270c602: je     270c629
    0x270c604: lea    rdi,[rbx+0x20]
    0x270c608: lea    rsi,[rbx+0x48]
    0x270c60c: call   1e2f890 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x270c611: mov    QWORD PTR [rax],r14
    0x270c614: mov    r14d,DWORD PTR [rbx+0x48]
    0x270c618: lea    eax,[r14+0x1]
    0x270c61c: mov    DWORD PTR [rbx+0x48],eax
    0x270c61f: mov    rdi,rbx
    0x270c622: call   1f77010 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::UpdateMaxAllocated()@plt>
    0x270c627: jmp    270c62f
    0x270c629: mov    r14d,0xffffffff
    0x270c62f: mov    eax,r14d
    0x270c632: add    rsp,0x8
    0x270c636: pop    rbx
    0x270c637: pop    r14
    0x270c639: ret
    */
    xp2::unimplemented(0x270c5f0);
}

// XP2 pending 0x270c640
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x270c640: push   rax
    0x270c641: mov    DWORD PTR [rsp+0x4],esi
    0x270c645: add    rdi,0x20
    0x270c649: lea    rsi,[rsp+0x4]
    0x270c64e: call   1f305a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x270c653: mov    rax,QWORD PTR [rax+0x8]
    0x270c657: pop    rcx
    0x270c658: ret
    */
    xp2::unimplemented(0x270c640);
}

// XP2 pending 0x270c660
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x270c660: push   r14
    0x270c662: push   rbx
    0x270c663: push   rax
    0x270c664: mov    rbx,rdi
    0x270c667: mov    DWORD PTR [rsp+0x4],esi
    0x270c66b: add    rbx,0x20
    0x270c66f: lea    rsi,[rsp+0x4]
    0x270c674: mov    rdi,rbx
    0x270c677: call   1e9d680 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x270c67c: mov    r14,rax
    0x270c67f: mov    rdi,rbx
    0x270c682: call   1ee4680 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x270c687: cmp    r14,rax
    0x270c68a: setne  al
    0x270c68d: add    rsp,0x8
    0x270c691: pop    rbx
    0x270c692: pop    r14
    0x270c694: ret
    */
    xp2::unimplemented(0x270c660);
}

// XP2 pending 0x270c6f0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::clear() {
    /* XP2 assembly
    0x270c6f0: push   r15
    0x270c6f2: push   r14
    0x270c6f4: push   r12
    0x270c6f6: push   rbx
    0x270c6f7: sub    rsp,0x38
    0x270c6fb: mov    r14,rdi
    0x270c6fe: call   1edf9a0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x270c703: lea    rbx,[r14+0x20]
    0x270c707: mov    rdi,rbx
    0x270c70a: call   1e81db0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x270c70f: lea    rsi,[rip+0x6ef512]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x270c716: mov    r15,rsp
    0x270c719: mov    rdi,r15
    0x270c71c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x270c721: lea    r12,[rsp+0x10]
    0x270c726: lea    rsi,[rsp+0x8]
    0x270c72b: mov    rdi,r12
    0x270c72e: mov    rdx,r15
    0x270c731: call   1e14f70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x270c736: mov    rdi,rbx
    0x270c739: mov    rsi,r12
    0x270c73c: call   1f13070 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x270c741: lea    rdi,[rsp+0x10]
    0x270c746: call   1ea1f00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x270c74b: mov    QWORD PTR [r14+0x48],0x0
    0x270c753: add    rsp,0x38
    0x270c757: pop    rbx
    0x270c758: pop    r12
    0x270c75a: pop    r14
    0x270c75c: pop    r15
    0x270c75e: ret
    0x270c75f: mov    rbx,rax
    0x270c762: lea    rdi,[rsp+0x10]
    0x270c767: call   1ea1f00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x270c76c: mov    rdi,rbx
    0x270c76f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x270c6f0);
}

// XP2 pending 0x270c980
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x270c980: push   rbx
    0x270c981: mov    rbx,rdi
    0x270c984: call   1fb7fe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::size() const@plt>
    0x270c989: cmp    eax,DWORD PTR [rbx+0x4c]
    0x270c98c: jbe    270c991
    0x270c98e: mov    DWORD PTR [rbx+0x4c],eax
    0x270c991: pop    rbx
    0x270c992: ret
    */
    xp2::unimplemented(0x270c980);
}

// XP2 pending 0x270d2d0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x270d2d0: push   rbx
    0x270d2d1: mov    rbx,rdi
    0x270d2d4: call   1e64990 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::FindAndRemove(unsigned int)@plt>
    0x270d2d9: test   rax,rax
    0x270d2dc: je     270d2ea
    0x270d2de: mov    rdi,rbx
    0x270d2e1: mov    rsi,rax
    0x270d2e4: pop    rbx
    0x270d2e5: jmp    1ea4860 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*)@plt>
    0x270d2ea: pop    rbx
    0x270d2eb: ret
    */
    xp2::unimplemented(0x270d2d0);
}

// XP2 pending 0x270d2f0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x270d2f0: push   rbp
    0x270d2f1: push   rbx
    0x270d2f2: push   rax
    0x270d2f3: mov    ebp,esi
    0x270d2f5: mov    rbx,rdi
    0x270d2f8: call   1fb7fe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::size() const@plt>
    0x270d2fd: test   eax,eax
    0x270d2ff: je     270d308
    0x270d301: add    rsp,0x8
    0x270d305: pop    rbx
    0x270d306: pop    rbp
    0x270d307: ret
    0x270d308: mov    rdi,rbx
    0x270d30b: add    rsp,0x8
    0x270d30f: test   ebp,ebp
    0x270d311: je     270d31a
    0x270d313: pop    rbx
    0x270d314: pop    rbp
    0x270d315: jmp    1ed7120 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::capacity() const@plt>
    0x270d31a: pop    rbx
    0x270d31b: pop    rbp
    0x270d31c: jmp    1f3bfe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::destroy()@plt>
    */
    xp2::unimplemented(0x270d2f0);
}

// XP2 pending 0x270d330
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x270d330: push   r15
    0x270d332: push   r14
    0x270d334: push   rbx
    0x270d335: sub    rsp,0x10
    0x270d339: mov    rbx,rdi
    0x270d33c: mov    DWORD PTR [rsp+0xc],esi
    0x270d340: add    rbx,0x20
    0x270d344: lea    rsi,[rsp+0xc]
    0x270d349: mov    rdi,rbx
    0x270d34c: call   1f305a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x270d351: mov    r14,rax
    0x270d354: mov    rdi,rbx
    0x270d357: call   1eb78b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x270d35c: cmp    r14,rax
    0x270d35f: je     270d372
    0x270d361: mov    r15,QWORD PTR [r14+0x8]
    0x270d365: mov    rdi,rbx
    0x270d368: mov    rsi,r14
    0x270d36b: call   1f30210 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>*>*)@plt>
    0x270d370: jmp    270d375
    0x270d372: xor    r15d,r15d
    0x270d375: mov    rax,r15
    0x270d378: add    rsp,0x10
    0x270d37c: pop    rbx
    0x270d37d: pop    r14
    0x270d37f: pop    r15
    0x270d381: ret
    */
    xp2::unimplemented(0x270d330);
}

// XP2 pending 0x270ecc0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x270ecc0: push   r15
    0x270ecc2: push   r14
    0x270ecc4: push   rbx
    0x270ecc5: sub    rsp,0x10
    0x270ecc9: mov    rbx,rdi
    0x270eccc: call   1e589a0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x270ecd1: lea    r14,[rbx+0x20]
    0x270ecd5: lea    rsi,[rip+0x6ecf4c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x270ecdc: mov    r15,rsp
    0x270ecdf: mov    rdi,r15
    0x270ece2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x270ece7: lea    rsi,[rsp+0x8]
    0x270ecec: mov    rdi,r14
    0x270ecef: mov    rdx,r15
    0x270ecf2: call   1e8f090 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x270ecf7: mov    QWORD PTR [rbx+0x48],0x0
    0x270ecff: add    rsp,0x10
    0x270ed03: pop    rbx
    0x270ed04: pop    r14
    0x270ed06: pop    r15
    0x270ed08: ret
    0x270ed09: mov    r14,rax
    0x270ed0c: mov    rdi,rbx
    0x270ed0f: call   1e9f270 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x270ed14: mov    rdi,r14
    0x270ed17: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x270ecc0);
}

// XP2 pending 0x270ed20
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x270ed20: push   rbx
    0x270ed21: mov    rbx,rdi
    0x270ed24: lea    rdi,[rbx+0x20]
    0x270ed28: call   1e46270 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x270ed2d: mov    rdi,rbx
    0x270ed30: pop    rbx
    0x270ed31: jmp    1e9f270 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x270ed20);
}

// XP2 pending 0x270ed60
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::destroy() {
    /* XP2 assembly
    0x270ed60: jmp    1e687f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::clear()@plt>
    */
    xp2::unimplemented(0x270ed60);
}

// XP2 pending 0x270ed70
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::size() const {
    /* XP2 assembly
    0x270ed70: jmp    1e35120 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x270ed70);
}

// XP2 pending 0x270ed80
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::capacity() const {
    /* XP2 assembly
    0x270ed80: jmp    1e38cb0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x270ed80);
}

// XP2 pending 0x270ed90
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::entry_size() const {
    /* XP2 assembly
    0x270ed90: mov    eax,0x50
    0x270ed95: ret
    */
    xp2::unimplemented(0x270ed90);
}

// XP2 pending 0x270eda0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::max_allocated() const {
    /* XP2 assembly
    0x270eda0: mov    eax,DWORD PTR [rdi+0x4c]
    0x270eda3: ret
    */
    xp2::unimplemented(0x270eda0);
}

// XP2 pending 0x270edb0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::Alloc() {
    /* XP2 assembly
    0x270edb0: push   r14
    0x270edb2: push   rbx
    0x270edb3: push   rax
    0x270edb4: mov    rbx,rdi
    0x270edb7: call   1f7da70 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x270edbc: mov    r14,rax
    0x270edbf: test   r14,r14
    0x270edc2: je     270ede9
    0x270edc4: lea    rdi,[rbx+0x20]
    0x270edc8: lea    rsi,[rbx+0x48]
    0x270edcc: call   1f1a590 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x270edd1: mov    QWORD PTR [rax],r14
    0x270edd4: mov    r14d,DWORD PTR [rbx+0x48]
    0x270edd8: lea    eax,[r14+0x1]
    0x270eddc: mov    DWORD PTR [rbx+0x48],eax
    0x270eddf: mov    rdi,rbx
    0x270ede2: call   1e6bab0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::UpdateMaxAllocated()@plt>
    0x270ede7: jmp    270edef
    0x270ede9: mov    r14d,0xffffffff
    0x270edef: mov    eax,r14d
    0x270edf2: add    rsp,0x8
    0x270edf6: pop    rbx
    0x270edf7: pop    r14
    0x270edf9: ret
    */
    xp2::unimplemented(0x270edb0);
}

// XP2 pending 0x270ee00
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x270ee00: push   rax
    0x270ee01: mov    DWORD PTR [rsp+0x4],esi
    0x270ee05: add    rdi,0x20
    0x270ee09: lea    rsi,[rsp+0x4]
    0x270ee0e: call   1e41e40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x270ee13: mov    rax,QWORD PTR [rax+0x8]
    0x270ee17: pop    rcx
    0x270ee18: ret
    */
    xp2::unimplemented(0x270ee00);
}

// XP2 pending 0x270ee20
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x270ee20: push   r14
    0x270ee22: push   rbx
    0x270ee23: push   rax
    0x270ee24: mov    rbx,rdi
    0x270ee27: mov    DWORD PTR [rsp+0x4],esi
    0x270ee2b: add    rbx,0x20
    0x270ee2f: lea    rsi,[rsp+0x4]
    0x270ee34: mov    rdi,rbx
    0x270ee37: call   1e77550 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x270ee3c: mov    r14,rax
    0x270ee3f: mov    rdi,rbx
    0x270ee42: call   1eb1ce0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x270ee47: cmp    r14,rax
    0x270ee4a: setne  al
    0x270ee4d: add    rsp,0x8
    0x270ee51: pop    rbx
    0x270ee52: pop    r14
    0x270ee54: ret
    */
    xp2::unimplemented(0x270ee20);
}

// XP2 pending 0x270eeb0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::clear() {
    /* XP2 assembly
    0x270eeb0: push   r15
    0x270eeb2: push   r14
    0x270eeb4: push   r12
    0x270eeb6: push   rbx
    0x270eeb7: sub    rsp,0x38
    0x270eebb: mov    r14,rdi
    0x270eebe: call   1eff360 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x270eec3: lea    rbx,[r14+0x20]
    0x270eec7: mov    rdi,rbx
    0x270eeca: call   1e98d20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x270eecf: lea    rsi,[rip+0x6ecd52]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x270eed6: mov    r15,rsp
    0x270eed9: mov    rdi,r15
    0x270eedc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x270eee1: lea    r12,[rsp+0x10]
    0x270eee6: lea    rsi,[rsp+0x8]
    0x270eeeb: mov    rdi,r12
    0x270eeee: mov    rdx,r15
    0x270eef1: call   1e8f090 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x270eef6: mov    rdi,rbx
    0x270eef9: mov    rsi,r12
    0x270eefc: call   1e22740 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x270ef01: lea    rdi,[rsp+0x10]
    0x270ef06: call   1e46270 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x270ef0b: mov    QWORD PTR [r14+0x48],0x0
    0x270ef13: add    rsp,0x38
    0x270ef17: pop    rbx
    0x270ef18: pop    r12
    0x270ef1a: pop    r14
    0x270ef1c: pop    r15
    0x270ef1e: ret
    0x270ef1f: mov    rbx,rax
    0x270ef22: lea    rdi,[rsp+0x10]
    0x270ef27: call   1e46270 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x270ef2c: mov    rdi,rbx
    0x270ef2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x270eeb0);
}

// XP2 pending 0x270f140
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x270f140: push   rbx
    0x270f141: mov    rbx,rdi
    0x270f144: call   1edab30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::size() const@plt>
    0x270f149: cmp    eax,DWORD PTR [rbx+0x4c]
    0x270f14c: jbe    270f151
    0x270f14e: mov    DWORD PTR [rbx+0x4c],eax
    0x270f151: pop    rbx
    0x270f152: ret
    */
    xp2::unimplemented(0x270f140);
}

// XP2 pending 0x270fa90
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x270fa90: push   rbx
    0x270fa91: mov    rbx,rdi
    0x270fa94: call   1e72d90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::FindAndRemove(unsigned int)@plt>
    0x270fa99: test   rax,rax
    0x270fa9c: je     270faaa
    0x270fa9e: mov    rdi,rbx
    0x270faa1: mov    rsi,rax
    0x270faa4: pop    rbx
    0x270faa5: jmp    1ebc4f0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*)@plt>
    0x270faaa: pop    rbx
    0x270faab: ret
    */
    xp2::unimplemented(0x270fa90);
}

// XP2 pending 0x270fab0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x270fab0: push   rbp
    0x270fab1: push   rbx
    0x270fab2: push   rax
    0x270fab3: mov    ebp,esi
    0x270fab5: mov    rbx,rdi
    0x270fab8: call   1edab30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::size() const@plt>
    0x270fabd: test   eax,eax
    0x270fabf: je     270fac8
    0x270fac1: add    rsp,0x8
    0x270fac5: pop    rbx
    0x270fac6: pop    rbp
    0x270fac7: ret
    0x270fac8: mov    rdi,rbx
    0x270facb: add    rsp,0x8
    0x270facf: test   ebp,ebp
    0x270fad1: je     270fada
    0x270fad3: pop    rbx
    0x270fad4: pop    rbp
    0x270fad5: jmp    1eb4750 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::capacity() const@plt>
    0x270fada: pop    rbx
    0x270fadb: pop    rbp
    0x270fadc: jmp    1f67090 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::destroy()@plt>
    */
    xp2::unimplemented(0x270fab0);
}

// XP2 pending 0x270faf0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x270faf0: push   r15
    0x270faf2: push   r14
    0x270faf4: push   rbx
    0x270faf5: sub    rsp,0x10
    0x270faf9: mov    rbx,rdi
    0x270fafc: mov    DWORD PTR [rsp+0xc],esi
    0x270fb00: add    rbx,0x20
    0x270fb04: lea    rsi,[rsp+0xc]
    0x270fb09: mov    rdi,rbx
    0x270fb0c: call   1e41e40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x270fb11: mov    r14,rax
    0x270fb14: mov    rdi,rbx
    0x270fb17: call   1e2d800 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x270fb1c: cmp    r14,rax
    0x270fb1f: je     270fb32
    0x270fb21: mov    r15,QWORD PTR [r14+0x8]
    0x270fb25: mov    rdi,rbx
    0x270fb28: mov    rsi,r14
    0x270fb2b: call   1f97010 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>*>*)@plt>
    0x270fb30: jmp    270fb35
    0x270fb32: xor    r15d,r15d
    0x270fb35: mov    rax,r15
    0x270fb38: add    rsp,0x10
    0x270fb3c: pop    rbx
    0x270fb3d: pop    r14
    0x270fb3f: pop    r15
    0x270fb41: ret
    */
    xp2::unimplemented(0x270faf0);
}

// XP2 pending 0x2710af0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2710af0: push   r15
    0x2710af2: push   r14
    0x2710af4: push   rbx
    0x2710af5: sub    rsp,0x10
    0x2710af9: mov    rbx,rdi
    0x2710afc: call   1ed2970 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x2710b01: lea    r14,[rbx+0x20]
    0x2710b05: lea    rsi,[rip+0x6eb11c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2710b0c: mov    r15,rsp
    0x2710b0f: mov    rdi,r15
    0x2710b12: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2710b17: lea    rsi,[rsp+0x8]
    0x2710b1c: mov    rdi,r14
    0x2710b1f: mov    rdx,r15
    0x2710b22: call   1f9eba0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2710b27: mov    QWORD PTR [rbx+0x48],0x0
    0x2710b2f: add    rsp,0x10
    0x2710b33: pop    rbx
    0x2710b34: pop    r14
    0x2710b36: pop    r15
    0x2710b38: ret
    0x2710b39: mov    r14,rax
    0x2710b3c: mov    rdi,rbx
    0x2710b3f: call   1ec0800 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2710b44: mov    rdi,r14
    0x2710b47: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2710af0);
}

// XP2 pending 0x2710b50
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2710b50: push   rbx
    0x2710b51: mov    rbx,rdi
    0x2710b54: lea    rdi,[rbx+0x20]
    0x2710b58: call   1ed6b50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2710b5d: mov    rdi,rbx
    0x2710b60: pop    rbx
    0x2710b61: jmp    1ec0800 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2710b50);
}

// XP2 pending 0x2710b90
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::destroy() {
    /* XP2 assembly
    0x2710b90: jmp    1ed5850 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::clear()@plt>
    */
    xp2::unimplemented(0x2710b90);
}

// XP2 pending 0x2710ba0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::size() const {
    /* XP2 assembly
    0x2710ba0: jmp    1e1b2d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x2710ba0);
}

// XP2 pending 0x2710bb0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::capacity() const {
    /* XP2 assembly
    0x2710bb0: jmp    1f9b290 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x2710bb0);
}

// XP2 pending 0x2710bc0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::entry_size() const {
    /* XP2 assembly
    0x2710bc0: mov    eax,0x78
    0x2710bc5: ret
    */
    xp2::unimplemented(0x2710bc0);
}

// XP2 pending 0x2710bd0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::max_allocated() const {
    /* XP2 assembly
    0x2710bd0: mov    eax,DWORD PTR [rdi+0x4c]
    0x2710bd3: ret
    */
    xp2::unimplemented(0x2710bd0);
}

// XP2 pending 0x2710be0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::Alloc() {
    /* XP2 assembly
    0x2710be0: push   r14
    0x2710be2: push   rbx
    0x2710be3: push   rax
    0x2710be4: mov    rbx,rdi
    0x2710be7: call   1fa9a70 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x2710bec: mov    r14,rax
    0x2710bef: test   r14,r14
    0x2710bf2: je     2710c19
    0x2710bf4: lea    rdi,[rbx+0x20]
    0x2710bf8: lea    rsi,[rbx+0x48]
    0x2710bfc: call   1e652d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2710c01: mov    QWORD PTR [rax],r14
    0x2710c04: mov    r14d,DWORD PTR [rbx+0x48]
    0x2710c08: lea    eax,[r14+0x1]
    0x2710c0c: mov    DWORD PTR [rbx+0x48],eax
    0x2710c0f: mov    rdi,rbx
    0x2710c12: call   1f17b20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::UpdateMaxAllocated()@plt>
    0x2710c17: jmp    2710c1f
    0x2710c19: mov    r14d,0xffffffff
    0x2710c1f: mov    eax,r14d
    0x2710c22: add    rsp,0x8
    0x2710c26: pop    rbx
    0x2710c27: pop    r14
    0x2710c29: ret
    */
    xp2::unimplemented(0x2710be0);
}

// XP2 pending 0x2710c30
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2710c30: push   rax
    0x2710c31: mov    DWORD PTR [rsp+0x4],esi
    0x2710c35: add    rdi,0x20
    0x2710c39: lea    rsi,[rsp+0x4]
    0x2710c3e: call   1ec9350 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2710c43: mov    rax,QWORD PTR [rax+0x8]
    0x2710c47: pop    rcx
    0x2710c48: ret
    */
    xp2::unimplemented(0x2710c30);
}

// XP2 pending 0x2710c50
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2710c50: push   r14
    0x2710c52: push   rbx
    0x2710c53: push   rax
    0x2710c54: mov    rbx,rdi
    0x2710c57: mov    DWORD PTR [rsp+0x4],esi
    0x2710c5b: add    rbx,0x20
    0x2710c5f: lea    rsi,[rsp+0x4]
    0x2710c64: mov    rdi,rbx
    0x2710c67: call   1e67c20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x2710c6c: mov    r14,rax
    0x2710c6f: mov    rdi,rbx
    0x2710c72: call   1f3bb40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2710c77: cmp    r14,rax
    0x2710c7a: setne  al
    0x2710c7d: add    rsp,0x8
    0x2710c81: pop    rbx
    0x2710c82: pop    r14
    0x2710c84: ret
    */
    xp2::unimplemented(0x2710c50);
}

// XP2 pending 0x2710ce0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::clear() {
    /* XP2 assembly
    0x2710ce0: push   r15
    0x2710ce2: push   r14
    0x2710ce4: push   r12
    0x2710ce6: push   rbx
    0x2710ce7: sub    rsp,0x38
    0x2710ceb: mov    r14,rdi
    0x2710cee: call   1fa9590 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2710cf3: lea    rbx,[r14+0x20]
    0x2710cf7: mov    rdi,rbx
    0x2710cfa: call   1e685f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x2710cff: lea    rsi,[rip+0x6eaf22]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2710d06: mov    r15,rsp
    0x2710d09: mov    rdi,r15
    0x2710d0c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2710d11: lea    r12,[rsp+0x10]
    0x2710d16: lea    rsi,[rsp+0x8]
    0x2710d1b: mov    rdi,r12
    0x2710d1e: mov    rdx,r15
    0x2710d21: call   1f9eba0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2710d26: mov    rdi,rbx
    0x2710d29: mov    rsi,r12
    0x2710d2c: call   1ef3bb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2710d31: lea    rdi,[rsp+0x10]
    0x2710d36: call   1ed6b50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2710d3b: mov    QWORD PTR [r14+0x48],0x0
    0x2710d43: add    rsp,0x38
    0x2710d47: pop    rbx
    0x2710d48: pop    r12
    0x2710d4a: pop    r14
    0x2710d4c: pop    r15
    0x2710d4e: ret
    0x2710d4f: mov    rbx,rax
    0x2710d52: lea    rdi,[rsp+0x10]
    0x2710d57: call   1ed6b50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2710d5c: mov    rdi,rbx
    0x2710d5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2710ce0);
}

// XP2 pending 0x2710f70
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2710f70: push   rbx
    0x2710f71: mov    rbx,rdi
    0x2710f74: call   1f76b10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::size() const@plt>
    0x2710f79: cmp    eax,DWORD PTR [rbx+0x4c]
    0x2710f7c: jbe    2710f81
    0x2710f7e: mov    DWORD PTR [rbx+0x4c],eax
    0x2710f81: pop    rbx
    0x2710f82: ret
    */
    xp2::unimplemented(0x2710f70);
}

// XP2 pending 0x27118c0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27118c0: push   rbx
    0x27118c1: mov    rbx,rdi
    0x27118c4: call   1e96d00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::FindAndRemove(unsigned int)@plt>
    0x27118c9: test   rax,rax
    0x27118cc: je     27118da
    0x27118ce: mov    rdi,rbx
    0x27118d1: mov    rsi,rax
    0x27118d4: pop    rbx
    0x27118d5: jmp    1f24260 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*)@plt>
    0x27118da: pop    rbx
    0x27118db: ret
    */
    xp2::unimplemented(0x27118c0);
}

// XP2 pending 0x27118e0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27118e0: push   rbp
    0x27118e1: push   rbx
    0x27118e2: push   rax
    0x27118e3: mov    ebp,esi
    0x27118e5: mov    rbx,rdi
    0x27118e8: call   1f76b10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::size() const@plt>
    0x27118ed: test   eax,eax
    0x27118ef: je     27118f8
    0x27118f1: add    rsp,0x8
    0x27118f5: pop    rbx
    0x27118f6: pop    rbp
    0x27118f7: ret
    0x27118f8: mov    rdi,rbx
    0x27118fb: add    rsp,0x8
    0x27118ff: test   ebp,ebp
    0x2711901: je     271190a
    0x2711903: pop    rbx
    0x2711904: pop    rbp
    0x2711905: jmp    1e91640 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::capacity() const@plt>
    0x271190a: pop    rbx
    0x271190b: pop    rbp
    0x271190c: jmp    1f81a30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::destroy()@plt>
    */
    xp2::unimplemented(0x27118e0);
}

// XP2 pending 0x2711920
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2711920: push   r15
    0x2711922: push   r14
    0x2711924: push   rbx
    0x2711925: sub    rsp,0x10
    0x2711929: mov    rbx,rdi
    0x271192c: mov    DWORD PTR [rsp+0xc],esi
    0x2711930: add    rbx,0x20
    0x2711934: lea    rsi,[rsp+0xc]
    0x2711939: mov    rdi,rbx
    0x271193c: call   1ec9350 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2711941: mov    r14,rax
    0x2711944: mov    rdi,rbx
    0x2711947: call   1e9dc00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x271194c: cmp    r14,rax
    0x271194f: je     2711962
    0x2711951: mov    r15,QWORD PTR [r14+0x8]
    0x2711955: mov    rdi,rbx
    0x2711958: mov    rsi,r14
    0x271195b: call   1faede0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>*>*)@plt>
    0x2711960: jmp    2711965
    0x2711962: xor    r15d,r15d
    0x2711965: mov    rax,r15
    0x2711968: add    rsp,0x10
    0x271196c: pop    rbx
    0x271196d: pop    r14
    0x271196f: pop    r15
    0x2711971: ret
    */
    xp2::unimplemented(0x2711920);
}

// XP2 pending 0x27263c0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27263c0: push   r15
    0x27263c2: push   r14
    0x27263c4: push   rbx
    0x27263c5: sub    rsp,0x10
    0x27263c9: mov    rbx,rdi
    0x27263cc: call   1f7b7c0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27263d1: lea    r14,[rbx+0x20]
    0x27263d5: lea    rsi,[rip+0x6d584c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27263dc: mov    r15,rsp
    0x27263df: mov    rdi,r15
    0x27263e2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27263e7: lea    rsi,[rsp+0x8]
    0x27263ec: mov    rdi,r14
    0x27263ef: mov    rdx,r15
    0x27263f2: call   1f89830 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27263f7: mov    QWORD PTR [rbx+0x48],0x0
    0x27263ff: add    rsp,0x10
    0x2726403: pop    rbx
    0x2726404: pop    r14
    0x2726406: pop    r15
    0x2726408: ret
    0x2726409: mov    r14,rax
    0x272640c: mov    rdi,rbx
    0x272640f: call   1f063c0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2726414: mov    rdi,r14
    0x2726417: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27263c0);
}

// XP2 pending 0x2726420
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2726420: push   rbx
    0x2726421: mov    rbx,rdi
    0x2726424: lea    rdi,[rbx+0x20]
    0x2726428: call   1e9f2d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x272642d: mov    rdi,rbx
    0x2726430: pop    rbx
    0x2726431: jmp    1f063c0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2726420);
}

// XP2 pending 0x2726460
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::destroy() {
    /* XP2 assembly
    0x2726460: jmp    1f031e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::clear()@plt>
    */
    xp2::unimplemented(0x2726460);
}

// XP2 pending 0x2726470
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::size() const {
    /* XP2 assembly
    0x2726470: jmp    1ed0380 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x2726470);
}

// XP2 pending 0x2726480
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::capacity() const {
    /* XP2 assembly
    0x2726480: jmp    1e09ff0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x2726480);
}

// XP2 pending 0x2726490
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::entry_size() const {
    /* XP2 assembly
    0x2726490: mov    eax,0x68
    0x2726495: ret
    */
    xp2::unimplemented(0x2726490);
}

// XP2 pending 0x27264a0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::max_allocated() const {
    /* XP2 assembly
    0x27264a0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27264a3: ret
    */
    xp2::unimplemented(0x27264a0);
}

// XP2 pending 0x27264d0
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>"> && x) {
    /* XP2 assembly
    0x27264d0: push   r14
    0x27264d2: push   rbx
    0x27264d3: push   rax
    0x27264d4: mov    rbx,rdi
    0x27264d7: call   1f3ffd0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>&&)@plt>
    0x27264dc: mov    r14,rax
    0x27264df: test   r14,r14
    0x27264e2: je     2726509
    0x27264e4: lea    rdi,[rbx+0x20]
    0x27264e8: lea    rsi,[rbx+0x48]
    0x27264ec: call   1f01830 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27264f1: mov    QWORD PTR [rax],r14
    0x27264f4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27264f8: lea    eax,[r14+0x1]
    0x27264fc: mov    DWORD PTR [rbx+0x48],eax
    0x27264ff: mov    rdi,rbx
    0x2726502: call   1fb1c50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::UpdateMaxAllocated()@plt>
    0x2726507: jmp    272650f
    0x2726509: mov    r14d,0xffffffff
    0x272650f: mov    eax,r14d
    0x2726512: add    rsp,0x8
    0x2726516: pop    rbx
    0x2726517: pop    r14
    0x2726519: ret
    */
    xp2::unimplemented(0x27264d0);
}

// XP2 pending 0x2726550
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2726550: push   r14
    0x2726552: push   rbx
    0x2726553: push   rax
    0x2726554: mov    rbx,rdi
    0x2726557: mov    DWORD PTR [rsp+0x4],esi
    0x272655b: add    rbx,0x20
    0x272655f: lea    rsi,[rsp+0x4]
    0x2726564: mov    rdi,rbx
    0x2726567: call   1ec7620 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x272656c: mov    r14,rax
    0x272656f: mov    rdi,rbx
    0x2726572: call   1e994a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2726577: cmp    r14,rax
    0x272657a: setne  al
    0x272657d: add    rsp,0x8
    0x2726581: pop    rbx
    0x2726582: pop    r14
    0x2726584: ret
    */
    xp2::unimplemented(0x2726550);
}

// XP2 pending 0x2726590
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2726590: push   rax
    0x2726591: mov    DWORD PTR [rsp+0x4],esi
    0x2726595: add    rdi,0x20
    0x2726599: lea    rsi,[rsp+0x4]
    0x272659e: call   1f5b070 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27265a3: mov    rax,QWORD PTR [rax+0x8]
    0x27265a7: pop    rcx
    0x27265a8: ret
    */
    xp2::unimplemented(0x2726590);
}

// XP2 pending 0x2726610
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::clear() {
    /* XP2 assembly
    0x2726610: push   r15
    0x2726612: push   r14
    0x2726614: push   r12
    0x2726616: push   rbx
    0x2726617: sub    rsp,0x38
    0x272661b: mov    r14,rdi
    0x272661e: call   1f03890 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2726623: lea    rbx,[r14+0x20]
    0x2726627: mov    rdi,rbx
    0x272662a: call   1f88db0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x272662f: lea    rsi,[rip+0x6d55f2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2726636: mov    r15,rsp
    0x2726639: mov    rdi,r15
    0x272663c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2726641: lea    r12,[rsp+0x10]
    0x2726646: lea    rsi,[rsp+0x8]
    0x272664b: mov    rdi,r12
    0x272664e: mov    rdx,r15
    0x2726651: call   1f89830 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2726656: mov    rdi,rbx
    0x2726659: mov    rsi,r12
    0x272665c: call   1f107a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2726661: lea    rdi,[rsp+0x10]
    0x2726666: call   1e9f2d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x272666b: mov    QWORD PTR [r14+0x48],0x0
    0x2726673: add    rsp,0x38
    0x2726677: pop    rbx
    0x2726678: pop    r12
    0x272667a: pop    r14
    0x272667c: pop    r15
    0x272667e: ret
    0x272667f: mov    rbx,rax
    0x2726682: lea    rdi,[rsp+0x10]
    0x2726687: call   1e9f2d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x272668c: mov    rdi,rbx
    0x272668f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2726610);
}

// XP2 pending 0x2726970
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2726970: push   rbx
    0x2726971: mov    rbx,rdi
    0x2726974: call   1e6db80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::size() const@plt>
    0x2726979: cmp    eax,DWORD PTR [rbx+0x4c]
    0x272697c: jbe    2726981
    0x272697e: mov    DWORD PTR [rbx+0x4c],eax
    0x2726981: pop    rbx
    0x2726982: ret
    */
    xp2::unimplemented(0x2726970);
}

// XP2 pending 0x2727830
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2727830: push   rbx
    0x2727831: mov    rbx,rdi
    0x2727834: call   1f1deb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::FindAndRemove(unsigned int)@plt>
    0x2727839: test   rax,rax
    0x272783c: je     272784a
    0x272783e: mov    rdi,rbx
    0x2727841: mov    rsi,rax
    0x2727844: pop    rbx
    0x2727845: jmp    1ed5a20 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*)@plt>
    0x272784a: pop    rbx
    0x272784b: ret
    */
    xp2::unimplemented(0x2727830);
}

// XP2 pending 0x2727850
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2727850: push   rbp
    0x2727851: push   rbx
    0x2727852: push   rax
    0x2727853: mov    ebp,esi
    0x2727855: mov    rbx,rdi
    0x2727858: call   1e6db80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::size() const@plt>
    0x272785d: test   eax,eax
    0x272785f: je     2727868
    0x2727861: add    rsp,0x8
    0x2727865: pop    rbx
    0x2727866: pop    rbp
    0x2727867: ret
    0x2727868: mov    rdi,rbx
    0x272786b: add    rsp,0x8
    0x272786f: test   ebp,ebp
    0x2727871: je     272787a
    0x2727873: pop    rbx
    0x2727874: pop    rbp
    0x2727875: jmp    1eeb770 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::capacity() const@plt>
    0x272787a: pop    rbx
    0x272787b: pop    rbp
    0x272787c: jmp    1f16bb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::destroy()@plt>
    */
    xp2::unimplemented(0x2727850);
}

// XP2 pending 0x2727890
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2727890: push   r15
    0x2727892: push   r14
    0x2727894: push   rbx
    0x2727895: sub    rsp,0x10
    0x2727899: mov    rbx,rdi
    0x272789c: mov    DWORD PTR [rsp+0xc],esi
    0x27278a0: add    rbx,0x20
    0x27278a4: lea    rsi,[rsp+0xc]
    0x27278a9: mov    rdi,rbx
    0x27278ac: call   1f5b070 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27278b1: mov    r14,rax
    0x27278b4: mov    rdi,rbx
    0x27278b7: call   1eea160 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27278bc: cmp    r14,rax
    0x27278bf: je     27278d2
    0x27278c1: mov    r15,QWORD PTR [r14+0x8]
    0x27278c5: mov    rdi,rbx
    0x27278c8: mov    rsi,r14
    0x27278cb: call   1ea2fd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>*>*)@plt>
    0x27278d0: jmp    27278d5
    0x27278d2: xor    r15d,r15d
    0x27278d5: mov    rax,r15
    0x27278d8: add    rsp,0x10
    0x27278dc: pop    rbx
    0x27278dd: pop    r14
    0x27278df: pop    r15
    0x27278e1: ret
    */
    xp2::unimplemented(0x2727890);
}

// XP2 pending 0x2728f30
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2728f30: push   r15
    0x2728f32: push   r14
    0x2728f34: push   rbx
    0x2728f35: sub    rsp,0x10
    0x2728f39: mov    rbx,rdi
    0x2728f3c: call   1fb1490 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x2728f41: lea    r14,[rbx+0x20]
    0x2728f45: lea    rsi,[rip+0x6d2cdc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2728f4c: mov    r15,rsp
    0x2728f4f: mov    rdi,r15
    0x2728f52: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2728f57: lea    rsi,[rsp+0x8]
    0x2728f5c: mov    rdi,r14
    0x2728f5f: mov    rdx,r15
    0x2728f62: call   1f3b3d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2728f67: mov    QWORD PTR [rbx+0x48],0x0
    0x2728f6f: add    rsp,0x10
    0x2728f73: pop    rbx
    0x2728f74: pop    r14
    0x2728f76: pop    r15
    0x2728f78: ret
    0x2728f79: mov    r14,rax
    0x2728f7c: mov    rdi,rbx
    0x2728f7f: call   1f5ea30 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2728f84: mov    rdi,r14
    0x2728f87: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2728f30);
}

// XP2 pending 0x2728f90
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2728f90: push   rbx
    0x2728f91: mov    rbx,rdi
    0x2728f94: lea    rdi,[rbx+0x20]
    0x2728f98: call   1f573c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2728f9d: mov    rdi,rbx
    0x2728fa0: pop    rbx
    0x2728fa1: jmp    1f5ea30 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2728f90);
}

// XP2 pending 0x2729050
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::destroy() {
    /* XP2 assembly
    0x2729050: jmp    1f32c50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::clear()@plt>
    */
    xp2::unimplemented(0x2729050);
}

// XP2 pending 0x2729070
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::size() const {
    /* XP2 assembly
    0x2729070: jmp    1fa7150 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x2729070);
}

// XP2 pending 0x2729080
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::capacity() const {
    /* XP2 assembly
    0x2729080: jmp    1e15130 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x2729080);
}

// XP2 pending 0x2729090
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::entry_size() const {
    /* XP2 assembly
    0x2729090: mov    eax,0x18
    0x2729095: ret
    */
    xp2::unimplemented(0x2729090);
}

// XP2 pending 0x27290a0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::max_allocated() const {
    /* XP2 assembly
    0x27290a0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27290a3: ret
    */
    xp2::unimplemented(0x27290a0);
}

// XP2 pending 0x27290f0
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>"> && x) {
    /* XP2 assembly
    0x27290f0: push   r14
    0x27290f2: push   rbx
    0x27290f3: push   rax
    0x27290f4: mov    rbx,rdi
    0x27290f7: call   1ed0ca0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>&&)@plt>
    0x27290fc: mov    r14,rax
    0x27290ff: test   r14,r14
    0x2729102: je     2729129
    0x2729104: lea    rdi,[rbx+0x20]
    0x2729108: lea    rsi,[rbx+0x48]
    0x272910c: call   1fb1730 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2729111: mov    QWORD PTR [rax],r14
    0x2729114: mov    r14d,DWORD PTR [rbx+0x48]
    0x2729118: lea    eax,[r14+0x1]
    0x272911c: mov    DWORD PTR [rbx+0x48],eax
    0x272911f: mov    rdi,rbx
    0x2729122: call   1f0c960 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::UpdateMaxAllocated()@plt>
    0x2729127: jmp    272912f
    0x2729129: mov    r14d,0xffffffff
    0x272912f: mov    eax,r14d
    0x2729132: add    rsp,0x8
    0x2729136: pop    rbx
    0x2729137: pop    r14
    0x2729139: ret
    */
    xp2::unimplemented(0x27290f0);
}

// XP2 pending 0x27291e0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27291e0: push   r14
    0x27291e2: push   rbx
    0x27291e3: push   rax
    0x27291e4: mov    rbx,rdi
    0x27291e7: mov    DWORD PTR [rsp+0x4],esi
    0x27291eb: add    rbx,0x20
    0x27291ef: lea    rsi,[rsp+0x4]
    0x27291f4: mov    rdi,rbx
    0x27291f7: call   1e783b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27291fc: mov    r14,rax
    0x27291ff: mov    rdi,rbx
    0x2729202: call   1f30960 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2729207: cmp    r14,rax
    0x272920a: setne  al
    0x272920d: add    rsp,0x8
    0x2729211: pop    rbx
    0x2729212: pop    r14
    0x2729214: ret
    */
    xp2::unimplemented(0x27291e0);
}

// XP2 pending 0x2729220
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2729220: push   rax
    0x2729221: mov    DWORD PTR [rsp+0x4],esi
    0x2729225: add    rdi,0x20
    0x2729229: lea    rsi,[rsp+0x4]
    0x272922e: call   1faf870 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2729233: mov    rax,QWORD PTR [rax+0x8]
    0x2729237: pop    rcx
    0x2729238: ret
    */
    xp2::unimplemented(0x2729220);
}

// XP2 pending 0x2729350
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::clear() {
    /* XP2 assembly
    0x2729350: push   r15
    0x2729352: push   r14
    0x2729354: push   r12
    0x2729356: push   rbx
    0x2729357: sub    rsp,0x38
    0x272935b: mov    r14,rdi
    0x272935e: call   1f68ed0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2729363: lea    rbx,[r14+0x20]
    0x2729367: mov    rdi,rbx
    0x272936a: call   1e86b20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x272936f: lea    rsi,[rip+0x6d28b2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2729376: mov    r15,rsp
    0x2729379: mov    rdi,r15
    0x272937c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2729381: lea    r12,[rsp+0x10]
    0x2729386: lea    rsi,[rsp+0x8]
    0x272938b: mov    rdi,r12
    0x272938e: mov    rdx,r15
    0x2729391: call   1f3b3d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2729396: mov    rdi,rbx
    0x2729399: mov    rsi,r12
    0x272939c: call   1e7d130 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27293a1: lea    rdi,[rsp+0x10]
    0x27293a6: call   1f573c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27293ab: mov    QWORD PTR [r14+0x48],0x0
    0x27293b3: add    rsp,0x38
    0x27293b7: pop    rbx
    0x27293b8: pop    r12
    0x27293ba: pop    r14
    0x27293bc: pop    r15
    0x27293be: ret
    0x27293bf: mov    rbx,rax
    0x27293c2: lea    rdi,[rsp+0x10]
    0x27293c7: call   1f573c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27293cc: mov    rdi,rbx
    0x27293cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2729350);
}

// XP2 pending 0x2729ae0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2729ae0: push   rbx
    0x2729ae1: mov    rbx,rdi
    0x2729ae4: call   1efea80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::size() const@plt>
    0x2729ae9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x2729aec: jbe    2729af1
    0x2729aee: mov    DWORD PTR [rbx+0x4c],eax
    0x2729af1: pop    rbx
    0x2729af2: ret
    */
    xp2::unimplemented(0x2729ae0);
}

// XP2 pending 0x272bb50
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x272bb50: push   rbx
    0x272bb51: mov    rbx,rdi
    0x272bb54: call   1e7d810 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::FindAndRemove(unsigned int)@plt>
    0x272bb59: test   rax,rax
    0x272bb5c: je     272bb6a
    0x272bb5e: mov    rdi,rbx
    0x272bb61: mov    rsi,rax
    0x272bb64: pop    rbx
    0x272bb65: jmp    1f725b0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*)@plt>
    0x272bb6a: pop    rbx
    0x272bb6b: ret
    */
    xp2::unimplemented(0x272bb50);
}

// XP2 pending 0x272bb70
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x272bb70: push   rbp
    0x272bb71: push   rbx
    0x272bb72: push   rax
    0x272bb73: mov    ebp,esi
    0x272bb75: mov    rbx,rdi
    0x272bb78: call   1efea80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::size() const@plt>
    0x272bb7d: test   eax,eax
    0x272bb7f: je     272bb88
    0x272bb81: add    rsp,0x8
    0x272bb85: pop    rbx
    0x272bb86: pop    rbp
    0x272bb87: ret
    0x272bb88: mov    rdi,rbx
    0x272bb8b: add    rsp,0x8
    0x272bb8f: test   ebp,ebp
    0x272bb91: je     272bb9a
    0x272bb93: pop    rbx
    0x272bb94: pop    rbp
    0x272bb95: jmp    1e44980 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::capacity() const@plt>
    0x272bb9a: pop    rbx
    0x272bb9b: pop    rbp
    0x272bb9c: jmp    1e90a30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::destroy()@plt>
    */
    xp2::unimplemented(0x272bb70);
}

// XP2 pending 0x272bbb0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x272bbb0: push   r15
    0x272bbb2: push   r14
    0x272bbb4: push   rbx
    0x272bbb5: sub    rsp,0x10
    0x272bbb9: mov    rbx,rdi
    0x272bbbc: mov    DWORD PTR [rsp+0xc],esi
    0x272bbc0: add    rbx,0x20
    0x272bbc4: lea    rsi,[rsp+0xc]
    0x272bbc9: mov    rdi,rbx
    0x272bbcc: call   1faf870 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x272bbd1: mov    r14,rax
    0x272bbd4: mov    rdi,rbx
    0x272bbd7: call   1e77a60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x272bbdc: cmp    r14,rax
    0x272bbdf: je     272bbf2
    0x272bbe1: mov    r15,QWORD PTR [r14+0x8]
    0x272bbe5: mov    rdi,rbx
    0x272bbe8: mov    rsi,r14
    0x272bbeb: call   1ef25c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>*>*)@plt>
    0x272bbf0: jmp    272bbf5
    0x272bbf2: xor    r15d,r15d
    0x272bbf5: mov    rax,r15
    0x272bbf8: add    rsp,0x10
    0x272bbfc: pop    rbx
    0x272bbfd: pop    r14
    0x272bbff: pop    r15
    0x272bc01: ret
    */
    xp2::unimplemented(0x272bbb0);
}

// XP2 pending 0x2728fb0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2728fb0: push   r15
    0x2728fb2: push   r14
    0x2728fb4: push   rbx
    0x2728fb5: sub    rsp,0x10
    0x2728fb9: mov    rbx,rdi
    0x2728fbc: call   1e17090 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1032, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x2728fc1: lea    r14,[rbx+0x20]
    0x2728fc5: lea    rsi,[rip+0x6d2c5c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2728fcc: mov    r15,rsp
    0x2728fcf: mov    rdi,r15
    0x2728fd2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2728fd7: lea    rsi,[rsp+0x8]
    0x2728fdc: mov    rdi,r14
    0x2728fdf: mov    rdx,r15
    0x2728fe2: call   1dffe80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2728fe7: mov    QWORD PTR [rbx+0x48],0x0
    0x2728fef: add    rsp,0x10
    0x2728ff3: pop    rbx
    0x2728ff4: pop    r14
    0x2728ff6: pop    r15
    0x2728ff8: ret
    0x2728ff9: mov    r14,rax
    0x2728ffc: mov    rdi,rbx
    0x2728fff: call   1f8a230 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1032, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2729004: mov    rdi,r14
    0x2729007: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2728fb0);
}

// XP2 pending 0x2729010
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2729010: push   rbx
    0x2729011: mov    rbx,rdi
    0x2729014: lea    rdi,[rbx+0x20]
    0x2729018: call   1eb2440 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x272901d: mov    rdi,rbx
    0x2729020: pop    rbx
    0x2729021: jmp    1f8a230 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1032, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2729010);
}

// XP2 pending 0x2729060
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::destroy() {
    /* XP2 assembly
    0x2729060: jmp    1f6f430 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::clear()@plt>
    */
    xp2::unimplemented(0x2729060);
}

// XP2 pending 0x27290b0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::size() const {
    /* XP2 assembly
    0x27290b0: jmp    1f24990 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1032, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27290b0);
}

// XP2 pending 0x27290c0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::capacity() const {
    /* XP2 assembly
    0x27290c0: jmp    1e2fb80 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1032, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27290c0);
}

// XP2 pending 0x27290d0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::entry_size() const {
    /* XP2 assembly
    0x27290d0: mov    eax,0x40
    0x27290d5: ret
    */
    xp2::unimplemented(0x27290d0);
}

// XP2 pending 0x27290e0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::max_allocated() const {
    /* XP2 assembly
    0x27290e0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27290e3: ret
    */
    xp2::unimplemented(0x27290e0);
}

// XP2 pending 0x2729160
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>"> && x) {
    /* XP2 assembly
    0x2729160: push   r14
    0x2729162: push   rbx
    0x2729163: push   rax
    0x2729164: mov    rbx,rdi
    0x2729167: call   1eb6940 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1032, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>&&)@plt>
    0x272916c: mov    r14,rax
    0x272916f: test   r14,r14
    0x2729172: je     2729199
    0x2729174: lea    rdi,[rbx+0x20]
    0x2729178: lea    rsi,[rbx+0x48]
    0x272917c: call   1fb3f80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2729181: mov    QWORD PTR [rax],r14
    0x2729184: mov    r14d,DWORD PTR [rbx+0x48]
    0x2729188: lea    eax,[r14+0x1]
    0x272918c: mov    DWORD PTR [rbx+0x48],eax
    0x272918f: mov    rdi,rbx
    0x2729192: call   1ed9010 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::UpdateMaxAllocated()@plt>
    0x2729197: jmp    272919f
    0x2729199: mov    r14d,0xffffffff
    0x272919f: mov    eax,r14d
    0x27291a2: add    rsp,0x8
    0x27291a6: pop    rbx
    0x27291a7: pop    r14
    0x27291a9: ret
    */
    xp2::unimplemented(0x2729160);
}

// XP2 pending 0x2729240
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2729240: push   r14
    0x2729242: push   rbx
    0x2729243: push   rax
    0x2729244: mov    rbx,rdi
    0x2729247: mov    DWORD PTR [rsp+0x4],esi
    0x272924b: add    rbx,0x20
    0x272924f: lea    rsi,[rsp+0x4]
    0x2729254: mov    rdi,rbx
    0x2729257: call   1f32980 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x272925c: mov    r14,rax
    0x272925f: mov    rdi,rbx
    0x2729262: call   1e8cb60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2729267: cmp    r14,rax
    0x272926a: setne  al
    0x272926d: add    rsp,0x8
    0x2729271: pop    rbx
    0x2729272: pop    r14
    0x2729274: ret
    */
    xp2::unimplemented(0x2729240);
}

// XP2 pending 0x2729280
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2729280: push   rax
    0x2729281: mov    DWORD PTR [rsp+0x4],esi
    0x2729285: add    rdi,0x20
    0x2729289: lea    rsi,[rsp+0x4]
    0x272928e: call   1e203f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2729293: mov    rax,QWORD PTR [rax+0x8]
    0x2729297: pop    rcx
    0x2729298: ret
    */
    xp2::unimplemented(0x2729280);
}

// XP2 pending 0x27293e0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::clear() {
    /* XP2 assembly
    0x27293e0: push   r15
    0x27293e2: push   r14
    0x27293e4: push   r12
    0x27293e6: push   rbx
    0x27293e7: sub    rsp,0x38
    0x27293eb: mov    r14,rdi
    0x27293ee: call   1e9ccc0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1032, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27293f3: lea    rbx,[r14+0x20]
    0x27293f7: mov    rdi,rbx
    0x27293fa: call   1f68310 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27293ff: lea    rsi,[rip+0x6d2822]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2729406: mov    r15,rsp
    0x2729409: mov    rdi,r15
    0x272940c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2729411: lea    r12,[rsp+0x10]
    0x2729416: lea    rsi,[rsp+0x8]
    0x272941b: mov    rdi,r12
    0x272941e: mov    rdx,r15
    0x2729421: call   1dffe80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2729426: mov    rdi,rbx
    0x2729429: mov    rsi,r12
    0x272942c: call   1f18d90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2729431: lea    rdi,[rsp+0x10]
    0x2729436: call   1eb2440 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x272943b: mov    QWORD PTR [r14+0x48],0x0
    0x2729443: add    rsp,0x38
    0x2729447: pop    rbx
    0x2729448: pop    r12
    0x272944a: pop    r14
    0x272944c: pop    r15
    0x272944e: ret
    0x272944f: mov    rbx,rax
    0x2729452: lea    rdi,[rsp+0x10]
    0x2729457: call   1eb2440 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x272945c: mov    rdi,rbx
    0x272945f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27293e0);
}

// XP2 pending 0x272a290
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x272a290: push   rbx
    0x272a291: mov    rbx,rdi
    0x272a294: call   1e85470 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::size() const@plt>
    0x272a299: cmp    eax,DWORD PTR [rbx+0x4c]
    0x272a29c: jbe    272a2a1
    0x272a29e: mov    DWORD PTR [rbx+0x4c],eax
    0x272a2a1: pop    rbx
    0x272a2a2: ret
    */
    xp2::unimplemented(0x272a290);
}

// XP2 pending 0x272bd20
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x272bd20: push   rbx
    0x272bd21: mov    rbx,rdi
    0x272bd24: call   1f85fc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::FindAndRemove(unsigned int)@plt>
    0x272bd29: test   rax,rax
    0x272bd2c: je     272bd3a
    0x272bd2e: mov    rdi,rbx
    0x272bd31: mov    rsi,rax
    0x272bd34: pop    rbx
    0x272bd35: jmp    1f53ed0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1032, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*)@plt>
    0x272bd3a: pop    rbx
    0x272bd3b: ret
    */
    xp2::unimplemented(0x272bd20);
}

// XP2 pending 0x272bd40
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x272bd40: push   rbp
    0x272bd41: push   rbx
    0x272bd42: push   rax
    0x272bd43: mov    ebp,esi
    0x272bd45: mov    rbx,rdi
    0x272bd48: call   1e85470 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::size() const@plt>
    0x272bd4d: test   eax,eax
    0x272bd4f: je     272bd58
    0x272bd51: add    rsp,0x8
    0x272bd55: pop    rbx
    0x272bd56: pop    rbp
    0x272bd57: ret
    0x272bd58: mov    rdi,rbx
    0x272bd5b: add    rsp,0x8
    0x272bd5f: test   ebp,ebp
    0x272bd61: je     272bd6a
    0x272bd63: pop    rbx
    0x272bd64: pop    rbp
    0x272bd65: jmp    1f61df0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::capacity() const@plt>
    0x272bd6a: pop    rbx
    0x272bd6b: pop    rbp
    0x272bd6c: jmp    1e60960 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::destroy()@plt>
    */
    xp2::unimplemented(0x272bd40);
}

// XP2 pending 0x272bd80
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x272bd80: push   r15
    0x272bd82: push   r14
    0x272bd84: push   rbx
    0x272bd85: sub    rsp,0x10
    0x272bd89: mov    rbx,rdi
    0x272bd8c: mov    DWORD PTR [rsp+0xc],esi
    0x272bd90: add    rbx,0x20
    0x272bd94: lea    rsi,[rsp+0xc]
    0x272bd99: mov    rdi,rbx
    0x272bd9c: call   1e203f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x272bda1: mov    r14,rax
    0x272bda4: mov    rdi,rbx
    0x272bda7: call   1e694e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x272bdac: cmp    r14,rax
    0x272bdaf: je     272bdc2
    0x272bdb1: mov    r15,QWORD PTR [r14+0x8]
    0x272bdb5: mov    rdi,rbx
    0x272bdb8: mov    rsi,r14
    0x272bdbb: call   1f28680 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>*>*)@plt>
    0x272bdc0: jmp    272bdc5
    0x272bdc2: xor    r15d,r15d
    0x272bdc5: mov    rax,r15
    0x272bdc8: add    rsp,0x10
    0x272bdcc: pop    rbx
    0x272bdcd: pop    r14
    0x272bdcf: pop    r15
    0x272bdd1: ret
    */
    xp2::unimplemented(0x272bd80);
}

// XP2 pending 0x273dc50
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x273dc50: push   r15
    0x273dc52: push   r14
    0x273dc54: push   rbx
    0x273dc55: sub    rsp,0x10
    0x273dc59: mov    rbx,rdi
    0x273dc5c: call   1f897f0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x273dc61: lea    r14,[rbx+0x20]
    0x273dc65: lea    rsi,[rip+0x6bdfbc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x273dc6c: mov    r15,rsp
    0x273dc6f: mov    rdi,r15
    0x273dc72: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x273dc77: lea    rsi,[rsp+0x8]
    0x273dc7c: mov    rdi,r14
    0x273dc7f: mov    rdx,r15
    0x273dc82: call   1f22b50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x273dc87: mov    QWORD PTR [rbx+0x48],0x0
    0x273dc8f: add    rsp,0x10
    0x273dc93: pop    rbx
    0x273dc94: pop    r14
    0x273dc96: pop    r15
    0x273dc98: ret
    0x273dc99: mov    r14,rax
    0x273dc9c: mov    rdi,rbx
    0x273dc9f: call   1f59580 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x273dca4: mov    rdi,r14
    0x273dca7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x273dc50);
}

// XP2 pending 0x273dcb0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x273dcb0: push   rbx
    0x273dcb1: mov    rbx,rdi
    0x273dcb4: lea    rdi,[rbx+0x20]
    0x273dcb8: call   1ef8b70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273dcbd: mov    rdi,rbx
    0x273dcc0: pop    rbx
    0x273dcc1: jmp    1f59580 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x273dcb0);
}

// XP2 pending 0x273ddb0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::destroy() {
    /* XP2 assembly
    0x273ddb0: jmp    1eb3030 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::clear()@plt>
    */
    xp2::unimplemented(0x273ddb0);
}

// XP2 pending 0x273ded0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::size() const {
    /* XP2 assembly
    0x273ded0: jmp    1ef4720 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x273ded0);
}

// XP2 pending 0x273dee0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::capacity() const {
    /* XP2 assembly
    0x273dee0: jmp    1fa7500 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x273dee0);
}

// XP2 pending 0x273def0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::entry_size() const {
    /* XP2 assembly
    0x273def0: mov    eax,0x20
    0x273def5: ret
    */
    xp2::unimplemented(0x273def0);
}

// XP2 pending 0x273df00
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::max_allocated() const {
    /* XP2 assembly
    0x273df00: mov    eax,DWORD PTR [rdi+0x4c]
    0x273df03: ret
    */
    xp2::unimplemented(0x273df00);
}

// XP2 pending 0x273e160
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>"> && x) {
    /* XP2 assembly
    0x273e160: push   r14
    0x273e162: push   rbx
    0x273e163: push   rax
    0x273e164: mov    rbx,rdi
    0x273e167: call   1f75960 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>&&)@plt>
    0x273e16c: mov    r14,rax
    0x273e16f: test   r14,r14
    0x273e172: je     273e199
    0x273e174: lea    rdi,[rbx+0x20]
    0x273e178: lea    rsi,[rbx+0x48]
    0x273e17c: call   1ebb960 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x273e181: mov    QWORD PTR [rax],r14
    0x273e184: mov    r14d,DWORD PTR [rbx+0x48]
    0x273e188: lea    eax,[r14+0x1]
    0x273e18c: mov    DWORD PTR [rbx+0x48],eax
    0x273e18f: mov    rdi,rbx
    0x273e192: call   1f27fa0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::UpdateMaxAllocated()@plt>
    0x273e197: jmp    273e19f
    0x273e199: mov    r14d,0xffffffff
    0x273e19f: mov    eax,r14d
    0x273e1a2: add    rsp,0x8
    0x273e1a6: pop    rbx
    0x273e1a7: pop    r14
    0x273e1a9: ret
    */
    xp2::unimplemented(0x273e160);
}

// XP2 pending 0x273e3e0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x273e3e0: push   r14
    0x273e3e2: push   rbx
    0x273e3e3: push   rax
    0x273e3e4: mov    rbx,rdi
    0x273e3e7: mov    DWORD PTR [rsp+0x4],esi
    0x273e3eb: add    rbx,0x20
    0x273e3ef: lea    rsi,[rsp+0x4]
    0x273e3f4: mov    rdi,rbx
    0x273e3f7: call   1edfcc0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x273e3fc: mov    r14,rax
    0x273e3ff: mov    rdi,rbx
    0x273e402: call   1e49470 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x273e407: cmp    r14,rax
    0x273e40a: setne  al
    0x273e40d: add    rsp,0x8
    0x273e411: pop    rbx
    0x273e412: pop    r14
    0x273e414: ret
    */
    xp2::unimplemented(0x273e3e0);
}

// XP2 pending 0x273e420
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x273e420: push   rax
    0x273e421: mov    DWORD PTR [rsp+0x4],esi
    0x273e425: add    rdi,0x20
    0x273e429: lea    rsi,[rsp+0x4]
    0x273e42e: call   1ec6840 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x273e433: mov    rax,QWORD PTR [rax+0x8]
    0x273e437: pop    rcx
    0x273e438: ret
    */
    xp2::unimplemented(0x273e420);
}

// XP2 pending 0x2740420
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::clear() {
    /* XP2 assembly
    0x2740420: push   r15
    0x2740422: push   r14
    0x2740424: push   r12
    0x2740426: push   rbx
    0x2740427: sub    rsp,0x38
    0x274042b: mov    r14,rdi
    0x274042e: call   1e4c160 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2740433: lea    rbx,[r14+0x20]
    0x2740437: mov    rdi,rbx
    0x274043a: call   1f052b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x274043f: lea    rsi,[rip+0x6bb7e2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2740446: mov    r15,rsp
    0x2740449: mov    rdi,r15
    0x274044c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2740451: lea    r12,[rsp+0x10]
    0x2740456: lea    rsi,[rsp+0x8]
    0x274045b: mov    rdi,r12
    0x274045e: mov    rdx,r15
    0x2740461: call   1f22b50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2740466: mov    rdi,rbx
    0x2740469: mov    rsi,r12
    0x274046c: call   1ecbfa0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2740471: lea    rdi,[rsp+0x10]
    0x2740476: call   1ef8b70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x274047b: mov    QWORD PTR [r14+0x48],0x0
    0x2740483: add    rsp,0x38
    0x2740487: pop    rbx
    0x2740488: pop    r12
    0x274048a: pop    r14
    0x274048c: pop    r15
    0x274048e: ret
    0x274048f: mov    rbx,rax
    0x2740492: lea    rdi,[rsp+0x10]
    0x2740497: call   1ef8b70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x274049c: mov    rdi,rbx
    0x274049f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2740420);
}

// XP2 pending 0x2743640
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2743640: push   rbx
    0x2743641: mov    rbx,rdi
    0x2743644: call   1f892b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::size() const@plt>
    0x2743649: cmp    eax,DWORD PTR [rbx+0x4c]
    0x274364c: jbe    2743651
    0x274364e: mov    DWORD PTR [rbx+0x4c],eax
    0x2743651: pop    rbx
    0x2743652: ret
    */
    xp2::unimplemented(0x2743640);
}

// XP2 pending 0x27453a0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27453a0: push   rbx
    0x27453a1: mov    rbx,rdi
    0x27453a4: call   1f23d70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::FindAndRemove(unsigned int)@plt>
    0x27453a9: test   rax,rax
    0x27453ac: je     27453ba
    0x27453ae: mov    rdi,rbx
    0x27453b1: mov    rsi,rax
    0x27453b4: pop    rbx
    0x27453b5: jmp    1efef50 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*)@plt>
    0x27453ba: pop    rbx
    0x27453bb: ret
    */
    xp2::unimplemented(0x27453a0);
}

// XP2 pending 0x27453c0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27453c0: push   rbp
    0x27453c1: push   rbx
    0x27453c2: push   rax
    0x27453c3: mov    ebp,esi
    0x27453c5: mov    rbx,rdi
    0x27453c8: call   1f892b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::size() const@plt>
    0x27453cd: test   eax,eax
    0x27453cf: je     27453d8
    0x27453d1: add    rsp,0x8
    0x27453d5: pop    rbx
    0x27453d6: pop    rbp
    0x27453d7: ret
    0x27453d8: mov    rdi,rbx
    0x27453db: add    rsp,0x8
    0x27453df: test   ebp,ebp
    0x27453e1: je     27453ea
    0x27453e3: pop    rbx
    0x27453e4: pop    rbp
    0x27453e5: jmp    1e565e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::capacity() const@plt>
    0x27453ea: pop    rbx
    0x27453eb: pop    rbp
    0x27453ec: jmp    1f9b820 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::destroy()@plt>
    */
    xp2::unimplemented(0x27453c0);
}

// XP2 pending 0x2745400
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2745400: push   r15
    0x2745402: push   r14
    0x2745404: push   rbx
    0x2745405: sub    rsp,0x10
    0x2745409: mov    rbx,rdi
    0x274540c: mov    DWORD PTR [rsp+0xc],esi
    0x2745410: add    rbx,0x20
    0x2745414: lea    rsi,[rsp+0xc]
    0x2745419: mov    rdi,rbx
    0x274541c: call   1ec6840 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2745421: mov    r14,rax
    0x2745424: mov    rdi,rbx
    0x2745427: call   1ed1dc0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x274542c: cmp    r14,rax
    0x274542f: je     2745442
    0x2745431: mov    r15,QWORD PTR [r14+0x8]
    0x2745435: mov    rdi,rbx
    0x2745438: mov    rsi,r14
    0x274543b: call   1e4f440 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>*>*)@plt>
    0x2745440: jmp    2745445
    0x2745442: xor    r15d,r15d
    0x2745445: mov    rax,r15
    0x2745448: add    rsp,0x10
    0x274544c: pop    rbx
    0x274544d: pop    r14
    0x274544f: pop    r15
    0x2745451: ret
    */
    xp2::unimplemented(0x2745400);
}

// XP2 pending 0x273da50
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x273da50: push   r15
    0x273da52: push   r14
    0x273da54: push   rbx
    0x273da55: sub    rsp,0x10
    0x273da59: mov    rbx,rdi
    0x273da5c: call   1e450b0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x273da61: lea    r14,[rbx+0x20]
    0x273da65: lea    rsi,[rip+0x6be1bc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x273da6c: mov    r15,rsp
    0x273da6f: mov    rdi,r15
    0x273da72: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x273da77: lea    rsi,[rsp+0x8]
    0x273da7c: mov    rdi,r14
    0x273da7f: mov    rdx,r15
    0x273da82: call   1e24fd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x273da87: mov    QWORD PTR [rbx+0x48],0x0
    0x273da8f: add    rsp,0x10
    0x273da93: pop    rbx
    0x273da94: pop    r14
    0x273da96: pop    r15
    0x273da98: ret
    0x273da99: mov    r14,rax
    0x273da9c: mov    rdi,rbx
    0x273da9f: call   1e28580 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x273daa4: mov    rdi,r14
    0x273daa7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x273da50);
}

// XP2 pending 0x273dab0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x273dab0: push   rbx
    0x273dab1: mov    rbx,rdi
    0x273dab4: lea    rdi,[rbx+0x20]
    0x273dab8: call   1f75f30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273dabd: mov    rdi,rbx
    0x273dac0: pop    rbx
    0x273dac1: jmp    1e28580 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x273dab0);
}

// XP2 pending 0x273dd70
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::destroy() {
    /* XP2 assembly
    0x273dd70: jmp    1eef1b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::clear()@plt>
    */
    xp2::unimplemented(0x273dd70);
}

// XP2 pending 0x273ddd0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::size() const {
    /* XP2 assembly
    0x273ddd0: jmp    1e555d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x273ddd0);
}

// XP2 pending 0x273dde0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::capacity() const {
    /* XP2 assembly
    0x273dde0: jmp    1e14e70 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x273dde0);
}

// XP2 pending 0x273ddf0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::entry_size() const {
    /* XP2 assembly
    0x273ddf0: mov    eax,0x48
    0x273ddf5: ret
    */
    xp2::unimplemented(0x273ddf0);
}

// XP2 pending 0x273de00
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::max_allocated() const {
    /* XP2 assembly
    0x273de00: mov    eax,DWORD PTR [rdi+0x4c]
    0x273de03: ret
    */
    xp2::unimplemented(0x273de00);
}

// XP2 pending 0x273df60
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>"> && x) {
    /* XP2 assembly
    0x273df60: push   r14
    0x273df62: push   rbx
    0x273df63: push   rax
    0x273df64: mov    rbx,rdi
    0x273df67: call   1e2eb80 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>&&)@plt>
    0x273df6c: mov    r14,rax
    0x273df6f: test   r14,r14
    0x273df72: je     273df99
    0x273df74: lea    rdi,[rbx+0x20]
    0x273df78: lea    rsi,[rbx+0x48]
    0x273df7c: call   1f70ef0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x273df81: mov    QWORD PTR [rax],r14
    0x273df84: mov    r14d,DWORD PTR [rbx+0x48]
    0x273df88: lea    eax,[r14+0x1]
    0x273df8c: mov    DWORD PTR [rbx+0x48],eax
    0x273df8f: mov    rdi,rbx
    0x273df92: call   1f067e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::UpdateMaxAllocated()@plt>
    0x273df97: jmp    273df9f
    0x273df99: mov    r14d,0xffffffff
    0x273df9f: mov    eax,r14d
    0x273dfa2: add    rsp,0x8
    0x273dfa6: pop    rbx
    0x273dfa7: pop    r14
    0x273dfa9: ret
    */
    xp2::unimplemented(0x273df60);
}

// XP2 pending 0x273e250
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x273e250: push   r14
    0x273e252: push   rbx
    0x273e253: push   rax
    0x273e254: mov    rbx,rdi
    0x273e257: mov    DWORD PTR [rsp+0x4],esi
    0x273e25b: add    rbx,0x20
    0x273e25f: lea    rsi,[rsp+0x4]
    0x273e264: mov    rdi,rbx
    0x273e267: call   1e2ed50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x273e26c: mov    r14,rax
    0x273e26f: mov    rdi,rbx
    0x273e272: call   1f3f5f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x273e277: cmp    r14,rax
    0x273e27a: setne  al
    0x273e27d: add    rsp,0x8
    0x273e281: pop    rbx
    0x273e282: pop    r14
    0x273e284: ret
    */
    xp2::unimplemented(0x273e250);
}

// XP2 pending 0x273e290
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x273e290: push   rax
    0x273e291: mov    DWORD PTR [rsp+0x4],esi
    0x273e295: add    rdi,0x20
    0x273e299: lea    rsi,[rsp+0x4]
    0x273e29e: call   1e4c590 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x273e2a3: mov    rax,QWORD PTR [rax+0x8]
    0x273e2a7: pop    rcx
    0x273e2a8: ret
    */
    xp2::unimplemented(0x273e290);
}

// XP2 pending 0x273e680
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::clear() {
    /* XP2 assembly
    0x273e680: push   r15
    0x273e682: push   r14
    0x273e684: push   r12
    0x273e686: push   rbx
    0x273e687: sub    rsp,0x38
    0x273e68b: mov    r14,rdi
    0x273e68e: call   1f3bc20 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x273e693: lea    rbx,[r14+0x20]
    0x273e697: mov    rdi,rbx
    0x273e69a: call   1e7ee40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x273e69f: lea    rsi,[rip+0x6bd582]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x273e6a6: mov    r15,rsp
    0x273e6a9: mov    rdi,r15
    0x273e6ac: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x273e6b1: lea    r12,[rsp+0x10]
    0x273e6b6: lea    rsi,[rsp+0x8]
    0x273e6bb: mov    rdi,r12
    0x273e6be: mov    rdx,r15
    0x273e6c1: call   1e24fd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x273e6c6: mov    rdi,rbx
    0x273e6c9: mov    rsi,r12
    0x273e6cc: call   1e76ea0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x273e6d1: lea    rdi,[rsp+0x10]
    0x273e6d6: call   1f75f30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273e6db: mov    QWORD PTR [r14+0x48],0x0
    0x273e6e3: add    rsp,0x38
    0x273e6e7: pop    rbx
    0x273e6e8: pop    r12
    0x273e6ea: pop    r14
    0x273e6ec: pop    r15
    0x273e6ee: ret
    0x273e6ef: mov    rbx,rax
    0x273e6f2: lea    rdi,[rsp+0x10]
    0x273e6f7: call   1f75f30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273e6fc: mov    rdi,rbx
    0x273e6ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x273e680);
}

// XP2 pending 0x2741a00
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2741a00: push   rbx
    0x2741a01: mov    rbx,rdi
    0x2741a04: call   1f2a2a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::size() const@plt>
    0x2741a09: cmp    eax,DWORD PTR [rbx+0x4c]
    0x2741a0c: jbe    2741a11
    0x2741a0e: mov    DWORD PTR [rbx+0x4c],eax
    0x2741a11: pop    rbx
    0x2741a12: ret
    */
    xp2::unimplemented(0x2741a00);
}

// XP2 pending 0x2744d00
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2744d00: push   rbx
    0x2744d01: mov    rbx,rdi
    0x2744d04: call   1f65030 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::FindAndRemove(unsigned int)@plt>
    0x2744d09: test   rax,rax
    0x2744d0c: je     2744d1a
    0x2744d0e: mov    rdi,rbx
    0x2744d11: mov    rsi,rax
    0x2744d14: pop    rbx
    0x2744d15: jmp    1e3f850 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*)@plt>
    0x2744d1a: pop    rbx
    0x2744d1b: ret
    */
    xp2::unimplemented(0x2744d00);
}

// XP2 pending 0x2744d20
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2744d20: push   rbp
    0x2744d21: push   rbx
    0x2744d22: push   rax
    0x2744d23: mov    ebp,esi
    0x2744d25: mov    rbx,rdi
    0x2744d28: call   1f2a2a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::size() const@plt>
    0x2744d2d: test   eax,eax
    0x2744d2f: je     2744d38
    0x2744d31: add    rsp,0x8
    0x2744d35: pop    rbx
    0x2744d36: pop    rbp
    0x2744d37: ret
    0x2744d38: mov    rdi,rbx
    0x2744d3b: add    rsp,0x8
    0x2744d3f: test   ebp,ebp
    0x2744d41: je     2744d4a
    0x2744d43: pop    rbx
    0x2744d44: pop    rbp
    0x2744d45: jmp    1eb9420 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::capacity() const@plt>
    0x2744d4a: pop    rbx
    0x2744d4b: pop    rbp
    0x2744d4c: jmp    1fa90e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::destroy()@plt>
    */
    xp2::unimplemented(0x2744d20);
}

// XP2 pending 0x2744d60
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2744d60: push   r15
    0x2744d62: push   r14
    0x2744d64: push   rbx
    0x2744d65: sub    rsp,0x10
    0x2744d69: mov    rbx,rdi
    0x2744d6c: mov    DWORD PTR [rsp+0xc],esi
    0x2744d70: add    rbx,0x20
    0x2744d74: lea    rsi,[rsp+0xc]
    0x2744d79: mov    rdi,rbx
    0x2744d7c: call   1e4c590 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2744d81: mov    r14,rax
    0x2744d84: mov    rdi,rbx
    0x2744d87: call   1ec6210 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x2744d8c: cmp    r14,rax
    0x2744d8f: je     2744da2
    0x2744d91: mov    r15,QWORD PTR [r14+0x8]
    0x2744d95: mov    rdi,rbx
    0x2744d98: mov    rsi,r14
    0x2744d9b: call   1edad60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>*>*)@plt>
    0x2744da0: jmp    2744da5
    0x2744da2: xor    r15d,r15d
    0x2744da5: mov    rax,r15
    0x2744da8: add    rsp,0x10
    0x2744dac: pop    rbx
    0x2744dad: pop    r14
    0x2744daf: pop    r15
    0x2744db1: ret
    */
    xp2::unimplemented(0x2744d60);
}

// XP2 pending 0x273dbd0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x273dbd0: push   r15
    0x273dbd2: push   r14
    0x273dbd4: push   rbx
    0x273dbd5: sub    rsp,0x10
    0x273dbd9: mov    rbx,rdi
    0x273dbdc: call   1e99a30 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x273dbe1: lea    r14,[rbx+0x20]
    0x273dbe5: lea    rsi,[rip+0x6be03c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x273dbec: mov    r15,rsp
    0x273dbef: mov    rdi,r15
    0x273dbf2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x273dbf7: lea    rsi,[rsp+0x8]
    0x273dbfc: mov    rdi,r14
    0x273dbff: mov    rdx,r15
    0x273dc02: call   1f96190 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x273dc07: mov    QWORD PTR [rbx+0x48],0x0
    0x273dc0f: add    rsp,0x10
    0x273dc13: pop    rbx
    0x273dc14: pop    r14
    0x273dc16: pop    r15
    0x273dc18: ret
    0x273dc19: mov    r14,rax
    0x273dc1c: mov    rdi,rbx
    0x273dc1f: call   1e9e450 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x273dc24: mov    rdi,r14
    0x273dc27: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x273dbd0);
}

// XP2 pending 0x273dc30
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x273dc30: push   rbx
    0x273dc31: mov    rbx,rdi
    0x273dc34: lea    rdi,[rbx+0x20]
    0x273dc38: call   1e7f840 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273dc3d: mov    rdi,rbx
    0x273dc40: pop    rbx
    0x273dc41: jmp    1e9e450 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x273dc30);
}

// XP2 pending 0x273dda0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::destroy() {
    /* XP2 assembly
    0x273dda0: jmp    1e3d960 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::clear()@plt>
    */
    xp2::unimplemented(0x273dda0);
}

// XP2 pending 0x273de90
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::size() const {
    /* XP2 assembly
    0x273de90: jmp    1f0d320 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x273de90);
}

// XP2 pending 0x273dea0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::capacity() const {
    /* XP2 assembly
    0x273dea0: jmp    1f1c350 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x273dea0);
}

// XP2 pending 0x273deb0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::entry_size() const {
    /* XP2 assembly
    0x273deb0: mov    eax,0x68
    0x273deb5: ret
    */
    xp2::unimplemented(0x273deb0);
}

// XP2 pending 0x273dec0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::max_allocated() const {
    /* XP2 assembly
    0x273dec0: mov    eax,DWORD PTR [rdi+0x4c]
    0x273dec3: ret
    */
    xp2::unimplemented(0x273dec0);
}

// XP2 pending 0x273e0e0
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>"> && x) {
    /* XP2 assembly
    0x273e0e0: push   r14
    0x273e0e2: push   rbx
    0x273e0e3: push   rax
    0x273e0e4: mov    rbx,rdi
    0x273e0e7: call   1f93460 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>&&)@plt>
    0x273e0ec: mov    r14,rax
    0x273e0ef: test   r14,r14
    0x273e0f2: je     273e119
    0x273e0f4: lea    rdi,[rbx+0x20]
    0x273e0f8: lea    rsi,[rbx+0x48]
    0x273e0fc: call   1ef6680 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x273e101: mov    QWORD PTR [rax],r14
    0x273e104: mov    r14d,DWORD PTR [rbx+0x48]
    0x273e108: lea    eax,[r14+0x1]
    0x273e10c: mov    DWORD PTR [rbx+0x48],eax
    0x273e10f: mov    rdi,rbx
    0x273e112: call   1e5d000 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::UpdateMaxAllocated()@plt>
    0x273e117: jmp    273e11f
    0x273e119: mov    r14d,0xffffffff
    0x273e11f: mov    eax,r14d
    0x273e122: add    rsp,0x8
    0x273e126: pop    rbx
    0x273e127: pop    r14
    0x273e129: ret
    */
    xp2::unimplemented(0x273e0e0);
}

// XP2 pending 0x273e380
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x273e380: push   r14
    0x273e382: push   rbx
    0x273e383: push   rax
    0x273e384: mov    rbx,rdi
    0x273e387: mov    DWORD PTR [rsp+0x4],esi
    0x273e38b: add    rbx,0x20
    0x273e38f: lea    rsi,[rsp+0x4]
    0x273e394: mov    rdi,rbx
    0x273e397: call   1e6bcf0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x273e39c: mov    r14,rax
    0x273e39f: mov    rdi,rbx
    0x273e3a2: call   1e3bbb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x273e3a7: cmp    r14,rax
    0x273e3aa: setne  al
    0x273e3ad: add    rsp,0x8
    0x273e3b1: pop    rbx
    0x273e3b2: pop    r14
    0x273e3b4: ret
    */
    xp2::unimplemented(0x273e380);
}

// XP2 pending 0x273e3c0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x273e3c0: push   rax
    0x273e3c1: mov    DWORD PTR [rsp+0x4],esi
    0x273e3c5: add    rdi,0x20
    0x273e3c9: lea    rsi,[rsp+0x4]
    0x273e3ce: call   1f5a8c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x273e3d3: mov    rax,QWORD PTR [rax+0x8]
    0x273e3d7: pop    rcx
    0x273e3d8: ret
    */
    xp2::unimplemented(0x273e3c0);
}

// XP2 pending 0x273fa20
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::clear() {
    /* XP2 assembly
    0x273fa20: push   r15
    0x273fa22: push   r14
    0x273fa24: push   r12
    0x273fa26: push   rbx
    0x273fa27: sub    rsp,0x38
    0x273fa2b: mov    r14,rdi
    0x273fa2e: call   1ec2d70 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x273fa33: lea    rbx,[r14+0x20]
    0x273fa37: mov    rdi,rbx
    0x273fa3a: call   1f22170 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x273fa3f: lea    rsi,[rip+0x6bc1e2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x273fa46: mov    r15,rsp
    0x273fa49: mov    rdi,r15
    0x273fa4c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x273fa51: lea    r12,[rsp+0x10]
    0x273fa56: lea    rsi,[rsp+0x8]
    0x273fa5b: mov    rdi,r12
    0x273fa5e: mov    rdx,r15
    0x273fa61: call   1f96190 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x273fa66: mov    rdi,rbx
    0x273fa69: mov    rsi,r12
    0x273fa6c: call   1e1ef10 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x273fa71: lea    rdi,[rsp+0x10]
    0x273fa76: call   1e7f840 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273fa7b: mov    QWORD PTR [r14+0x48],0x0
    0x273fa83: add    rsp,0x38
    0x273fa87: pop    rbx
    0x273fa88: pop    r12
    0x273fa8a: pop    r14
    0x273fa8c: pop    r15
    0x273fa8e: ret
    0x273fa8f: mov    rbx,rax
    0x273fa92: lea    rdi,[rsp+0x10]
    0x273fa97: call   1e7f840 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273fa9c: mov    rdi,rbx
    0x273fa9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x273fa20);
}

// XP2 pending 0x2743010
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2743010: push   rbx
    0x2743011: mov    rbx,rdi
    0x2743014: call   1e94d00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::size() const@plt>
    0x2743019: cmp    eax,DWORD PTR [rbx+0x4c]
    0x274301c: jbe    2743021
    0x274301e: mov    DWORD PTR [rbx+0x4c],eax
    0x2743021: pop    rbx
    0x2743022: ret
    */
    xp2::unimplemented(0x2743010);
}

// XP2 pending 0x2745220
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2745220: push   rbx
    0x2745221: mov    rbx,rdi
    0x2745224: call   1e0e610 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::FindAndRemove(unsigned int)@plt>
    0x2745229: test   rax,rax
    0x274522c: je     274523a
    0x274522e: mov    rdi,rbx
    0x2745231: mov    rsi,rax
    0x2745234: pop    rbx
    0x2745235: jmp    1f42450 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*)@plt>
    0x274523a: pop    rbx
    0x274523b: ret
    */
    xp2::unimplemented(0x2745220);
}

// XP2 pending 0x2745240
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2745240: push   rbp
    0x2745241: push   rbx
    0x2745242: push   rax
    0x2745243: mov    ebp,esi
    0x2745245: mov    rbx,rdi
    0x2745248: call   1e94d00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::size() const@plt>
    0x274524d: test   eax,eax
    0x274524f: je     2745258
    0x2745251: add    rsp,0x8
    0x2745255: pop    rbx
    0x2745256: pop    rbp
    0x2745257: ret
    0x2745258: mov    rdi,rbx
    0x274525b: add    rsp,0x8
    0x274525f: test   ebp,ebp
    0x2745261: je     274526a
    0x2745263: pop    rbx
    0x2745264: pop    rbp
    0x2745265: jmp    1f4e880 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::capacity() const@plt>
    0x274526a: pop    rbx
    0x274526b: pop    rbp
    0x274526c: jmp    1ef4270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::destroy()@plt>
    */
    xp2::unimplemented(0x2745240);
}

// XP2 pending 0x2745280
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2745280: push   r15
    0x2745282: push   r14
    0x2745284: push   rbx
    0x2745285: sub    rsp,0x10
    0x2745289: mov    rbx,rdi
    0x274528c: mov    DWORD PTR [rsp+0xc],esi
    0x2745290: add    rbx,0x20
    0x2745294: lea    rsi,[rsp+0xc]
    0x2745299: mov    rdi,rbx
    0x274529c: call   1f5a8c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27452a1: mov    r14,rax
    0x27452a4: mov    rdi,rbx
    0x27452a7: call   1ee6da0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27452ac: cmp    r14,rax
    0x27452af: je     27452c2
    0x27452b1: mov    r15,QWORD PTR [r14+0x8]
    0x27452b5: mov    rdi,rbx
    0x27452b8: mov    rsi,r14
    0x27452bb: call   1e43300 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>*>*)@plt>
    0x27452c0: jmp    27452c5
    0x27452c2: xor    r15d,r15d
    0x27452c5: mov    rax,r15
    0x27452c8: add    rsp,0x10
    0x27452cc: pop    rbx
    0x27452cd: pop    r14
    0x27452cf: pop    r15
    0x27452d1: ret
    */
    xp2::unimplemented(0x2745280);
}

// XP2 pending 0x273dcd0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x273dcd0: push   r15
    0x273dcd2: push   r14
    0x273dcd4: push   rbx
    0x273dcd5: sub    rsp,0x10
    0x273dcd9: mov    rbx,rdi
    0x273dcdc: call   1ed8830 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x273dce1: lea    r14,[rbx+0x20]
    0x273dce5: lea    rsi,[rip+0x6bdf3c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x273dcec: mov    r15,rsp
    0x273dcef: mov    rdi,r15
    0x273dcf2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x273dcf7: lea    rsi,[rsp+0x8]
    0x273dcfc: mov    rdi,r14
    0x273dcff: mov    rdx,r15
    0x273dd02: call   1f5c1a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x273dd07: mov    QWORD PTR [rbx+0x48],0x0
    0x273dd0f: add    rsp,0x10
    0x273dd13: pop    rbx
    0x273dd14: pop    r14
    0x273dd16: pop    r15
    0x273dd18: ret
    0x273dd19: mov    r14,rax
    0x273dd1c: mov    rdi,rbx
    0x273dd1f: call   1f69db0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x273dd24: mov    rdi,r14
    0x273dd27: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x273dcd0);
}

// XP2 pending 0x273dd30
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x273dd30: push   rbx
    0x273dd31: mov    rbx,rdi
    0x273dd34: lea    rdi,[rbx+0x20]
    0x273dd38: call   1ec8a90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273dd3d: mov    rdi,rbx
    0x273dd40: pop    rbx
    0x273dd41: jmp    1f69db0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x273dd30);
}

// XP2 pending 0x273ddc0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::destroy() {
    /* XP2 assembly
    0x273ddc0: jmp    1f7e5f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::clear()@plt>
    */
    xp2::unimplemented(0x273ddc0);
}

// XP2 pending 0x273df10
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::size() const {
    /* XP2 assembly
    0x273df10: jmp    1e97c10 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x273df10);
}

// XP2 pending 0x273df20
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::capacity() const {
    /* XP2 assembly
    0x273df20: jmp    1e82080 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x273df20);
}

// XP2 pending 0x273df30
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::entry_size() const {
    /* XP2 assembly
    0x273df30: mov    eax,0x58
    0x273df35: ret
    */
    xp2::unimplemented(0x273df30);
}

// XP2 pending 0x273df40
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::max_allocated() const {
    /* XP2 assembly
    0x273df40: mov    eax,DWORD PTR [rdi+0x4c]
    0x273df43: ret
    */
    xp2::unimplemented(0x273df40);
}

// XP2 pending 0x273e1d0
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>"> && x) {
    /* XP2 assembly
    0x273e1d0: push   r14
    0x273e1d2: push   rbx
    0x273e1d3: push   rax
    0x273e1d4: mov    rbx,rdi
    0x273e1d7: call   1e358d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>&&)@plt>
    0x273e1dc: mov    r14,rax
    0x273e1df: test   r14,r14
    0x273e1e2: je     273e209
    0x273e1e4: lea    rdi,[rbx+0x20]
    0x273e1e8: lea    rsi,[rbx+0x48]
    0x273e1ec: call   1e956b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x273e1f1: mov    QWORD PTR [rax],r14
    0x273e1f4: mov    r14d,DWORD PTR [rbx+0x48]
    0x273e1f8: lea    eax,[r14+0x1]
    0x273e1fc: mov    DWORD PTR [rbx+0x48],eax
    0x273e1ff: mov    rdi,rbx
    0x273e202: call   1f68090 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::UpdateMaxAllocated()@plt>
    0x273e207: jmp    273e20f
    0x273e209: mov    r14d,0xffffffff
    0x273e20f: mov    eax,r14d
    0x273e212: add    rsp,0x8
    0x273e216: pop    rbx
    0x273e217: pop    r14
    0x273e219: ret
    */
    xp2::unimplemented(0x273e1d0);
}

// XP2 pending 0x273e440
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x273e440: push   r14
    0x273e442: push   rbx
    0x273e443: push   rax
    0x273e444: mov    rbx,rdi
    0x273e447: mov    DWORD PTR [rsp+0x4],esi
    0x273e44b: add    rbx,0x20
    0x273e44f: lea    rsi,[rsp+0x4]
    0x273e454: mov    rdi,rbx
    0x273e457: call   1e09ec0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x273e45c: mov    r14,rax
    0x273e45f: mov    rdi,rbx
    0x273e462: call   1fa9250 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x273e467: cmp    r14,rax
    0x273e46a: setne  al
    0x273e46d: add    rsp,0x8
    0x273e471: pop    rbx
    0x273e472: pop    r14
    0x273e474: ret
    */
    xp2::unimplemented(0x273e440);
}

// XP2 pending 0x273e480
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x273e480: push   rax
    0x273e481: mov    DWORD PTR [rsp+0x4],esi
    0x273e485: add    rdi,0x20
    0x273e489: lea    rsi,[rsp+0x4]
    0x273e48e: call   1e33c90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x273e493: mov    rax,QWORD PTR [rax+0x8]
    0x273e497: pop    rcx
    0x273e498: ret
    */
    xp2::unimplemented(0x273e480);
}

// XP2 pending 0x2740e00
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::clear() {
    /* XP2 assembly
    0x2740e00: push   r15
    0x2740e02: push   r14
    0x2740e04: push   r12
    0x2740e06: push   rbx
    0x2740e07: sub    rsp,0x38
    0x2740e0b: mov    r14,rdi
    0x2740e0e: call   1f5c8f0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2740e13: lea    rbx,[r14+0x20]
    0x2740e17: mov    rdi,rbx
    0x2740e1a: call   1e100a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x2740e1f: lea    rsi,[rip+0x6bae02]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2740e26: mov    r15,rsp
    0x2740e29: mov    rdi,r15
    0x2740e2c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2740e31: lea    r12,[rsp+0x10]
    0x2740e36: lea    rsi,[rsp+0x8]
    0x2740e3b: mov    rdi,r12
    0x2740e3e: mov    rdx,r15
    0x2740e41: call   1f5c1a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2740e46: mov    rdi,rbx
    0x2740e49: mov    rsi,r12
    0x2740e4c: call   1e8cac0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2740e51: lea    rdi,[rsp+0x10]
    0x2740e56: call   1ec8a90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2740e5b: mov    QWORD PTR [r14+0x48],0x0
    0x2740e63: add    rsp,0x38
    0x2740e67: pop    rbx
    0x2740e68: pop    r12
    0x2740e6a: pop    r14
    0x2740e6c: pop    r15
    0x2740e6e: ret
    0x2740e6f: mov    rbx,rax
    0x2740e72: lea    rdi,[rsp+0x10]
    0x2740e77: call   1ec8a90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2740e7c: mov    rdi,rbx
    0x2740e7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2740e00);
}

// XP2 pending 0x2743bd0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2743bd0: push   rbx
    0x2743bd1: mov    rbx,rdi
    0x2743bd4: call   1f0df90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::size() const@plt>
    0x2743bd9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x2743bdc: jbe    2743be1
    0x2743bde: mov    DWORD PTR [rbx+0x4c],eax
    0x2743be1: pop    rbx
    0x2743be2: ret
    */
    xp2::unimplemented(0x2743bd0);
}

// XP2 pending 0x2745500
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2745500: push   rbx
    0x2745501: mov    rbx,rdi
    0x2745504: call   1f04300 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::FindAndRemove(unsigned int)@plt>
    0x2745509: test   rax,rax
    0x274550c: je     274551a
    0x274550e: mov    rdi,rbx
    0x2745511: mov    rsi,rax
    0x2745514: pop    rbx
    0x2745515: jmp    1f5f080 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*)@plt>
    0x274551a: pop    rbx
    0x274551b: ret
    */
    xp2::unimplemented(0x2745500);
}

// XP2 pending 0x2745520
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2745520: push   rbp
    0x2745521: push   rbx
    0x2745522: push   rax
    0x2745523: mov    ebp,esi
    0x2745525: mov    rbx,rdi
    0x2745528: call   1f0df90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::size() const@plt>
    0x274552d: test   eax,eax
    0x274552f: je     2745538
    0x2745531: add    rsp,0x8
    0x2745535: pop    rbx
    0x2745536: pop    rbp
    0x2745537: ret
    0x2745538: mov    rdi,rbx
    0x274553b: add    rsp,0x8
    0x274553f: test   ebp,ebp
    0x2745541: je     274554a
    0x2745543: pop    rbx
    0x2745544: pop    rbp
    0x2745545: jmp    1e6e4e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::capacity() const@plt>
    0x274554a: pop    rbx
    0x274554b: pop    rbp
    0x274554c: jmp    1f94eb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::destroy()@plt>
    */
    xp2::unimplemented(0x2745520);
}

// XP2 pending 0x2745560
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2745560: push   r15
    0x2745562: push   r14
    0x2745564: push   rbx
    0x2745565: sub    rsp,0x10
    0x2745569: mov    rbx,rdi
    0x274556c: mov    DWORD PTR [rsp+0xc],esi
    0x2745570: add    rbx,0x20
    0x2745574: lea    rsi,[rsp+0xc]
    0x2745579: mov    rdi,rbx
    0x274557c: call   1e33c90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2745581: mov    r14,rax
    0x2745584: mov    rdi,rbx
    0x2745587: call   1e50140 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x274558c: cmp    r14,rax
    0x274558f: je     27455a2
    0x2745591: mov    r15,QWORD PTR [r14+0x8]
    0x2745595: mov    rdi,rbx
    0x2745598: mov    rsi,r14
    0x274559b: call   1e425a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>*>*)@plt>
    0x27455a0: jmp    27455a5
    0x27455a2: xor    r15d,r15d
    0x27455a5: mov    rax,r15
    0x27455a8: add    rsp,0x10
    0x27455ac: pop    rbx
    0x27455ad: pop    r14
    0x27455af: pop    r15
    0x27455b1: ret
    */
    xp2::unimplemented(0x2745560);
}

// XP2 pending 0x273dad0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x273dad0: push   r15
    0x273dad2: push   r14
    0x273dad4: push   rbx
    0x273dad5: sub    rsp,0x10
    0x273dad9: mov    rbx,rdi
    0x273dadc: call   1f0ff00 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x273dae1: lea    r14,[rbx+0x20]
    0x273dae5: lea    rsi,[rip+0x6be13c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x273daec: mov    r15,rsp
    0x273daef: mov    rdi,r15
    0x273daf2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x273daf7: lea    rsi,[rsp+0x8]
    0x273dafc: mov    rdi,r14
    0x273daff: mov    rdx,r15
    0x273db02: call   1ef7890 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x273db07: mov    QWORD PTR [rbx+0x48],0x0
    0x273db0f: add    rsp,0x10
    0x273db13: pop    rbx
    0x273db14: pop    r14
    0x273db16: pop    r15
    0x273db18: ret
    0x273db19: mov    r14,rax
    0x273db1c: mov    rdi,rbx
    0x273db1f: call   1f63550 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x273db24: mov    rdi,r14
    0x273db27: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x273dad0);
}

// XP2 pending 0x273db30
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x273db30: push   rbx
    0x273db31: mov    rbx,rdi
    0x273db34: lea    rdi,[rbx+0x20]
    0x273db38: call   1e2f5f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273db3d: mov    rdi,rbx
    0x273db40: pop    rbx
    0x273db41: jmp    1f63550 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x273db30);
}

// XP2 pending 0x273dd80
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::destroy() {
    /* XP2 assembly
    0x273dd80: jmp    1f78110 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::clear()@plt>
    */
    xp2::unimplemented(0x273dd80);
}

// XP2 pending 0x273de10
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::size() const {
    /* XP2 assembly
    0x273de10: jmp    1f1bc00 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x273de10);
}

// XP2 pending 0x273de20
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::capacity() const {
    /* XP2 assembly
    0x273de20: jmp    1e9fa50 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x273de20);
}

// XP2 pending 0x273de30
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::entry_size() const {
    /* XP2 assembly
    0x273de30: mov    eax,0x30
    0x273de35: ret
    */
    xp2::unimplemented(0x273de30);
}

// XP2 pending 0x273de40
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::max_allocated() const {
    /* XP2 assembly
    0x273de40: mov    eax,DWORD PTR [rdi+0x4c]
    0x273de43: ret
    */
    xp2::unimplemented(0x273de40);
}

// XP2 pending 0x273dfe0
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>"> && x) {
    /* XP2 assembly
    0x273dfe0: push   r14
    0x273dfe2: push   rbx
    0x273dfe3: push   rax
    0x273dfe4: mov    rbx,rdi
    0x273dfe7: call   1f9bec0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>&&)@plt>
    0x273dfec: mov    r14,rax
    0x273dfef: test   r14,r14
    0x273dff2: je     273e019
    0x273dff4: lea    rdi,[rbx+0x20]
    0x273dff8: lea    rsi,[rbx+0x48]
    0x273dffc: call   1ee9990 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x273e001: mov    QWORD PTR [rax],r14
    0x273e004: mov    r14d,DWORD PTR [rbx+0x48]
    0x273e008: lea    eax,[r14+0x1]
    0x273e00c: mov    DWORD PTR [rbx+0x48],eax
    0x273e00f: mov    rdi,rbx
    0x273e012: call   1f9cd00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::UpdateMaxAllocated()@plt>
    0x273e017: jmp    273e01f
    0x273e019: mov    r14d,0xffffffff
    0x273e01f: mov    eax,r14d
    0x273e022: add    rsp,0x8
    0x273e026: pop    rbx
    0x273e027: pop    r14
    0x273e029: ret
    */
    xp2::unimplemented(0x273dfe0);
}

// XP2 pending 0x273e2c0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x273e2c0: push   r14
    0x273e2c2: push   rbx
    0x273e2c3: push   rax
    0x273e2c4: mov    rbx,rdi
    0x273e2c7: mov    DWORD PTR [rsp+0x4],esi
    0x273e2cb: add    rbx,0x20
    0x273e2cf: lea    rsi,[rsp+0x4]
    0x273e2d4: mov    rdi,rbx
    0x273e2d7: call   1efd240 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x273e2dc: mov    r14,rax
    0x273e2df: mov    rdi,rbx
    0x273e2e2: call   1f14c60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x273e2e7: cmp    r14,rax
    0x273e2ea: setne  al
    0x273e2ed: add    rsp,0x8
    0x273e2f1: pop    rbx
    0x273e2f2: pop    r14
    0x273e2f4: ret
    */
    xp2::unimplemented(0x273e2c0);
}

// XP2 pending 0x273e300
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x273e300: push   rax
    0x273e301: mov    DWORD PTR [rsp+0x4],esi
    0x273e305: add    rdi,0x20
    0x273e309: lea    rsi,[rsp+0x4]
    0x273e30e: call   1f565e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x273e313: mov    rax,QWORD PTR [rax+0x8]
    0x273e317: pop    rcx
    0x273e318: ret
    */
    xp2::unimplemented(0x273e300);
}

// XP2 pending 0x273e710
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::clear() {
    /* XP2 assembly
    0x273e710: push   r15
    0x273e712: push   r14
    0x273e714: push   r12
    0x273e716: push   rbx
    0x273e717: sub    rsp,0x38
    0x273e71b: mov    r14,rdi
    0x273e71e: call   1eca620 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x273e723: lea    rbx,[r14+0x20]
    0x273e727: mov    rdi,rbx
    0x273e72a: call   1e6c4d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x273e72f: lea    rsi,[rip+0x6bd4f2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x273e736: mov    r15,rsp
    0x273e739: mov    rdi,r15
    0x273e73c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x273e741: lea    r12,[rsp+0x10]
    0x273e746: lea    rsi,[rsp+0x8]
    0x273e74b: mov    rdi,r12
    0x273e74e: mov    rdx,r15
    0x273e751: call   1ef7890 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x273e756: mov    rdi,rbx
    0x273e759: mov    rsi,r12
    0x273e75c: call   1e0d250 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x273e761: lea    rdi,[rsp+0x10]
    0x273e766: call   1e2f5f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273e76b: mov    QWORD PTR [r14+0x48],0x0
    0x273e773: add    rsp,0x38
    0x273e777: pop    rbx
    0x273e778: pop    r12
    0x273e77a: pop    r14
    0x273e77c: pop    r15
    0x273e77e: ret
    0x273e77f: mov    rbx,rax
    0x273e782: lea    rdi,[rsp+0x10]
    0x273e787: call   1e2f5f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273e78c: mov    rdi,rbx
    0x273e78f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x273e710);
}

// XP2 pending 0x27421b0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27421b0: push   rbx
    0x27421b1: mov    rbx,rdi
    0x27421b4: call   1f7cbf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::size() const@plt>
    0x27421b9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27421bc: jbe    27421c1
    0x27421be: mov    DWORD PTR [rbx+0x4c],eax
    0x27421c1: pop    rbx
    0x27421c2: ret
    */
    xp2::unimplemented(0x27421b0);
}

// XP2 pending 0x2744ed0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2744ed0: push   rbx
    0x2744ed1: mov    rbx,rdi
    0x2744ed4: call   1edc390 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::FindAndRemove(unsigned int)@plt>
    0x2744ed9: test   rax,rax
    0x2744edc: je     2744eea
    0x2744ede: mov    rdi,rbx
    0x2744ee1: mov    rsi,rax
    0x2744ee4: pop    rbx
    0x2744ee5: jmp    1ee7e40 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*)@plt>
    0x2744eea: pop    rbx
    0x2744eeb: ret
    */
    xp2::unimplemented(0x2744ed0);
}

// XP2 pending 0x2744ef0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2744ef0: push   rbp
    0x2744ef1: push   rbx
    0x2744ef2: push   rax
    0x2744ef3: mov    ebp,esi
    0x2744ef5: mov    rbx,rdi
    0x2744ef8: call   1f7cbf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::size() const@plt>
    0x2744efd: test   eax,eax
    0x2744eff: je     2744f08
    0x2744f01: add    rsp,0x8
    0x2744f05: pop    rbx
    0x2744f06: pop    rbp
    0x2744f07: ret
    0x2744f08: mov    rdi,rbx
    0x2744f0b: add    rsp,0x8
    0x2744f0f: test   ebp,ebp
    0x2744f11: je     2744f1a
    0x2744f13: pop    rbx
    0x2744f14: pop    rbp
    0x2744f15: jmp    1ed0720 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::capacity() const@plt>
    0x2744f1a: pop    rbx
    0x2744f1b: pop    rbp
    0x2744f1c: jmp    1e6f270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::destroy()@plt>
    */
    xp2::unimplemented(0x2744ef0);
}

// XP2 pending 0x2744f30
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2744f30: push   r15
    0x2744f32: push   r14
    0x2744f34: push   rbx
    0x2744f35: sub    rsp,0x10
    0x2744f39: mov    rbx,rdi
    0x2744f3c: mov    DWORD PTR [rsp+0xc],esi
    0x2744f40: add    rbx,0x20
    0x2744f44: lea    rsi,[rsp+0xc]
    0x2744f49: mov    rdi,rbx
    0x2744f4c: call   1f565e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2744f51: mov    r14,rax
    0x2744f54: mov    rdi,rbx
    0x2744f57: call   1f59e80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x2744f5c: cmp    r14,rax
    0x2744f5f: je     2744f72
    0x2744f61: mov    r15,QWORD PTR [r14+0x8]
    0x2744f65: mov    rdi,rbx
    0x2744f68: mov    rsi,r14
    0x2744f6b: call   1f567a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>*>*)@plt>
    0x2744f70: jmp    2744f75
    0x2744f72: xor    r15d,r15d
    0x2744f75: mov    rax,r15
    0x2744f78: add    rsp,0x10
    0x2744f7c: pop    rbx
    0x2744f7d: pop    r14
    0x2744f7f: pop    r15
    0x2744f81: ret
    */
    xp2::unimplemented(0x2744f30);
}

// XP2 pending 0x273db50
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x273db50: push   r15
    0x273db52: push   r14
    0x273db54: push   rbx
    0x273db55: sub    rsp,0x10
    0x273db59: mov    rbx,rdi
    0x273db5c: call   1e3c1b0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2184, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x273db61: lea    r14,[rbx+0x20]
    0x273db65: lea    rsi,[rip+0x6be0bc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x273db6c: mov    r15,rsp
    0x273db6f: mov    rdi,r15
    0x273db72: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x273db77: lea    rsi,[rsp+0x8]
    0x273db7c: mov    rdi,r14
    0x273db7f: mov    rdx,r15
    0x273db82: call   1e11510 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x273db87: mov    QWORD PTR [rbx+0x48],0x0
    0x273db8f: add    rsp,0x10
    0x273db93: pop    rbx
    0x273db94: pop    r14
    0x273db96: pop    r15
    0x273db98: ret
    0x273db99: mov    r14,rax
    0x273db9c: mov    rdi,rbx
    0x273db9f: call   1e638c0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2184, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x273dba4: mov    rdi,r14
    0x273dba7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x273db50);
}

// XP2 pending 0x273dbb0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x273dbb0: push   rbx
    0x273dbb1: mov    rbx,rdi
    0x273dbb4: lea    rdi,[rbx+0x20]
    0x273dbb8: call   1edff40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273dbbd: mov    rdi,rbx
    0x273dbc0: pop    rbx
    0x273dbc1: jmp    1e638c0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2184, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x273dbb0);
}

// XP2 pending 0x273dd90
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::destroy() {
    /* XP2 assembly
    0x273dd90: jmp    1ea53a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::clear()@plt>
    */
    xp2::unimplemented(0x273dd90);
}

// XP2 pending 0x273de50
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::size() const {
    /* XP2 assembly
    0x273de50: jmp    1e4b090 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2184, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x273de50);
}

// XP2 pending 0x273de60
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::capacity() const {
    /* XP2 assembly
    0x273de60: jmp    1f28ef0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2184, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x273de60);
}

// XP2 pending 0x273de70
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::entry_size() const {
    /* XP2 assembly
    0x273de70: mov    eax,0x88
    0x273de75: ret
    */
    xp2::unimplemented(0x273de70);
}

// XP2 pending 0x273de80
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::max_allocated() const {
    /* XP2 assembly
    0x273de80: mov    eax,DWORD PTR [rdi+0x4c]
    0x273de83: ret
    */
    xp2::unimplemented(0x273de80);
}

// XP2 pending 0x273e050
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>"> && x) {
    /* XP2 assembly
    0x273e050: push   r14
    0x273e052: push   rbx
    0x273e053: push   rax
    0x273e054: mov    rbx,rdi
    0x273e057: call   1f61a70 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2184, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>&&)@plt>
    0x273e05c: mov    r14,rax
    0x273e05f: test   r14,r14
    0x273e062: je     273e089
    0x273e064: lea    rdi,[rbx+0x20]
    0x273e068: lea    rsi,[rbx+0x48]
    0x273e06c: call   1ed1050 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x273e071: mov    QWORD PTR [rax],r14
    0x273e074: mov    r14d,DWORD PTR [rbx+0x48]
    0x273e078: lea    eax,[r14+0x1]
    0x273e07c: mov    DWORD PTR [rbx+0x48],eax
    0x273e07f: mov    rdi,rbx
    0x273e082: call   1e87a80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::UpdateMaxAllocated()@plt>
    0x273e087: jmp    273e08f
    0x273e089: mov    r14d,0xffffffff
    0x273e08f: mov    eax,r14d
    0x273e092: add    rsp,0x8
    0x273e096: pop    rbx
    0x273e097: pop    r14
    0x273e099: ret
    */
    xp2::unimplemented(0x273e050);
}

// XP2 pending 0x273e320
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x273e320: push   r14
    0x273e322: push   rbx
    0x273e323: push   rax
    0x273e324: mov    rbx,rdi
    0x273e327: mov    DWORD PTR [rsp+0x4],esi
    0x273e32b: add    rbx,0x20
    0x273e32f: lea    rsi,[rsp+0x4]
    0x273e334: mov    rdi,rbx
    0x273e337: call   1ec8570 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x273e33c: mov    r14,rax
    0x273e33f: mov    rdi,rbx
    0x273e342: call   1e462e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x273e347: cmp    r14,rax
    0x273e34a: setne  al
    0x273e34d: add    rsp,0x8
    0x273e351: pop    rbx
    0x273e352: pop    r14
    0x273e354: ret
    */
    xp2::unimplemented(0x273e320);
}

// XP2 pending 0x273e360
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x273e360: push   rax
    0x273e361: mov    DWORD PTR [rsp+0x4],esi
    0x273e365: add    rdi,0x20
    0x273e369: lea    rsi,[rsp+0x4]
    0x273e36e: call   1eb39c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x273e373: mov    rax,QWORD PTR [rax+0x8]
    0x273e377: pop    rcx
    0x273e378: ret
    */
    xp2::unimplemented(0x273e360);
}

// XP2 pending 0x273f020
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::clear() {
    /* XP2 assembly
    0x273f020: push   r15
    0x273f022: push   r14
    0x273f024: push   r12
    0x273f026: push   rbx
    0x273f027: sub    rsp,0x38
    0x273f02b: mov    r14,rdi
    0x273f02e: call   1e2add0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2184, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x273f033: lea    rbx,[r14+0x20]
    0x273f037: mov    rdi,rbx
    0x273f03a: call   1f1eca0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x273f03f: lea    rsi,[rip+0x6bcbe2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x273f046: mov    r15,rsp
    0x273f049: mov    rdi,r15
    0x273f04c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x273f051: lea    r12,[rsp+0x10]
    0x273f056: lea    rsi,[rsp+0x8]
    0x273f05b: mov    rdi,r12
    0x273f05e: mov    rdx,r15
    0x273f061: call   1e11510 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x273f066: mov    rdi,rbx
    0x273f069: mov    rsi,r12
    0x273f06c: call   1f1f620 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x273f071: lea    rdi,[rsp+0x10]
    0x273f076: call   1edff40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273f07b: mov    QWORD PTR [r14+0x48],0x0
    0x273f083: add    rsp,0x38
    0x273f087: pop    rbx
    0x273f088: pop    r12
    0x273f08a: pop    r14
    0x273f08c: pop    r15
    0x273f08e: ret
    0x273f08f: mov    rbx,rax
    0x273f092: lea    rdi,[rsp+0x10]
    0x273f097: call   1edff40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x273f09c: mov    rdi,rbx
    0x273f09f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x273f020);
}

// XP2 pending 0x27429d0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27429d0: push   rbx
    0x27429d1: mov    rbx,rdi
    0x27429d4: call   1e1ba40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::size() const@plt>
    0x27429d9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27429dc: jbe    27429e1
    0x27429de: mov    DWORD PTR [rbx+0x4c],eax
    0x27429e1: pop    rbx
    0x27429e2: ret
    */
    xp2::unimplemented(0x27429d0);
}

// XP2 pending 0x27450a0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27450a0: push   rbx
    0x27450a1: mov    rbx,rdi
    0x27450a4: call   1f20ca0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::FindAndRemove(unsigned int)@plt>
    0x27450a9: test   rax,rax
    0x27450ac: je     27450ba
    0x27450ae: mov    rdi,rbx
    0x27450b1: mov    rsi,rax
    0x27450b4: pop    rbx
    0x27450b5: jmp    1e8c430 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2184, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*)@plt>
    0x27450ba: pop    rbx
    0x27450bb: ret
    */
    xp2::unimplemented(0x27450a0);
}

// XP2 pending 0x27450c0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27450c0: push   rbp
    0x27450c1: push   rbx
    0x27450c2: push   rax
    0x27450c3: mov    ebp,esi
    0x27450c5: mov    rbx,rdi
    0x27450c8: call   1e1ba40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::size() const@plt>
    0x27450cd: test   eax,eax
    0x27450cf: je     27450d8
    0x27450d1: add    rsp,0x8
    0x27450d5: pop    rbx
    0x27450d6: pop    rbp
    0x27450d7: ret
    0x27450d8: mov    rdi,rbx
    0x27450db: add    rsp,0x8
    0x27450df: test   ebp,ebp
    0x27450e1: je     27450ea
    0x27450e3: pop    rbx
    0x27450e4: pop    rbp
    0x27450e5: jmp    1e896e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::capacity() const@plt>
    0x27450ea: pop    rbx
    0x27450eb: pop    rbp
    0x27450ec: jmp    1f77eb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::destroy()@plt>
    */
    xp2::unimplemented(0x27450c0);
}

// XP2 pending 0x2745100
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2745100: push   r15
    0x2745102: push   r14
    0x2745104: push   rbx
    0x2745105: sub    rsp,0x10
    0x2745109: mov    rbx,rdi
    0x274510c: mov    DWORD PTR [rsp+0xc],esi
    0x2745110: add    rbx,0x20
    0x2745114: lea    rsi,[rsp+0xc]
    0x2745119: mov    rdi,rbx
    0x274511c: call   1eb39c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2745121: mov    r14,rax
    0x2745124: mov    rdi,rbx
    0x2745127: call   1f0c890 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x274512c: cmp    r14,rax
    0x274512f: je     2745142
    0x2745131: mov    r15,QWORD PTR [r14+0x8]
    0x2745135: mov    rdi,rbx
    0x2745138: mov    rsi,r14
    0x274513b: call   1e50ed0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>*>*)@plt>
    0x2745140: jmp    2745145
    0x2745142: xor    r15d,r15d
    0x2745145: mov    rax,r15
    0x2745148: add    rsp,0x10
    0x274514c: pop    rbx
    0x274514d: pop    r14
    0x274514f: pop    r15
    0x2745151: ret
    */
    xp2::unimplemented(0x2745100);
}

// XP2 pending 0x2748b90
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2748b90: push   r15
    0x2748b92: push   r14
    0x2748b94: push   rbx
    0x2748b95: sub    rsp,0x10
    0x2748b99: mov    rbx,rdi
    0x2748b9c: call   1f64580 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x2748ba1: lea    r14,[rbx+0x20]
    0x2748ba5: lea    rsi,[rip+0x6b307c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2748bac: mov    r15,rsp
    0x2748baf: mov    rdi,r15
    0x2748bb2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2748bb7: lea    rsi,[rsp+0x8]
    0x2748bbc: mov    rdi,r14
    0x2748bbf: mov    rdx,r15
    0x2748bc2: call   1f6cb10 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2748bc7: mov    QWORD PTR [rbx+0x48],0x0
    0x2748bcf: add    rsp,0x10
    0x2748bd3: pop    rbx
    0x2748bd4: pop    r14
    0x2748bd6: pop    r15
    0x2748bd8: ret
    0x2748bd9: mov    r14,rax
    0x2748bdc: mov    rdi,rbx
    0x2748bdf: call   1f5c550 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2748be4: mov    rdi,r14
    0x2748be7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2748b90);
}

// XP2 pending 0x2748bf0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2748bf0: push   rbx
    0x2748bf1: mov    rbx,rdi
    0x2748bf4: lea    rdi,[rbx+0x20]
    0x2748bf8: call   1ecc4c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2748bfd: mov    rdi,rbx
    0x2748c00: pop    rbx
    0x2748c01: jmp    1f5c550 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2748bf0);
}

// XP2 pending 0x2748c30
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::destroy() {
    /* XP2 assembly
    0x2748c30: jmp    1dffde0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::clear()@plt>
    */
    xp2::unimplemented(0x2748c30);
}

// XP2 pending 0x2748c40
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::size() const {
    /* XP2 assembly
    0x2748c40: jmp    1ea3800 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x2748c40);
}

// XP2 pending 0x2748c50
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::capacity() const {
    /* XP2 assembly
    0x2748c50: jmp    1e63f90 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x2748c50);
}

// XP2 pending 0x2748c60
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::entry_size() const {
    /* XP2 assembly
    0x2748c60: mov    eax,0x18
    0x2748c65: ret
    */
    xp2::unimplemented(0x2748c60);
}

// XP2 pending 0x2748c70
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::max_allocated() const {
    /* XP2 assembly
    0x2748c70: mov    eax,DWORD PTR [rdi+0x4c]
    0x2748c73: ret
    */
    xp2::unimplemented(0x2748c70);
}

// XP2 pending 0x2748c80
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::Alloc() {
    /* XP2 assembly
    0x2748c80: push   r14
    0x2748c82: push   rbx
    0x2748c83: push   rax
    0x2748c84: mov    rbx,rdi
    0x2748c87: call   1e561a0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x2748c8c: mov    r14,rax
    0x2748c8f: test   r14,r14
    0x2748c92: je     2748cb9
    0x2748c94: lea    rdi,[rbx+0x20]
    0x2748c98: lea    rsi,[rbx+0x48]
    0x2748c9c: call   1e50990 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2748ca1: mov    QWORD PTR [rax],r14
    0x2748ca4: mov    r14d,DWORD PTR [rbx+0x48]
    0x2748ca8: lea    eax,[r14+0x1]
    0x2748cac: mov    DWORD PTR [rbx+0x48],eax
    0x2748caf: mov    rdi,rbx
    0x2748cb2: call   1e71340 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::UpdateMaxAllocated()@plt>
    0x2748cb7: jmp    2748cbf
    0x2748cb9: mov    r14d,0xffffffff
    0x2748cbf: mov    eax,r14d
    0x2748cc2: add    rsp,0x8
    0x2748cc6: pop    rbx
    0x2748cc7: pop    r14
    0x2748cc9: ret
    */
    xp2::unimplemented(0x2748c80);
}

// XP2 pending 0x2748cd0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2748cd0: push   rax
    0x2748cd1: mov    DWORD PTR [rsp+0x4],esi
    0x2748cd5: add    rdi,0x20
    0x2748cd9: lea    rsi,[rsp+0x4]
    0x2748cde: call   1eda900 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2748ce3: mov    rax,QWORD PTR [rax+0x8]
    0x2748ce7: pop    rcx
    0x2748ce8: ret
    */
    xp2::unimplemented(0x2748cd0);
}

// XP2 pending 0x2748cf0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2748cf0: push   r14
    0x2748cf2: push   rbx
    0x2748cf3: push   rax
    0x2748cf4: mov    rbx,rdi
    0x2748cf7: mov    DWORD PTR [rsp+0x4],esi
    0x2748cfb: add    rbx,0x20
    0x2748cff: lea    rsi,[rsp+0x4]
    0x2748d04: mov    rdi,rbx
    0x2748d07: call   1f4fc70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x2748d0c: mov    r14,rax
    0x2748d0f: mov    rdi,rbx
    0x2748d12: call   1ed3d30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2748d17: cmp    r14,rax
    0x2748d1a: setne  al
    0x2748d1d: add    rsp,0x8
    0x2748d21: pop    rbx
    0x2748d22: pop    r14
    0x2748d24: ret
    */
    xp2::unimplemented(0x2748cf0);
}

// XP2 pending 0x2748d90
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::clear() {
    /* XP2 assembly
    0x2748d90: push   r15
    0x2748d92: push   r14
    0x2748d94: push   r12
    0x2748d96: push   rbx
    0x2748d97: sub    rsp,0x38
    0x2748d9b: mov    r14,rdi
    0x2748d9e: call   1ef7070 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2748da3: lea    rbx,[r14+0x20]
    0x2748da7: mov    rdi,rbx
    0x2748daa: call   1ef0d30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x2748daf: lea    rsi,[rip+0x6b2e72]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2748db6: mov    r15,rsp
    0x2748db9: mov    rdi,r15
    0x2748dbc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2748dc1: lea    r12,[rsp+0x10]
    0x2748dc6: lea    rsi,[rsp+0x8]
    0x2748dcb: mov    rdi,r12
    0x2748dce: mov    rdx,r15
    0x2748dd1: call   1f6cb10 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2748dd6: mov    rdi,rbx
    0x2748dd9: mov    rsi,r12
    0x2748ddc: call   1ec3df0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2748de1: lea    rdi,[rsp+0x10]
    0x2748de6: call   1ecc4c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2748deb: mov    QWORD PTR [r14+0x48],0x0
    0x2748df3: add    rsp,0x38
    0x2748df7: pop    rbx
    0x2748df8: pop    r12
    0x2748dfa: pop    r14
    0x2748dfc: pop    r15
    0x2748dfe: ret
    0x2748dff: mov    rbx,rax
    0x2748e02: lea    rdi,[rsp+0x10]
    0x2748e07: call   1ecc4c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2748e0c: mov    rdi,rbx
    0x2748e0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2748d90);
}

// XP2 pending 0x2749020
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2749020: push   rbx
    0x2749021: mov    rbx,rdi
    0x2749024: call   1dffd90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::size() const@plt>
    0x2749029: cmp    eax,DWORD PTR [rbx+0x4c]
    0x274902c: jbe    2749031
    0x274902e: mov    DWORD PTR [rbx+0x4c],eax
    0x2749031: pop    rbx
    0x2749032: ret
    */
    xp2::unimplemented(0x2749020);
}

// XP2 pending 0x2749960
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2749960: push   rbx
    0x2749961: mov    rbx,rdi
    0x2749964: call   1eff0e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::FindAndRemove(unsigned int)@plt>
    0x2749969: test   rax,rax
    0x274996c: je     274997a
    0x274996e: mov    rdi,rbx
    0x2749971: mov    rsi,rax
    0x2749974: pop    rbx
    0x2749975: jmp    1e2ef80 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*)@plt>
    0x274997a: pop    rbx
    0x274997b: ret
    */
    xp2::unimplemented(0x2749960);
}

// XP2 pending 0x2749980
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2749980: push   rbp
    0x2749981: push   rbx
    0x2749982: push   rax
    0x2749983: mov    ebp,esi
    0x2749985: mov    rbx,rdi
    0x2749988: call   1dffd90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::size() const@plt>
    0x274998d: test   eax,eax
    0x274998f: je     2749998
    0x2749991: add    rsp,0x8
    0x2749995: pop    rbx
    0x2749996: pop    rbp
    0x2749997: ret
    0x2749998: mov    rdi,rbx
    0x274999b: add    rsp,0x8
    0x274999f: test   ebp,ebp
    0x27499a1: je     27499aa
    0x27499a3: pop    rbx
    0x27499a4: pop    rbp
    0x27499a5: jmp    1edad20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::capacity() const@plt>
    0x27499aa: pop    rbx
    0x27499ab: pop    rbp
    0x27499ac: jmp    1ea0ac0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::destroy()@plt>
    */
    xp2::unimplemented(0x2749980);
}

// XP2 pending 0x27499c0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27499c0: push   r15
    0x27499c2: push   r14
    0x27499c4: push   rbx
    0x27499c5: sub    rsp,0x10
    0x27499c9: mov    rbx,rdi
    0x27499cc: mov    DWORD PTR [rsp+0xc],esi
    0x27499d0: add    rbx,0x20
    0x27499d4: lea    rsi,[rsp+0xc]
    0x27499d9: mov    rdi,rbx
    0x27499dc: call   1eda900 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27499e1: mov    r14,rax
    0x27499e4: mov    rdi,rbx
    0x27499e7: call   1f03e40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27499ec: cmp    r14,rax
    0x27499ef: je     2749a02
    0x27499f1: mov    r15,QWORD PTR [r14+0x8]
    0x27499f5: mov    rdi,rbx
    0x27499f8: mov    rsi,r14
    0x27499fb: call   1ec2920 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>*>*)@plt>
    0x2749a00: jmp    2749a05
    0x2749a02: xor    r15d,r15d
    0x2749a05: mov    rax,r15
    0x2749a08: add    rsp,0x10
    0x2749a0c: pop    rbx
    0x2749a0d: pop    r14
    0x2749a0f: pop    r15
    0x2749a11: ret
    */
    xp2::unimplemented(0x27499c0);
}

// XP2 pending 0x274f3e0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x274f3e0: push   r15
    0x274f3e2: push   r14
    0x274f3e4: push   rbx
    0x274f3e5: sub    rsp,0x10
    0x274f3e9: mov    rbx,rdi
    0x274f3ec: call   1e13ce0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x274f3f1: lea    r14,[rbx+0x20]
    0x274f3f5: lea    rsi,[rip+0x6ac82c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x274f3fc: mov    r15,rsp
    0x274f3ff: mov    rdi,r15
    0x274f402: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x274f407: lea    rsi,[rsp+0x8]
    0x274f40c: mov    rdi,r14
    0x274f40f: mov    rdx,r15
    0x274f412: call   1f87920 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x274f417: mov    QWORD PTR [rbx+0x48],0x0
    0x274f41f: add    rsp,0x10
    0x274f423: pop    rbx
    0x274f424: pop    r14
    0x274f426: pop    r15
    0x274f428: ret
    0x274f429: mov    r14,rax
    0x274f42c: mov    rdi,rbx
    0x274f42f: call   1eaa5e0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x274f434: mov    rdi,r14
    0x274f437: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x274f3e0);
}

// XP2 pending 0x274f440
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x274f440: push   rbx
    0x274f441: mov    rbx,rdi
    0x274f444: lea    rdi,[rbx+0x20]
    0x274f448: call   1f516d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x274f44d: mov    rdi,rbx
    0x274f450: pop    rbx
    0x274f451: jmp    1eaa5e0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x274f440);
}

// XP2 pending 0x274f500
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::destroy() {
    /* XP2 assembly
    0x274f500: jmp    1ef93b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::clear()@plt>
    */
    xp2::unimplemented(0x274f500);
}

// XP2 pending 0x274f520
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::size() const {
    /* XP2 assembly
    0x274f520: jmp    1e28650 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x274f520);
}

// XP2 pending 0x274f530
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::capacity() const {
    /* XP2 assembly
    0x274f530: jmp    1f058d0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x274f530);
}

// XP2 pending 0x274f540
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::entry_size() const {
    /* XP2 assembly
    0x274f540: mov    eax,0x78
    0x274f545: ret
    */
    xp2::unimplemented(0x274f540);
}

// XP2 pending 0x274f550
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::max_allocated() const {
    /* XP2 assembly
    0x274f550: mov    eax,DWORD PTR [rdi+0x4c]
    0x274f553: ret
    */
    xp2::unimplemented(0x274f550);
}

// XP2 pending 0x274f5a0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::Alloc() {
    /* XP2 assembly
    0x274f5a0: push   r14
    0x274f5a2: push   rbx
    0x274f5a3: push   rax
    0x274f5a4: mov    rbx,rdi
    0x274f5a7: call   1eb5790 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x274f5ac: mov    r14,rax
    0x274f5af: test   r14,r14
    0x274f5b2: je     274f5d9
    0x274f5b4: lea    rdi,[rbx+0x20]
    0x274f5b8: lea    rsi,[rbx+0x48]
    0x274f5bc: call   1e7cc70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x274f5c1: mov    QWORD PTR [rax],r14
    0x274f5c4: mov    r14d,DWORD PTR [rbx+0x48]
    0x274f5c8: lea    eax,[r14+0x1]
    0x274f5cc: mov    DWORD PTR [rbx+0x48],eax
    0x274f5cf: mov    rdi,rbx
    0x274f5d2: call   1f8ad30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::UpdateMaxAllocated()@plt>
    0x274f5d7: jmp    274f5df
    0x274f5d9: mov    r14d,0xffffffff
    0x274f5df: mov    eax,r14d
    0x274f5e2: add    rsp,0x8
    0x274f5e6: pop    rbx
    0x274f5e7: pop    r14
    0x274f5e9: ret
    */
    xp2::unimplemented(0x274f5a0);
}

// XP2 pending 0x274f5f0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x274f5f0: push   rax
    0x274f5f1: mov    DWORD PTR [rsp+0x4],esi
    0x274f5f5: add    rdi,0x20
    0x274f5f9: lea    rsi,[rsp+0x4]
    0x274f5fe: call   1e1fdd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x274f603: mov    rax,QWORD PTR [rax+0x8]
    0x274f607: pop    rcx
    0x274f608: ret
    */
    xp2::unimplemented(0x274f5f0);
}

// XP2 pending 0x274f680
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x274f680: push   r14
    0x274f682: push   rbx
    0x274f683: push   rax
    0x274f684: mov    rbx,rdi
    0x274f687: mov    DWORD PTR [rsp+0x4],esi
    0x274f68b: add    rbx,0x20
    0x274f68f: lea    rsi,[rsp+0x4]
    0x274f694: mov    rdi,rbx
    0x274f697: call   1e983d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x274f69c: mov    r14,rax
    0x274f69f: mov    rdi,rbx
    0x274f6a2: call   1f2c370 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x274f6a7: cmp    r14,rax
    0x274f6aa: setne  al
    0x274f6ad: add    rsp,0x8
    0x274f6b1: pop    rbx
    0x274f6b2: pop    r14
    0x274f6b4: ret
    */
    xp2::unimplemented(0x274f680);
}

// XP2 pending 0x274f7a0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::clear() {
    /* XP2 assembly
    0x274f7a0: push   r15
    0x274f7a2: push   r14
    0x274f7a4: push   r12
    0x274f7a6: push   rbx
    0x274f7a7: sub    rsp,0x38
    0x274f7ab: mov    r14,rdi
    0x274f7ae: call   1e5db80 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x274f7b3: lea    rbx,[r14+0x20]
    0x274f7b7: mov    rdi,rbx
    0x274f7ba: call   1f7e390 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x274f7bf: lea    rsi,[rip+0x6ac462]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x274f7c6: mov    r15,rsp
    0x274f7c9: mov    rdi,r15
    0x274f7cc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x274f7d1: lea    r12,[rsp+0x10]
    0x274f7d6: lea    rsi,[rsp+0x8]
    0x274f7db: mov    rdi,r12
    0x274f7de: mov    rdx,r15
    0x274f7e1: call   1f87920 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x274f7e6: mov    rdi,rbx
    0x274f7e9: mov    rsi,r12
    0x274f7ec: call   1f5ddf0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x274f7f1: lea    rdi,[rsp+0x10]
    0x274f7f6: call   1f516d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x274f7fb: mov    QWORD PTR [r14+0x48],0x0
    0x274f803: add    rsp,0x38
    0x274f807: pop    rbx
    0x274f808: pop    r12
    0x274f80a: pop    r14
    0x274f80c: pop    r15
    0x274f80e: ret
    0x274f80f: mov    rbx,rax
    0x274f812: lea    rdi,[rsp+0x10]
    0x274f817: call   1f516d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x274f81c: mov    rdi,rbx
    0x274f81f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x274f7a0);
}

// XP2 pending 0x274fc60
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x274fc60: push   rbx
    0x274fc61: mov    rbx,rdi
    0x274fc64: call   1ee0d20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::size() const@plt>
    0x274fc69: cmp    eax,DWORD PTR [rbx+0x4c]
    0x274fc6c: jbe    274fc71
    0x274fc6e: mov    DWORD PTR [rbx+0x4c],eax
    0x274fc71: pop    rbx
    0x274fc72: ret
    */
    xp2::unimplemented(0x274fc60);
}

// XP2 pending 0x2750f50
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2750f50: push   rbx
    0x2750f51: mov    rbx,rdi
    0x2750f54: call   1ee99d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::FindAndRemove(unsigned int)@plt>
    0x2750f59: test   rax,rax
    0x2750f5c: je     2750f6a
    0x2750f5e: mov    rdi,rbx
    0x2750f61: mov    rsi,rax
    0x2750f64: pop    rbx
    0x2750f65: jmp    1eec950 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*)@plt>
    0x2750f6a: pop    rbx
    0x2750f6b: ret
    */
    xp2::unimplemented(0x2750f50);
}

// XP2 pending 0x2750f70
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2750f70: push   rbp
    0x2750f71: push   rbx
    0x2750f72: push   rax
    0x2750f73: mov    ebp,esi
    0x2750f75: mov    rbx,rdi
    0x2750f78: call   1ee0d20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::size() const@plt>
    0x2750f7d: test   eax,eax
    0x2750f7f: je     2750f88
    0x2750f81: add    rsp,0x8
    0x2750f85: pop    rbx
    0x2750f86: pop    rbp
    0x2750f87: ret
    0x2750f88: mov    rdi,rbx
    0x2750f8b: add    rsp,0x8
    0x2750f8f: test   ebp,ebp
    0x2750f91: je     2750f9a
    0x2750f93: pop    rbx
    0x2750f94: pop    rbp
    0x2750f95: jmp    1e5c370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::capacity() const@plt>
    0x2750f9a: pop    rbx
    0x2750f9b: pop    rbp
    0x2750f9c: jmp    1e8b160 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::destroy()@plt>
    */
    xp2::unimplemented(0x2750f70);
}

// XP2 pending 0x2750fb0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2750fb0: push   r15
    0x2750fb2: push   r14
    0x2750fb4: push   rbx
    0x2750fb5: sub    rsp,0x10
    0x2750fb9: mov    rbx,rdi
    0x2750fbc: mov    DWORD PTR [rsp+0xc],esi
    0x2750fc0: add    rbx,0x20
    0x2750fc4: lea    rsi,[rsp+0xc]
    0x2750fc9: mov    rdi,rbx
    0x2750fcc: call   1e1fdd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2750fd1: mov    r14,rax
    0x2750fd4: mov    rdi,rbx
    0x2750fd7: call   1f668e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x2750fdc: cmp    r14,rax
    0x2750fdf: je     2750ff2
    0x2750fe1: mov    r15,QWORD PTR [r14+0x8]
    0x2750fe5: mov    rdi,rbx
    0x2750fe8: mov    rsi,r14
    0x2750feb: call   1f55ba0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>*>*)@plt>
    0x2750ff0: jmp    2750ff5
    0x2750ff2: xor    r15d,r15d
    0x2750ff5: mov    rax,r15
    0x2750ff8: add    rsp,0x10
    0x2750ffc: pop    rbx
    0x2750ffd: pop    r14
    0x2750fff: pop    r15
    0x2751001: ret
    */
    xp2::unimplemented(0x2750fb0);
}

// XP2 pending 0x274f460
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x274f460: push   r15
    0x274f462: push   r14
    0x274f464: push   rbx
    0x274f465: sub    rsp,0x10
    0x274f469: mov    rbx,rdi
    0x274f46c: call   1e20f00 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x274f471: lea    r14,[rbx+0x20]
    0x274f475: lea    rsi,[rip+0x6ac7ac]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x274f47c: mov    r15,rsp
    0x274f47f: mov    rdi,r15
    0x274f482: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x274f487: lea    rsi,[rsp+0x8]
    0x274f48c: mov    rdi,r14
    0x274f48f: mov    rdx,r15
    0x274f492: call   1e55ec0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x274f497: mov    QWORD PTR [rbx+0x48],0x0
    0x274f49f: add    rsp,0x10
    0x274f4a3: pop    rbx
    0x274f4a4: pop    r14
    0x274f4a6: pop    r15
    0x274f4a8: ret
    0x274f4a9: mov    r14,rax
    0x274f4ac: mov    rdi,rbx
    0x274f4af: call   1f85980 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x274f4b4: mov    rdi,r14
    0x274f4b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x274f460);
}

// XP2 pending 0x274f4c0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x274f4c0: push   rbx
    0x274f4c1: mov    rbx,rdi
    0x274f4c4: lea    rdi,[rbx+0x20]
    0x274f4c8: call   1e33700 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x274f4cd: mov    rdi,rbx
    0x274f4d0: pop    rbx
    0x274f4d1: jmp    1f85980 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x274f4c0);
}

// XP2 pending 0x274f510
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::destroy() {
    /* XP2 assembly
    0x274f510: jmp    1ed3340 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::clear()@plt>
    */
    xp2::unimplemented(0x274f510);
}

// XP2 pending 0x274f560
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::size() const {
    /* XP2 assembly
    0x274f560: jmp    1f61360 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x274f560);
}

// XP2 pending 0x274f570
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::capacity() const {
    /* XP2 assembly
    0x274f570: jmp    1fa3fd0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x274f570);
}

// XP2 pending 0x274f580
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::entry_size() const {
    /* XP2 assembly
    0x274f580: mov    eax,0x18
    0x274f585: ret
    */
    xp2::unimplemented(0x274f580);
}

// XP2 pending 0x274f590
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::max_allocated() const {
    /* XP2 assembly
    0x274f590: mov    eax,DWORD PTR [rdi+0x4c]
    0x274f593: ret
    */
    xp2::unimplemented(0x274f590);
}

// XP2 pending 0x274f610
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::Alloc() {
    /* XP2 assembly
    0x274f610: push   r14
    0x274f612: push   rbx
    0x274f613: push   rax
    0x274f614: mov    rbx,rdi
    0x274f617: call   1e11320 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x274f61c: mov    r14,rax
    0x274f61f: test   r14,r14
    0x274f622: je     274f649
    0x274f624: lea    rdi,[rbx+0x20]
    0x274f628: lea    rsi,[rbx+0x48]
    0x274f62c: call   1f5c0e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x274f631: mov    QWORD PTR [rax],r14
    0x274f634: mov    r14d,DWORD PTR [rbx+0x48]
    0x274f638: lea    eax,[r14+0x1]
    0x274f63c: mov    DWORD PTR [rbx+0x48],eax
    0x274f63f: mov    rdi,rbx
    0x274f642: call   1e1f0e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::UpdateMaxAllocated()@plt>
    0x274f647: jmp    274f64f
    0x274f649: mov    r14d,0xffffffff
    0x274f64f: mov    eax,r14d
    0x274f652: add    rsp,0x8
    0x274f656: pop    rbx
    0x274f657: pop    r14
    0x274f659: ret
    */
    xp2::unimplemented(0x274f610);
}

// XP2 pending 0x274f660
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x274f660: push   rax
    0x274f661: mov    DWORD PTR [rsp+0x4],esi
    0x274f665: add    rdi,0x20
    0x274f669: lea    rsi,[rsp+0x4]
    0x274f66e: call   1e50680 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x274f673: mov    rax,QWORD PTR [rax+0x8]
    0x274f677: pop    rcx
    0x274f678: ret
    */
    xp2::unimplemented(0x274f660);
}

// XP2 pending 0x274f6c0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x274f6c0: push   r14
    0x274f6c2: push   rbx
    0x274f6c3: push   rax
    0x274f6c4: mov    rbx,rdi
    0x274f6c7: mov    DWORD PTR [rsp+0x4],esi
    0x274f6cb: add    rbx,0x20
    0x274f6cf: lea    rsi,[rsp+0x4]
    0x274f6d4: mov    rdi,rbx
    0x274f6d7: call   1e7bae0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x274f6dc: mov    r14,rax
    0x274f6df: mov    rdi,rbx
    0x274f6e2: call   1ef8410 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x274f6e7: cmp    r14,rax
    0x274f6ea: setne  al
    0x274f6ed: add    rsp,0x8
    0x274f6f1: pop    rbx
    0x274f6f2: pop    r14
    0x274f6f4: ret
    */
    xp2::unimplemented(0x274f6c0);
}

// XP2 pending 0x274f830
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::clear() {
    /* XP2 assembly
    0x274f830: push   r15
    0x274f832: push   r14
    0x274f834: push   r12
    0x274f836: push   rbx
    0x274f837: sub    rsp,0x38
    0x274f83b: mov    r14,rdi
    0x274f83e: call   1f44b60 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x274f843: lea    rbx,[r14+0x20]
    0x274f847: mov    rdi,rbx
    0x274f84a: call   1f77930 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x274f84f: lea    rsi,[rip+0x6ac3d2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x274f856: mov    r15,rsp
    0x274f859: mov    rdi,r15
    0x274f85c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x274f861: lea    r12,[rsp+0x10]
    0x274f866: lea    rsi,[rsp+0x8]
    0x274f86b: mov    rdi,r12
    0x274f86e: mov    rdx,r15
    0x274f871: call   1e55ec0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x274f876: mov    rdi,rbx
    0x274f879: mov    rsi,r12
    0x274f87c: call   1f90920 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x274f881: lea    rdi,[rsp+0x10]
    0x274f886: call   1e33700 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x274f88b: mov    QWORD PTR [r14+0x48],0x0
    0x274f893: add    rsp,0x38
    0x274f897: pop    rbx
    0x274f898: pop    r12
    0x274f89a: pop    r14
    0x274f89c: pop    r15
    0x274f89e: ret
    0x274f89f: mov    rbx,rax
    0x274f8a2: lea    rdi,[rsp+0x10]
    0x274f8a7: call   1e33700 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x274f8ac: mov    rdi,rbx
    0x274f8af: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x274f830);
}

// XP2 pending 0x2750470
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2750470: push   rbx
    0x2750471: mov    rbx,rdi
    0x2750474: call   1e002b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::size() const@plt>
    0x2750479: cmp    eax,DWORD PTR [rbx+0x4c]
    0x275047c: jbe    2750481
    0x275047e: mov    DWORD PTR [rbx+0x4c],eax
    0x2750481: pop    rbx
    0x2750482: ret
    */
    xp2::unimplemented(0x2750470);
}

// XP2 pending 0x2751160
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2751160: push   rbx
    0x2751161: mov    rbx,rdi
    0x2751164: call   1f8d4f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::FindAndRemove(unsigned int)@plt>
    0x2751169: test   rax,rax
    0x275116c: je     275117a
    0x275116e: mov    rdi,rbx
    0x2751171: mov    rsi,rax
    0x2751174: pop    rbx
    0x2751175: jmp    1eae1f0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*)@plt>
    0x275117a: pop    rbx
    0x275117b: ret
    */
    xp2::unimplemented(0x2751160);
}

// XP2 pending 0x2751180
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2751180: push   rbp
    0x2751181: push   rbx
    0x2751182: push   rax
    0x2751183: mov    ebp,esi
    0x2751185: mov    rbx,rdi
    0x2751188: call   1e002b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::size() const@plt>
    0x275118d: test   eax,eax
    0x275118f: je     2751198
    0x2751191: add    rsp,0x8
    0x2751195: pop    rbx
    0x2751196: pop    rbp
    0x2751197: ret
    0x2751198: mov    rdi,rbx
    0x275119b: add    rsp,0x8
    0x275119f: test   ebp,ebp
    0x27511a1: je     27511aa
    0x27511a3: pop    rbx
    0x27511a4: pop    rbp
    0x27511a5: jmp    1e72610 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::capacity() const@plt>
    0x27511aa: pop    rbx
    0x27511ab: pop    rbp
    0x27511ac: jmp    1ee6470 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::destroy()@plt>
    */
    xp2::unimplemented(0x2751180);
}

// XP2 pending 0x27511c0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27511c0: push   r15
    0x27511c2: push   r14
    0x27511c4: push   rbx
    0x27511c5: sub    rsp,0x10
    0x27511c9: mov    rbx,rdi
    0x27511cc: mov    DWORD PTR [rsp+0xc],esi
    0x27511d0: add    rbx,0x20
    0x27511d4: lea    rsi,[rsp+0xc]
    0x27511d9: mov    rdi,rbx
    0x27511dc: call   1e50680 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27511e1: mov    r14,rax
    0x27511e4: mov    rdi,rbx
    0x27511e7: call   1ece220 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27511ec: cmp    r14,rax
    0x27511ef: je     2751202
    0x27511f1: mov    r15,QWORD PTR [r14+0x8]
    0x27511f5: mov    rdi,rbx
    0x27511f8: mov    rsi,r14
    0x27511fb: call   1e98d10 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>*>*)@plt>
    0x2751200: jmp    2751205
    0x2751202: xor    r15d,r15d
    0x2751205: mov    rax,r15
    0x2751208: add    rsp,0x10
    0x275120c: pop    rbx
    0x275120d: pop    r14
    0x275120f: pop    r15
    0x2751211: ret
    */
    xp2::unimplemented(0x27511c0);
}

// XP2 pending 0x2753330
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2753330: push   r15
    0x2753332: push   r14
    0x2753334: push   rbx
    0x2753335: sub    rsp,0x10
    0x2753339: mov    rbx,rdi
    0x275333c: call   1eabfb0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x2753341: lea    r14,[rbx+0x20]
    0x2753345: lea    rsi,[rip+0x6a88dc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x275334c: mov    r15,rsp
    0x275334f: mov    rdi,r15
    0x2753352: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2753357: lea    rsi,[rsp+0x8]
    0x275335c: mov    rdi,r14
    0x275335f: mov    rdx,r15
    0x2753362: call   1ec5920 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2753367: mov    QWORD PTR [rbx+0x48],0x0
    0x275336f: add    rsp,0x10
    0x2753373: pop    rbx
    0x2753374: pop    r14
    0x2753376: pop    r15
    0x2753378: ret
    0x2753379: mov    r14,rax
    0x275337c: mov    rdi,rbx
    0x275337f: call   1e6e760 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2753384: mov    rdi,r14
    0x2753387: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2753330);
}

// XP2 pending 0x2753390
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2753390: push   rbx
    0x2753391: mov    rbx,rdi
    0x2753394: lea    rdi,[rbx+0x20]
    0x2753398: call   1fb15c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275339d: mov    rdi,rbx
    0x27533a0: pop    rbx
    0x27533a1: jmp    1e6e760 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2753390);
}

// XP2 pending 0x2753450
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::destroy() {
    /* XP2 assembly
    0x2753450: jmp    1f4a600 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::clear()@plt>
    */
    xp2::unimplemented(0x2753450);
}

// XP2 pending 0x2753470
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::size() const {
    /* XP2 assembly
    0x2753470: jmp    1f49410 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x2753470);
}

// XP2 pending 0x2753480
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::capacity() const {
    /* XP2 assembly
    0x2753480: jmp    1ef5840 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x2753480);
}

// XP2 pending 0x2753490
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::entry_size() const {
    /* XP2 assembly
    0x2753490: mov    eax,0x20
    0x2753495: ret
    */
    xp2::unimplemented(0x2753490);
}

// XP2 pending 0x27534a0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::max_allocated() const {
    /* XP2 assembly
    0x27534a0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27534a3: ret
    */
    xp2::unimplemented(0x27534a0);
}

// XP2 pending 0x27534f0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::Alloc() {
    /* XP2 assembly
    0x27534f0: push   r14
    0x27534f2: push   rbx
    0x27534f3: push   rax
    0x27534f4: mov    rbx,rdi
    0x27534f7: call   1f67060 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27534fc: mov    r14,rax
    0x27534ff: test   r14,r14
    0x2753502: je     2753529
    0x2753504: lea    rdi,[rbx+0x20]
    0x2753508: lea    rsi,[rbx+0x48]
    0x275350c: call   1f3d9a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2753511: mov    QWORD PTR [rax],r14
    0x2753514: mov    r14d,DWORD PTR [rbx+0x48]
    0x2753518: lea    eax,[r14+0x1]
    0x275351c: mov    DWORD PTR [rbx+0x48],eax
    0x275351f: mov    rdi,rbx
    0x2753522: call   1f64980 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::UpdateMaxAllocated()@plt>
    0x2753527: jmp    275352f
    0x2753529: mov    r14d,0xffffffff
    0x275352f: mov    eax,r14d
    0x2753532: add    rsp,0x8
    0x2753536: pop    rbx
    0x2753537: pop    r14
    0x2753539: ret
    */
    xp2::unimplemented(0x27534f0);
}

// XP2 pending 0x2753540
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2753540: push   rax
    0x2753541: mov    DWORD PTR [rsp+0x4],esi
    0x2753545: add    rdi,0x20
    0x2753549: lea    rsi,[rsp+0x4]
    0x275354e: call   1e52980 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2753553: mov    rax,QWORD PTR [rax+0x8]
    0x2753557: pop    rcx
    0x2753558: ret
    */
    xp2::unimplemented(0x2753540);
}

// XP2 pending 0x27535d0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27535d0: push   r14
    0x27535d2: push   rbx
    0x27535d3: push   rax
    0x27535d4: mov    rbx,rdi
    0x27535d7: mov    DWORD PTR [rsp+0x4],esi
    0x27535db: add    rbx,0x20
    0x27535df: lea    rsi,[rsp+0x4]
    0x27535e4: mov    rdi,rbx
    0x27535e7: call   1f90fa0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27535ec: mov    r14,rax
    0x27535ef: mov    rdi,rbx
    0x27535f2: call   1ebc2c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27535f7: cmp    r14,rax
    0x27535fa: setne  al
    0x27535fd: add    rsp,0x8
    0x2753601: pop    rbx
    0x2753602: pop    r14
    0x2753604: ret
    */
    xp2::unimplemented(0x27535d0);
}

// XP2 pending 0x2753700
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::clear() {
    /* XP2 assembly
    0x2753700: push   r15
    0x2753702: push   r14
    0x2753704: push   r12
    0x2753706: push   rbx
    0x2753707: sub    rsp,0x38
    0x275370b: mov    r14,rdi
    0x275370e: call   1f01540 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2753713: lea    rbx,[r14+0x20]
    0x2753717: mov    rdi,rbx
    0x275371a: call   1f40660 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x275371f: lea    rsi,[rip+0x6a8502]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2753726: mov    r15,rsp
    0x2753729: mov    rdi,r15
    0x275372c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2753731: lea    r12,[rsp+0x10]
    0x2753736: lea    rsi,[rsp+0x8]
    0x275373b: mov    rdi,r12
    0x275373e: mov    rdx,r15
    0x2753741: call   1ec5920 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2753746: mov    rdi,rbx
    0x2753749: mov    rsi,r12
    0x275374c: call   1e779e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2753751: lea    rdi,[rsp+0x10]
    0x2753756: call   1fb15c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275375b: mov    QWORD PTR [r14+0x48],0x0
    0x2753763: add    rsp,0x38
    0x2753767: pop    rbx
    0x2753768: pop    r12
    0x275376a: pop    r14
    0x275376c: pop    r15
    0x275376e: ret
    0x275376f: mov    rbx,rax
    0x2753772: lea    rdi,[rsp+0x10]
    0x2753777: call   1fb15c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275377c: mov    rdi,rbx
    0x275377f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2753700);
}

// XP2 pending 0x2753bc0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2753bc0: push   rbx
    0x2753bc1: mov    rbx,rdi
    0x2753bc4: call   1e4dbf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::size() const@plt>
    0x2753bc9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x2753bcc: jbe    2753bd1
    0x2753bce: mov    DWORD PTR [rbx+0x4c],eax
    0x2753bd1: pop    rbx
    0x2753bd2: ret
    */
    xp2::unimplemented(0x2753bc0);
}

// XP2 pending 0x2754ea0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2754ea0: push   rbx
    0x2754ea1: mov    rbx,rdi
    0x2754ea4: call   1ec7370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::FindAndRemove(unsigned int)@plt>
    0x2754ea9: test   rax,rax
    0x2754eac: je     2754eba
    0x2754eae: mov    rdi,rbx
    0x2754eb1: mov    rsi,rax
    0x2754eb4: pop    rbx
    0x2754eb5: jmp    1f9d3b0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*)@plt>
    0x2754eba: pop    rbx
    0x2754ebb: ret
    */
    xp2::unimplemented(0x2754ea0);
}

// XP2 pending 0x2754ec0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2754ec0: push   rbp
    0x2754ec1: push   rbx
    0x2754ec2: push   rax
    0x2754ec3: mov    ebp,esi
    0x2754ec5: mov    rbx,rdi
    0x2754ec8: call   1e4dbf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::size() const@plt>
    0x2754ecd: test   eax,eax
    0x2754ecf: je     2754ed8
    0x2754ed1: add    rsp,0x8
    0x2754ed5: pop    rbx
    0x2754ed6: pop    rbp
    0x2754ed7: ret
    0x2754ed8: mov    rdi,rbx
    0x2754edb: add    rsp,0x8
    0x2754edf: test   ebp,ebp
    0x2754ee1: je     2754eea
    0x2754ee3: pop    rbx
    0x2754ee4: pop    rbp
    0x2754ee5: jmp    1ed1ac0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::capacity() const@plt>
    0x2754eea: pop    rbx
    0x2754eeb: pop    rbp
    0x2754eec: jmp    1f2ac30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::destroy()@plt>
    */
    xp2::unimplemented(0x2754ec0);
}

// XP2 pending 0x2754f00
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2754f00: push   r15
    0x2754f02: push   r14
    0x2754f04: push   rbx
    0x2754f05: sub    rsp,0x10
    0x2754f09: mov    rbx,rdi
    0x2754f0c: mov    DWORD PTR [rsp+0xc],esi
    0x2754f10: add    rbx,0x20
    0x2754f14: lea    rsi,[rsp+0xc]
    0x2754f19: mov    rdi,rbx
    0x2754f1c: call   1e52980 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2754f21: mov    r14,rax
    0x2754f24: mov    rdi,rbx
    0x2754f27: call   1f2d060 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x2754f2c: cmp    r14,rax
    0x2754f2f: je     2754f42
    0x2754f31: mov    r15,QWORD PTR [r14+0x8]
    0x2754f35: mov    rdi,rbx
    0x2754f38: mov    rsi,r14
    0x2754f3b: call   1e44c40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>*>*)@plt>
    0x2754f40: jmp    2754f45
    0x2754f42: xor    r15d,r15d
    0x2754f45: mov    rax,r15
    0x2754f48: add    rsp,0x10
    0x2754f4c: pop    rbx
    0x2754f4d: pop    r14
    0x2754f4f: pop    r15
    0x2754f51: ret
    */
    xp2::unimplemented(0x2754f00);
}

// XP2 pending 0x27533b0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27533b0: push   r15
    0x27533b2: push   r14
    0x27533b4: push   rbx
    0x27533b5: sub    rsp,0x10
    0x27533b9: mov    rbx,rdi
    0x27533bc: call   1f55fe0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27533c1: lea    r14,[rbx+0x20]
    0x27533c5: lea    rsi,[rip+0x6a885c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27533cc: mov    r15,rsp
    0x27533cf: mov    rdi,r15
    0x27533d2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27533d7: lea    rsi,[rsp+0x8]
    0x27533dc: mov    rdi,r14
    0x27533df: mov    rdx,r15
    0x27533e2: call   1ea75a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27533e7: mov    QWORD PTR [rbx+0x48],0x0
    0x27533ef: add    rsp,0x10
    0x27533f3: pop    rbx
    0x27533f4: pop    r14
    0x27533f6: pop    r15
    0x27533f8: ret
    0x27533f9: mov    r14,rax
    0x27533fc: mov    rdi,rbx
    0x27533ff: call   1f590c0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2753404: mov    rdi,r14
    0x2753407: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27533b0);
}

// XP2 pending 0x2753410
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2753410: push   rbx
    0x2753411: mov    rbx,rdi
    0x2753414: lea    rdi,[rbx+0x20]
    0x2753418: call   1ec0fa0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275341d: mov    rdi,rbx
    0x2753420: pop    rbx
    0x2753421: jmp    1f590c0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2753410);
}

// XP2 pending 0x2753460
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::destroy() {
    /* XP2 assembly
    0x2753460: jmp    1ea6fc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::clear()@plt>
    */
    xp2::unimplemented(0x2753460);
}

// XP2 pending 0x27534b0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::size() const {
    /* XP2 assembly
    0x27534b0: jmp    1e59980 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27534b0);
}

// XP2 pending 0x27534c0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::capacity() const {
    /* XP2 assembly
    0x27534c0: jmp    1f0cc40 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27534c0);
}

// XP2 pending 0x27534d0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::entry_size() const {
    /* XP2 assembly
    0x27534d0: mov    eax,0x18
    0x27534d5: ret
    */
    xp2::unimplemented(0x27534d0);
}

// XP2 pending 0x27534e0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::max_allocated() const {
    /* XP2 assembly
    0x27534e0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27534e3: ret
    */
    xp2::unimplemented(0x27534e0);
}

// XP2 pending 0x2753560
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::Alloc() {
    /* XP2 assembly
    0x2753560: push   r14
    0x2753562: push   rbx
    0x2753563: push   rax
    0x2753564: mov    rbx,rdi
    0x2753567: call   1e5c0a0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x275356c: mov    r14,rax
    0x275356f: test   r14,r14
    0x2753572: je     2753599
    0x2753574: lea    rdi,[rbx+0x20]
    0x2753578: lea    rsi,[rbx+0x48]
    0x275357c: call   1e77140 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2753581: mov    QWORD PTR [rax],r14
    0x2753584: mov    r14d,DWORD PTR [rbx+0x48]
    0x2753588: lea    eax,[r14+0x1]
    0x275358c: mov    DWORD PTR [rbx+0x48],eax
    0x275358f: mov    rdi,rbx
    0x2753592: call   1f2ae50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::UpdateMaxAllocated()@plt>
    0x2753597: jmp    275359f
    0x2753599: mov    r14d,0xffffffff
    0x275359f: mov    eax,r14d
    0x27535a2: add    rsp,0x8
    0x27535a6: pop    rbx
    0x27535a7: pop    r14
    0x27535a9: ret
    */
    xp2::unimplemented(0x2753560);
}

// XP2 pending 0x27535b0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27535b0: push   rax
    0x27535b1: mov    DWORD PTR [rsp+0x4],esi
    0x27535b5: add    rdi,0x20
    0x27535b9: lea    rsi,[rsp+0x4]
    0x27535be: call   1e89cb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27535c3: mov    rax,QWORD PTR [rax+0x8]
    0x27535c7: pop    rcx
    0x27535c8: ret
    */
    xp2::unimplemented(0x27535b0);
}

// XP2 pending 0x2753620
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2753620: push   r14
    0x2753622: push   rbx
    0x2753623: push   rax
    0x2753624: mov    rbx,rdi
    0x2753627: mov    DWORD PTR [rsp+0x4],esi
    0x275362b: add    rbx,0x20
    0x275362f: lea    rsi,[rsp+0x4]
    0x2753634: mov    rdi,rbx
    0x2753637: call   1fa73b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x275363c: mov    r14,rax
    0x275363f: mov    rdi,rbx
    0x2753642: call   1eea090 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2753647: cmp    r14,rax
    0x275364a: setne  al
    0x275364d: add    rsp,0x8
    0x2753651: pop    rbx
    0x2753652: pop    r14
    0x2753654: ret
    */
    xp2::unimplemented(0x2753620);
}

// XP2 pending 0x2753790
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::clear() {
    /* XP2 assembly
    0x2753790: push   r15
    0x2753792: push   r14
    0x2753794: push   r12
    0x2753796: push   rbx
    0x2753797: sub    rsp,0x38
    0x275379b: mov    r14,rdi
    0x275379e: call   1f4c3d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27537a3: lea    rbx,[r14+0x20]
    0x27537a7: mov    rdi,rbx
    0x27537aa: call   1f37ab0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27537af: lea    rsi,[rip+0x6a8472]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27537b6: mov    r15,rsp
    0x27537b9: mov    rdi,r15
    0x27537bc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27537c1: lea    r12,[rsp+0x10]
    0x27537c6: lea    rsi,[rsp+0x8]
    0x27537cb: mov    rdi,r12
    0x27537ce: mov    rdx,r15
    0x27537d1: call   1ea75a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27537d6: mov    rdi,rbx
    0x27537d9: mov    rsi,r12
    0x27537dc: call   1e0f150 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27537e1: lea    rdi,[rsp+0x10]
    0x27537e6: call   1ec0fa0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27537eb: mov    QWORD PTR [r14+0x48],0x0
    0x27537f3: add    rsp,0x38
    0x27537f7: pop    rbx
    0x27537f8: pop    r12
    0x27537fa: pop    r14
    0x27537fc: pop    r15
    0x27537fe: ret
    0x27537ff: mov    rbx,rax
    0x2753802: lea    rdi,[rsp+0x10]
    0x2753807: call   1ec0fa0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275380c: mov    rdi,rbx
    0x275380f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2753790);
}

// XP2 pending 0x27543c0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27543c0: push   rbx
    0x27543c1: mov    rbx,rdi
    0x27543c4: call   1eb1300 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::size() const@plt>
    0x27543c9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27543cc: jbe    27543d1
    0x27543ce: mov    DWORD PTR [rbx+0x4c],eax
    0x27543d1: pop    rbx
    0x27543d2: ret
    */
    xp2::unimplemented(0x27543c0);
}

// XP2 pending 0x2755070
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2755070: push   rbx
    0x2755071: mov    rbx,rdi
    0x2755074: call   1f516c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::FindAndRemove(unsigned int)@plt>
    0x2755079: test   rax,rax
    0x275507c: je     275508a
    0x275507e: mov    rdi,rbx
    0x2755081: mov    rsi,rax
    0x2755084: pop    rbx
    0x2755085: jmp    1ef0500 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*)@plt>
    0x275508a: pop    rbx
    0x275508b: ret
    */
    xp2::unimplemented(0x2755070);
}

// XP2 pending 0x2755090
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2755090: push   rbp
    0x2755091: push   rbx
    0x2755092: push   rax
    0x2755093: mov    ebp,esi
    0x2755095: mov    rbx,rdi
    0x2755098: call   1eb1300 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::size() const@plt>
    0x275509d: test   eax,eax
    0x275509f: je     27550a8
    0x27550a1: add    rsp,0x8
    0x27550a5: pop    rbx
    0x27550a6: pop    rbp
    0x27550a7: ret
    0x27550a8: mov    rdi,rbx
    0x27550ab: add    rsp,0x8
    0x27550af: test   ebp,ebp
    0x27550b1: je     27550ba
    0x27550b3: pop    rbx
    0x27550b4: pop    rbp
    0x27550b5: jmp    1f6ccb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::capacity() const@plt>
    0x27550ba: pop    rbx
    0x27550bb: pop    rbp
    0x27550bc: jmp    1e94df0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::destroy()@plt>
    */
    xp2::unimplemented(0x2755090);
}

// XP2 pending 0x27550d0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27550d0: push   r15
    0x27550d2: push   r14
    0x27550d4: push   rbx
    0x27550d5: sub    rsp,0x10
    0x27550d9: mov    rbx,rdi
    0x27550dc: mov    DWORD PTR [rsp+0xc],esi
    0x27550e0: add    rbx,0x20
    0x27550e4: lea    rsi,[rsp+0xc]
    0x27550e9: mov    rdi,rbx
    0x27550ec: call   1e89cb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27550f1: mov    r14,rax
    0x27550f4: mov    rdi,rbx
    0x27550f7: call   1e9c4c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27550fc: cmp    r14,rax
    0x27550ff: je     2755112
    0x2755101: mov    r15,QWORD PTR [r14+0x8]
    0x2755105: mov    rdi,rbx
    0x2755108: mov    rsi,r14
    0x275510b: call   1e05370 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>*>*)@plt>
    0x2755110: jmp    2755115
    0x2755112: xor    r15d,r15d
    0x2755115: mov    rax,r15
    0x2755118: add    rsp,0x10
    0x275511c: pop    rbx
    0x275511d: pop    r14
    0x275511f: pop    r15
    0x2755121: ret
    */
    xp2::unimplemented(0x27550d0);
}

// XP2 pending 0x274d680
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x274d680: push   r15
    0x274d682: push   r14
    0x274d684: push   rbx
    0x274d685: sub    rsp,0x10
    0x274d689: mov    rbx,rdi
    0x274d68c: call   1ed2520 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x274d691: lea    r14,[rbx+0x20]
    0x274d695: lea    rsi,[rip+0x6ae58c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x274d69c: mov    r15,rsp
    0x274d69f: mov    rdi,r15
    0x274d6a2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x274d6a7: lea    rsi,[rsp+0x8]
    0x274d6ac: mov    rdi,r14
    0x274d6af: mov    rdx,r15
    0x274d6b2: call   1ee8770 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x274d6b7: mov    QWORD PTR [rbx+0x48],0x0
    0x274d6bf: add    rsp,0x10
    0x274d6c3: pop    rbx
    0x274d6c4: pop    r14
    0x274d6c6: pop    r15
    0x274d6c8: ret
    0x274d6c9: mov    r14,rax
    0x274d6cc: mov    rdi,rbx
    0x274d6cf: call   1ecd410 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x274d6d4: mov    rdi,r14
    0x274d6d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x274d680);
}

// XP2 pending 0x274d6e0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x274d6e0: push   rbx
    0x274d6e1: mov    rbx,rdi
    0x274d6e4: lea    rdi,[rbx+0x20]
    0x274d6e8: call   1eaf5b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x274d6ed: mov    rdi,rbx
    0x274d6f0: pop    rbx
    0x274d6f1: jmp    1ecd410 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x274d6e0);
}

// XP2 pending 0x274d720
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::destroy() {
    /* XP2 assembly
    0x274d720: jmp    1e89770 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::clear()@plt>
    */
    xp2::unimplemented(0x274d720);
}

// XP2 pending 0x274d730
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::size() const {
    /* XP2 assembly
    0x274d730: jmp    1eedeb0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x274d730);
}

// XP2 pending 0x274d740
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::capacity() const {
    /* XP2 assembly
    0x274d740: jmp    1e06120 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x274d740);
}

// XP2 pending 0x274d750
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::entry_size() const {
    /* XP2 assembly
    0x274d750: mov    eax,0x9130
    0x274d755: ret
    */
    xp2::unimplemented(0x274d750);
}

// XP2 pending 0x274d760
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::max_allocated() const {
    /* XP2 assembly
    0x274d760: mov    eax,DWORD PTR [rdi+0x4c]
    0x274d763: ret
    */
    xp2::unimplemented(0x274d760);
}

// XP2 pending 0x274d770
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::Alloc() {
    /* XP2 assembly
    0x274d770: push   r14
    0x274d772: push   rbx
    0x274d773: push   rax
    0x274d774: mov    rbx,rdi
    0x274d777: call   1efaa40 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x274d77c: mov    r14,rax
    0x274d77f: test   r14,r14
    0x274d782: je     274d7a9
    0x274d784: lea    rdi,[rbx+0x20]
    0x274d788: lea    rsi,[rbx+0x48]
    0x274d78c: call   1f7e3c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x274d791: mov    QWORD PTR [rax],r14
    0x274d794: mov    r14d,DWORD PTR [rbx+0x48]
    0x274d798: lea    eax,[r14+0x1]
    0x274d79c: mov    DWORD PTR [rbx+0x48],eax
    0x274d79f: mov    rdi,rbx
    0x274d7a2: call   1ee5560 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::UpdateMaxAllocated()@plt>
    0x274d7a7: jmp    274d7af
    0x274d7a9: mov    r14d,0xffffffff
    0x274d7af: mov    eax,r14d
    0x274d7b2: add    rsp,0x8
    0x274d7b6: pop    rbx
    0x274d7b7: pop    r14
    0x274d7b9: ret
    */
    xp2::unimplemented(0x274d770);
}

// XP2 pending 0x274d7c0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x274d7c0: push   rax
    0x274d7c1: mov    DWORD PTR [rsp+0x4],esi
    0x274d7c5: add    rdi,0x20
    0x274d7c9: lea    rsi,[rsp+0x4]
    0x274d7ce: call   1e709f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x274d7d3: mov    rax,QWORD PTR [rax+0x8]
    0x274d7d7: pop    rcx
    0x274d7d8: ret
    */
    xp2::unimplemented(0x274d7c0);
}

// XP2 pending 0x274d7e0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x274d7e0: push   r14
    0x274d7e2: push   rbx
    0x274d7e3: push   rax
    0x274d7e4: mov    rbx,rdi
    0x274d7e7: mov    DWORD PTR [rsp+0x4],esi
    0x274d7eb: add    rbx,0x20
    0x274d7ef: lea    rsi,[rsp+0x4]
    0x274d7f4: mov    rdi,rbx
    0x274d7f7: call   1f40ed0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x274d7fc: mov    r14,rax
    0x274d7ff: mov    rdi,rbx
    0x274d802: call   1e93710 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x274d807: cmp    r14,rax
    0x274d80a: setne  al
    0x274d80d: add    rsp,0x8
    0x274d811: pop    rbx
    0x274d812: pop    r14
    0x274d814: ret
    */
    xp2::unimplemented(0x274d7e0);
}

// XP2 pending 0x274d880
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::clear() {
    /* XP2 assembly
    0x274d880: push   r15
    0x274d882: push   r14
    0x274d884: push   r12
    0x274d886: push   rbx
    0x274d887: sub    rsp,0x38
    0x274d88b: mov    r14,rdi
    0x274d88e: call   1e43890 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x274d893: lea    rbx,[r14+0x20]
    0x274d897: mov    rdi,rbx
    0x274d89a: call   1e94d20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x274d89f: lea    rsi,[rip+0x6ae382]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x274d8a6: mov    r15,rsp
    0x274d8a9: mov    rdi,r15
    0x274d8ac: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x274d8b1: lea    r12,[rsp+0x10]
    0x274d8b6: lea    rsi,[rsp+0x8]
    0x274d8bb: mov    rdi,r12
    0x274d8be: mov    rdx,r15
    0x274d8c1: call   1ee8770 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x274d8c6: mov    rdi,rbx
    0x274d8c9: mov    rsi,r12
    0x274d8cc: call   1e5f360 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x274d8d1: lea    rdi,[rsp+0x10]
    0x274d8d6: call   1eaf5b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x274d8db: mov    QWORD PTR [r14+0x48],0x0
    0x274d8e3: add    rsp,0x38
    0x274d8e7: pop    rbx
    0x274d8e8: pop    r12
    0x274d8ea: pop    r14
    0x274d8ec: pop    r15
    0x274d8ee: ret
    0x274d8ef: mov    rbx,rax
    0x274d8f2: lea    rdi,[rsp+0x10]
    0x274d8f7: call   1eaf5b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x274d8fc: mov    rdi,rbx
    0x274d8ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x274d880);
}

// XP2 pending 0x274db10
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x274db10: push   rbx
    0x274db11: mov    rbx,rdi
    0x274db14: call   1f3f490 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::size() const@plt>
    0x274db19: cmp    eax,DWORD PTR [rbx+0x4c]
    0x274db1c: jbe    274db21
    0x274db1e: mov    DWORD PTR [rbx+0x4c],eax
    0x274db21: pop    rbx
    0x274db22: ret
    */
    xp2::unimplemented(0x274db10);
}

// XP2 pending 0x274e460
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x274e460: push   rbx
    0x274e461: mov    rbx,rdi
    0x274e464: call   1f23120 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::FindAndRemove(unsigned int)@plt>
    0x274e469: test   rax,rax
    0x274e46c: je     274e47a
    0x274e46e: mov    rdi,rbx
    0x274e471: mov    rsi,rax
    0x274e474: pop    rbx
    0x274e475: jmp    1e0afc0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74344, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*)@plt>
    0x274e47a: pop    rbx
    0x274e47b: ret
    */
    xp2::unimplemented(0x274e460);
}

// XP2 pending 0x274e480
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x274e480: push   rbp
    0x274e481: push   rbx
    0x274e482: push   rax
    0x274e483: mov    ebp,esi
    0x274e485: mov    rbx,rdi
    0x274e488: call   1f3f490 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::size() const@plt>
    0x274e48d: test   eax,eax
    0x274e48f: je     274e498
    0x274e491: add    rsp,0x8
    0x274e495: pop    rbx
    0x274e496: pop    rbp
    0x274e497: ret
    0x274e498: mov    rdi,rbx
    0x274e49b: add    rsp,0x8
    0x274e49f: test   ebp,ebp
    0x274e4a1: je     274e4aa
    0x274e4a3: pop    rbx
    0x274e4a4: pop    rbp
    0x274e4a5: jmp    1e869d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::capacity() const@plt>
    0x274e4aa: pop    rbx
    0x274e4ab: pop    rbp
    0x274e4ac: jmp    1e01660 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::destroy()@plt>
    */
    xp2::unimplemented(0x274e480);
}

// XP2 pending 0x274e4c0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x274e4c0: push   r15
    0x274e4c2: push   r14
    0x274e4c4: push   rbx
    0x274e4c5: sub    rsp,0x10
    0x274e4c9: mov    rbx,rdi
    0x274e4cc: mov    DWORD PTR [rsp+0xc],esi
    0x274e4d0: add    rbx,0x20
    0x274e4d4: lea    rsi,[rsp+0xc]
    0x274e4d9: mov    rdi,rbx
    0x274e4dc: call   1e709f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x274e4e1: mov    r14,rax
    0x274e4e4: mov    rdi,rbx
    0x274e4e7: call   1f1cd60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x274e4ec: cmp    r14,rax
    0x274e4ef: je     274e502
    0x274e4f1: mov    r15,QWORD PTR [r14+0x8]
    0x274e4f5: mov    rdi,rbx
    0x274e4f8: mov    rsi,r14
    0x274e4fb: call   1f3ce30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>*>*)@plt>
    0x274e500: jmp    274e505
    0x274e502: xor    r15d,r15d
    0x274e505: mov    rax,r15
    0x274e508: add    rsp,0x10
    0x274e50c: pop    rbx
    0x274e50d: pop    r14
    0x274e50f: pop    r15
    0x274e511: ret
    */
    xp2::unimplemented(0x274e4c0);
}

// XP2 pending 0x27593e0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27593e0: push   r15
    0x27593e2: push   r14
    0x27593e4: push   rbx
    0x27593e5: sub    rsp,0x10
    0x27593e9: mov    rbx,rdi
    0x27593ec: call   1ea0da0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27593f1: lea    r14,[rbx+0x20]
    0x27593f5: lea    rsi,[rip+0x6a282c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27593fc: mov    r15,rsp
    0x27593ff: mov    rdi,r15
    0x2759402: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2759407: lea    rsi,[rsp+0x8]
    0x275940c: mov    rdi,r14
    0x275940f: mov    rdx,r15
    0x2759412: call   1f843f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2759417: mov    QWORD PTR [rbx+0x48],0x0
    0x275941f: add    rsp,0x10
    0x2759423: pop    rbx
    0x2759424: pop    r14
    0x2759426: pop    r15
    0x2759428: ret
    0x2759429: mov    r14,rax
    0x275942c: mov    rdi,rbx
    0x275942f: call   1e2d750 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2759434: mov    rdi,r14
    0x2759437: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27593e0);
}

// XP2 pending 0x2759440
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2759440: push   rbx
    0x2759441: mov    rbx,rdi
    0x2759444: lea    rdi,[rbx+0x20]
    0x2759448: call   1f0b320 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275944d: mov    rdi,rbx
    0x2759450: pop    rbx
    0x2759451: jmp    1e2d750 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2759440);
}

// XP2 pending 0x2759480
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::destroy() {
    /* XP2 assembly
    0x2759480: jmp    1f45760 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::clear()@plt>
    */
    xp2::unimplemented(0x2759480);
}

// XP2 pending 0x2759490
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::size() const {
    /* XP2 assembly
    0x2759490: jmp    1e38040 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x2759490);
}

// XP2 pending 0x27594a0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::capacity() const {
    /* XP2 assembly
    0x27594a0: jmp    1e456f0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27594a0);
}

// XP2 pending 0x27594b0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::entry_size() const {
    /* XP2 assembly
    0x27594b0: mov    eax,0x50
    0x27594b5: ret
    */
    xp2::unimplemented(0x27594b0);
}

// XP2 pending 0x27594c0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::max_allocated() const {
    /* XP2 assembly
    0x27594c0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27594c3: ret
    */
    xp2::unimplemented(0x27594c0);
}

// XP2 pending 0x27594d0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::Alloc() {
    /* XP2 assembly
    0x27594d0: push   r14
    0x27594d2: push   rbx
    0x27594d3: push   rax
    0x27594d4: mov    rbx,rdi
    0x27594d7: call   1ec4270 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27594dc: mov    r14,rax
    0x27594df: test   r14,r14
    0x27594e2: je     2759509
    0x27594e4: lea    rdi,[rbx+0x20]
    0x27594e8: lea    rsi,[rbx+0x48]
    0x27594ec: call   1fa8820 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27594f1: mov    QWORD PTR [rax],r14
    0x27594f4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27594f8: lea    eax,[r14+0x1]
    0x27594fc: mov    DWORD PTR [rbx+0x48],eax
    0x27594ff: mov    rdi,rbx
    0x2759502: call   1fa2830 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::UpdateMaxAllocated()@plt>
    0x2759507: jmp    275950f
    0x2759509: mov    r14d,0xffffffff
    0x275950f: mov    eax,r14d
    0x2759512: add    rsp,0x8
    0x2759516: pop    rbx
    0x2759517: pop    r14
    0x2759519: ret
    */
    xp2::unimplemented(0x27594d0);
}

// XP2 pending 0x2759520
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2759520: push   rax
    0x2759521: mov    DWORD PTR [rsp+0x4],esi
    0x2759525: add    rdi,0x20
    0x2759529: lea    rsi,[rsp+0x4]
    0x275952e: call   1ef9c50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2759533: mov    rax,QWORD PTR [rax+0x8]
    0x2759537: pop    rcx
    0x2759538: ret
    */
    xp2::unimplemented(0x2759520);
}

// XP2 pending 0x2759540
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2759540: push   r14
    0x2759542: push   rbx
    0x2759543: push   rax
    0x2759544: mov    rbx,rdi
    0x2759547: mov    DWORD PTR [rsp+0x4],esi
    0x275954b: add    rbx,0x20
    0x275954f: lea    rsi,[rsp+0x4]
    0x2759554: mov    rdi,rbx
    0x2759557: call   1e14ba0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x275955c: mov    r14,rax
    0x275955f: mov    rdi,rbx
    0x2759562: call   1ef82a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2759567: cmp    r14,rax
    0x275956a: setne  al
    0x275956d: add    rsp,0x8
    0x2759571: pop    rbx
    0x2759572: pop    r14
    0x2759574: ret
    */
    xp2::unimplemented(0x2759540);
}

// XP2 pending 0x27595e0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::clear() {
    /* XP2 assembly
    0x27595e0: push   r15
    0x27595e2: push   r14
    0x27595e4: push   r12
    0x27595e6: push   rbx
    0x27595e7: sub    rsp,0x38
    0x27595eb: mov    r14,rdi
    0x27595ee: call   1e59d50 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27595f3: lea    rbx,[r14+0x20]
    0x27595f7: mov    rdi,rbx
    0x27595fa: call   1ed2980 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27595ff: lea    rsi,[rip+0x6a2622]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2759606: mov    r15,rsp
    0x2759609: mov    rdi,r15
    0x275960c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2759611: lea    r12,[rsp+0x10]
    0x2759616: lea    rsi,[rsp+0x8]
    0x275961b: mov    rdi,r12
    0x275961e: mov    rdx,r15
    0x2759621: call   1f843f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2759626: mov    rdi,rbx
    0x2759629: mov    rsi,r12
    0x275962c: call   1f23570 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2759631: lea    rdi,[rsp+0x10]
    0x2759636: call   1f0b320 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275963b: mov    QWORD PTR [r14+0x48],0x0
    0x2759643: add    rsp,0x38
    0x2759647: pop    rbx
    0x2759648: pop    r12
    0x275964a: pop    r14
    0x275964c: pop    r15
    0x275964e: ret
    0x275964f: mov    rbx,rax
    0x2759652: lea    rdi,[rsp+0x10]
    0x2759657: call   1f0b320 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275965c: mov    rdi,rbx
    0x275965f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27595e0);
}

// XP2 pending 0x2759870
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2759870: push   rbx
    0x2759871: mov    rbx,rdi
    0x2759874: call   1e6f490 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::size() const@plt>
    0x2759879: cmp    eax,DWORD PTR [rbx+0x4c]
    0x275987c: jbe    2759881
    0x275987e: mov    DWORD PTR [rbx+0x4c],eax
    0x2759881: pop    rbx
    0x2759882: ret
    */
    xp2::unimplemented(0x2759870);
}

// XP2 pending 0x275a1c0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x275a1c0: push   rbx
    0x275a1c1: mov    rbx,rdi
    0x275a1c4: call   1ed9640 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::FindAndRemove(unsigned int)@plt>
    0x275a1c9: test   rax,rax
    0x275a1cc: je     275a1da
    0x275a1ce: mov    rdi,rbx
    0x275a1d1: mov    rsi,rax
    0x275a1d4: pop    rbx
    0x275a1d5: jmp    1f5dd90 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*)@plt>
    0x275a1da: pop    rbx
    0x275a1db: ret
    */
    xp2::unimplemented(0x275a1c0);
}

// XP2 pending 0x275a1e0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x275a1e0: push   rbp
    0x275a1e1: push   rbx
    0x275a1e2: push   rax
    0x275a1e3: mov    ebp,esi
    0x275a1e5: mov    rbx,rdi
    0x275a1e8: call   1e6f490 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::size() const@plt>
    0x275a1ed: test   eax,eax
    0x275a1ef: je     275a1f8
    0x275a1f1: add    rsp,0x8
    0x275a1f5: pop    rbx
    0x275a1f6: pop    rbp
    0x275a1f7: ret
    0x275a1f8: mov    rdi,rbx
    0x275a1fb: add    rsp,0x8
    0x275a1ff: test   ebp,ebp
    0x275a201: je     275a20a
    0x275a203: pop    rbx
    0x275a204: pop    rbp
    0x275a205: jmp    1f13370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::capacity() const@plt>
    0x275a20a: pop    rbx
    0x275a20b: pop    rbp
    0x275a20c: jmp    1e421e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::destroy()@plt>
    */
    xp2::unimplemented(0x275a1e0);
}

// XP2 pending 0x275a220
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x275a220: push   r15
    0x275a222: push   r14
    0x275a224: push   rbx
    0x275a225: sub    rsp,0x10
    0x275a229: mov    rbx,rdi
    0x275a22c: mov    DWORD PTR [rsp+0xc],esi
    0x275a230: add    rbx,0x20
    0x275a234: lea    rsi,[rsp+0xc]
    0x275a239: mov    rdi,rbx
    0x275a23c: call   1ef9c50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x275a241: mov    r14,rax
    0x275a244: mov    rdi,rbx
    0x275a247: call   1e920a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x275a24c: cmp    r14,rax
    0x275a24f: je     275a262
    0x275a251: mov    r15,QWORD PTR [r14+0x8]
    0x275a255: mov    rdi,rbx
    0x275a258: mov    rsi,r14
    0x275a25b: call   1e14210 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>*>*)@plt>
    0x275a260: jmp    275a265
    0x275a262: xor    r15d,r15d
    0x275a265: mov    rax,r15
    0x275a268: add    rsp,0x10
    0x275a26c: pop    rbx
    0x275a26d: pop    r14
    0x275a26f: pop    r15
    0x275a271: ret
    */
    xp2::unimplemented(0x275a220);
}

// XP2 pending 0x275c680
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x275c680: push   r15
    0x275c682: push   r14
    0x275c684: push   rbx
    0x275c685: sub    rsp,0x10
    0x275c689: mov    rbx,rdi
    0x275c68c: call   1ed5e50 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x275c691: lea    r14,[rbx+0x20]
    0x275c695: lea    rsi,[rip+0x69f58c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x275c69c: mov    r15,rsp
    0x275c69f: mov    rdi,r15
    0x275c6a2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x275c6a7: lea    rsi,[rsp+0x8]
    0x275c6ac: mov    rdi,r14
    0x275c6af: mov    rdx,r15
    0x275c6b2: call   1f8c5f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x275c6b7: mov    QWORD PTR [rbx+0x48],0x0
    0x275c6bf: add    rsp,0x10
    0x275c6c3: pop    rbx
    0x275c6c4: pop    r14
    0x275c6c6: pop    r15
    0x275c6c8: ret
    0x275c6c9: mov    r14,rax
    0x275c6cc: mov    rdi,rbx
    0x275c6cf: call   1e7b9d0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x275c6d4: mov    rdi,r14
    0x275c6d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x275c680);
}

// XP2 pending 0x275c6e0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x275c6e0: push   rbx
    0x275c6e1: mov    rbx,rdi
    0x275c6e4: lea    rdi,[rbx+0x20]
    0x275c6e8: call   1e719d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275c6ed: mov    rdi,rbx
    0x275c6f0: pop    rbx
    0x275c6f1: jmp    1e7b9d0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x275c6e0);
}

// XP2 pending 0x275c720
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::destroy() {
    /* XP2 assembly
    0x275c720: jmp    1e71ca0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::clear()@plt>
    */
    xp2::unimplemented(0x275c720);
}

// XP2 pending 0x275c730
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::size() const {
    /* XP2 assembly
    0x275c730: jmp    1f75820 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x275c730);
}

// XP2 pending 0x275c740
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::capacity() const {
    /* XP2 assembly
    0x275c740: jmp    1f16580 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x275c740);
}

// XP2 pending 0x275c750
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::entry_size() const {
    /* XP2 assembly
    0x275c750: mov    eax,0x50
    0x275c755: ret
    */
    xp2::unimplemented(0x275c750);
}

// XP2 pending 0x275c760
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::max_allocated() const {
    /* XP2 assembly
    0x275c760: mov    eax,DWORD PTR [rdi+0x4c]
    0x275c763: ret
    */
    xp2::unimplemented(0x275c760);
}

// XP2 pending 0x275c770
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::Alloc() {
    /* XP2 assembly
    0x275c770: push   r14
    0x275c772: push   rbx
    0x275c773: push   rax
    0x275c774: mov    rbx,rdi
    0x275c777: call   1e147d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x275c77c: mov    r14,rax
    0x275c77f: test   r14,r14
    0x275c782: je     275c7a9
    0x275c784: lea    rdi,[rbx+0x20]
    0x275c788: lea    rsi,[rbx+0x48]
    0x275c78c: call   1e10c20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x275c791: mov    QWORD PTR [rax],r14
    0x275c794: mov    r14d,DWORD PTR [rbx+0x48]
    0x275c798: lea    eax,[r14+0x1]
    0x275c79c: mov    DWORD PTR [rbx+0x48],eax
    0x275c79f: mov    rdi,rbx
    0x275c7a2: call   1f64ba0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::UpdateMaxAllocated()@plt>
    0x275c7a7: jmp    275c7af
    0x275c7a9: mov    r14d,0xffffffff
    0x275c7af: mov    eax,r14d
    0x275c7b2: add    rsp,0x8
    0x275c7b6: pop    rbx
    0x275c7b7: pop    r14
    0x275c7b9: ret
    */
    xp2::unimplemented(0x275c770);
}

// XP2 pending 0x275c7c0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x275c7c0: push   rax
    0x275c7c1: mov    DWORD PTR [rsp+0x4],esi
    0x275c7c5: add    rdi,0x20
    0x275c7c9: lea    rsi,[rsp+0x4]
    0x275c7ce: call   1f98db0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x275c7d3: mov    rax,QWORD PTR [rax+0x8]
    0x275c7d7: pop    rcx
    0x275c7d8: ret
    */
    xp2::unimplemented(0x275c7c0);
}

// XP2 pending 0x275c7e0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x275c7e0: push   r14
    0x275c7e2: push   rbx
    0x275c7e3: push   rax
    0x275c7e4: mov    rbx,rdi
    0x275c7e7: mov    DWORD PTR [rsp+0x4],esi
    0x275c7eb: add    rbx,0x20
    0x275c7ef: lea    rsi,[rsp+0x4]
    0x275c7f4: mov    rdi,rbx
    0x275c7f7: call   1ee2e00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x275c7fc: mov    r14,rax
    0x275c7ff: mov    rdi,rbx
    0x275c802: call   1f6b610 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x275c807: cmp    r14,rax
    0x275c80a: setne  al
    0x275c80d: add    rsp,0x8
    0x275c811: pop    rbx
    0x275c812: pop    r14
    0x275c814: ret
    */
    xp2::unimplemented(0x275c7e0);
}

// XP2 pending 0x275c880
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::clear() {
    /* XP2 assembly
    0x275c880: push   r15
    0x275c882: push   r14
    0x275c884: push   r12
    0x275c886: push   rbx
    0x275c887: sub    rsp,0x38
    0x275c88b: mov    r14,rdi
    0x275c88e: call   1ee29a0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x275c893: lea    rbx,[r14+0x20]
    0x275c897: mov    rdi,rbx
    0x275c89a: call   1fafb00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x275c89f: lea    rsi,[rip+0x69f382]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x275c8a6: mov    r15,rsp
    0x275c8a9: mov    rdi,r15
    0x275c8ac: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x275c8b1: lea    r12,[rsp+0x10]
    0x275c8b6: lea    rsi,[rsp+0x8]
    0x275c8bb: mov    rdi,r12
    0x275c8be: mov    rdx,r15
    0x275c8c1: call   1f8c5f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x275c8c6: mov    rdi,rbx
    0x275c8c9: mov    rsi,r12
    0x275c8cc: call   1f2f690 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x275c8d1: lea    rdi,[rsp+0x10]
    0x275c8d6: call   1e719d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275c8db: mov    QWORD PTR [r14+0x48],0x0
    0x275c8e3: add    rsp,0x38
    0x275c8e7: pop    rbx
    0x275c8e8: pop    r12
    0x275c8ea: pop    r14
    0x275c8ec: pop    r15
    0x275c8ee: ret
    0x275c8ef: mov    rbx,rax
    0x275c8f2: lea    rdi,[rsp+0x10]
    0x275c8f7: call   1e719d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275c8fc: mov    rdi,rbx
    0x275c8ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x275c880);
}

// XP2 pending 0x275cb10
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x275cb10: push   rbx
    0x275cb11: mov    rbx,rdi
    0x275cb14: call   1e9e770 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::size() const@plt>
    0x275cb19: cmp    eax,DWORD PTR [rbx+0x4c]
    0x275cb1c: jbe    275cb21
    0x275cb1e: mov    DWORD PTR [rbx+0x4c],eax
    0x275cb21: pop    rbx
    0x275cb22: ret
    */
    xp2::unimplemented(0x275cb10);
}

// XP2 pending 0x275d460
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x275d460: push   rbx
    0x275d461: mov    rbx,rdi
    0x275d464: call   1f15b50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::FindAndRemove(unsigned int)@plt>
    0x275d469: test   rax,rax
    0x275d46c: je     275d47a
    0x275d46e: mov    rdi,rbx
    0x275d471: mov    rsi,rax
    0x275d474: pop    rbx
    0x275d475: jmp    1f7c470 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*)@plt>
    0x275d47a: pop    rbx
    0x275d47b: ret
    */
    xp2::unimplemented(0x275d460);
}

// XP2 pending 0x275d480
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x275d480: push   rbp
    0x275d481: push   rbx
    0x275d482: push   rax
    0x275d483: mov    ebp,esi
    0x275d485: mov    rbx,rdi
    0x275d488: call   1e9e770 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::size() const@plt>
    0x275d48d: test   eax,eax
    0x275d48f: je     275d498
    0x275d491: add    rsp,0x8
    0x275d495: pop    rbx
    0x275d496: pop    rbp
    0x275d497: ret
    0x275d498: mov    rdi,rbx
    0x275d49b: add    rsp,0x8
    0x275d49f: test   ebp,ebp
    0x275d4a1: je     275d4aa
    0x275d4a3: pop    rbx
    0x275d4a4: pop    rbp
    0x275d4a5: jmp    1f38390 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::capacity() const@plt>
    0x275d4aa: pop    rbx
    0x275d4ab: pop    rbp
    0x275d4ac: jmp    1f82ea0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::destroy()@plt>
    */
    xp2::unimplemented(0x275d480);
}

// XP2 pending 0x275d4c0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x275d4c0: push   r15
    0x275d4c2: push   r14
    0x275d4c4: push   rbx
    0x275d4c5: sub    rsp,0x10
    0x275d4c9: mov    rbx,rdi
    0x275d4cc: mov    DWORD PTR [rsp+0xc],esi
    0x275d4d0: add    rbx,0x20
    0x275d4d4: lea    rsi,[rsp+0xc]
    0x275d4d9: mov    rdi,rbx
    0x275d4dc: call   1f98db0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x275d4e1: mov    r14,rax
    0x275d4e4: mov    rdi,rbx
    0x275d4e7: call   1f70300 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x275d4ec: cmp    r14,rax
    0x275d4ef: je     275d502
    0x275d4f1: mov    r15,QWORD PTR [r14+0x8]
    0x275d4f5: mov    rdi,rbx
    0x275d4f8: mov    rsi,r14
    0x275d4fb: call   1e60af0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>*>*)@plt>
    0x275d500: jmp    275d505
    0x275d502: xor    r15d,r15d
    0x275d505: mov    rax,r15
    0x275d508: add    rsp,0x10
    0x275d50c: pop    rbx
    0x275d50d: pop    r14
    0x275d50f: pop    r15
    0x275d511: ret
    */
    xp2::unimplemented(0x275d4c0);
}

// XP2 pending 0x275fe50
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x275fe50: push   r15
    0x275fe52: push   r14
    0x275fe54: push   rbx
    0x275fe55: sub    rsp,0x10
    0x275fe59: mov    rbx,rdi
    0x275fe5c: call   1ecf6a0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1544, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x275fe61: lea    r14,[rbx+0x20]
    0x275fe65: lea    rsi,[rip+0x69bdbc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x275fe6c: mov    r15,rsp
    0x275fe6f: mov    rdi,r15
    0x275fe72: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x275fe77: lea    rsi,[rsp+0x8]
    0x275fe7c: mov    rdi,r14
    0x275fe7f: mov    rdx,r15
    0x275fe82: call   1efd880 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x275fe87: mov    QWORD PTR [rbx+0x48],0x0
    0x275fe8f: add    rsp,0x10
    0x275fe93: pop    rbx
    0x275fe94: pop    r14
    0x275fe96: pop    r15
    0x275fe98: ret
    0x275fe99: mov    r14,rax
    0x275fe9c: mov    rdi,rbx
    0x275fe9f: call   1ee63e0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1544, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x275fea4: mov    rdi,r14
    0x275fea7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x275fe50);
}

// XP2 pending 0x275feb0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x275feb0: push   rbx
    0x275feb1: mov    rbx,rdi
    0x275feb4: lea    rdi,[rbx+0x20]
    0x275feb8: call   1f9c730 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275febd: mov    rdi,rbx
    0x275fec0: pop    rbx
    0x275fec1: jmp    1ee63e0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1544, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x275feb0);
}

// XP2 pending 0x275ff00
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::destroy() {
    /* XP2 assembly
    0x275ff00: jmp    1f93ab0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::clear()@plt>
    */
    xp2::unimplemented(0x275ff00);
}

// XP2 pending 0x275ff50
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::size() const {
    /* XP2 assembly
    0x275ff50: jmp    1f9fc10 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1544, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x275ff50);
}

// XP2 pending 0x275ff60
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::capacity() const {
    /* XP2 assembly
    0x275ff60: jmp    1e72c20 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1544, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x275ff60);
}

// XP2 pending 0x275ff70
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::entry_size() const {
    /* XP2 assembly
    0x275ff70: mov    eax,0x60
    0x275ff75: ret
    */
    xp2::unimplemented(0x275ff70);
}

// XP2 pending 0x275ff80
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::max_allocated() const {
    /* XP2 assembly
    0x275ff80: mov    eax,DWORD PTR [rdi+0x4c]
    0x275ff83: ret
    */
    xp2::unimplemented(0x275ff80);
}

// XP2 pending 0x2760000
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::Alloc() {
    /* XP2 assembly
    0x2760000: push   r14
    0x2760002: push   rbx
    0x2760003: push   rax
    0x2760004: mov    rbx,rdi
    0x2760007: call   1e2c5b0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1544, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x276000c: mov    r14,rax
    0x276000f: test   r14,r14
    0x2760012: je     2760039
    0x2760014: lea    rdi,[rbx+0x20]
    0x2760018: lea    rsi,[rbx+0x48]
    0x276001c: call   1e624e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2760021: mov    QWORD PTR [rax],r14
    0x2760024: mov    r14d,DWORD PTR [rbx+0x48]
    0x2760028: lea    eax,[r14+0x1]
    0x276002c: mov    DWORD PTR [rbx+0x48],eax
    0x276002f: mov    rdi,rbx
    0x2760032: call   1e4e3a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::UpdateMaxAllocated()@plt>
    0x2760037: jmp    276003f
    0x2760039: mov    r14d,0xffffffff
    0x276003f: mov    eax,r14d
    0x2760042: add    rsp,0x8
    0x2760046: pop    rbx
    0x2760047: pop    r14
    0x2760049: ret
    */
    xp2::unimplemented(0x2760000);
}

// XP2 pending 0x2760050
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2760050: push   rax
    0x2760051: mov    DWORD PTR [rsp+0x4],esi
    0x2760055: add    rdi,0x20
    0x2760059: lea    rsi,[rsp+0x4]
    0x276005e: call   1e9ca30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2760063: mov    rax,QWORD PTR [rax+0x8]
    0x2760067: pop    rcx
    0x2760068: ret
    */
    xp2::unimplemented(0x2760050);
}

// XP2 pending 0x27600c0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27600c0: push   r14
    0x27600c2: push   rbx
    0x27600c3: push   rax
    0x27600c4: mov    rbx,rdi
    0x27600c7: mov    DWORD PTR [rsp+0x4],esi
    0x27600cb: add    rbx,0x20
    0x27600cf: lea    rsi,[rsp+0x4]
    0x27600d4: mov    rdi,rbx
    0x27600d7: call   1e74930 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27600dc: mov    r14,rax
    0x27600df: mov    rdi,rbx
    0x27600e2: call   1e09fa0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27600e7: cmp    r14,rax
    0x27600ea: setne  al
    0x27600ed: add    rsp,0x8
    0x27600f1: pop    rbx
    0x27600f2: pop    r14
    0x27600f4: ret
    */
    xp2::unimplemented(0x27600c0);
}

// XP2 pending 0x2760230
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::clear() {
    /* XP2 assembly
    0x2760230: push   r15
    0x2760232: push   r14
    0x2760234: push   r12
    0x2760236: push   rbx
    0x2760237: sub    rsp,0x38
    0x276023b: mov    r14,rdi
    0x276023e: call   1e099b0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1544, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2760243: lea    rbx,[r14+0x20]
    0x2760247: mov    rdi,rbx
    0x276024a: call   1e09490 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x276024f: lea    rsi,[rip+0x69b9d2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2760256: mov    r15,rsp
    0x2760259: mov    rdi,r15
    0x276025c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2760261: lea    r12,[rsp+0x10]
    0x2760266: lea    rsi,[rsp+0x8]
    0x276026b: mov    rdi,r12
    0x276026e: mov    rdx,r15
    0x2760271: call   1efd880 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2760276: mov    rdi,rbx
    0x2760279: mov    rsi,r12
    0x276027c: call   1f81eb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2760281: lea    rdi,[rsp+0x10]
    0x2760286: call   1f9c730 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x276028b: mov    QWORD PTR [r14+0x48],0x0
    0x2760293: add    rsp,0x38
    0x2760297: pop    rbx
    0x2760298: pop    r12
    0x276029a: pop    r14
    0x276029c: pop    r15
    0x276029e: ret
    0x276029f: mov    rbx,rax
    0x27602a2: lea    rdi,[rsp+0x10]
    0x27602a7: call   1f9c730 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27602ac: mov    rdi,rbx
    0x27602af: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2760230);
}

// XP2 pending 0x2760e70
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2760e70: push   rbx
    0x2760e71: mov    rbx,rdi
    0x2760e74: call   1f88f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::size() const@plt>
    0x2760e79: cmp    eax,DWORD PTR [rbx+0x4c]
    0x2760e7c: jbe    2760e81
    0x2760e7e: mov    DWORD PTR [rbx+0x4c],eax
    0x2760e81: pop    rbx
    0x2760e82: ret
    */
    xp2::unimplemented(0x2760e70);
}

// XP2 pending 0x2761b70
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2761b70: push   rbx
    0x2761b71: mov    rbx,rdi
    0x2761b74: call   1f56710 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::FindAndRemove(unsigned int)@plt>
    0x2761b79: test   rax,rax
    0x2761b7c: je     2761b8a
    0x2761b7e: mov    rdi,rbx
    0x2761b81: mov    rsi,rax
    0x2761b84: pop    rbx
    0x2761b85: jmp    1e2fa50 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1544, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*)@plt>
    0x2761b8a: pop    rbx
    0x2761b8b: ret
    */
    xp2::unimplemented(0x2761b70);
}

// XP2 pending 0x2761b90
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2761b90: push   rbp
    0x2761b91: push   rbx
    0x2761b92: push   rax
    0x2761b93: mov    ebp,esi
    0x2761b95: mov    rbx,rdi
    0x2761b98: call   1f88f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::size() const@plt>
    0x2761b9d: test   eax,eax
    0x2761b9f: je     2761ba8
    0x2761ba1: add    rsp,0x8
    0x2761ba5: pop    rbx
    0x2761ba6: pop    rbp
    0x2761ba7: ret
    0x2761ba8: mov    rdi,rbx
    0x2761bab: add    rsp,0x8
    0x2761baf: test   ebp,ebp
    0x2761bb1: je     2761bba
    0x2761bb3: pop    rbx
    0x2761bb4: pop    rbp
    0x2761bb5: jmp    1f0e060 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::capacity() const@plt>
    0x2761bba: pop    rbx
    0x2761bbb: pop    rbp
    0x2761bbc: jmp    1e5b850 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::destroy()@plt>
    */
    xp2::unimplemented(0x2761b90);
}

// XP2 pending 0x2761bd0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2761bd0: push   r15
    0x2761bd2: push   r14
    0x2761bd4: push   rbx
    0x2761bd5: sub    rsp,0x10
    0x2761bd9: mov    rbx,rdi
    0x2761bdc: mov    DWORD PTR [rsp+0xc],esi
    0x2761be0: add    rbx,0x20
    0x2761be4: lea    rsi,[rsp+0xc]
    0x2761be9: mov    rdi,rbx
    0x2761bec: call   1e9ca30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2761bf1: mov    r14,rax
    0x2761bf4: mov    rdi,rbx
    0x2761bf7: call   1f11f00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x2761bfc: cmp    r14,rax
    0x2761bff: je     2761c12
    0x2761c01: mov    r15,QWORD PTR [r14+0x8]
    0x2761c05: mov    rdi,rbx
    0x2761c08: mov    rsi,r14
    0x2761c0b: call   1e42e80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>*>*)@plt>
    0x2761c10: jmp    2761c15
    0x2761c12: xor    r15d,r15d
    0x2761c15: mov    rax,r15
    0x2761c18: add    rsp,0x10
    0x2761c1c: pop    rbx
    0x2761c1d: pop    r14
    0x2761c1f: pop    r15
    0x2761c21: ret
    */
    xp2::unimplemented(0x2761bd0);
}

// XP2 pending 0x275fdd0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x275fdd0: push   r15
    0x275fdd2: push   r14
    0x275fdd4: push   rbx
    0x275fdd5: sub    rsp,0x10
    0x275fdd9: mov    rbx,rdi
    0x275fddc: call   1e67350 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x275fde1: lea    r14,[rbx+0x20]
    0x275fde5: lea    rsi,[rip+0x69be3c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x275fdec: mov    r15,rsp
    0x275fdef: mov    rdi,r15
    0x275fdf2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x275fdf7: lea    rsi,[rsp+0x8]
    0x275fdfc: mov    rdi,r14
    0x275fdff: mov    rdx,r15
    0x275fe02: call   1eedbe0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x275fe07: mov    QWORD PTR [rbx+0x48],0x0
    0x275fe0f: add    rsp,0x10
    0x275fe13: pop    rbx
    0x275fe14: pop    r14
    0x275fe16: pop    r15
    0x275fe18: ret
    0x275fe19: mov    r14,rax
    0x275fe1c: mov    rdi,rbx
    0x275fe1f: call   1f52ab0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x275fe24: mov    rdi,r14
    0x275fe27: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x275fdd0);
}

// XP2 pending 0x275fe30
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x275fe30: push   rbx
    0x275fe31: mov    rbx,rdi
    0x275fe34: lea    rdi,[rbx+0x20]
    0x275fe38: call   1ee1d50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x275fe3d: mov    rdi,rbx
    0x275fe40: pop    rbx
    0x275fe41: jmp    1f52ab0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x275fe30);
}

// XP2 pending 0x275fef0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::destroy() {
    /* XP2 assembly
    0x275fef0: jmp    1e43910 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::clear()@plt>
    */
    xp2::unimplemented(0x275fef0);
}

// XP2 pending 0x275ff10
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::size() const {
    /* XP2 assembly
    0x275ff10: jmp    1e62ce0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x275ff10);
}

// XP2 pending 0x275ff20
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::capacity() const {
    /* XP2 assembly
    0x275ff20: jmp    1f288f0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x275ff20);
}

// XP2 pending 0x275ff30
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::entry_size() const {
    /* XP2 assembly
    0x275ff30: mov    eax,0x30
    0x275ff35: ret
    */
    xp2::unimplemented(0x275ff30);
}

// XP2 pending 0x275ff40
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::max_allocated() const {
    /* XP2 assembly
    0x275ff40: mov    eax,DWORD PTR [rdi+0x4c]
    0x275ff43: ret
    */
    xp2::unimplemented(0x275ff40);
}

// XP2 pending 0x275ff90
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::Alloc() {
    /* XP2 assembly
    0x275ff90: push   r14
    0x275ff92: push   rbx
    0x275ff93: push   rax
    0x275ff94: mov    rbx,rdi
    0x275ff97: call   1f475a0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x275ff9c: mov    r14,rax
    0x275ff9f: test   r14,r14
    0x275ffa2: je     275ffc9
    0x275ffa4: lea    rdi,[rbx+0x20]
    0x275ffa8: lea    rsi,[rbx+0x48]
    0x275ffac: call   1e2c140 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x275ffb1: mov    QWORD PTR [rax],r14
    0x275ffb4: mov    r14d,DWORD PTR [rbx+0x48]
    0x275ffb8: lea    eax,[r14+0x1]
    0x275ffbc: mov    DWORD PTR [rbx+0x48],eax
    0x275ffbf: mov    rdi,rbx
    0x275ffc2: call   1f6e1d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::UpdateMaxAllocated()@plt>
    0x275ffc7: jmp    275ffcf
    0x275ffc9: mov    r14d,0xffffffff
    0x275ffcf: mov    eax,r14d
    0x275ffd2: add    rsp,0x8
    0x275ffd6: pop    rbx
    0x275ffd7: pop    r14
    0x275ffd9: ret
    */
    xp2::unimplemented(0x275ff90);
}

// XP2 pending 0x275ffe0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x275ffe0: push   rax
    0x275ffe1: mov    DWORD PTR [rsp+0x4],esi
    0x275ffe5: add    rdi,0x20
    0x275ffe9: lea    rsi,[rsp+0x4]
    0x275ffee: call   1e63b60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x275fff3: mov    rax,QWORD PTR [rax+0x8]
    0x275fff7: pop    rcx
    0x275fff8: ret
    */
    xp2::unimplemented(0x275ffe0);
}

// XP2 pending 0x2760070
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2760070: push   r14
    0x2760072: push   rbx
    0x2760073: push   rax
    0x2760074: mov    rbx,rdi
    0x2760077: mov    DWORD PTR [rsp+0x4],esi
    0x276007b: add    rbx,0x20
    0x276007f: lea    rsi,[rsp+0x4]
    0x2760084: mov    rdi,rbx
    0x2760087: call   1ec6140 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x276008c: mov    r14,rax
    0x276008f: mov    rdi,rbx
    0x2760092: call   1f5b940 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2760097: cmp    r14,rax
    0x276009a: setne  al
    0x276009d: add    rsp,0x8
    0x27600a1: pop    rbx
    0x27600a2: pop    r14
    0x27600a4: ret
    */
    xp2::unimplemented(0x2760070);
}

// XP2 pending 0x27601a0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::clear() {
    /* XP2 assembly
    0x27601a0: push   r15
    0x27601a2: push   r14
    0x27601a4: push   r12
    0x27601a6: push   rbx
    0x27601a7: sub    rsp,0x38
    0x27601ab: mov    r14,rdi
    0x27601ae: call   1e9c810 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27601b3: lea    rbx,[r14+0x20]
    0x27601b7: mov    rdi,rbx
    0x27601ba: call   1e7f1b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27601bf: lea    rsi,[rip+0x69ba62]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27601c6: mov    r15,rsp
    0x27601c9: mov    rdi,r15
    0x27601cc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27601d1: lea    r12,[rsp+0x10]
    0x27601d6: lea    rsi,[rsp+0x8]
    0x27601db: mov    rdi,r12
    0x27601de: mov    rdx,r15
    0x27601e1: call   1eedbe0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27601e6: mov    rdi,rbx
    0x27601e9: mov    rsi,r12
    0x27601ec: call   1e99180 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27601f1: lea    rdi,[rsp+0x10]
    0x27601f6: call   1ee1d50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27601fb: mov    QWORD PTR [r14+0x48],0x0
    0x2760203: add    rsp,0x38
    0x2760207: pop    rbx
    0x2760208: pop    r12
    0x276020a: pop    r14
    0x276020c: pop    r15
    0x276020e: ret
    0x276020f: mov    rbx,rax
    0x2760212: lea    rdi,[rsp+0x10]
    0x2760217: call   1ee1d50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x276021c: mov    rdi,rbx
    0x276021f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27601a0);
}

// XP2 pending 0x2760660
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2760660: push   rbx
    0x2760661: mov    rbx,rdi
    0x2760664: call   1f66cc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::size() const@plt>
    0x2760669: cmp    eax,DWORD PTR [rbx+0x4c]
    0x276066c: jbe    2760671
    0x276066e: mov    DWORD PTR [rbx+0x4c],eax
    0x2760671: pop    rbx
    0x2760672: ret
    */
    xp2::unimplemented(0x2760660);
}

// XP2 pending 0x2761960
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2761960: push   rbx
    0x2761961: mov    rbx,rdi
    0x2761964: call   1f77e50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::FindAndRemove(unsigned int)@plt>
    0x2761969: test   rax,rax
    0x276196c: je     276197a
    0x276196e: mov    rdi,rbx
    0x2761971: mov    rsi,rax
    0x2761974: pop    rbx
    0x2761975: jmp    1e22780 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*)@plt>
    0x276197a: pop    rbx
    0x276197b: ret
    */
    xp2::unimplemented(0x2761960);
}

// XP2 pending 0x2761980
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2761980: push   rbp
    0x2761981: push   rbx
    0x2761982: push   rax
    0x2761983: mov    ebp,esi
    0x2761985: mov    rbx,rdi
    0x2761988: call   1f66cc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::size() const@plt>
    0x276198d: test   eax,eax
    0x276198f: je     2761998
    0x2761991: add    rsp,0x8
    0x2761995: pop    rbx
    0x2761996: pop    rbp
    0x2761997: ret
    0x2761998: mov    rdi,rbx
    0x276199b: add    rsp,0x8
    0x276199f: test   ebp,ebp
    0x27619a1: je     27619aa
    0x27619a3: pop    rbx
    0x27619a4: pop    rbp
    0x27619a5: jmp    1f13f10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::capacity() const@plt>
    0x27619aa: pop    rbx
    0x27619ab: pop    rbp
    0x27619ac: jmp    1f29950 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::destroy()@plt>
    */
    xp2::unimplemented(0x2761980);
}

// XP2 pending 0x27619c0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27619c0: push   r15
    0x27619c2: push   r14
    0x27619c4: push   rbx
    0x27619c5: sub    rsp,0x10
    0x27619c9: mov    rbx,rdi
    0x27619cc: mov    DWORD PTR [rsp+0xc],esi
    0x27619d0: add    rbx,0x20
    0x27619d4: lea    rsi,[rsp+0xc]
    0x27619d9: mov    rdi,rbx
    0x27619dc: call   1e63b60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27619e1: mov    r14,rax
    0x27619e4: mov    rdi,rbx
    0x27619e7: call   1f54ed0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27619ec: cmp    r14,rax
    0x27619ef: je     2761a02
    0x27619f1: mov    r15,QWORD PTR [r14+0x8]
    0x27619f5: mov    rdi,rbx
    0x27619f8: mov    rsi,r14
    0x27619fb: call   1e39070 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>*>*)@plt>
    0x2761a00: jmp    2761a05
    0x2761a02: xor    r15d,r15d
    0x2761a05: mov    rax,r15
    0x2761a08: add    rsp,0x10
    0x2761a0c: pop    rbx
    0x2761a0d: pop    r14
    0x2761a0f: pop    r15
    0x2761a11: ret
    */
    xp2::unimplemented(0x27619c0);
}

// XP2 pending 0x2765610
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2765610: push   r15
    0x2765612: push   r14
    0x2765614: push   rbx
    0x2765615: sub    rsp,0x10
    0x2765619: mov    rbx,rdi
    0x276561c: call   1e23cf0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x2765621: lea    r14,[rbx+0x20]
    0x2765625: lea    rsi,[rip+0x6965fc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x276562c: mov    r15,rsp
    0x276562f: mov    rdi,r15
    0x2765632: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2765637: lea    rsi,[rsp+0x8]
    0x276563c: mov    rdi,r14
    0x276563f: mov    rdx,r15
    0x2765642: call   1e2a550 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2765647: mov    QWORD PTR [rbx+0x48],0x0
    0x276564f: add    rsp,0x10
    0x2765653: pop    rbx
    0x2765654: pop    r14
    0x2765656: pop    r15
    0x2765658: ret
    0x2765659: mov    r14,rax
    0x276565c: mov    rdi,rbx
    0x276565f: call   1eae840 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2765664: mov    rdi,r14
    0x2765667: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2765610);
}

// XP2 pending 0x2765670
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2765670: push   rbx
    0x2765671: mov    rbx,rdi
    0x2765674: lea    rdi,[rbx+0x20]
    0x2765678: call   1eb6e30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x276567d: mov    rdi,rbx
    0x2765680: pop    rbx
    0x2765681: jmp    1eae840 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2765670);
}

// XP2 pending 0x27656b0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::destroy() {
    /* XP2 assembly
    0x27656b0: jmp    1f0e500 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::clear()@plt>
    */
    xp2::unimplemented(0x27656b0);
}

// XP2 pending 0x27656c0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::size() const {
    /* XP2 assembly
    0x27656c0: jmp    1eafc60 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27656c0);
}

// XP2 pending 0x27656d0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::capacity() const {
    /* XP2 assembly
    0x27656d0: jmp    1f7e040 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27656d0);
}

// XP2 pending 0x27656e0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::entry_size() const {
    /* XP2 assembly
    0x27656e0: mov    eax,0x30
    0x27656e5: ret
    */
    xp2::unimplemented(0x27656e0);
}

// XP2 pending 0x27656f0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::max_allocated() const {
    /* XP2 assembly
    0x27656f0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27656f3: ret
    */
    xp2::unimplemented(0x27656f0);
}

// XP2 pending 0x2765700
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::Alloc() {
    /* XP2 assembly
    0x2765700: push   r14
    0x2765702: push   rbx
    0x2765703: push   rax
    0x2765704: mov    rbx,rdi
    0x2765707: call   1e8d560 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x276570c: mov    r14,rax
    0x276570f: test   r14,r14
    0x2765712: je     2765739
    0x2765714: lea    rdi,[rbx+0x20]
    0x2765718: lea    rsi,[rbx+0x48]
    0x276571c: call   1e62410 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2765721: mov    QWORD PTR [rax],r14
    0x2765724: mov    r14d,DWORD PTR [rbx+0x48]
    0x2765728: lea    eax,[r14+0x1]
    0x276572c: mov    DWORD PTR [rbx+0x48],eax
    0x276572f: mov    rdi,rbx
    0x2765732: call   1ece350 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::UpdateMaxAllocated()@plt>
    0x2765737: jmp    276573f
    0x2765739: mov    r14d,0xffffffff
    0x276573f: mov    eax,r14d
    0x2765742: add    rsp,0x8
    0x2765746: pop    rbx
    0x2765747: pop    r14
    0x2765749: ret
    */
    xp2::unimplemented(0x2765700);
}

// XP2 pending 0x2765750
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2765750: push   rax
    0x2765751: mov    DWORD PTR [rsp+0x4],esi
    0x2765755: add    rdi,0x20
    0x2765759: lea    rsi,[rsp+0x4]
    0x276575e: call   1e3bf50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2765763: mov    rax,QWORD PTR [rax+0x8]
    0x2765767: pop    rcx
    0x2765768: ret
    */
    xp2::unimplemented(0x2765750);
}

// XP2 pending 0x2765770
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2765770: push   r14
    0x2765772: push   rbx
    0x2765773: push   rax
    0x2765774: mov    rbx,rdi
    0x2765777: mov    DWORD PTR [rsp+0x4],esi
    0x276577b: add    rbx,0x20
    0x276577f: lea    rsi,[rsp+0x4]
    0x2765784: mov    rdi,rbx
    0x2765787: call   1f6ea70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x276578c: mov    r14,rax
    0x276578f: mov    rdi,rbx
    0x2765792: call   1f1f1b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2765797: cmp    r14,rax
    0x276579a: setne  al
    0x276579d: add    rsp,0x8
    0x27657a1: pop    rbx
    0x27657a2: pop    r14
    0x27657a4: ret
    */
    xp2::unimplemented(0x2765770);
}

// XP2 pending 0x2765810
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::clear() {
    /* XP2 assembly
    0x2765810: push   r15
    0x2765812: push   r14
    0x2765814: push   r12
    0x2765816: push   rbx
    0x2765817: sub    rsp,0x38
    0x276581b: mov    r14,rdi
    0x276581e: call   1e7c3c0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2765823: lea    rbx,[r14+0x20]
    0x2765827: mov    rdi,rbx
    0x276582a: call   1eaecc0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x276582f: lea    rsi,[rip+0x6963f2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2765836: mov    r15,rsp
    0x2765839: mov    rdi,r15
    0x276583c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2765841: lea    r12,[rsp+0x10]
    0x2765846: lea    rsi,[rsp+0x8]
    0x276584b: mov    rdi,r12
    0x276584e: mov    rdx,r15
    0x2765851: call   1e2a550 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2765856: mov    rdi,rbx
    0x2765859: mov    rsi,r12
    0x276585c: call   1e30a70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2765861: lea    rdi,[rsp+0x10]
    0x2765866: call   1eb6e30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x276586b: mov    QWORD PTR [r14+0x48],0x0
    0x2765873: add    rsp,0x38
    0x2765877: pop    rbx
    0x2765878: pop    r12
    0x276587a: pop    r14
    0x276587c: pop    r15
    0x276587e: ret
    0x276587f: mov    rbx,rax
    0x2765882: lea    rdi,[rsp+0x10]
    0x2765887: call   1eb6e30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x276588c: mov    rdi,rbx
    0x276588f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2765810);
}

// XP2 pending 0x2765aa0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2765aa0: push   rbx
    0x2765aa1: mov    rbx,rdi
    0x2765aa4: call   1efaec0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::size() const@plt>
    0x2765aa9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x2765aac: jbe    2765ab1
    0x2765aae: mov    DWORD PTR [rbx+0x4c],eax
    0x2765ab1: pop    rbx
    0x2765ab2: ret
    */
    xp2::unimplemented(0x2765aa0);
}

// XP2 pending 0x27663f0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27663f0: push   rbx
    0x27663f1: mov    rbx,rdi
    0x27663f4: call   1f34500 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::FindAndRemove(unsigned int)@plt>
    0x27663f9: test   rax,rax
    0x27663fc: je     276640a
    0x27663fe: mov    rdi,rbx
    0x2766401: mov    rsi,rax
    0x2766404: pop    rbx
    0x2766405: jmp    1f17d30 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*)@plt>
    0x276640a: pop    rbx
    0x276640b: ret
    */
    xp2::unimplemented(0x27663f0);
}

// XP2 pending 0x2766410
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2766410: push   rbp
    0x2766411: push   rbx
    0x2766412: push   rax
    0x2766413: mov    ebp,esi
    0x2766415: mov    rbx,rdi
    0x2766418: call   1efaec0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::size() const@plt>
    0x276641d: test   eax,eax
    0x276641f: je     2766428
    0x2766421: add    rsp,0x8
    0x2766425: pop    rbx
    0x2766426: pop    rbp
    0x2766427: ret
    0x2766428: mov    rdi,rbx
    0x276642b: add    rsp,0x8
    0x276642f: test   ebp,ebp
    0x2766431: je     276643a
    0x2766433: pop    rbx
    0x2766434: pop    rbp
    0x2766435: jmp    1e388a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::capacity() const@plt>
    0x276643a: pop    rbx
    0x276643b: pop    rbp
    0x276643c: jmp    1e77500 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::destroy()@plt>
    */
    xp2::unimplemented(0x2766410);
}

// XP2 pending 0x2766450
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2766450: push   r15
    0x2766452: push   r14
    0x2766454: push   rbx
    0x2766455: sub    rsp,0x10
    0x2766459: mov    rbx,rdi
    0x276645c: mov    DWORD PTR [rsp+0xc],esi
    0x2766460: add    rbx,0x20
    0x2766464: lea    rsi,[rsp+0xc]
    0x2766469: mov    rdi,rbx
    0x276646c: call   1e3bf50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2766471: mov    r14,rax
    0x2766474: mov    rdi,rbx
    0x2766477: call   1e93fd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x276647c: cmp    r14,rax
    0x276647f: je     2766492
    0x2766481: mov    r15,QWORD PTR [r14+0x8]
    0x2766485: mov    rdi,rbx
    0x2766488: mov    rsi,r14
    0x276648b: call   1e434c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>*>*)@plt>
    0x2766490: jmp    2766495
    0x2766492: xor    r15d,r15d
    0x2766495: mov    rax,r15
    0x2766498: add    rsp,0x10
    0x276649c: pop    rbx
    0x276649d: pop    r14
    0x276649f: pop    r15
    0x27664a1: ret
    */
    xp2::unimplemented(0x2766450);
}

// XP2 pending 0x2768800
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2768800: push   r15
    0x2768802: push   r14
    0x2768804: push   rbx
    0x2768805: sub    rsp,0x10
    0x2768809: mov    rbx,rdi
    0x276880c: call   1f8a6a0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x2768811: lea    r14,[rbx+0x20]
    0x2768815: lea    rsi,[rip+0x69340c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x276881c: mov    r15,rsp
    0x276881f: mov    rdi,r15
    0x2768822: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2768827: lea    rsi,[rsp+0x8]
    0x276882c: mov    rdi,r14
    0x276882f: mov    rdx,r15
    0x2768832: call   1f39080 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2768837: mov    QWORD PTR [rbx+0x48],0x0
    0x276883f: add    rsp,0x10
    0x2768843: pop    rbx
    0x2768844: pop    r14
    0x2768846: pop    r15
    0x2768848: ret
    0x2768849: mov    r14,rax
    0x276884c: mov    rdi,rbx
    0x276884f: call   1f3c2a0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2768854: mov    rdi,r14
    0x2768857: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2768800);
}

// XP2 pending 0x2768860
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2768860: push   rbx
    0x2768861: mov    rbx,rdi
    0x2768864: lea    rdi,[rbx+0x20]
    0x2768868: call   1e3e260 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x276886d: mov    rdi,rbx
    0x2768870: pop    rbx
    0x2768871: jmp    1f3c2a0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2768860);
}

// XP2 pending 0x27688a0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::destroy() {
    /* XP2 assembly
    0x27688a0: jmp    1ecf380 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::clear()@plt>
    */
    xp2::unimplemented(0x27688a0);
}

// XP2 pending 0x27688b0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::size() const {
    /* XP2 assembly
    0x27688b0: jmp    1f54cd0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27688b0);
}

// XP2 pending 0x27688c0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::capacity() const {
    /* XP2 assembly
    0x27688c0: jmp    1eaecb0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27688c0);
}

// XP2 pending 0x27688d0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::entry_size() const {
    /* XP2 assembly
    0x27688d0: mov    eax,0x30
    0x27688d5: ret
    */
    xp2::unimplemented(0x27688d0);
}

// XP2 pending 0x27688e0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::max_allocated() const {
    /* XP2 assembly
    0x27688e0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27688e3: ret
    */
    xp2::unimplemented(0x27688e0);
}

// XP2 pending 0x27688f0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::Alloc() {
    /* XP2 assembly
    0x27688f0: push   r14
    0x27688f2: push   rbx
    0x27688f3: push   rax
    0x27688f4: mov    rbx,rdi
    0x27688f7: call   1e3abf0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27688fc: mov    r14,rax
    0x27688ff: test   r14,r14
    0x2768902: je     2768929
    0x2768904: lea    rdi,[rbx+0x20]
    0x2768908: lea    rsi,[rbx+0x48]
    0x276890c: call   1ef2980 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2768911: mov    QWORD PTR [rax],r14
    0x2768914: mov    r14d,DWORD PTR [rbx+0x48]
    0x2768918: lea    eax,[r14+0x1]
    0x276891c: mov    DWORD PTR [rbx+0x48],eax
    0x276891f: mov    rdi,rbx
    0x2768922: call   1f2ced0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::UpdateMaxAllocated()@plt>
    0x2768927: jmp    276892f
    0x2768929: mov    r14d,0xffffffff
    0x276892f: mov    eax,r14d
    0x2768932: add    rsp,0x8
    0x2768936: pop    rbx
    0x2768937: pop    r14
    0x2768939: ret
    */
    xp2::unimplemented(0x27688f0);
}

// XP2 pending 0x2768940
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2768940: push   rax
    0x2768941: mov    DWORD PTR [rsp+0x4],esi
    0x2768945: add    rdi,0x20
    0x2768949: lea    rsi,[rsp+0x4]
    0x276894e: call   1e9f590 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2768953: mov    rax,QWORD PTR [rax+0x8]
    0x2768957: pop    rcx
    0x2768958: ret
    */
    xp2::unimplemented(0x2768940);
}

// XP2 pending 0x2768960
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2768960: push   r14
    0x2768962: push   rbx
    0x2768963: push   rax
    0x2768964: mov    rbx,rdi
    0x2768967: mov    DWORD PTR [rsp+0x4],esi
    0x276896b: add    rbx,0x20
    0x276896f: lea    rsi,[rsp+0x4]
    0x2768974: mov    rdi,rbx
    0x2768977: call   1e57ca0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x276897c: mov    r14,rax
    0x276897f: mov    rdi,rbx
    0x2768982: call   1f67f30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2768987: cmp    r14,rax
    0x276898a: setne  al
    0x276898d: add    rsp,0x8
    0x2768991: pop    rbx
    0x2768992: pop    r14
    0x2768994: ret
    */
    xp2::unimplemented(0x2768960);
}

// XP2 pending 0x2768a00
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::clear() {
    /* XP2 assembly
    0x2768a00: push   r15
    0x2768a02: push   r14
    0x2768a04: push   r12
    0x2768a06: push   rbx
    0x2768a07: sub    rsp,0x38
    0x2768a0b: mov    r14,rdi
    0x2768a0e: call   1e9dad0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2768a13: lea    rbx,[r14+0x20]
    0x2768a17: mov    rdi,rbx
    0x2768a1a: call   1e476a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x2768a1f: lea    rsi,[rip+0x693202]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2768a26: mov    r15,rsp
    0x2768a29: mov    rdi,r15
    0x2768a2c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2768a31: lea    r12,[rsp+0x10]
    0x2768a36: lea    rsi,[rsp+0x8]
    0x2768a3b: mov    rdi,r12
    0x2768a3e: mov    rdx,r15
    0x2768a41: call   1f39080 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2768a46: mov    rdi,rbx
    0x2768a49: mov    rsi,r12
    0x2768a4c: call   1ebd8c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2768a51: lea    rdi,[rsp+0x10]
    0x2768a56: call   1e3e260 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2768a5b: mov    QWORD PTR [r14+0x48],0x0
    0x2768a63: add    rsp,0x38
    0x2768a67: pop    rbx
    0x2768a68: pop    r12
    0x2768a6a: pop    r14
    0x2768a6c: pop    r15
    0x2768a6e: ret
    0x2768a6f: mov    rbx,rax
    0x2768a72: lea    rdi,[rsp+0x10]
    0x2768a77: call   1e3e260 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2768a7c: mov    rdi,rbx
    0x2768a7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2768a00);
}

// XP2 pending 0x2768c90
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2768c90: push   rbx
    0x2768c91: mov    rbx,rdi
    0x2768c94: call   1f924c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::size() const@plt>
    0x2768c99: cmp    eax,DWORD PTR [rbx+0x4c]
    0x2768c9c: jbe    2768ca1
    0x2768c9e: mov    DWORD PTR [rbx+0x4c],eax
    0x2768ca1: pop    rbx
    0x2768ca2: ret
    */
    xp2::unimplemented(0x2768c90);
}

// XP2 pending 0x27695e0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27695e0: push   rbx
    0x27695e1: mov    rbx,rdi
    0x27695e4: call   1f16810 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::FindAndRemove(unsigned int)@plt>
    0x27695e9: test   rax,rax
    0x27695ec: je     27695fa
    0x27695ee: mov    rdi,rbx
    0x27695f1: mov    rsi,rax
    0x27695f4: pop    rbx
    0x27695f5: jmp    1e7b1b0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*)@plt>
    0x27695fa: pop    rbx
    0x27695fb: ret
    */
    xp2::unimplemented(0x27695e0);
}

// XP2 pending 0x2769600
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2769600: push   rbp
    0x2769601: push   rbx
    0x2769602: push   rax
    0x2769603: mov    ebp,esi
    0x2769605: mov    rbx,rdi
    0x2769608: call   1f924c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::size() const@plt>
    0x276960d: test   eax,eax
    0x276960f: je     2769618
    0x2769611: add    rsp,0x8
    0x2769615: pop    rbx
    0x2769616: pop    rbp
    0x2769617: ret
    0x2769618: mov    rdi,rbx
    0x276961b: add    rsp,0x8
    0x276961f: test   ebp,ebp
    0x2769621: je     276962a
    0x2769623: pop    rbx
    0x2769624: pop    rbp
    0x2769625: jmp    1e99850 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::capacity() const@plt>
    0x276962a: pop    rbx
    0x276962b: pop    rbp
    0x276962c: jmp    1f9aec0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::destroy()@plt>
    */
    xp2::unimplemented(0x2769600);
}

// XP2 pending 0x2769640
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2769640: push   r15
    0x2769642: push   r14
    0x2769644: push   rbx
    0x2769645: sub    rsp,0x10
    0x2769649: mov    rbx,rdi
    0x276964c: mov    DWORD PTR [rsp+0xc],esi
    0x2769650: add    rbx,0x20
    0x2769654: lea    rsi,[rsp+0xc]
    0x2769659: mov    rdi,rbx
    0x276965c: call   1e9f590 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2769661: mov    r14,rax
    0x2769664: mov    rdi,rbx
    0x2769667: call   1f3cfd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x276966c: cmp    r14,rax
    0x276966f: je     2769682
    0x2769671: mov    r15,QWORD PTR [r14+0x8]
    0x2769675: mov    rdi,rbx
    0x2769678: mov    rsi,r14
    0x276967b: call   1f726f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>*>*)@plt>
    0x2769680: jmp    2769685
    0x2769682: xor    r15d,r15d
    0x2769685: mov    rax,r15
    0x2769688: add    rsp,0x10
    0x276968c: pop    rbx
    0x276968d: pop    r14
    0x276968f: pop    r15
    0x2769691: ret
    */
    xp2::unimplemented(0x2769640);
}

// XP2 pending 0x276b590
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x276b590: push   r15
    0x276b592: push   r14
    0x276b594: push   rbx
    0x276b595: sub    rsp,0x10
    0x276b599: mov    rbx,rdi
    0x276b59c: call   1f84030 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x276b5a1: lea    r14,[rbx+0x20]
    0x276b5a5: lea    rsi,[rip+0x69067c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x276b5ac: mov    r15,rsp
    0x276b5af: mov    rdi,r15
    0x276b5b2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x276b5b7: lea    rsi,[rsp+0x8]
    0x276b5bc: mov    rdi,r14
    0x276b5bf: mov    rdx,r15
    0x276b5c2: call   1e31f60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x276b5c7: mov    QWORD PTR [rbx+0x48],0x0
    0x276b5cf: add    rsp,0x10
    0x276b5d3: pop    rbx
    0x276b5d4: pop    r14
    0x276b5d6: pop    r15
    0x276b5d8: ret
    0x276b5d9: mov    r14,rax
    0x276b5dc: mov    rdi,rbx
    0x276b5df: call   1eefd50 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x276b5e4: mov    rdi,r14
    0x276b5e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x276b590);
}

// XP2 pending 0x276b5f0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x276b5f0: push   rbx
    0x276b5f1: mov    rbx,rdi
    0x276b5f4: lea    rdi,[rbx+0x20]
    0x276b5f8: call   1f24960 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x276b5fd: mov    rdi,rbx
    0x276b600: pop    rbx
    0x276b601: jmp    1eefd50 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x276b5f0);
}

// XP2 pending 0x276b630
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::destroy() {
    /* XP2 assembly
    0x276b630: jmp    1fa4da0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::clear()@plt>
    */
    xp2::unimplemented(0x276b630);
}

// XP2 pending 0x276b640
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::size() const {
    /* XP2 assembly
    0x276b640: jmp    1eab000 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x276b640);
}

// XP2 pending 0x276b650
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::capacity() const {
    /* XP2 assembly
    0x276b650: jmp    1e4c760 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x276b650);
}

// XP2 pending 0x276b660
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::entry_size() const {
    /* XP2 assembly
    0x276b660: mov    eax,0x28
    0x276b665: ret
    */
    xp2::unimplemented(0x276b660);
}

// XP2 pending 0x276b670
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::max_allocated() const {
    /* XP2 assembly
    0x276b670: mov    eax,DWORD PTR [rdi+0x4c]
    0x276b673: ret
    */
    xp2::unimplemented(0x276b670);
}

// XP2 pending 0x276b680
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::Alloc() {
    /* XP2 assembly
    0x276b680: push   r14
    0x276b682: push   rbx
    0x276b683: push   rax
    0x276b684: mov    rbx,rdi
    0x276b687: call   1e6ee20 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x276b68c: mov    r14,rax
    0x276b68f: test   r14,r14
    0x276b692: je     276b6b9
    0x276b694: lea    rdi,[rbx+0x20]
    0x276b698: lea    rsi,[rbx+0x48]
    0x276b69c: call   1fa1850 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x276b6a1: mov    QWORD PTR [rax],r14
    0x276b6a4: mov    r14d,DWORD PTR [rbx+0x48]
    0x276b6a8: lea    eax,[r14+0x1]
    0x276b6ac: mov    DWORD PTR [rbx+0x48],eax
    0x276b6af: mov    rdi,rbx
    0x276b6b2: call   1e35d00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::UpdateMaxAllocated()@plt>
    0x276b6b7: jmp    276b6bf
    0x276b6b9: mov    r14d,0xffffffff
    0x276b6bf: mov    eax,r14d
    0x276b6c2: add    rsp,0x8
    0x276b6c6: pop    rbx
    0x276b6c7: pop    r14
    0x276b6c9: ret
    */
    xp2::unimplemented(0x276b680);
}

// XP2 pending 0x276b6d0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x276b6d0: push   rax
    0x276b6d1: mov    DWORD PTR [rsp+0x4],esi
    0x276b6d5: add    rdi,0x20
    0x276b6d9: lea    rsi,[rsp+0x4]
    0x276b6de: call   1eecd90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x276b6e3: mov    rax,QWORD PTR [rax+0x8]
    0x276b6e7: pop    rcx
    0x276b6e8: ret
    */
    xp2::unimplemented(0x276b6d0);
}

// XP2 pending 0x276b6f0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x276b6f0: push   r14
    0x276b6f2: push   rbx
    0x276b6f3: push   rax
    0x276b6f4: mov    rbx,rdi
    0x276b6f7: mov    DWORD PTR [rsp+0x4],esi
    0x276b6fb: add    rbx,0x20
    0x276b6ff: lea    rsi,[rsp+0x4]
    0x276b704: mov    rdi,rbx
    0x276b707: call   1e76490 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x276b70c: mov    r14,rax
    0x276b70f: mov    rdi,rbx
    0x276b712: call   1fb27d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x276b717: cmp    r14,rax
    0x276b71a: setne  al
    0x276b71d: add    rsp,0x8
    0x276b721: pop    rbx
    0x276b722: pop    r14
    0x276b724: ret
    */
    xp2::unimplemented(0x276b6f0);
}

// XP2 pending 0x276b790
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::clear() {
    /* XP2 assembly
    0x276b790: push   r15
    0x276b792: push   r14
    0x276b794: push   r12
    0x276b796: push   rbx
    0x276b797: sub    rsp,0x38
    0x276b79b: mov    r14,rdi
    0x276b79e: call   1e575b0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x276b7a3: lea    rbx,[r14+0x20]
    0x276b7a7: mov    rdi,rbx
    0x276b7aa: call   1f802d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x276b7af: lea    rsi,[rip+0x690472]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x276b7b6: mov    r15,rsp
    0x276b7b9: mov    rdi,r15
    0x276b7bc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x276b7c1: lea    r12,[rsp+0x10]
    0x276b7c6: lea    rsi,[rsp+0x8]
    0x276b7cb: mov    rdi,r12
    0x276b7ce: mov    rdx,r15
    0x276b7d1: call   1e31f60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x276b7d6: mov    rdi,rbx
    0x276b7d9: mov    rsi,r12
    0x276b7dc: call   1e54c90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x276b7e1: lea    rdi,[rsp+0x10]
    0x276b7e6: call   1f24960 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x276b7eb: mov    QWORD PTR [r14+0x48],0x0
    0x276b7f3: add    rsp,0x38
    0x276b7f7: pop    rbx
    0x276b7f8: pop    r12
    0x276b7fa: pop    r14
    0x276b7fc: pop    r15
    0x276b7fe: ret
    0x276b7ff: mov    rbx,rax
    0x276b802: lea    rdi,[rsp+0x10]
    0x276b807: call   1f24960 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x276b80c: mov    rdi,rbx
    0x276b80f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x276b790);
}

// XP2 pending 0x276ba20
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x276ba20: push   rbx
    0x276ba21: mov    rbx,rdi
    0x276ba24: call   1f82300 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::size() const@plt>
    0x276ba29: cmp    eax,DWORD PTR [rbx+0x4c]
    0x276ba2c: jbe    276ba31
    0x276ba2e: mov    DWORD PTR [rbx+0x4c],eax
    0x276ba31: pop    rbx
    0x276ba32: ret
    */
    xp2::unimplemented(0x276ba20);
}

// XP2 pending 0x276c370
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x276c370: push   rbx
    0x276c371: mov    rbx,rdi
    0x276c374: call   1ed8950 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::FindAndRemove(unsigned int)@plt>
    0x276c379: test   rax,rax
    0x276c37c: je     276c38a
    0x276c37e: mov    rdi,rbx
    0x276c381: mov    rsi,rax
    0x276c384: pop    rbx
    0x276c385: jmp    1f5ef40 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*)@plt>
    0x276c38a: pop    rbx
    0x276c38b: ret
    */
    xp2::unimplemented(0x276c370);
}

// XP2 pending 0x276c390
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x276c390: push   rbp
    0x276c391: push   rbx
    0x276c392: push   rax
    0x276c393: mov    ebp,esi
    0x276c395: mov    rbx,rdi
    0x276c398: call   1f82300 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::size() const@plt>
    0x276c39d: test   eax,eax
    0x276c39f: je     276c3a8
    0x276c3a1: add    rsp,0x8
    0x276c3a5: pop    rbx
    0x276c3a6: pop    rbp
    0x276c3a7: ret
    0x276c3a8: mov    rdi,rbx
    0x276c3ab: add    rsp,0x8
    0x276c3af: test   ebp,ebp
    0x276c3b1: je     276c3ba
    0x276c3b3: pop    rbx
    0x276c3b4: pop    rbp
    0x276c3b5: jmp    1f6c040 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::capacity() const@plt>
    0x276c3ba: pop    rbx
    0x276c3bb: pop    rbp
    0x276c3bc: jmp    1e05700 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::destroy()@plt>
    */
    xp2::unimplemented(0x276c390);
}

// XP2 pending 0x276c3d0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x276c3d0: push   r15
    0x276c3d2: push   r14
    0x276c3d4: push   rbx
    0x276c3d5: sub    rsp,0x10
    0x276c3d9: mov    rbx,rdi
    0x276c3dc: mov    DWORD PTR [rsp+0xc],esi
    0x276c3e0: add    rbx,0x20
    0x276c3e4: lea    rsi,[rsp+0xc]
    0x276c3e9: mov    rdi,rbx
    0x276c3ec: call   1eecd90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x276c3f1: mov    r14,rax
    0x276c3f4: mov    rdi,rbx
    0x276c3f7: call   1ec42e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x276c3fc: cmp    r14,rax
    0x276c3ff: je     276c412
    0x276c401: mov    r15,QWORD PTR [r14+0x8]
    0x276c405: mov    rdi,rbx
    0x276c408: mov    rsi,r14
    0x276c40b: call   1ea1fb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>*>*)@plt>
    0x276c410: jmp    276c415
    0x276c412: xor    r15d,r15d
    0x276c415: mov    rax,r15
    0x276c418: add    rsp,0x10
    0x276c41c: pop    rbx
    0x276c41d: pop    r14
    0x276c41f: pop    r15
    0x276c421: ret
    */
    xp2::unimplemented(0x276c3d0);
}

// XP2 pending 0x27bd5b0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27bd5b0: push   r15
    0x27bd5b2: push   r14
    0x27bd5b4: push   rbx
    0x27bd5b5: sub    rsp,0x10
    0x27bd5b9: mov    rbx,rdi
    0x27bd5bc: call   1eba960 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27bd5c1: lea    r14,[rbx+0x20]
    0x27bd5c5: lea    rsi,[rip+0x63e65c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27bd5cc: mov    r15,rsp
    0x27bd5cf: mov    rdi,r15
    0x27bd5d2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27bd5d7: lea    rsi,[rsp+0x8]
    0x27bd5dc: mov    rdi,r14
    0x27bd5df: mov    rdx,r15
    0x27bd5e2: call   1f89f00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27bd5e7: mov    QWORD PTR [rbx+0x48],0x0
    0x27bd5ef: add    rsp,0x10
    0x27bd5f3: pop    rbx
    0x27bd5f4: pop    r14
    0x27bd5f6: pop    r15
    0x27bd5f8: ret
    0x27bd5f9: mov    r14,rax
    0x27bd5fc: mov    rdi,rbx
    0x27bd5ff: call   1f20be0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27bd604: mov    rdi,r14
    0x27bd607: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27bd5b0);
}

// XP2 pending 0x27bd610
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27bd610: push   rbx
    0x27bd611: mov    rbx,rdi
    0x27bd614: lea    rdi,[rbx+0x20]
    0x27bd618: call   1f9dbd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27bd61d: mov    rdi,rbx
    0x27bd620: pop    rbx
    0x27bd621: jmp    1f20be0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27bd610);
}

// XP2 pending 0x27bd680
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::destroy() {
    /* XP2 assembly
    0x27bd680: jmp    1ec3390 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::clear()@plt>
    */
    xp2::unimplemented(0x27bd680);
}

// XP2 pending 0x27bd710
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::size() const {
    /* XP2 assembly
    0x27bd710: jmp    1eb54c0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27bd710);
}

// XP2 pending 0x27bd720
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::capacity() const {
    /* XP2 assembly
    0x27bd720: jmp    1f1e910 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27bd720);
}

// XP2 pending 0x27bd730
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::entry_size() const {
    /* XP2 assembly
    0x27bd730: mov    eax,0x20
    0x27bd735: ret
    */
    xp2::unimplemented(0x27bd730);
}

// XP2 pending 0x27bd740
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::max_allocated() const {
    /* XP2 assembly
    0x27bd740: mov    eax,DWORD PTR [rdi+0x4c]
    0x27bd743: ret
    */
    xp2::unimplemented(0x27bd740);
}

// XP2 pending 0x27bd950
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>"> && x) {
    /* XP2 assembly
    0x27bd950: push   r14
    0x27bd952: push   rbx
    0x27bd953: push   rax
    0x27bd954: mov    rbx,rdi
    0x27bd957: call   1f71f90 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>&&)@plt>
    0x27bd95c: mov    r14,rax
    0x27bd95f: test   r14,r14
    0x27bd962: je     27bd989
    0x27bd964: lea    rdi,[rbx+0x20]
    0x27bd968: lea    rsi,[rbx+0x48]
    0x27bd96c: call   1f8acc0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27bd971: mov    QWORD PTR [rax],r14
    0x27bd974: mov    r14d,DWORD PTR [rbx+0x48]
    0x27bd978: lea    eax,[r14+0x1]
    0x27bd97c: mov    DWORD PTR [rbx+0x48],eax
    0x27bd97f: mov    rdi,rbx
    0x27bd982: call   1f97230 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::UpdateMaxAllocated()@plt>
    0x27bd987: jmp    27bd98f
    0x27bd989: mov    r14d,0xffffffff
    0x27bd98f: mov    eax,r14d
    0x27bd992: add    rsp,0x8
    0x27bd996: pop    rbx
    0x27bd997: pop    r14
    0x27bd999: ret
    */
    xp2::unimplemented(0x27bd950);
}

// XP2 pending 0x27bdaf0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27bdaf0: push   r14
    0x27bdaf2: push   rbx
    0x27bdaf3: push   rax
    0x27bdaf4: mov    rbx,rdi
    0x27bdaf7: mov    DWORD PTR [rsp+0x4],esi
    0x27bdafb: add    rbx,0x20
    0x27bdaff: lea    rsi,[rsp+0x4]
    0x27bdb04: mov    rdi,rbx
    0x27bdb07: call   1ed47c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27bdb0c: mov    r14,rax
    0x27bdb0f: mov    rdi,rbx
    0x27bdb12: call   1e874e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27bdb17: cmp    r14,rax
    0x27bdb1a: setne  al
    0x27bdb1d: add    rsp,0x8
    0x27bdb21: pop    rbx
    0x27bdb22: pop    r14
    0x27bdb24: ret
    */
    xp2::unimplemented(0x27bdaf0);
}

// XP2 pending 0x27bdb30
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27bdb30: push   rax
    0x27bdb31: mov    DWORD PTR [rsp+0x4],esi
    0x27bdb35: add    rdi,0x20
    0x27bdb39: lea    rsi,[rsp+0x4]
    0x27bdb3e: call   1e60870 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27bdb43: mov    rax,QWORD PTR [rax+0x8]
    0x27bdb47: pop    rcx
    0x27bdb48: ret
    */
    xp2::unimplemented(0x27bdb30);
}

// XP2 pending 0x27be420
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::clear() {
    /* XP2 assembly
    0x27be420: push   r15
    0x27be422: push   r14
    0x27be424: push   r12
    0x27be426: push   rbx
    0x27be427: sub    rsp,0x38
    0x27be42b: mov    r14,rdi
    0x27be42e: call   1f903e0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27be433: lea    rbx,[r14+0x20]
    0x27be437: mov    rdi,rbx
    0x27be43a: call   1e8f920 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27be43f: lea    rsi,[rip+0x63d7e2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27be446: mov    r15,rsp
    0x27be449: mov    rdi,r15
    0x27be44c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27be451: lea    r12,[rsp+0x10]
    0x27be456: lea    rsi,[rsp+0x8]
    0x27be45b: mov    rdi,r12
    0x27be45e: mov    rdx,r15
    0x27be461: call   1f89f00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27be466: mov    rdi,rbx
    0x27be469: mov    rsi,r12
    0x27be46c: call   1f0ef70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27be471: lea    rdi,[rsp+0x10]
    0x27be476: call   1f9dbd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27be47b: mov    QWORD PTR [r14+0x48],0x0
    0x27be483: add    rsp,0x38
    0x27be487: pop    rbx
    0x27be488: pop    r12
    0x27be48a: pop    r14
    0x27be48c: pop    r15
    0x27be48e: ret
    0x27be48f: mov    rbx,rax
    0x27be492: lea    rdi,[rsp+0x10]
    0x27be497: call   1f9dbd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27be49c: mov    rdi,rbx
    0x27be49f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27be420);
}

// XP2 pending 0x27c06b0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27c06b0: push   rbx
    0x27c06b1: mov    rbx,rdi
    0x27c06b4: call   1eee3b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::size() const@plt>
    0x27c06b9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27c06bc: jbe    27c06c1
    0x27c06be: mov    DWORD PTR [rbx+0x4c],eax
    0x27c06c1: pop    rbx
    0x27c06c2: ret
    */
    xp2::unimplemented(0x27c06b0);
}

// XP2 pending 0x27c1920
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c1920: push   rbx
    0x27c1921: mov    rbx,rdi
    0x27c1924: call   1e9e800 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::FindAndRemove(unsigned int)@plt>
    0x27c1929: test   rax,rax
    0x27c192c: je     27c193a
    0x27c192e: mov    rdi,rbx
    0x27c1931: mov    rsi,rax
    0x27c1934: pop    rbx
    0x27c1935: jmp    1f30e90 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*)@plt>
    0x27c193a: pop    rbx
    0x27c193b: ret
    */
    xp2::unimplemented(0x27c1920);
}

// XP2 pending 0x27c1940
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27c1940: push   rbp
    0x27c1941: push   rbx
    0x27c1942: push   rax
    0x27c1943: mov    ebp,esi
    0x27c1945: mov    rbx,rdi
    0x27c1948: call   1eee3b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::size() const@plt>
    0x27c194d: test   eax,eax
    0x27c194f: je     27c1958
    0x27c1951: add    rsp,0x8
    0x27c1955: pop    rbx
    0x27c1956: pop    rbp
    0x27c1957: ret
    0x27c1958: mov    rdi,rbx
    0x27c195b: add    rsp,0x8
    0x27c195f: test   ebp,ebp
    0x27c1961: je     27c196a
    0x27c1963: pop    rbx
    0x27c1964: pop    rbp
    0x27c1965: jmp    1f17d00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::capacity() const@plt>
    0x27c196a: pop    rbx
    0x27c196b: pop    rbp
    0x27c196c: jmp    1f2e7b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::destroy()@plt>
    */
    xp2::unimplemented(0x27c1940);
}

// XP2 pending 0x27c1980
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c1980: push   r15
    0x27c1982: push   r14
    0x27c1984: push   rbx
    0x27c1985: sub    rsp,0x10
    0x27c1989: mov    rbx,rdi
    0x27c198c: mov    DWORD PTR [rsp+0xc],esi
    0x27c1990: add    rbx,0x20
    0x27c1994: lea    rsi,[rsp+0xc]
    0x27c1999: mov    rdi,rbx
    0x27c199c: call   1e60870 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27c19a1: mov    r14,rax
    0x27c19a4: mov    rdi,rbx
    0x27c19a7: call   1ef4f70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27c19ac: cmp    r14,rax
    0x27c19af: je     27c19c2
    0x27c19b1: mov    r15,QWORD PTR [r14+0x8]
    0x27c19b5: mov    rdi,rbx
    0x27c19b8: mov    rsi,r14
    0x27c19bb: call   1faaaa0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>*>*)@plt>
    0x27c19c0: jmp    27c19c5
    0x27c19c2: xor    r15d,r15d
    0x27c19c5: mov    rax,r15
    0x27c19c8: add    rsp,0x10
    0x27c19cc: pop    rbx
    0x27c19cd: pop    r14
    0x27c19cf: pop    r15
    0x27c19d1: ret
    */
    xp2::unimplemented(0x27c1980);
}

// XP2 pending 0x27bd430
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27bd430: push   r15
    0x27bd432: push   r14
    0x27bd434: push   rbx
    0x27bd435: sub    rsp,0x10
    0x27bd439: mov    rbx,rdi
    0x27bd43c: call   1e82ce0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27bd441: lea    r14,[rbx+0x20]
    0x27bd445: lea    rsi,[rip+0x63e7dc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27bd44c: mov    r15,rsp
    0x27bd44f: mov    rdi,r15
    0x27bd452: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27bd457: lea    rsi,[rsp+0x8]
    0x27bd45c: mov    rdi,r14
    0x27bd45f: mov    rdx,r15
    0x27bd462: call   1e2fbb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27bd467: mov    QWORD PTR [rbx+0x48],0x0
    0x27bd46f: add    rsp,0x10
    0x27bd473: pop    rbx
    0x27bd474: pop    r14
    0x27bd476: pop    r15
    0x27bd478: ret
    0x27bd479: mov    r14,rax
    0x27bd47c: mov    rdi,rbx
    0x27bd47f: call   1e52b10 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27bd484: mov    rdi,r14
    0x27bd487: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27bd430);
}

// XP2 pending 0x27bd490
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27bd490: push   rbx
    0x27bd491: mov    rbx,rdi
    0x27bd494: lea    rdi,[rbx+0x20]
    0x27bd498: call   1e96460 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27bd49d: mov    rdi,rbx
    0x27bd4a0: pop    rbx
    0x27bd4a1: jmp    1e52b10 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27bd490);
}

// XP2 pending 0x27bd650
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::destroy() {
    /* XP2 assembly
    0x27bd650: jmp    1f0b190 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::clear()@plt>
    */
    xp2::unimplemented(0x27bd650);
}

// XP2 pending 0x27bd690
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::size() const {
    /* XP2 assembly
    0x27bd690: jmp    1fb56e0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27bd690);
}

// XP2 pending 0x27bd6a0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::capacity() const {
    /* XP2 assembly
    0x27bd6a0: jmp    1f5ec20 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27bd6a0);
}

// XP2 pending 0x27bd6b0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::entry_size() const {
    /* XP2 assembly
    0x27bd6b0: mov    eax,0x58
    0x27bd6b5: ret
    */
    xp2::unimplemented(0x27bd6b0);
}

// XP2 pending 0x27bd6c0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::max_allocated() const {
    /* XP2 assembly
    0x27bd6c0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27bd6c3: ret
    */
    xp2::unimplemented(0x27bd6c0);
}

// XP2 pending 0x27bd790
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>"> && x) {
    /* XP2 assembly
    0x27bd790: push   r14
    0x27bd792: push   rbx
    0x27bd793: push   rax
    0x27bd794: mov    rbx,rdi
    0x27bd797: call   1f7e030 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>&&)@plt>
    0x27bd79c: mov    r14,rax
    0x27bd79f: test   r14,r14
    0x27bd7a2: je     27bd7c9
    0x27bd7a4: lea    rdi,[rbx+0x20]
    0x27bd7a8: lea    rsi,[rbx+0x48]
    0x27bd7ac: call   1ed9fe0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27bd7b1: mov    QWORD PTR [rax],r14
    0x27bd7b4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27bd7b8: lea    eax,[r14+0x1]
    0x27bd7bc: mov    DWORD PTR [rbx+0x48],eax
    0x27bd7bf: mov    rdi,rbx
    0x27bd7c2: call   1ebe240 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::UpdateMaxAllocated()@plt>
    0x27bd7c7: jmp    27bd7cf
    0x27bd7c9: mov    r14d,0xffffffff
    0x27bd7cf: mov    eax,r14d
    0x27bd7d2: add    rsp,0x8
    0x27bd7d6: pop    rbx
    0x27bd7d7: pop    r14
    0x27bd7d9: ret
    */
    xp2::unimplemented(0x27bd790);
}

// XP2 pending 0x27bd9b0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27bd9b0: push   r14
    0x27bd9b2: push   rbx
    0x27bd9b3: push   rax
    0x27bd9b4: mov    rbx,rdi
    0x27bd9b7: mov    DWORD PTR [rsp+0x4],esi
    0x27bd9bb: add    rbx,0x20
    0x27bd9bf: lea    rsi,[rsp+0x4]
    0x27bd9c4: mov    rdi,rbx
    0x27bd9c7: call   1e7ca30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27bd9cc: mov    r14,rax
    0x27bd9cf: mov    rdi,rbx
    0x27bd9d2: call   1e26a00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27bd9d7: cmp    r14,rax
    0x27bd9da: setne  al
    0x27bd9dd: add    rsp,0x8
    0x27bd9e1: pop    rbx
    0x27bd9e2: pop    r14
    0x27bd9e4: ret
    */
    xp2::unimplemented(0x27bd9b0);
}

// XP2 pending 0x27bd9f0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27bd9f0: push   rax
    0x27bd9f1: mov    DWORD PTR [rsp+0x4],esi
    0x27bd9f5: add    rdi,0x20
    0x27bd9f9: lea    rsi,[rsp+0x4]
    0x27bd9fe: call   1f27650 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27bda03: mov    rax,QWORD PTR [rax+0x8]
    0x27bda07: pop    rcx
    0x27bda08: ret
    */
    xp2::unimplemented(0x27bd9f0);
}

// XP2 pending 0x27bdc90
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::clear() {
    /* XP2 assembly
    0x27bdc90: push   r15
    0x27bdc92: push   r14
    0x27bdc94: push   r12
    0x27bdc96: push   rbx
    0x27bdc97: sub    rsp,0x38
    0x27bdc9b: mov    r14,rdi
    0x27bdc9e: call   1fa3870 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27bdca3: lea    rbx,[r14+0x20]
    0x27bdca7: mov    rdi,rbx
    0x27bdcaa: call   1eb4540 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27bdcaf: lea    rsi,[rip+0x63df72]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27bdcb6: mov    r15,rsp
    0x27bdcb9: mov    rdi,r15
    0x27bdcbc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27bdcc1: lea    r12,[rsp+0x10]
    0x27bdcc6: lea    rsi,[rsp+0x8]
    0x27bdccb: mov    rdi,r12
    0x27bdcce: mov    rdx,r15
    0x27bdcd1: call   1e2fbb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27bdcd6: mov    rdi,rbx
    0x27bdcd9: mov    rsi,r12
    0x27bdcdc: call   1fa7380 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27bdce1: lea    rdi,[rsp+0x10]
    0x27bdce6: call   1e96460 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27bdceb: mov    QWORD PTR [r14+0x48],0x0
    0x27bdcf3: add    rsp,0x38
    0x27bdcf7: pop    rbx
    0x27bdcf8: pop    r12
    0x27bdcfa: pop    r14
    0x27bdcfc: pop    r15
    0x27bdcfe: ret
    0x27bdcff: mov    rbx,rax
    0x27bdd02: lea    rdi,[rsp+0x10]
    0x27bdd07: call   1e96460 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27bdd0c: mov    rdi,rbx
    0x27bdd0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27bdc90);
}

// XP2 pending 0x27bef80
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27bef80: push   rbx
    0x27bef81: mov    rbx,rdi
    0x27bef84: call   1f15920 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::size() const@plt>
    0x27bef89: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27bef8c: jbe    27bef91
    0x27bef8e: mov    DWORD PTR [rbx+0x4c],eax
    0x27bef91: pop    rbx
    0x27bef92: ret
    */
    xp2::unimplemented(0x27bef80);
}

// XP2 pending 0x27c1390
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c1390: push   rbx
    0x27c1391: mov    rbx,rdi
    0x27c1394: call   1ea0330 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::FindAndRemove(unsigned int)@plt>
    0x27c1399: test   rax,rax
    0x27c139c: je     27c13aa
    0x27c139e: mov    rdi,rbx
    0x27c13a1: mov    rsi,rax
    0x27c13a4: pop    rbx
    0x27c13a5: jmp    1e4e740 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*)@plt>
    0x27c13aa: pop    rbx
    0x27c13ab: ret
    */
    xp2::unimplemented(0x27c1390);
}

// XP2 pending 0x27c13b0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27c13b0: push   rbp
    0x27c13b1: push   rbx
    0x27c13b2: push   rax
    0x27c13b3: mov    ebp,esi
    0x27c13b5: mov    rbx,rdi
    0x27c13b8: call   1f15920 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::size() const@plt>
    0x27c13bd: test   eax,eax
    0x27c13bf: je     27c13c8
    0x27c13c1: add    rsp,0x8
    0x27c13c5: pop    rbx
    0x27c13c6: pop    rbp
    0x27c13c7: ret
    0x27c13c8: mov    rdi,rbx
    0x27c13cb: add    rsp,0x8
    0x27c13cf: test   ebp,ebp
    0x27c13d1: je     27c13da
    0x27c13d3: pop    rbx
    0x27c13d4: pop    rbp
    0x27c13d5: jmp    1e042d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::capacity() const@plt>
    0x27c13da: pop    rbx
    0x27c13db: pop    rbp
    0x27c13dc: jmp    1eb92d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::destroy()@plt>
    */
    xp2::unimplemented(0x27c13b0);
}

// XP2 pending 0x27c13f0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c13f0: push   r15
    0x27c13f2: push   r14
    0x27c13f4: push   rbx
    0x27c13f5: sub    rsp,0x10
    0x27c13f9: mov    rbx,rdi
    0x27c13fc: mov    DWORD PTR [rsp+0xc],esi
    0x27c1400: add    rbx,0x20
    0x27c1404: lea    rsi,[rsp+0xc]
    0x27c1409: mov    rdi,rbx
    0x27c140c: call   1f27650 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27c1411: mov    r14,rax
    0x27c1414: mov    rdi,rbx
    0x27c1417: call   1e172e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27c141c: cmp    r14,rax
    0x27c141f: je     27c1432
    0x27c1421: mov    r15,QWORD PTR [r14+0x8]
    0x27c1425: mov    rdi,rbx
    0x27c1428: mov    rsi,r14
    0x27c142b: call   1e283f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>*>*)@plt>
    0x27c1430: jmp    27c1435
    0x27c1432: xor    r15d,r15d
    0x27c1435: mov    rax,r15
    0x27c1438: add    rsp,0x10
    0x27c143c: pop    rbx
    0x27c143d: pop    r14
    0x27c143f: pop    r15
    0x27c1441: ret
    */
    xp2::unimplemented(0x27c13f0);
}

// XP2 pending 0x27bd530
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27bd530: push   r15
    0x27bd532: push   r14
    0x27bd534: push   rbx
    0x27bd535: sub    rsp,0x10
    0x27bd539: mov    rbx,rdi
    0x27bd53c: call   1e617d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27bd541: lea    r14,[rbx+0x20]
    0x27bd545: lea    rsi,[rip+0x63e6dc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27bd54c: mov    r15,rsp
    0x27bd54f: mov    rdi,r15
    0x27bd552: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27bd557: lea    rsi,[rsp+0x8]
    0x27bd55c: mov    rdi,r14
    0x27bd55f: mov    rdx,r15
    0x27bd562: call   1e23a40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27bd567: mov    QWORD PTR [rbx+0x48],0x0
    0x27bd56f: add    rsp,0x10
    0x27bd573: pop    rbx
    0x27bd574: pop    r14
    0x27bd576: pop    r15
    0x27bd578: ret
    0x27bd579: mov    r14,rax
    0x27bd57c: mov    rdi,rbx
    0x27bd57f: call   1ebbcb0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27bd584: mov    rdi,r14
    0x27bd587: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27bd530);
}

// XP2 pending 0x27bd590
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27bd590: push   rbx
    0x27bd591: mov    rbx,rdi
    0x27bd594: lea    rdi,[rbx+0x20]
    0x27bd598: call   1f83710 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27bd59d: mov    rdi,rbx
    0x27bd5a0: pop    rbx
    0x27bd5a1: jmp    1ebbcb0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27bd590);
}

// XP2 pending 0x27bd670
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::destroy() {
    /* XP2 assembly
    0x27bd670: jmp    1f7bc90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::clear()@plt>
    */
    xp2::unimplemented(0x27bd670);
}

// XP2 pending 0x27bd6d0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::size() const {
    /* XP2 assembly
    0x27bd6d0: jmp    1e63120 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27bd6d0);
}

// XP2 pending 0x27bd6e0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::capacity() const {
    /* XP2 assembly
    0x27bd6e0: jmp    1f6a3e0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27bd6e0);
}

// XP2 pending 0x27bd6f0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::entry_size() const {
    /* XP2 assembly
    0x27bd6f0: mov    eax,0x30
    0x27bd6f5: ret
    */
    xp2::unimplemented(0x27bd6f0);
}

// XP2 pending 0x27bd700
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::max_allocated() const {
    /* XP2 assembly
    0x27bd700: mov    eax,DWORD PTR [rdi+0x4c]
    0x27bd703: ret
    */
    xp2::unimplemented(0x27bd700);
}

// XP2 pending 0x27bd810
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>"> && x) {
    /* XP2 assembly
    0x27bd810: push   r14
    0x27bd812: push   rbx
    0x27bd813: push   rax
    0x27bd814: mov    rbx,rdi
    0x27bd817: call   1e22b80 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>&&)@plt>
    0x27bd81c: mov    r14,rax
    0x27bd81f: test   r14,r14
    0x27bd822: je     27bd849
    0x27bd824: lea    rdi,[rbx+0x20]
    0x27bd828: lea    rsi,[rbx+0x48]
    0x27bd82c: call   1ee4d30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27bd831: mov    QWORD PTR [rax],r14
    0x27bd834: mov    r14d,DWORD PTR [rbx+0x48]
    0x27bd838: lea    eax,[r14+0x1]
    0x27bd83c: mov    DWORD PTR [rbx+0x48],eax
    0x27bd83f: mov    rdi,rbx
    0x27bd842: call   1f06dc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::UpdateMaxAllocated()@plt>
    0x27bd847: jmp    27bd84f
    0x27bd849: mov    r14d,0xffffffff
    0x27bd84f: mov    eax,r14d
    0x27bd852: add    rsp,0x8
    0x27bd856: pop    rbx
    0x27bd857: pop    r14
    0x27bd859: ret
    */
    xp2::unimplemented(0x27bd810);
}

// XP2 pending 0x27bda10
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27bda10: push   r14
    0x27bda12: push   rbx
    0x27bda13: push   rax
    0x27bda14: mov    rbx,rdi
    0x27bda17: mov    DWORD PTR [rsp+0x4],esi
    0x27bda1b: add    rbx,0x20
    0x27bda1f: lea    rsi,[rsp+0x4]
    0x27bda24: mov    rdi,rbx
    0x27bda27: call   1f30340 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27bda2c: mov    r14,rax
    0x27bda2f: mov    rdi,rbx
    0x27bda32: call   1fa7c50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27bda37: cmp    r14,rax
    0x27bda3a: setne  al
    0x27bda3d: add    rsp,0x8
    0x27bda41: pop    rbx
    0x27bda42: pop    r14
    0x27bda44: ret
    */
    xp2::unimplemented(0x27bda10);
}

// XP2 pending 0x27bda50
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27bda50: push   rax
    0x27bda51: mov    DWORD PTR [rsp+0x4],esi
    0x27bda55: add    rdi,0x20
    0x27bda59: lea    rsi,[rsp+0x4]
    0x27bda5e: call   1ef9520 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27bda63: mov    rax,QWORD PTR [rax+0x8]
    0x27bda67: pop    rcx
    0x27bda68: ret
    */
    xp2::unimplemented(0x27bda50);
}

// XP2 pending 0x27bdd20
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::clear() {
    /* XP2 assembly
    0x27bdd20: push   r15
    0x27bdd22: push   r14
    0x27bdd24: push   r12
    0x27bdd26: push   rbx
    0x27bdd27: sub    rsp,0x38
    0x27bdd2b: mov    r14,rdi
    0x27bdd2e: call   1f69460 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27bdd33: lea    rbx,[r14+0x20]
    0x27bdd37: mov    rdi,rbx
    0x27bdd3a: call   1e03d80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27bdd3f: lea    rsi,[rip+0x63dee2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27bdd46: mov    r15,rsp
    0x27bdd49: mov    rdi,r15
    0x27bdd4c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27bdd51: lea    r12,[rsp+0x10]
    0x27bdd56: lea    rsi,[rsp+0x8]
    0x27bdd5b: mov    rdi,r12
    0x27bdd5e: mov    rdx,r15
    0x27bdd61: call   1e23a40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27bdd66: mov    rdi,rbx
    0x27bdd69: mov    rsi,r12
    0x27bdd6c: call   1fa8520 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27bdd71: lea    rdi,[rsp+0x10]
    0x27bdd76: call   1f83710 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27bdd7b: mov    QWORD PTR [r14+0x48],0x0
    0x27bdd83: add    rsp,0x38
    0x27bdd87: pop    rbx
    0x27bdd88: pop    r12
    0x27bdd8a: pop    r14
    0x27bdd8c: pop    r15
    0x27bdd8e: ret
    0x27bdd8f: mov    rbx,rax
    0x27bdd92: lea    rdi,[rsp+0x10]
    0x27bdd97: call   1f83710 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27bdd9c: mov    rdi,rbx
    0x27bdd9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27bdd20);
}

// XP2 pending 0x27bf730
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27bf730: push   rbx
    0x27bf731: mov    rbx,rdi
    0x27bf734: call   1f14040 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::size() const@plt>
    0x27bf739: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27bf73c: jbe    27bf741
    0x27bf73e: mov    DWORD PTR [rbx+0x4c],eax
    0x27bf741: pop    rbx
    0x27bf742: ret
    */
    xp2::unimplemented(0x27bf730);
}

// XP2 pending 0x27c1560
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c1560: push   rbx
    0x27c1561: mov    rbx,rdi
    0x27c1564: call   1f20530 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::FindAndRemove(unsigned int)@plt>
    0x27c1569: test   rax,rax
    0x27c156c: je     27c157a
    0x27c156e: mov    rdi,rbx
    0x27c1571: mov    rsi,rax
    0x27c1574: pop    rbx
    0x27c1575: jmp    1ec6380 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*)@plt>
    0x27c157a: pop    rbx
    0x27c157b: ret
    */
    xp2::unimplemented(0x27c1560);
}

// XP2 pending 0x27c1580
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27c1580: push   rbp
    0x27c1581: push   rbx
    0x27c1582: push   rax
    0x27c1583: mov    ebp,esi
    0x27c1585: mov    rbx,rdi
    0x27c1588: call   1f14040 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::size() const@plt>
    0x27c158d: test   eax,eax
    0x27c158f: je     27c1598
    0x27c1591: add    rsp,0x8
    0x27c1595: pop    rbx
    0x27c1596: pop    rbp
    0x27c1597: ret
    0x27c1598: mov    rdi,rbx
    0x27c159b: add    rsp,0x8
    0x27c159f: test   ebp,ebp
    0x27c15a1: je     27c15aa
    0x27c15a3: pop    rbx
    0x27c15a4: pop    rbp
    0x27c15a5: jmp    1f902d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::capacity() const@plt>
    0x27c15aa: pop    rbx
    0x27c15ab: pop    rbp
    0x27c15ac: jmp    1f5e580 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::destroy()@plt>
    */
    xp2::unimplemented(0x27c1580);
}

// XP2 pending 0x27c15c0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c15c0: push   r15
    0x27c15c2: push   r14
    0x27c15c4: push   rbx
    0x27c15c5: sub    rsp,0x10
    0x27c15c9: mov    rbx,rdi
    0x27c15cc: mov    DWORD PTR [rsp+0xc],esi
    0x27c15d0: add    rbx,0x20
    0x27c15d4: lea    rsi,[rsp+0xc]
    0x27c15d9: mov    rdi,rbx
    0x27c15dc: call   1ef9520 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27c15e1: mov    r14,rax
    0x27c15e4: mov    rdi,rbx
    0x27c15e7: call   1f3f580 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27c15ec: cmp    r14,rax
    0x27c15ef: je     27c1602
    0x27c15f1: mov    r15,QWORD PTR [r14+0x8]
    0x27c15f5: mov    rdi,rbx
    0x27c15f8: mov    rsi,r14
    0x27c15fb: call   1e17260 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>*>*)@plt>
    0x27c1600: jmp    27c1605
    0x27c1602: xor    r15d,r15d
    0x27c1605: mov    rax,r15
    0x27c1608: add    rsp,0x10
    0x27c160c: pop    rbx
    0x27c160d: pop    r14
    0x27c160f: pop    r15
    0x27c1611: ret
    */
    xp2::unimplemented(0x27c15c0);
}

// XP2 pending 0x27bd4b0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27bd4b0: push   r15
    0x27bd4b2: push   r14
    0x27bd4b4: push   rbx
    0x27bd4b5: sub    rsp,0x10
    0x27bd4b9: mov    rbx,rdi
    0x27bd4bc: call   1f56280 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27bd4c1: lea    r14,[rbx+0x20]
    0x27bd4c5: lea    rsi,[rip+0x63e75c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27bd4cc: mov    r15,rsp
    0x27bd4cf: mov    rdi,r15
    0x27bd4d2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27bd4d7: lea    rsi,[rsp+0x8]
    0x27bd4dc: mov    rdi,r14
    0x27bd4df: mov    rdx,r15
    0x27bd4e2: call   1f39a20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27bd4e7: mov    QWORD PTR [rbx+0x48],0x0
    0x27bd4ef: add    rsp,0x10
    0x27bd4f3: pop    rbx
    0x27bd4f4: pop    r14
    0x27bd4f6: pop    r15
    0x27bd4f8: ret
    0x27bd4f9: mov    r14,rax
    0x27bd4fc: mov    rdi,rbx
    0x27bd4ff: call   1f3b4e0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27bd504: mov    rdi,r14
    0x27bd507: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27bd4b0);
}

// XP2 pending 0x27bd510
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27bd510: push   rbx
    0x27bd511: mov    rbx,rdi
    0x27bd514: lea    rdi,[rbx+0x20]
    0x27bd518: call   1f8be70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27bd51d: mov    rdi,rbx
    0x27bd520: pop    rbx
    0x27bd521: jmp    1f3b4e0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27bd510);
}

// XP2 pending 0x27bd660
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::destroy() {
    /* XP2 assembly
    0x27bd660: jmp    1f848e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::clear()@plt>
    */
    xp2::unimplemented(0x27bd660);
}

// XP2 pending 0x27bd750
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::size() const {
    /* XP2 assembly
    0x27bd750: jmp    1e49210 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27bd750);
}

// XP2 pending 0x27bd760
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::capacity() const {
    /* XP2 assembly
    0x27bd760: jmp    1e5bd40 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27bd760);
}

// XP2 pending 0x27bd770
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::entry_size() const {
    /* XP2 assembly
    0x27bd770: mov    eax,0x28
    0x27bd775: ret
    */
    xp2::unimplemented(0x27bd770);
}

// XP2 pending 0x27bd780
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::max_allocated() const {
    /* XP2 assembly
    0x27bd780: mov    eax,DWORD PTR [rdi+0x4c]
    0x27bd783: ret
    */
    xp2::unimplemented(0x27bd780);
}

// XP2 pending 0x27bd8f0
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>"> && x) {
    /* XP2 assembly
    0x27bd8f0: push   r14
    0x27bd8f2: push   rbx
    0x27bd8f3: push   rax
    0x27bd8f4: mov    rbx,rdi
    0x27bd8f7: call   1f743f0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>&&)@plt>
    0x27bd8fc: mov    r14,rax
    0x27bd8ff: test   r14,r14
    0x27bd902: je     27bd929
    0x27bd904: lea    rdi,[rbx+0x20]
    0x27bd908: lea    rsi,[rbx+0x48]
    0x27bd90c: call   1ebed60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27bd911: mov    QWORD PTR [rax],r14
    0x27bd914: mov    r14d,DWORD PTR [rbx+0x48]
    0x27bd918: lea    eax,[r14+0x1]
    0x27bd91c: mov    DWORD PTR [rbx+0x48],eax
    0x27bd91f: mov    rdi,rbx
    0x27bd922: call   1f792c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::UpdateMaxAllocated()@plt>
    0x27bd927: jmp    27bd92f
    0x27bd929: mov    r14d,0xffffffff
    0x27bd92f: mov    eax,r14d
    0x27bd932: add    rsp,0x8
    0x27bd936: pop    rbx
    0x27bd937: pop    r14
    0x27bd939: ret
    */
    xp2::unimplemented(0x27bd8f0);
}

// XP2 pending 0x27bda70
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27bda70: push   r14
    0x27bda72: push   rbx
    0x27bda73: push   rax
    0x27bda74: mov    rbx,rdi
    0x27bda77: mov    DWORD PTR [rsp+0x4],esi
    0x27bda7b: add    rbx,0x20
    0x27bda7f: lea    rsi,[rsp+0x4]
    0x27bda84: mov    rdi,rbx
    0x27bda87: call   1e59b80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27bda8c: mov    r14,rax
    0x27bda8f: mov    rdi,rbx
    0x27bda92: call   1e57090 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27bda97: cmp    r14,rax
    0x27bda9a: setne  al
    0x27bda9d: add    rsp,0x8
    0x27bdaa1: pop    rbx
    0x27bdaa2: pop    r14
    0x27bdaa4: ret
    */
    xp2::unimplemented(0x27bda70);
}

// XP2 pending 0x27bdab0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27bdab0: push   rax
    0x27bdab1: mov    DWORD PTR [rsp+0x4],esi
    0x27bdab5: add    rdi,0x20
    0x27bdab9: lea    rsi,[rsp+0x4]
    0x27bdabe: call   1f2a000 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27bdac3: mov    rax,QWORD PTR [rax+0x8]
    0x27bdac7: pop    rcx
    0x27bdac8: ret
    */
    xp2::unimplemented(0x27bdab0);
}

// XP2 pending 0x27bddb0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::clear() {
    /* XP2 assembly
    0x27bddb0: push   r15
    0x27bddb2: push   r14
    0x27bddb4: push   r12
    0x27bddb6: push   rbx
    0x27bddb7: sub    rsp,0x38
    0x27bddbb: mov    r14,rdi
    0x27bddbe: call   1f554a0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27bddc3: lea    rbx,[r14+0x20]
    0x27bddc7: mov    rdi,rbx
    0x27bddca: call   1f6fdf0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27bddcf: lea    rsi,[rip+0x63de52]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27bddd6: mov    r15,rsp
    0x27bddd9: mov    rdi,r15
    0x27bdddc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27bdde1: lea    r12,[rsp+0x10]
    0x27bdde6: lea    rsi,[rsp+0x8]
    0x27bddeb: mov    rdi,r12
    0x27bddee: mov    rdx,r15
    0x27bddf1: call   1f39a20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27bddf6: mov    rdi,rbx
    0x27bddf9: mov    rsi,r12
    0x27bddfc: call   1f02b40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27bde01: lea    rdi,[rsp+0x10]
    0x27bde06: call   1f8be70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27bde0b: mov    QWORD PTR [r14+0x48],0x0
    0x27bde13: add    rsp,0x38
    0x27bde17: pop    rbx
    0x27bde18: pop    r12
    0x27bde1a: pop    r14
    0x27bde1c: pop    r15
    0x27bde1e: ret
    0x27bde1f: mov    rbx,rax
    0x27bde22: lea    rdi,[rsp+0x10]
    0x27bde27: call   1f8be70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27bde2c: mov    rdi,rbx
    0x27bde2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27bddb0);
}

// XP2 pending 0x27bff10
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27bff10: push   rbx
    0x27bff11: mov    rbx,rdi
    0x27bff14: call   1eb6d30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::size() const@plt>
    0x27bff19: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27bff1c: jbe    27bff21
    0x27bff1e: mov    DWORD PTR [rbx+0x4c],eax
    0x27bff21: pop    rbx
    0x27bff22: ret
    */
    xp2::unimplemented(0x27bff10);
}

// XP2 pending 0x27c1750
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c1750: push   rbx
    0x27c1751: mov    rbx,rdi
    0x27c1754: call   1e47bb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::FindAndRemove(unsigned int)@plt>
    0x27c1759: test   rax,rax
    0x27c175c: je     27c176a
    0x27c175e: mov    rdi,rbx
    0x27c1761: mov    rsi,rax
    0x27c1764: pop    rbx
    0x27c1765: jmp    1e8cbd0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*)@plt>
    0x27c176a: pop    rbx
    0x27c176b: ret
    */
    xp2::unimplemented(0x27c1750);
}

// XP2 pending 0x27c1770
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27c1770: push   rbp
    0x27c1771: push   rbx
    0x27c1772: push   rax
    0x27c1773: mov    ebp,esi
    0x27c1775: mov    rbx,rdi
    0x27c1778: call   1eb6d30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::size() const@plt>
    0x27c177d: test   eax,eax
    0x27c177f: je     27c1788
    0x27c1781: add    rsp,0x8
    0x27c1785: pop    rbx
    0x27c1786: pop    rbp
    0x27c1787: ret
    0x27c1788: mov    rdi,rbx
    0x27c178b: add    rsp,0x8
    0x27c178f: test   ebp,ebp
    0x27c1791: je     27c179a
    0x27c1793: pop    rbx
    0x27c1794: pop    rbp
    0x27c1795: jmp    1e0a590 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::capacity() const@plt>
    0x27c179a: pop    rbx
    0x27c179b: pop    rbp
    0x27c179c: jmp    1e1a110 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::destroy()@plt>
    */
    xp2::unimplemented(0x27c1770);
}

// XP2 pending 0x27c17b0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c17b0: push   r15
    0x27c17b2: push   r14
    0x27c17b4: push   rbx
    0x27c17b5: sub    rsp,0x10
    0x27c17b9: mov    rbx,rdi
    0x27c17bc: mov    DWORD PTR [rsp+0xc],esi
    0x27c17c0: add    rbx,0x20
    0x27c17c4: lea    rsi,[rsp+0xc]
    0x27c17c9: mov    rdi,rbx
    0x27c17cc: call   1f2a000 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27c17d1: mov    r14,rax
    0x27c17d4: mov    rdi,rbx
    0x27c17d7: call   1ed5780 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27c17dc: cmp    r14,rax
    0x27c17df: je     27c17f2
    0x27c17e1: mov    r15,QWORD PTR [r14+0x8]
    0x27c17e5: mov    rdi,rbx
    0x27c17e8: mov    rsi,r14
    0x27c17eb: call   1fa0a60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>*>*)@plt>
    0x27c17f0: jmp    27c17f5
    0x27c17f2: xor    r15d,r15d
    0x27c17f5: mov    rax,r15
    0x27c17f8: add    rsp,0x10
    0x27c17fc: pop    rbx
    0x27c17fd: pop    r14
    0x27c17ff: pop    r15
    0x27c1801: ret
    */
    xp2::unimplemented(0x27c17b0);
}

// XP2 pending 0x2815b90
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2815b90: push   r15
    0x2815b92: push   r14
    0x2815b94: push   rbx
    0x2815b95: sub    rsp,0x10
    0x2815b99: mov    rbx,rdi
    0x2815b9c: call   1e8a9b0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x2815ba1: lea    r14,[rbx+0x20]
    0x2815ba5: lea    rsi,[rip+0x5e607c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2815bac: mov    r15,rsp
    0x2815baf: mov    rdi,r15
    0x2815bb2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2815bb7: lea    rsi,[rsp+0x8]
    0x2815bbc: mov    rdi,r14
    0x2815bbf: mov    rdx,r15
    0x2815bc2: call   1f6bd00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2815bc7: mov    QWORD PTR [rbx+0x48],0x0
    0x2815bcf: add    rsp,0x10
    0x2815bd3: pop    rbx
    0x2815bd4: pop    r14
    0x2815bd6: pop    r15
    0x2815bd8: ret
    0x2815bd9: mov    r14,rax
    0x2815bdc: mov    rdi,rbx
    0x2815bdf: call   1ee05b0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2815be4: mov    rdi,r14
    0x2815be7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2815b90);
}

// XP2 pending 0x2815bf0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2815bf0: push   rbx
    0x2815bf1: mov    rbx,rdi
    0x2815bf4: lea    rdi,[rbx+0x20]
    0x2815bf8: call   1f287d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2815bfd: mov    rdi,rbx
    0x2815c00: pop    rbx
    0x2815c01: jmp    1ee05b0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2815bf0);
}

// XP2 pending 0x2815c30
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::destroy() {
    /* XP2 assembly
    0x2815c30: jmp    1fa6660 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::clear()@plt>
    */
    xp2::unimplemented(0x2815c30);
}

// XP2 pending 0x2815c40
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::size() const {
    /* XP2 assembly
    0x2815c40: jmp    1e1d7e0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x2815c40);
}

// XP2 pending 0x2815c50
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::capacity() const {
    /* XP2 assembly
    0x2815c50: jmp    1e448b0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x2815c50);
}

// XP2 pending 0x2815c60
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::entry_size() const {
    /* XP2 assembly
    0x2815c60: mov    eax,0x38
    0x2815c65: ret
    */
    xp2::unimplemented(0x2815c60);
}

// XP2 pending 0x2815c70
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::max_allocated() const {
    /* XP2 assembly
    0x2815c70: mov    eax,DWORD PTR [rdi+0x4c]
    0x2815c73: ret
    */
    xp2::unimplemented(0x2815c70);
}

// XP2 pending 0x2815c80
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>"> && x) {
    /* XP2 assembly
    0x2815c80: push   r14
    0x2815c82: push   rbx
    0x2815c83: push   rax
    0x2815c84: mov    rbx,rdi
    0x2815c87: call   1f91fb0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>&&)@plt>
    0x2815c8c: mov    r14,rax
    0x2815c8f: test   r14,r14
    0x2815c92: je     2815cb9
    0x2815c94: lea    rdi,[rbx+0x20]
    0x2815c98: lea    rsi,[rbx+0x48]
    0x2815c9c: call   1e622d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2815ca1: mov    QWORD PTR [rax],r14
    0x2815ca4: mov    r14d,DWORD PTR [rbx+0x48]
    0x2815ca8: lea    eax,[r14+0x1]
    0x2815cac: mov    DWORD PTR [rbx+0x48],eax
    0x2815caf: mov    rdi,rbx
    0x2815cb2: call   1f87740 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::UpdateMaxAllocated()@plt>
    0x2815cb7: jmp    2815cbf
    0x2815cb9: mov    r14d,0xffffffff
    0x2815cbf: mov    eax,r14d
    0x2815cc2: add    rsp,0x8
    0x2815cc6: pop    rbx
    0x2815cc7: pop    r14
    0x2815cc9: ret
    */
    xp2::unimplemented(0x2815c80);
}

// XP2 pending 0x2815cf0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2815cf0: push   r14
    0x2815cf2: push   rbx
    0x2815cf3: push   rax
    0x2815cf4: mov    rbx,rdi
    0x2815cf7: mov    DWORD PTR [rsp+0x4],esi
    0x2815cfb: add    rbx,0x20
    0x2815cff: lea    rsi,[rsp+0x4]
    0x2815d04: mov    rdi,rbx
    0x2815d07: call   1f92770 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x2815d0c: mov    r14,rax
    0x2815d0f: mov    rdi,rbx
    0x2815d12: call   1f84d60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2815d17: cmp    r14,rax
    0x2815d1a: setne  al
    0x2815d1d: add    rsp,0x8
    0x2815d21: pop    rbx
    0x2815d22: pop    r14
    0x2815d24: ret
    */
    xp2::unimplemented(0x2815cf0);
}

// XP2 pending 0x2815d30
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2815d30: push   rax
    0x2815d31: mov    DWORD PTR [rsp+0x4],esi
    0x2815d35: add    rdi,0x20
    0x2815d39: lea    rsi,[rsp+0x4]
    0x2815d3e: call   1ef1920 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2815d43: mov    rax,QWORD PTR [rax+0x8]
    0x2815d47: pop    rcx
    0x2815d48: ret
    */
    xp2::unimplemented(0x2815d30);
}

// XP2 pending 0x2815db0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::clear() {
    /* XP2 assembly
    0x2815db0: push   r15
    0x2815db2: push   r14
    0x2815db4: push   r12
    0x2815db6: push   rbx
    0x2815db7: sub    rsp,0x38
    0x2815dbb: mov    r14,rdi
    0x2815dbe: call   1f83b50 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2815dc3: lea    rbx,[r14+0x20]
    0x2815dc7: mov    rdi,rbx
    0x2815dca: call   1e123e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x2815dcf: lea    rsi,[rip+0x5e5e52]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2815dd6: mov    r15,rsp
    0x2815dd9: mov    rdi,r15
    0x2815ddc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2815de1: lea    r12,[rsp+0x10]
    0x2815de6: lea    rsi,[rsp+0x8]
    0x2815deb: mov    rdi,r12
    0x2815dee: mov    rdx,r15
    0x2815df1: call   1f6bd00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2815df6: mov    rdi,rbx
    0x2815df9: mov    rsi,r12
    0x2815dfc: call   1eb7120 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2815e01: lea    rdi,[rsp+0x10]
    0x2815e06: call   1f287d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2815e0b: mov    QWORD PTR [r14+0x48],0x0
    0x2815e13: add    rsp,0x38
    0x2815e17: pop    rbx
    0x2815e18: pop    r12
    0x2815e1a: pop    r14
    0x2815e1c: pop    r15
    0x2815e1e: ret
    0x2815e1f: mov    rbx,rax
    0x2815e22: lea    rdi,[rsp+0x10]
    0x2815e27: call   1f287d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2815e2c: mov    rdi,rbx
    0x2815e2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2815db0);
}

// XP2 pending 0x2816050
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2816050: push   rbx
    0x2816051: mov    rbx,rdi
    0x2816054: call   1f48f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::size() const@plt>
    0x2816059: cmp    eax,DWORD PTR [rbx+0x4c]
    0x281605c: jbe    2816061
    0x281605e: mov    DWORD PTR [rbx+0x4c],eax
    0x2816061: pop    rbx
    0x2816062: ret
    */
    xp2::unimplemented(0x2816050);
}

// XP2 pending 0x2816980
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2816980: push   rbx
    0x2816981: mov    rbx,rdi
    0x2816984: call   1eea880 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::FindAndRemove(unsigned int)@plt>
    0x2816989: test   rax,rax
    0x281698c: je     281699a
    0x281698e: mov    rdi,rbx
    0x2816991: mov    rsi,rax
    0x2816994: pop    rbx
    0x2816995: jmp    1f4bea0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*)@plt>
    0x281699a: pop    rbx
    0x281699b: ret
    */
    xp2::unimplemented(0x2816980);
}

// XP2 pending 0x28169a0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x28169a0: push   rbp
    0x28169a1: push   rbx
    0x28169a2: push   rax
    0x28169a3: mov    ebp,esi
    0x28169a5: mov    rbx,rdi
    0x28169a8: call   1f48f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::size() const@plt>
    0x28169ad: test   eax,eax
    0x28169af: je     28169b8
    0x28169b1: add    rsp,0x8
    0x28169b5: pop    rbx
    0x28169b6: pop    rbp
    0x28169b7: ret
    0x28169b8: mov    rdi,rbx
    0x28169bb: add    rsp,0x8
    0x28169bf: test   ebp,ebp
    0x28169c1: je     28169ca
    0x28169c3: pop    rbx
    0x28169c4: pop    rbp
    0x28169c5: jmp    1f2f750 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::capacity() const@plt>
    0x28169ca: pop    rbx
    0x28169cb: pop    rbp
    0x28169cc: jmp    1f6a0c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::destroy()@plt>
    */
    xp2::unimplemented(0x28169a0);
}

// XP2 pending 0x28169e0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x28169e0: push   r15
    0x28169e2: push   r14
    0x28169e4: push   rbx
    0x28169e5: sub    rsp,0x10
    0x28169e9: mov    rbx,rdi
    0x28169ec: mov    DWORD PTR [rsp+0xc],esi
    0x28169f0: add    rbx,0x20
    0x28169f4: lea    rsi,[rsp+0xc]
    0x28169f9: mov    rdi,rbx
    0x28169fc: call   1ef1920 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2816a01: mov    r14,rax
    0x2816a04: mov    rdi,rbx
    0x2816a07: call   1e50590 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x2816a0c: cmp    r14,rax
    0x2816a0f: je     2816a22
    0x2816a11: mov    r15,QWORD PTR [r14+0x8]
    0x2816a15: mov    rdi,rbx
    0x2816a18: mov    rsi,r14
    0x2816a1b: call   1f247b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>*>*)@plt>
    0x2816a20: jmp    2816a25
    0x2816a22: xor    r15d,r15d
    0x2816a25: mov    rax,r15
    0x2816a28: add    rsp,0x10
    0x2816a2c: pop    rbx
    0x2816a2d: pop    r14
    0x2816a2f: pop    r15
    0x2816a31: ret
    */
    xp2::unimplemented(0x28169e0);
}

// XP2 pending 0x27c4f60
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27c4f60: push   r15
    0x27c4f62: push   r14
    0x27c4f64: push   rbx
    0x27c4f65: sub    rsp,0x10
    0x27c4f69: mov    rbx,rdi
    0x27c4f6c: call   1e6abb0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27c4f71: lea    r14,[rbx+0x20]
    0x27c4f75: lea    rsi,[rip+0x636cac]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27c4f7c: mov    r15,rsp
    0x27c4f7f: mov    rdi,r15
    0x27c4f82: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27c4f87: lea    rsi,[rsp+0x8]
    0x27c4f8c: mov    rdi,r14
    0x27c4f8f: mov    rdx,r15
    0x27c4f92: call   1efdf90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27c4f97: mov    QWORD PTR [rbx+0x48],0x0
    0x27c4f9f: add    rsp,0x10
    0x27c4fa3: pop    rbx
    0x27c4fa4: pop    r14
    0x27c4fa6: pop    r15
    0x27c4fa8: ret
    0x27c4fa9: mov    r14,rax
    0x27c4fac: mov    rdi,rbx
    0x27c4faf: call   1ed3f50 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27c4fb4: mov    rdi,r14
    0x27c4fb7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27c4f60);
}

// XP2 pending 0x27c4fc0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27c4fc0: push   rbx
    0x27c4fc1: mov    rbx,rdi
    0x27c4fc4: lea    rdi,[rbx+0x20]
    0x27c4fc8: call   1e63b40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27c4fcd: mov    rdi,rbx
    0x27c4fd0: pop    rbx
    0x27c4fd1: jmp    1ed3f50 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27c4fc0);
}

// XP2 pending 0x27c5000
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::destroy() {
    /* XP2 assembly
    0x27c5000: jmp    1f18080 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::clear()@plt>
    */
    xp2::unimplemented(0x27c5000);
}

// XP2 pending 0x27c5010
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::size() const {
    /* XP2 assembly
    0x27c5010: jmp    1ebc040 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27c5010);
}

// XP2 pending 0x27c5020
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::capacity() const {
    /* XP2 assembly
    0x27c5020: jmp    1e62dc0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27c5020);
}

// XP2 pending 0x27c5030
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::entry_size() const {
    /* XP2 assembly
    0x27c5030: mov    eax,0x28
    0x27c5035: ret
    */
    xp2::unimplemented(0x27c5030);
}

// XP2 pending 0x27c5040
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::max_allocated() const {
    /* XP2 assembly
    0x27c5040: mov    eax,DWORD PTR [rdi+0x4c]
    0x27c5043: ret
    */
    xp2::unimplemented(0x27c5040);
}

// XP2 pending 0x27c5070
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>"> && x) {
    /* XP2 assembly
    0x27c5070: push   r14
    0x27c5072: push   rbx
    0x27c5073: push   rax
    0x27c5074: mov    rbx,rdi
    0x27c5077: call   1f6dfb0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>&&)@plt>
    0x27c507c: mov    r14,rax
    0x27c507f: test   r14,r14
    0x27c5082: je     27c50a9
    0x27c5084: lea    rdi,[rbx+0x20]
    0x27c5088: lea    rsi,[rbx+0x48]
    0x27c508c: call   1f04930 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27c5091: mov    QWORD PTR [rax],r14
    0x27c5094: mov    r14d,DWORD PTR [rbx+0x48]
    0x27c5098: lea    eax,[r14+0x1]
    0x27c509c: mov    DWORD PTR [rbx+0x48],eax
    0x27c509f: mov    rdi,rbx
    0x27c50a2: call   1eeb6d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::UpdateMaxAllocated()@plt>
    0x27c50a7: jmp    27c50af
    0x27c50a9: mov    r14d,0xffffffff
    0x27c50af: mov    eax,r14d
    0x27c50b2: add    rsp,0x8
    0x27c50b6: pop    rbx
    0x27c50b7: pop    r14
    0x27c50b9: ret
    */
    xp2::unimplemented(0x27c5070);
}

// XP2 pending 0x27c50d0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27c50d0: push   r14
    0x27c50d2: push   rbx
    0x27c50d3: push   rax
    0x27c50d4: mov    rbx,rdi
    0x27c50d7: mov    DWORD PTR [rsp+0x4],esi
    0x27c50db: add    rbx,0x20
    0x27c50df: lea    rsi,[rsp+0x4]
    0x27c50e4: mov    rdi,rbx
    0x27c50e7: call   1f7c110 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27c50ec: mov    r14,rax
    0x27c50ef: mov    rdi,rbx
    0x27c50f2: call   1eb4440 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27c50f7: cmp    r14,rax
    0x27c50fa: setne  al
    0x27c50fd: add    rsp,0x8
    0x27c5101: pop    rbx
    0x27c5102: pop    r14
    0x27c5104: ret
    */
    xp2::unimplemented(0x27c50d0);
}

// XP2 pending 0x27c5110
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c5110: push   rax
    0x27c5111: mov    DWORD PTR [rsp+0x4],esi
    0x27c5115: add    rdi,0x20
    0x27c5119: lea    rsi,[rsp+0x4]
    0x27c511e: call   1e42800 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27c5123: mov    rax,QWORD PTR [rax+0x8]
    0x27c5127: pop    rcx
    0x27c5128: ret
    */
    xp2::unimplemented(0x27c5110);
}

// XP2 pending 0x27c5190
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::clear() {
    /* XP2 assembly
    0x27c5190: push   r15
    0x27c5192: push   r14
    0x27c5194: push   r12
    0x27c5196: push   rbx
    0x27c5197: sub    rsp,0x38
    0x27c519b: mov    r14,rdi
    0x27c519e: call   1e35f90 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27c51a3: lea    rbx,[r14+0x20]
    0x27c51a7: mov    rdi,rbx
    0x27c51aa: call   1ea8ca0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27c51af: lea    rsi,[rip+0x636a72]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27c51b6: mov    r15,rsp
    0x27c51b9: mov    rdi,r15
    0x27c51bc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27c51c1: lea    r12,[rsp+0x10]
    0x27c51c6: lea    rsi,[rsp+0x8]
    0x27c51cb: mov    rdi,r12
    0x27c51ce: mov    rdx,r15
    0x27c51d1: call   1efdf90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27c51d6: mov    rdi,rbx
    0x27c51d9: mov    rsi,r12
    0x27c51dc: call   1e44540 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27c51e1: lea    rdi,[rsp+0x10]
    0x27c51e6: call   1e63b40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27c51eb: mov    QWORD PTR [r14+0x48],0x0
    0x27c51f3: add    rsp,0x38
    0x27c51f7: pop    rbx
    0x27c51f8: pop    r12
    0x27c51fa: pop    r14
    0x27c51fc: pop    r15
    0x27c51fe: ret
    0x27c51ff: mov    rbx,rax
    0x27c5202: lea    rdi,[rsp+0x10]
    0x27c5207: call   1e63b40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27c520c: mov    rdi,rbx
    0x27c520f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27c5190);
}

// XP2 pending 0x27c5430
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27c5430: push   rbx
    0x27c5431: mov    rbx,rdi
    0x27c5434: call   1ebb720 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::size() const@plt>
    0x27c5439: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27c543c: jbe    27c5441
    0x27c543e: mov    DWORD PTR [rbx+0x4c],eax
    0x27c5441: pop    rbx
    0x27c5442: ret
    */
    xp2::unimplemented(0x27c5430);
}

// XP2 pending 0x27c5e10
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c5e10: push   rbx
    0x27c5e11: mov    rbx,rdi
    0x27c5e14: call   1e5c030 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::FindAndRemove(unsigned int)@plt>
    0x27c5e19: test   rax,rax
    0x27c5e1c: je     27c5e2a
    0x27c5e1e: mov    rdi,rbx
    0x27c5e21: mov    rsi,rax
    0x27c5e24: pop    rbx
    0x27c5e25: jmp    1ea8320 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*)@plt>
    0x27c5e2a: pop    rbx
    0x27c5e2b: ret
    */
    xp2::unimplemented(0x27c5e10);
}

// XP2 pending 0x27c5e30
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27c5e30: push   rbp
    0x27c5e31: push   rbx
    0x27c5e32: push   rax
    0x27c5e33: mov    ebp,esi
    0x27c5e35: mov    rbx,rdi
    0x27c5e38: call   1ebb720 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::size() const@plt>
    0x27c5e3d: test   eax,eax
    0x27c5e3f: je     27c5e48
    0x27c5e41: add    rsp,0x8
    0x27c5e45: pop    rbx
    0x27c5e46: pop    rbp
    0x27c5e47: ret
    0x27c5e48: mov    rdi,rbx
    0x27c5e4b: add    rsp,0x8
    0x27c5e4f: test   ebp,ebp
    0x27c5e51: je     27c5e5a
    0x27c5e53: pop    rbx
    0x27c5e54: pop    rbp
    0x27c5e55: jmp    1e5ca70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::capacity() const@plt>
    0x27c5e5a: pop    rbx
    0x27c5e5b: pop    rbp
    0x27c5e5c: jmp    1ed7d60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::destroy()@plt>
    */
    xp2::unimplemented(0x27c5e30);
}

// XP2 pending 0x27c5e70
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c5e70: push   r15
    0x27c5e72: push   r14
    0x27c5e74: push   rbx
    0x27c5e75: sub    rsp,0x10
    0x27c5e79: mov    rbx,rdi
    0x27c5e7c: mov    DWORD PTR [rsp+0xc],esi
    0x27c5e80: add    rbx,0x20
    0x27c5e84: lea    rsi,[rsp+0xc]
    0x27c5e89: mov    rdi,rbx
    0x27c5e8c: call   1e42800 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27c5e91: mov    r14,rax
    0x27c5e94: mov    rdi,rbx
    0x27c5e97: call   1ee8460 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27c5e9c: cmp    r14,rax
    0x27c5e9f: je     27c5eb2
    0x27c5ea1: mov    r15,QWORD PTR [r14+0x8]
    0x27c5ea5: mov    rdi,rbx
    0x27c5ea8: mov    rsi,r14
    0x27c5eab: call   1e867d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>*>*)@plt>
    0x27c5eb0: jmp    27c5eb5
    0x27c5eb2: xor    r15d,r15d
    0x27c5eb5: mov    rax,r15
    0x27c5eb8: add    rsp,0x10
    0x27c5ebc: pop    rbx
    0x27c5ebd: pop    r14
    0x27c5ebf: pop    r15
    0x27c5ec1: ret
    */
    xp2::unimplemented(0x27c5e70);
}

// XP2 pending 0x27d2bb0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27d2bb0: push   r15
    0x27d2bb2: push   r14
    0x27d2bb4: push   rbx
    0x27d2bb5: sub    rsp,0x10
    0x27d2bb9: mov    rbx,rdi
    0x27d2bbc: call   1e6a7d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2952, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27d2bc1: lea    r14,[rbx+0x20]
    0x27d2bc5: lea    rsi,[rip+0x62905c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27d2bcc: mov    r15,rsp
    0x27d2bcf: mov    rdi,r15
    0x27d2bd2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27d2bd7: lea    rsi,[rsp+0x8]
    0x27d2bdc: mov    rdi,r14
    0x27d2bdf: mov    rdx,r15
    0x27d2be2: call   1ee1d40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27d2be7: mov    QWORD PTR [rbx+0x48],0x0
    0x27d2bef: add    rsp,0x10
    0x27d2bf3: pop    rbx
    0x27d2bf4: pop    r14
    0x27d2bf6: pop    r15
    0x27d2bf8: ret
    0x27d2bf9: mov    r14,rax
    0x27d2bfc: mov    rdi,rbx
    0x27d2bff: call   1e28010 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2952, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27d2c04: mov    rdi,r14
    0x27d2c07: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27d2bb0);
}

// XP2 pending 0x27d2c10
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27d2c10: push   rbx
    0x27d2c11: mov    rbx,rdi
    0x27d2c14: lea    rdi,[rbx+0x20]
    0x27d2c18: call   1f50350 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27d2c1d: mov    rdi,rbx
    0x27d2c20: pop    rbx
    0x27d2c21: jmp    1e28010 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2952, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27d2c10);
}

// XP2 pending 0x27d2d50
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::destroy() {
    /* XP2 assembly
    0x27d2d50: jmp    1ebfc70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::clear()@plt>
    */
    xp2::unimplemented(0x27d2d50);
}

// XP2 pending 0x27d2d80
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::size() const {
    /* XP2 assembly
    0x27d2d80: jmp    1e33fe0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2952, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27d2d80);
}

// XP2 pending 0x27d2d90
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::capacity() const {
    /* XP2 assembly
    0x27d2d90: jmp    1f398f0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2952, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27d2d90);
}

// XP2 pending 0x27d2da0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::entry_size() const {
    /* XP2 assembly
    0x27d2da0: mov    eax,0xb8
    0x27d2da5: ret
    */
    xp2::unimplemented(0x27d2da0);
}

// XP2 pending 0x27d2db0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::max_allocated() const {
    /* XP2 assembly
    0x27d2db0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27d2db3: ret
    */
    xp2::unimplemented(0x27d2db0);
}

// XP2 pending 0x27d2e80
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>"> && x) {
    /* XP2 assembly
    0x27d2e80: push   r14
    0x27d2e82: push   rbx
    0x27d2e83: push   rax
    0x27d2e84: mov    rbx,rdi
    0x27d2e87: call   1f90990 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2952, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>&&)@plt>
    0x27d2e8c: mov    r14,rax
    0x27d2e8f: test   r14,r14
    0x27d2e92: je     27d2eb9
    0x27d2e94: lea    rdi,[rbx+0x20]
    0x27d2e98: lea    rsi,[rbx+0x48]
    0x27d2e9c: call   1ecd380 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27d2ea1: mov    QWORD PTR [rax],r14
    0x27d2ea4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27d2ea8: lea    eax,[r14+0x1]
    0x27d2eac: mov    DWORD PTR [rbx+0x48],eax
    0x27d2eaf: mov    rdi,rbx
    0x27d2eb2: call   1e27590 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::UpdateMaxAllocated()@plt>
    0x27d2eb7: jmp    27d2ebf
    0x27d2eb9: mov    r14d,0xffffffff
    0x27d2ebf: mov    eax,r14d
    0x27d2ec2: add    rsp,0x8
    0x27d2ec6: pop    rbx
    0x27d2ec7: pop    r14
    0x27d2ec9: ret
    */
    xp2::unimplemented(0x27d2e80);
}

// XP2 pending 0x27d2fd0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27d2fd0: push   r14
    0x27d2fd2: push   rbx
    0x27d2fd3: push   rax
    0x27d2fd4: mov    rbx,rdi
    0x27d2fd7: mov    DWORD PTR [rsp+0x4],esi
    0x27d2fdb: add    rbx,0x20
    0x27d2fdf: lea    rsi,[rsp+0x4]
    0x27d2fe4: mov    rdi,rbx
    0x27d2fe7: call   1f31760 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27d2fec: mov    r14,rax
    0x27d2fef: mov    rdi,rbx
    0x27d2ff2: call   1f7abb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27d2ff7: cmp    r14,rax
    0x27d2ffa: setne  al
    0x27d2ffd: add    rsp,0x8
    0x27d3001: pop    rbx
    0x27d3002: pop    r14
    0x27d3004: ret
    */
    xp2::unimplemented(0x27d2fd0);
}

// XP2 pending 0x27d3010
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27d3010: push   rax
    0x27d3011: mov    DWORD PTR [rsp+0x4],esi
    0x27d3015: add    rdi,0x20
    0x27d3019: lea    rsi,[rsp+0x4]
    0x27d301e: call   1e26b70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27d3023: mov    rax,QWORD PTR [rax+0x8]
    0x27d3027: pop    rcx
    0x27d3028: ret
    */
    xp2::unimplemented(0x27d3010);
}

// XP2 pending 0x27d31e0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::clear() {
    /* XP2 assembly
    0x27d31e0: push   r15
    0x27d31e2: push   r14
    0x27d31e4: push   r12
    0x27d31e6: push   rbx
    0x27d31e7: sub    rsp,0x38
    0x27d31eb: mov    r14,rdi
    0x27d31ee: call   1ece750 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2952, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27d31f3: lea    rbx,[r14+0x20]
    0x27d31f7: mov    rdi,rbx
    0x27d31fa: call   1f9cd60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27d31ff: lea    rsi,[rip+0x628a22]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27d3206: mov    r15,rsp
    0x27d3209: mov    rdi,r15
    0x27d320c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27d3211: lea    r12,[rsp+0x10]
    0x27d3216: lea    rsi,[rsp+0x8]
    0x27d321b: mov    rdi,r12
    0x27d321e: mov    rdx,r15
    0x27d3221: call   1ee1d40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27d3226: mov    rdi,rbx
    0x27d3229: mov    rsi,r12
    0x27d322c: call   1eff650 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27d3231: lea    rdi,[rsp+0x10]
    0x27d3236: call   1f50350 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27d323b: mov    QWORD PTR [r14+0x48],0x0
    0x27d3243: add    rsp,0x38
    0x27d3247: pop    rbx
    0x27d3248: pop    r12
    0x27d324a: pop    r14
    0x27d324c: pop    r15
    0x27d324e: ret
    0x27d324f: mov    rbx,rax
    0x27d3252: lea    rdi,[rsp+0x10]
    0x27d3257: call   1f50350 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27d325c: mov    rdi,rbx
    0x27d325f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27d31e0);
}

// XP2 pending 0x27d3a70
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27d3a70: push   rbx
    0x27d3a71: mov    rbx,rdi
    0x27d3a74: call   1e4eac0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::size() const@plt>
    0x27d3a79: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27d3a7c: jbe    27d3a81
    0x27d3a7e: mov    DWORD PTR [rbx+0x4c],eax
    0x27d3a81: pop    rbx
    0x27d3a82: ret
    */
    xp2::unimplemented(0x27d3a70);
}

// XP2 pending 0x27d5e10
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27d5e10: push   rbx
    0x27d5e11: mov    rbx,rdi
    0x27d5e14: call   1fb5fe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::FindAndRemove(unsigned int)@plt>
    0x27d5e19: test   rax,rax
    0x27d5e1c: je     27d5e2a
    0x27d5e1e: mov    rdi,rbx
    0x27d5e21: mov    rsi,rax
    0x27d5e24: pop    rbx
    0x27d5e25: jmp    1e73e40 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2952, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*)@plt>
    0x27d5e2a: pop    rbx
    0x27d5e2b: ret
    */
    xp2::unimplemented(0x27d5e10);
}

// XP2 pending 0x27d5e30
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27d5e30: push   rbp
    0x27d5e31: push   rbx
    0x27d5e32: push   rax
    0x27d5e33: mov    ebp,esi
    0x27d5e35: mov    rbx,rdi
    0x27d5e38: call   1e4eac0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::size() const@plt>
    0x27d5e3d: test   eax,eax
    0x27d5e3f: je     27d5e48
    0x27d5e41: add    rsp,0x8
    0x27d5e45: pop    rbx
    0x27d5e46: pop    rbp
    0x27d5e47: ret
    0x27d5e48: mov    rdi,rbx
    0x27d5e4b: add    rsp,0x8
    0x27d5e4f: test   ebp,ebp
    0x27d5e51: je     27d5e5a
    0x27d5e53: pop    rbx
    0x27d5e54: pop    rbp
    0x27d5e55: jmp    1ea8560 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::capacity() const@plt>
    0x27d5e5a: pop    rbx
    0x27d5e5b: pop    rbp
    0x27d5e5c: jmp    1ec1de0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::destroy()@plt>
    */
    xp2::unimplemented(0x27d5e30);
}

// XP2 pending 0x27d5e70
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27d5e70: push   r15
    0x27d5e72: push   r14
    0x27d5e74: push   rbx
    0x27d5e75: sub    rsp,0x10
    0x27d5e79: mov    rbx,rdi
    0x27d5e7c: mov    DWORD PTR [rsp+0xc],esi
    0x27d5e80: add    rbx,0x20
    0x27d5e84: lea    rsi,[rsp+0xc]
    0x27d5e89: mov    rdi,rbx
    0x27d5e8c: call   1e26b70 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27d5e91: mov    r14,rax
    0x27d5e94: mov    rdi,rbx
    0x27d5e97: call   1e89820 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27d5e9c: cmp    r14,rax
    0x27d5e9f: je     27d5eb2
    0x27d5ea1: mov    r15,QWORD PTR [r14+0x8]
    0x27d5ea5: mov    rdi,rbx
    0x27d5ea8: mov    rsi,r14
    0x27d5eab: call   1e40720 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>*>*)@plt>
    0x27d5eb0: jmp    27d5eb5
    0x27d5eb2: xor    r15d,r15d
    0x27d5eb5: mov    rax,r15
    0x27d5eb8: add    rsp,0x10
    0x27d5ebc: pop    rbx
    0x27d5ebd: pop    r14
    0x27d5ebf: pop    r15
    0x27d5ec1: ret
    */
    xp2::unimplemented(0x27d5e70);
}

// XP2 pending 0x27d2cb0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27d2cb0: push   r15
    0x27d2cb2: push   r14
    0x27d2cb4: push   rbx
    0x27d2cb5: sub    rsp,0x10
    0x27d2cb9: mov    rbx,rdi
    0x27d2cbc: call   1f33f20 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27d2cc1: lea    r14,[rbx+0x20]
    0x27d2cc5: lea    rsi,[rip+0x628f5c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27d2ccc: mov    r15,rsp
    0x27d2ccf: mov    rdi,r15
    0x27d2cd2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27d2cd7: lea    rsi,[rsp+0x8]
    0x27d2cdc: mov    rdi,r14
    0x27d2cdf: mov    rdx,r15
    0x27d2ce2: call   1f8c1e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27d2ce7: mov    QWORD PTR [rbx+0x48],0x0
    0x27d2cef: add    rsp,0x10
    0x27d2cf3: pop    rbx
    0x27d2cf4: pop    r14
    0x27d2cf6: pop    r15
    0x27d2cf8: ret
    0x27d2cf9: mov    r14,rax
    0x27d2cfc: mov    rdi,rbx
    0x27d2cff: call   1f3ab30 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27d2d04: mov    rdi,r14
    0x27d2d07: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27d2cb0);
}

// XP2 pending 0x27d2d10
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27d2d10: push   rbx
    0x27d2d11: mov    rbx,rdi
    0x27d2d14: lea    rdi,[rbx+0x20]
    0x27d2d18: call   1e14840 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27d2d1d: mov    rdi,rbx
    0x27d2d20: pop    rbx
    0x27d2d21: jmp    1f3ab30 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27d2d10);
}

// XP2 pending 0x27d2d70
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::destroy() {
    /* XP2 assembly
    0x27d2d70: jmp    1ea6570 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::clear()@plt>
    */
    xp2::unimplemented(0x27d2d70);
}

// XP2 pending 0x27d2e00
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::size() const {
    /* XP2 assembly
    0x27d2e00: jmp    1e97890 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27d2e00);
}

// XP2 pending 0x27d2e10
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::capacity() const {
    /* XP2 assembly
    0x27d2e10: jmp    1f3d5e0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27d2e10);
}

// XP2 pending 0x27d2e20
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::entry_size() const {
    /* XP2 assembly
    0x27d2e20: mov    eax,0x18
    0x27d2e25: ret
    */
    xp2::unimplemented(0x27d2e20);
}

// XP2 pending 0x27d2e30
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::max_allocated() const {
    /* XP2 assembly
    0x27d2e30: mov    eax,DWORD PTR [rdi+0x4c]
    0x27d2e33: ret
    */
    xp2::unimplemented(0x27d2e30);
}

// XP2 pending 0x27d2f70
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>"> && x) {
    /* XP2 assembly
    0x27d2f70: push   r14
    0x27d2f72: push   rbx
    0x27d2f73: push   rax
    0x27d2f74: mov    rbx,rdi
    0x27d2f77: call   1ea9290 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>&&)@plt>
    0x27d2f7c: mov    r14,rax
    0x27d2f7f: test   r14,r14
    0x27d2f82: je     27d2fa9
    0x27d2f84: lea    rdi,[rbx+0x20]
    0x27d2f88: lea    rsi,[rbx+0x48]
    0x27d2f8c: call   1e10dd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27d2f91: mov    QWORD PTR [rax],r14
    0x27d2f94: mov    r14d,DWORD PTR [rbx+0x48]
    0x27d2f98: lea    eax,[r14+0x1]
    0x27d2f9c: mov    DWORD PTR [rbx+0x48],eax
    0x27d2f9f: mov    rdi,rbx
    0x27d2fa2: call   1e59370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::UpdateMaxAllocated()@plt>
    0x27d2fa7: jmp    27d2faf
    0x27d2fa9: mov    r14d,0xffffffff
    0x27d2faf: mov    eax,r14d
    0x27d2fb2: add    rsp,0x8
    0x27d2fb6: pop    rbx
    0x27d2fb7: pop    r14
    0x27d2fb9: ret
    */
    xp2::unimplemented(0x27d2f70);
}

// XP2 pending 0x27d3090
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27d3090: push   r14
    0x27d3092: push   rbx
    0x27d3093: push   rax
    0x27d3094: mov    rbx,rdi
    0x27d3097: mov    DWORD PTR [rsp+0x4],esi
    0x27d309b: add    rbx,0x20
    0x27d309f: lea    rsi,[rsp+0x4]
    0x27d30a4: mov    rdi,rbx
    0x27d30a7: call   1f11730 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27d30ac: mov    r14,rax
    0x27d30af: mov    rdi,rbx
    0x27d30b2: call   1ed5230 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27d30b7: cmp    r14,rax
    0x27d30ba: setne  al
    0x27d30bd: add    rsp,0x8
    0x27d30c1: pop    rbx
    0x27d30c2: pop    r14
    0x27d30c4: ret
    */
    xp2::unimplemented(0x27d3090);
}

// XP2 pending 0x27d30d0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27d30d0: push   rax
    0x27d30d1: mov    DWORD PTR [rsp+0x4],esi
    0x27d30d5: add    rdi,0x20
    0x27d30d9: lea    rsi,[rsp+0x4]
    0x27d30de: call   1eb8340 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27d30e3: mov    rax,QWORD PTR [rax+0x8]
    0x27d30e7: pop    rcx
    0x27d30e8: ret
    */
    xp2::unimplemented(0x27d30d0);
}

// XP2 pending 0x27d3300
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::clear() {
    /* XP2 assembly
    0x27d3300: push   r15
    0x27d3302: push   r14
    0x27d3304: push   r12
    0x27d3306: push   rbx
    0x27d3307: sub    rsp,0x38
    0x27d330b: mov    r14,rdi
    0x27d330e: call   1efaf10 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27d3313: lea    rbx,[r14+0x20]
    0x27d3317: mov    rdi,rbx
    0x27d331a: call   1f0ecb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27d331f: lea    rsi,[rip+0x628902]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27d3326: mov    r15,rsp
    0x27d3329: mov    rdi,r15
    0x27d332c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27d3331: lea    r12,[rsp+0x10]
    0x27d3336: lea    rsi,[rsp+0x8]
    0x27d333b: mov    rdi,r12
    0x27d333e: mov    rdx,r15
    0x27d3341: call   1f8c1e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27d3346: mov    rdi,rbx
    0x27d3349: mov    rsi,r12
    0x27d334c: call   1f6e500 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27d3351: lea    rdi,[rsp+0x10]
    0x27d3356: call   1e14840 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27d335b: mov    QWORD PTR [r14+0x48],0x0
    0x27d3363: add    rsp,0x38
    0x27d3367: pop    rbx
    0x27d3368: pop    r12
    0x27d336a: pop    r14
    0x27d336c: pop    r15
    0x27d336e: ret
    0x27d336f: mov    rbx,rax
    0x27d3372: lea    rdi,[rsp+0x10]
    0x27d3377: call   1e14840 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27d337c: mov    rdi,rbx
    0x27d337f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27d3300);
}

// XP2 pending 0x27d5100
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27d5100: push   rbx
    0x27d5101: mov    rbx,rdi
    0x27d5104: call   1e78a80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::size() const@plt>
    0x27d5109: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27d510c: jbe    27d5111
    0x27d510e: mov    DWORD PTR [rbx+0x4c],eax
    0x27d5111: pop    rbx
    0x27d5112: ret
    */
    xp2::unimplemented(0x27d5100);
}

// XP2 pending 0x27d61d0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27d61d0: push   rbx
    0x27d61d1: mov    rbx,rdi
    0x27d61d4: call   1efda80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::FindAndRemove(unsigned int)@plt>
    0x27d61d9: test   rax,rax
    0x27d61dc: je     27d61ea
    0x27d61de: mov    rdi,rbx
    0x27d61e1: mov    rsi,rax
    0x27d61e4: pop    rbx
    0x27d61e5: jmp    1e6eb70 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*)@plt>
    0x27d61ea: pop    rbx
    0x27d61eb: ret
    */
    xp2::unimplemented(0x27d61d0);
}

// XP2 pending 0x27d61f0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27d61f0: push   rbp
    0x27d61f1: push   rbx
    0x27d61f2: push   rax
    0x27d61f3: mov    ebp,esi
    0x27d61f5: mov    rbx,rdi
    0x27d61f8: call   1e78a80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::size() const@plt>
    0x27d61fd: test   eax,eax
    0x27d61ff: je     27d6208
    0x27d6201: add    rsp,0x8
    0x27d6205: pop    rbx
    0x27d6206: pop    rbp
    0x27d6207: ret
    0x27d6208: mov    rdi,rbx
    0x27d620b: add    rsp,0x8
    0x27d620f: test   ebp,ebp
    0x27d6211: je     27d621a
    0x27d6213: pop    rbx
    0x27d6214: pop    rbp
    0x27d6215: jmp    1f87b30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::capacity() const@plt>
    0x27d621a: pop    rbx
    0x27d621b: pop    rbp
    0x27d621c: jmp    1f80270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::destroy()@plt>
    */
    xp2::unimplemented(0x27d61f0);
}

// XP2 pending 0x27d6230
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27d6230: push   r15
    0x27d6232: push   r14
    0x27d6234: push   rbx
    0x27d6235: sub    rsp,0x10
    0x27d6239: mov    rbx,rdi
    0x27d623c: mov    DWORD PTR [rsp+0xc],esi
    0x27d6240: add    rbx,0x20
    0x27d6244: lea    rsi,[rsp+0xc]
    0x27d6249: mov    rdi,rbx
    0x27d624c: call   1eb8340 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27d6251: mov    r14,rax
    0x27d6254: mov    rdi,rbx
    0x27d6257: call   1e8c180 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27d625c: cmp    r14,rax
    0x27d625f: je     27d6272
    0x27d6261: mov    r15,QWORD PTR [r14+0x8]
    0x27d6265: mov    rdi,rbx
    0x27d6268: mov    rsi,r14
    0x27d626b: call   1f17780 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>*>*)@plt>
    0x27d6270: jmp    27d6275
    0x27d6272: xor    r15d,r15d
    0x27d6275: mov    rax,r15
    0x27d6278: add    rsp,0x10
    0x27d627c: pop    rbx
    0x27d627d: pop    r14
    0x27d627f: pop    r15
    0x27d6281: ret
    */
    xp2::unimplemented(0x27d6230);
}

// XP2 pending 0x27d2c30
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27d2c30: push   r15
    0x27d2c32: push   r14
    0x27d2c34: push   rbx
    0x27d2c35: sub    rsp,0x10
    0x27d2c39: mov    rbx,rdi
    0x27d2c3c: call   1ee8d90 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27d2c41: lea    r14,[rbx+0x20]
    0x27d2c45: lea    rsi,[rip+0x628fdc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27d2c4c: mov    r15,rsp
    0x27d2c4f: mov    rdi,r15
    0x27d2c52: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27d2c57: lea    rsi,[rsp+0x8]
    0x27d2c5c: mov    rdi,r14
    0x27d2c5f: mov    rdx,r15
    0x27d2c62: call   1ed7bf0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27d2c67: mov    QWORD PTR [rbx+0x48],0x0
    0x27d2c6f: add    rsp,0x10
    0x27d2c73: pop    rbx
    0x27d2c74: pop    r14
    0x27d2c76: pop    r15
    0x27d2c78: ret
    0x27d2c79: mov    r14,rax
    0x27d2c7c: mov    rdi,rbx
    0x27d2c7f: call   1eb7b60 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27d2c84: mov    rdi,r14
    0x27d2c87: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27d2c30);
}

// XP2 pending 0x27d2c90
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27d2c90: push   rbx
    0x27d2c91: mov    rbx,rdi
    0x27d2c94: lea    rdi,[rbx+0x20]
    0x27d2c98: call   1e7eca0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27d2c9d: mov    rdi,rbx
    0x27d2ca0: pop    rbx
    0x27d2ca1: jmp    1eb7b60 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27d2c90);
}

// XP2 pending 0x27d2d60
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::destroy() {
    /* XP2 assembly
    0x27d2d60: jmp    1ec2130 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::clear()@plt>
    */
    xp2::unimplemented(0x27d2d60);
}

// XP2 pending 0x27d2dc0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::size() const {
    /* XP2 assembly
    0x27d2dc0: jmp    1e4d900 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27d2dc0);
}

// XP2 pending 0x27d2dd0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::capacity() const {
    /* XP2 assembly
    0x27d2dd0: jmp    1e292c0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27d2dd0);
}

// XP2 pending 0x27d2de0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::entry_size() const {
    /* XP2 assembly
    0x27d2de0: mov    eax,0x18
    0x27d2de5: ret
    */
    xp2::unimplemented(0x27d2de0);
}

// XP2 pending 0x27d2df0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::max_allocated() const {
    /* XP2 assembly
    0x27d2df0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27d2df3: ret
    */
    xp2::unimplemented(0x27d2df0);
}

// XP2 pending 0x27d2f10
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>"> && x) {
    /* XP2 assembly
    0x27d2f10: push   r14
    0x27d2f12: push   rbx
    0x27d2f13: push   rax
    0x27d2f14: mov    rbx,rdi
    0x27d2f17: call   1f37e40 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>&&)@plt>
    0x27d2f1c: mov    r14,rax
    0x27d2f1f: test   r14,r14
    0x27d2f22: je     27d2f49
    0x27d2f24: lea    rdi,[rbx+0x20]
    0x27d2f28: lea    rsi,[rbx+0x48]
    0x27d2f2c: call   1f769c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27d2f31: mov    QWORD PTR [rax],r14
    0x27d2f34: mov    r14d,DWORD PTR [rbx+0x48]
    0x27d2f38: lea    eax,[r14+0x1]
    0x27d2f3c: mov    DWORD PTR [rbx+0x48],eax
    0x27d2f3f: mov    rdi,rbx
    0x27d2f42: call   1e2ead0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::UpdateMaxAllocated()@plt>
    0x27d2f47: jmp    27d2f4f
    0x27d2f49: mov    r14d,0xffffffff
    0x27d2f4f: mov    eax,r14d
    0x27d2f52: add    rsp,0x8
    0x27d2f56: pop    rbx
    0x27d2f57: pop    r14
    0x27d2f59: ret
    */
    xp2::unimplemented(0x27d2f10);
}

// XP2 pending 0x27d3030
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27d3030: push   r14
    0x27d3032: push   rbx
    0x27d3033: push   rax
    0x27d3034: mov    rbx,rdi
    0x27d3037: mov    DWORD PTR [rsp+0x4],esi
    0x27d303b: add    rbx,0x20
    0x27d303f: lea    rsi,[rsp+0x4]
    0x27d3044: mov    rdi,rbx
    0x27d3047: call   1fb25b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27d304c: mov    r14,rax
    0x27d304f: mov    rdi,rbx
    0x27d3052: call   1e4b890 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27d3057: cmp    r14,rax
    0x27d305a: setne  al
    0x27d305d: add    rsp,0x8
    0x27d3061: pop    rbx
    0x27d3062: pop    r14
    0x27d3064: ret
    */
    xp2::unimplemented(0x27d3030);
}

// XP2 pending 0x27d3070
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27d3070: push   rax
    0x27d3071: mov    DWORD PTR [rsp+0x4],esi
    0x27d3075: add    rdi,0x20
    0x27d3079: lea    rsi,[rsp+0x4]
    0x27d307e: call   1f0f6e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27d3083: mov    rax,QWORD PTR [rax+0x8]
    0x27d3087: pop    rcx
    0x27d3088: ret
    */
    xp2::unimplemented(0x27d3070);
}

// XP2 pending 0x27d3270
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::clear() {
    /* XP2 assembly
    0x27d3270: push   r15
    0x27d3272: push   r14
    0x27d3274: push   r12
    0x27d3276: push   rbx
    0x27d3277: sub    rsp,0x38
    0x27d327b: mov    r14,rdi
    0x27d327e: call   1ecde00 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27d3283: lea    rbx,[r14+0x20]
    0x27d3287: mov    rdi,rbx
    0x27d328a: call   1f4f600 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27d328f: lea    rsi,[rip+0x628992]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27d3296: mov    r15,rsp
    0x27d3299: mov    rdi,r15
    0x27d329c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27d32a1: lea    r12,[rsp+0x10]
    0x27d32a6: lea    rsi,[rsp+0x8]
    0x27d32ab: mov    rdi,r12
    0x27d32ae: mov    rdx,r15
    0x27d32b1: call   1ed7bf0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27d32b6: mov    rdi,rbx
    0x27d32b9: mov    rsi,r12
    0x27d32bc: call   1ea9a60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27d32c1: lea    rdi,[rsp+0x10]
    0x27d32c6: call   1e7eca0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27d32cb: mov    QWORD PTR [r14+0x48],0x0
    0x27d32d3: add    rsp,0x38
    0x27d32d7: pop    rbx
    0x27d32d8: pop    r12
    0x27d32da: pop    r14
    0x27d32dc: pop    r15
    0x27d32de: ret
    0x27d32df: mov    rbx,rax
    0x27d32e2: lea    rdi,[rsp+0x10]
    0x27d32e7: call   1e7eca0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27d32ec: mov    rdi,rbx
    0x27d32ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27d3270);
}

// XP2 pending 0x27d4960
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27d4960: push   rbx
    0x27d4961: mov    rbx,rdi
    0x27d4964: call   1eb2270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::size() const@plt>
    0x27d4969: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27d496c: jbe    27d4971
    0x27d496e: mov    DWORD PTR [rbx+0x4c],eax
    0x27d4971: pop    rbx
    0x27d4972: ret
    */
    xp2::unimplemented(0x27d4960);
}

// XP2 pending 0x27d6000
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27d6000: push   rbx
    0x27d6001: mov    rbx,rdi
    0x27d6004: call   1e942b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::FindAndRemove(unsigned int)@plt>
    0x27d6009: test   rax,rax
    0x27d600c: je     27d601a
    0x27d600e: mov    rdi,rbx
    0x27d6011: mov    rsi,rax
    0x27d6014: pop    rbx
    0x27d6015: jmp    1e194e0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*)@plt>
    0x27d601a: pop    rbx
    0x27d601b: ret
    */
    xp2::unimplemented(0x27d6000);
}

// XP2 pending 0x27d6020
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27d6020: push   rbp
    0x27d6021: push   rbx
    0x27d6022: push   rax
    0x27d6023: mov    ebp,esi
    0x27d6025: mov    rbx,rdi
    0x27d6028: call   1eb2270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::size() const@plt>
    0x27d602d: test   eax,eax
    0x27d602f: je     27d6038
    0x27d6031: add    rsp,0x8
    0x27d6035: pop    rbx
    0x27d6036: pop    rbp
    0x27d6037: ret
    0x27d6038: mov    rdi,rbx
    0x27d603b: add    rsp,0x8
    0x27d603f: test   ebp,ebp
    0x27d6041: je     27d604a
    0x27d6043: pop    rbx
    0x27d6044: pop    rbp
    0x27d6045: jmp    1e34340 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::capacity() const@plt>
    0x27d604a: pop    rbx
    0x27d604b: pop    rbp
    0x27d604c: jmp    1f51610 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::destroy()@plt>
    */
    xp2::unimplemented(0x27d6020);
}

// XP2 pending 0x27d6060
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27d6060: push   r15
    0x27d6062: push   r14
    0x27d6064: push   rbx
    0x27d6065: sub    rsp,0x10
    0x27d6069: mov    rbx,rdi
    0x27d606c: mov    DWORD PTR [rsp+0xc],esi
    0x27d6070: add    rbx,0x20
    0x27d6074: lea    rsi,[rsp+0xc]
    0x27d6079: mov    rdi,rbx
    0x27d607c: call   1f0f6e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27d6081: mov    r14,rax
    0x27d6084: mov    rdi,rbx
    0x27d6087: call   1f30760 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27d608c: cmp    r14,rax
    0x27d608f: je     27d60a2
    0x27d6091: mov    r15,QWORD PTR [r14+0x8]
    0x27d6095: mov    rdi,rbx
    0x27d6098: mov    rsi,r14
    0x27d609b: call   1efabe0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>*>*)@plt>
    0x27d60a0: jmp    27d60a5
    0x27d60a2: xor    r15d,r15d
    0x27d60a5: mov    rax,r15
    0x27d60a8: add    rsp,0x10
    0x27d60ac: pop    rbx
    0x27d60ad: pop    r14
    0x27d60af: pop    r15
    0x27d60b1: ret
    */
    xp2::unimplemented(0x27d6060);
}

// XP2 pending 0x27c6af0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27c6af0: push   r15
    0x27c6af2: push   r14
    0x27c6af4: push   rbx
    0x27c6af5: sub    rsp,0x10
    0x27c6af9: mov    rbx,rdi
    0x27c6afc: call   1f9d330 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3464, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27c6b01: lea    r14,[rbx+0x20]
    0x27c6b05: lea    rsi,[rip+0x63511c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27c6b0c: mov    r15,rsp
    0x27c6b0f: mov    rdi,r15
    0x27c6b12: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27c6b17: lea    rsi,[rsp+0x8]
    0x27c6b1c: mov    rdi,r14
    0x27c6b1f: mov    rdx,r15
    0x27c6b22: call   1ea1a20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27c6b27: mov    QWORD PTR [rbx+0x48],0x0
    0x27c6b2f: add    rsp,0x10
    0x27c6b33: pop    rbx
    0x27c6b34: pop    r14
    0x27c6b36: pop    r15
    0x27c6b38: ret
    0x27c6b39: mov    r14,rax
    0x27c6b3c: mov    rdi,rbx
    0x27c6b3f: call   1f785b0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3464, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27c6b44: mov    rdi,r14
    0x27c6b47: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27c6af0);
}

// XP2 pending 0x27c6b50
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27c6b50: push   rbx
    0x27c6b51: mov    rbx,rdi
    0x27c6b54: lea    rdi,[rbx+0x20]
    0x27c6b58: call   1e56050 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27c6b5d: mov    rdi,rbx
    0x27c6b60: pop    rbx
    0x27c6b61: jmp    1f785b0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3464, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27c6b50);
}

// XP2 pending 0x27c6b90
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::destroy() {
    /* XP2 assembly
    0x27c6b90: jmp    1f90fc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::clear()@plt>
    */
    xp2::unimplemented(0x27c6b90);
}

// XP2 pending 0x27c6ba0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::size() const {
    /* XP2 assembly
    0x27c6ba0: jmp    1e56080 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3464, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27c6ba0);
}

// XP2 pending 0x27c6bb0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::capacity() const {
    /* XP2 assembly
    0x27c6bb0: jmp    1fa02e0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3464, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27c6bb0);
}

// XP2 pending 0x27c6bc0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::entry_size() const {
    /* XP2 assembly
    0x27c6bc0: mov    eax,0xd8
    0x27c6bc5: ret
    */
    xp2::unimplemented(0x27c6bc0);
}

// XP2 pending 0x27c6bd0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::max_allocated() const {
    /* XP2 assembly
    0x27c6bd0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27c6bd3: ret
    */
    xp2::unimplemented(0x27c6bd0);
}

// XP2 pending 0x27c6cc0
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>"> && x) {
    /* XP2 assembly
    0x27c6cc0: push   r14
    0x27c6cc2: push   rbx
    0x27c6cc3: push   rax
    0x27c6cc4: mov    rbx,rdi
    0x27c6cc7: call   1f585d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3464, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>&&)@plt>
    0x27c6ccc: mov    r14,rax
    0x27c6ccf: test   r14,r14
    0x27c6cd2: je     27c6cf9
    0x27c6cd4: lea    rdi,[rbx+0x20]
    0x27c6cd8: lea    rsi,[rbx+0x48]
    0x27c6cdc: call   1f7f3b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27c6ce1: mov    QWORD PTR [rax],r14
    0x27c6ce4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27c6ce8: lea    eax,[r14+0x1]
    0x27c6cec: mov    DWORD PTR [rbx+0x48],eax
    0x27c6cef: mov    rdi,rbx
    0x27c6cf2: call   1f42290 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::UpdateMaxAllocated()@plt>
    0x27c6cf7: jmp    27c6cff
    0x27c6cf9: mov    r14d,0xffffffff
    0x27c6cff: mov    eax,r14d
    0x27c6d02: add    rsp,0x8
    0x27c6d06: pop    rbx
    0x27c6d07: pop    r14
    0x27c6d09: ret
    */
    xp2::unimplemented(0x27c6cc0);
}

// XP2 pending 0x27c6d60
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27c6d60: push   r14
    0x27c6d62: push   rbx
    0x27c6d63: push   rax
    0x27c6d64: mov    rbx,rdi
    0x27c6d67: mov    DWORD PTR [rsp+0x4],esi
    0x27c6d6b: add    rbx,0x20
    0x27c6d6f: lea    rsi,[rsp+0x4]
    0x27c6d74: mov    rdi,rbx
    0x27c6d77: call   1f8a2c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27c6d7c: mov    r14,rax
    0x27c6d7f: mov    rdi,rbx
    0x27c6d82: call   1f7c090 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27c6d87: cmp    r14,rax
    0x27c6d8a: setne  al
    0x27c6d8d: add    rsp,0x8
    0x27c6d91: pop    rbx
    0x27c6d92: pop    r14
    0x27c6d94: ret
    */
    xp2::unimplemented(0x27c6d60);
}

// XP2 pending 0x27c6da0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c6da0: push   rax
    0x27c6da1: mov    DWORD PTR [rsp+0x4],esi
    0x27c6da5: add    rdi,0x20
    0x27c6da9: lea    rsi,[rsp+0x4]
    0x27c6dae: call   1fafdd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27c6db3: mov    rax,QWORD PTR [rax+0x8]
    0x27c6db7: pop    rcx
    0x27c6db8: ret
    */
    xp2::unimplemented(0x27c6da0);
}

// XP2 pending 0x27c6e60
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::clear() {
    /* XP2 assembly
    0x27c6e60: push   r15
    0x27c6e62: push   r14
    0x27c6e64: push   r12
    0x27c6e66: push   rbx
    0x27c6e67: sub    rsp,0x38
    0x27c6e6b: mov    r14,rdi
    0x27c6e6e: call   1f23270 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3464, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27c6e73: lea    rbx,[r14+0x20]
    0x27c6e77: mov    rdi,rbx
    0x27c6e7a: call   1e3d540 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27c6e7f: lea    rsi,[rip+0x634da2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27c6e86: mov    r15,rsp
    0x27c6e89: mov    rdi,r15
    0x27c6e8c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27c6e91: lea    r12,[rsp+0x10]
    0x27c6e96: lea    rsi,[rsp+0x8]
    0x27c6e9b: mov    rdi,r12
    0x27c6e9e: mov    rdx,r15
    0x27c6ea1: call   1ea1a20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27c6ea6: mov    rdi,rbx
    0x27c6ea9: mov    rsi,r12
    0x27c6eac: call   1fa5f60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27c6eb1: lea    rdi,[rsp+0x10]
    0x27c6eb6: call   1e56050 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27c6ebb: mov    QWORD PTR [r14+0x48],0x0
    0x27c6ec3: add    rsp,0x38
    0x27c6ec7: pop    rbx
    0x27c6ec8: pop    r12
    0x27c6eca: pop    r14
    0x27c6ecc: pop    r15
    0x27c6ece: ret
    0x27c6ecf: mov    rbx,rax
    0x27c6ed2: lea    rdi,[rsp+0x10]
    0x27c6ed7: call   1e56050 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27c6edc: mov    rdi,rbx
    0x27c6edf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27c6e60);
}

// XP2 pending 0x27c74d0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27c74d0: push   rbx
    0x27c74d1: mov    rbx,rdi
    0x27c74d4: call   1e1ec40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::size() const@plt>
    0x27c74d9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27c74dc: jbe    27c74e1
    0x27c74de: mov    DWORD PTR [rbx+0x4c],eax
    0x27c74e1: pop    rbx
    0x27c74e2: ret
    */
    xp2::unimplemented(0x27c74d0);
}

// XP2 pending 0x27c8710
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c8710: push   rbx
    0x27c8711: mov    rbx,rdi
    0x27c8714: call   1f23ae0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::FindAndRemove(unsigned int)@plt>
    0x27c8719: test   rax,rax
    0x27c871c: je     27c872a
    0x27c871e: mov    rdi,rbx
    0x27c8721: mov    rsi,rax
    0x27c8724: pop    rbx
    0x27c8725: jmp    1e528b0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3464, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*)@plt>
    0x27c872a: pop    rbx
    0x27c872b: ret
    */
    xp2::unimplemented(0x27c8710);
}

// XP2 pending 0x27c8730
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27c8730: push   rbp
    0x27c8731: push   rbx
    0x27c8732: push   rax
    0x27c8733: mov    ebp,esi
    0x27c8735: mov    rbx,rdi
    0x27c8738: call   1e1ec40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::size() const@plt>
    0x27c873d: test   eax,eax
    0x27c873f: je     27c8748
    0x27c8741: add    rsp,0x8
    0x27c8745: pop    rbx
    0x27c8746: pop    rbp
    0x27c8747: ret
    0x27c8748: mov    rdi,rbx
    0x27c874b: add    rsp,0x8
    0x27c874f: test   ebp,ebp
    0x27c8751: je     27c875a
    0x27c8753: pop    rbx
    0x27c8754: pop    rbp
    0x27c8755: jmp    1e70250 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::capacity() const@plt>
    0x27c875a: pop    rbx
    0x27c875b: pop    rbp
    0x27c875c: jmp    1f00330 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::destroy()@plt>
    */
    xp2::unimplemented(0x27c8730);
}

// XP2 pending 0x27c8770
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27c8770: push   r15
    0x27c8772: push   r14
    0x27c8774: push   rbx
    0x27c8775: sub    rsp,0x10
    0x27c8779: mov    rbx,rdi
    0x27c877c: mov    DWORD PTR [rsp+0xc],esi
    0x27c8780: add    rbx,0x20
    0x27c8784: lea    rsi,[rsp+0xc]
    0x27c8789: mov    rdi,rbx
    0x27c878c: call   1fafdd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27c8791: mov    r14,rax
    0x27c8794: mov    rdi,rbx
    0x27c8797: call   1f3f910 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27c879c: cmp    r14,rax
    0x27c879f: je     27c87b2
    0x27c87a1: mov    r15,QWORD PTR [r14+0x8]
    0x27c87a5: mov    rdi,rbx
    0x27c87a8: mov    rsi,r14
    0x27c87ab: call   1fa8920 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>*>*)@plt>
    0x27c87b0: jmp    27c87b5
    0x27c87b2: xor    r15d,r15d
    0x27c87b5: mov    rax,r15
    0x27c87b8: add    rsp,0x10
    0x27c87bc: pop    rbx
    0x27c87bd: pop    r14
    0x27c87bf: pop    r15
    0x27c87c1: ret
    */
    xp2::unimplemented(0x27c8770);
}

// XP2 pending 0x27cc750
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27cc750: push   r15
    0x27cc752: push   r14
    0x27cc754: push   rbx
    0x27cc755: sub    rsp,0x10
    0x27cc759: mov    rbx,rdi
    0x27cc75c: call   1fb8310 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5896, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27cc761: lea    r14,[rbx+0x20]
    0x27cc765: lea    rsi,[rip+0x62f4bc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27cc76c: mov    r15,rsp
    0x27cc76f: mov    rdi,r15
    0x27cc772: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27cc777: lea    rsi,[rsp+0x8]
    0x27cc77c: mov    rdi,r14
    0x27cc77f: mov    rdx,r15
    0x27cc782: call   1e61890 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27cc787: mov    QWORD PTR [rbx+0x48],0x0
    0x27cc78f: add    rsp,0x10
    0x27cc793: pop    rbx
    0x27cc794: pop    r14
    0x27cc796: pop    r15
    0x27cc798: ret
    0x27cc799: mov    r14,rax
    0x27cc79c: mov    rdi,rbx
    0x27cc79f: call   1e09640 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5896, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27cc7a4: mov    rdi,r14
    0x27cc7a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27cc750);
}

// XP2 pending 0x27cc7b0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27cc7b0: push   rbx
    0x27cc7b1: mov    rbx,rdi
    0x27cc7b4: lea    rdi,[rbx+0x20]
    0x27cc7b8: call   1f939f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27cc7bd: mov    rdi,rbx
    0x27cc7c0: pop    rbx
    0x27cc7c1: jmp    1e09640 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5896, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27cc7b0);
}

// XP2 pending 0x27cc7f0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::destroy() {
    /* XP2 assembly
    0x27cc7f0: jmp    1f6e590 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::clear()@plt>
    */
    xp2::unimplemented(0x27cc7f0);
}

// XP2 pending 0x27cc800
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::size() const {
    /* XP2 assembly
    0x27cc800: jmp    1f32fd0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5896, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27cc800);
}

// XP2 pending 0x27cc810
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::capacity() const {
    /* XP2 assembly
    0x27cc810: jmp    1fa2200 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5896, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27cc810);
}

// XP2 pending 0x27cc820
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::entry_size() const {
    /* XP2 assembly
    0x27cc820: mov    eax,0x170
    0x27cc825: ret
    */
    xp2::unimplemented(0x27cc820);
}

// XP2 pending 0x27cc830
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::max_allocated() const {
    /* XP2 assembly
    0x27cc830: mov    eax,DWORD PTR [rdi+0x4c]
    0x27cc833: ret
    */
    xp2::unimplemented(0x27cc830);
}

// XP2 pending 0x27cc840
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::Alloc() {
    /* XP2 assembly
    0x27cc840: push   r14
    0x27cc842: push   rbx
    0x27cc843: push   rax
    0x27cc844: mov    rbx,rdi
    0x27cc847: call   1eb0930 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5896, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27cc84c: mov    r14,rax
    0x27cc84f: test   r14,r14
    0x27cc852: je     27cc879
    0x27cc854: lea    rdi,[rbx+0x20]
    0x27cc858: lea    rsi,[rbx+0x48]
    0x27cc85c: call   1e27980 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27cc861: mov    QWORD PTR [rax],r14
    0x27cc864: mov    r14d,DWORD PTR [rbx+0x48]
    0x27cc868: lea    eax,[r14+0x1]
    0x27cc86c: mov    DWORD PTR [rbx+0x48],eax
    0x27cc86f: mov    rdi,rbx
    0x27cc872: call   1f4a8f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::UpdateMaxAllocated()@plt>
    0x27cc877: jmp    27cc87f
    0x27cc879: mov    r14d,0xffffffff
    0x27cc87f: mov    eax,r14d
    0x27cc882: add    rsp,0x8
    0x27cc886: pop    rbx
    0x27cc887: pop    r14
    0x27cc889: ret
    */
    xp2::unimplemented(0x27cc840);
}

// XP2 pending 0x27cc890
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27cc890: push   rax
    0x27cc891: mov    DWORD PTR [rsp+0x4],esi
    0x27cc895: add    rdi,0x20
    0x27cc899: lea    rsi,[rsp+0x4]
    0x27cc89e: call   1f6d670 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27cc8a3: mov    rax,QWORD PTR [rax+0x8]
    0x27cc8a7: pop    rcx
    0x27cc8a8: ret
    */
    xp2::unimplemented(0x27cc890);
}

// XP2 pending 0x27cc8b0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27cc8b0: push   r14
    0x27cc8b2: push   rbx
    0x27cc8b3: push   rax
    0x27cc8b4: mov    rbx,rdi
    0x27cc8b7: mov    DWORD PTR [rsp+0x4],esi
    0x27cc8bb: add    rbx,0x20
    0x27cc8bf: lea    rsi,[rsp+0x4]
    0x27cc8c4: mov    rdi,rbx
    0x27cc8c7: call   1f20180 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27cc8cc: mov    r14,rax
    0x27cc8cf: mov    rdi,rbx
    0x27cc8d2: call   1f730d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27cc8d7: cmp    r14,rax
    0x27cc8da: setne  al
    0x27cc8dd: add    rsp,0x8
    0x27cc8e1: pop    rbx
    0x27cc8e2: pop    r14
    0x27cc8e4: ret
    */
    xp2::unimplemented(0x27cc8b0);
}

// XP2 pending 0x27cc940
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::clear() {
    /* XP2 assembly
    0x27cc940: push   r15
    0x27cc942: push   r14
    0x27cc944: push   r12
    0x27cc946: push   rbx
    0x27cc947: sub    rsp,0x38
    0x27cc94b: mov    r14,rdi
    0x27cc94e: call   1e3a3c0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5896, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27cc953: lea    rbx,[r14+0x20]
    0x27cc957: mov    rdi,rbx
    0x27cc95a: call   1e47e20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27cc95f: lea    rsi,[rip+0x62f2c2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27cc966: mov    r15,rsp
    0x27cc969: mov    rdi,r15
    0x27cc96c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27cc971: lea    r12,[rsp+0x10]
    0x27cc976: lea    rsi,[rsp+0x8]
    0x27cc97b: mov    rdi,r12
    0x27cc97e: mov    rdx,r15
    0x27cc981: call   1e61890 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27cc986: mov    rdi,rbx
    0x27cc989: mov    rsi,r12
    0x27cc98c: call   1e58510 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27cc991: lea    rdi,[rsp+0x10]
    0x27cc996: call   1f939f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27cc99b: mov    QWORD PTR [r14+0x48],0x0
    0x27cc9a3: add    rsp,0x38
    0x27cc9a7: pop    rbx
    0x27cc9a8: pop    r12
    0x27cc9aa: pop    r14
    0x27cc9ac: pop    r15
    0x27cc9ae: ret
    0x27cc9af: mov    rbx,rax
    0x27cc9b2: lea    rdi,[rsp+0x10]
    0x27cc9b7: call   1f939f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27cc9bc: mov    rdi,rbx
    0x27cc9bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27cc940);
}

// XP2 pending 0x27ccbd0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27ccbd0: push   rbx
    0x27ccbd1: mov    rbx,rdi
    0x27ccbd4: call   1f1c950 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::size() const@plt>
    0x27ccbd9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27ccbdc: jbe    27ccbe1
    0x27ccbde: mov    DWORD PTR [rbx+0x4c],eax
    0x27ccbe1: pop    rbx
    0x27ccbe2: ret
    */
    xp2::unimplemented(0x27ccbd0);
}

// XP2 pending 0x27cd540
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27cd540: push   rbx
    0x27cd541: mov    rbx,rdi
    0x27cd544: call   1f90880 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::FindAndRemove(unsigned int)@plt>
    0x27cd549: test   rax,rax
    0x27cd54c: je     27cd55a
    0x27cd54e: mov    rdi,rbx
    0x27cd551: mov    rsi,rax
    0x27cd554: pop    rbx
    0x27cd555: jmp    1e77ae0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5896, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*)@plt>
    0x27cd55a: pop    rbx
    0x27cd55b: ret
    */
    xp2::unimplemented(0x27cd540);
}

// XP2 pending 0x27cd560
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27cd560: push   rbp
    0x27cd561: push   rbx
    0x27cd562: push   rax
    0x27cd563: mov    ebp,esi
    0x27cd565: mov    rbx,rdi
    0x27cd568: call   1f1c950 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::size() const@plt>
    0x27cd56d: test   eax,eax
    0x27cd56f: je     27cd578
    0x27cd571: add    rsp,0x8
    0x27cd575: pop    rbx
    0x27cd576: pop    rbp
    0x27cd577: ret
    0x27cd578: mov    rdi,rbx
    0x27cd57b: add    rsp,0x8
    0x27cd57f: test   ebp,ebp
    0x27cd581: je     27cd58a
    0x27cd583: pop    rbx
    0x27cd584: pop    rbp
    0x27cd585: jmp    1e067f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::capacity() const@plt>
    0x27cd58a: pop    rbx
    0x27cd58b: pop    rbp
    0x27cd58c: jmp    1f77b40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::destroy()@plt>
    */
    xp2::unimplemented(0x27cd560);
}

// XP2 pending 0x27cd5a0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27cd5a0: push   r15
    0x27cd5a2: push   r14
    0x27cd5a4: push   rbx
    0x27cd5a5: sub    rsp,0x10
    0x27cd5a9: mov    rbx,rdi
    0x27cd5ac: mov    DWORD PTR [rsp+0xc],esi
    0x27cd5b0: add    rbx,0x20
    0x27cd5b4: lea    rsi,[rsp+0xc]
    0x27cd5b9: mov    rdi,rbx
    0x27cd5bc: call   1f6d670 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27cd5c1: mov    r14,rax
    0x27cd5c4: mov    rdi,rbx
    0x27cd5c7: call   1e2ce40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27cd5cc: cmp    r14,rax
    0x27cd5cf: je     27cd5e2
    0x27cd5d1: mov    r15,QWORD PTR [r14+0x8]
    0x27cd5d5: mov    rdi,rbx
    0x27cd5d8: mov    rsi,r14
    0x27cd5db: call   1eef160 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>*>*)@plt>
    0x27cd5e0: jmp    27cd5e5
    0x27cd5e2: xor    r15d,r15d
    0x27cd5e5: mov    rax,r15
    0x27cd5e8: add    rsp,0x10
    0x27cd5ec: pop    rbx
    0x27cd5ed: pop    r14
    0x27cd5ef: pop    r15
    0x27cd5f1: ret
    */
    xp2::unimplemented(0x27cd5a0);
}

// XP2 pending 0x27cfaa0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27cfaa0: push   r15
    0x27cfaa2: push   r14
    0x27cfaa4: push   rbx
    0x27cfaa5: sub    rsp,0x10
    0x27cfaa9: mov    rbx,rdi
    0x27cfaac: call   1efb0f0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71176, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27cfab1: lea    r14,[rbx+0x20]
    0x27cfab5: lea    rsi,[rip+0x62c16c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27cfabc: mov    r15,rsp
    0x27cfabf: mov    rdi,r15
    0x27cfac2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27cfac7: lea    rsi,[rsp+0x8]
    0x27cfacc: mov    rdi,r14
    0x27cfacf: mov    rdx,r15
    0x27cfad2: call   1ecbe40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27cfad7: mov    QWORD PTR [rbx+0x48],0x0
    0x27cfadf: add    rsp,0x10
    0x27cfae3: pop    rbx
    0x27cfae4: pop    r14
    0x27cfae6: pop    r15
    0x27cfae8: ret
    0x27cfae9: mov    r14,rax
    0x27cfaec: mov    rdi,rbx
    0x27cfaef: call   1f9d690 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71176, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27cfaf4: mov    rdi,r14
    0x27cfaf7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27cfaa0);
}

// XP2 pending 0x27cfb00
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27cfb00: push   rbx
    0x27cfb01: mov    rbx,rdi
    0x27cfb04: lea    rdi,[rbx+0x20]
    0x27cfb08: call   1e25c10 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27cfb0d: mov    rdi,rbx
    0x27cfb10: pop    rbx
    0x27cfb11: jmp    1f9d690 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71176, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27cfb00);
}

// XP2 pending 0x27cfb40
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::destroy() {
    /* XP2 assembly
    0x27cfb40: jmp    1e9dc30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::clear()@plt>
    */
    xp2::unimplemented(0x27cfb40);
}

// XP2 pending 0x27cfb50
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::size() const {
    /* XP2 assembly
    0x27cfb50: jmp    1f0fda0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71176, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27cfb50);
}

// XP2 pending 0x27cfb60
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::capacity() const {
    /* XP2 assembly
    0x27cfb60: jmp    1ece0f0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71176, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27cfb60);
}

// XP2 pending 0x27cfb70
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::entry_size() const {
    /* XP2 assembly
    0x27cfb70: mov    eax,0x1160
    0x27cfb75: ret
    */
    xp2::unimplemented(0x27cfb70);
}

// XP2 pending 0x27cfb80
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::max_allocated() const {
    /* XP2 assembly
    0x27cfb80: mov    eax,DWORD PTR [rdi+0x4c]
    0x27cfb83: ret
    */
    xp2::unimplemented(0x27cfb80);
}

// XP2 pending 0x27cfba0
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>"> && x) {
    /* XP2 assembly
    0x27cfba0: push   r14
    0x27cfba2: push   rbx
    0x27cfba3: push   rax
    0x27cfba4: mov    rbx,rdi
    0x27cfba7: call   1f5bc60 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71176, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>&&)@plt>
    0x27cfbac: mov    r14,rax
    0x27cfbaf: test   r14,r14
    0x27cfbb2: je     27cfbd9
    0x27cfbb4: lea    rdi,[rbx+0x20]
    0x27cfbb8: lea    rsi,[rbx+0x48]
    0x27cfbbc: call   1e95550 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27cfbc1: mov    QWORD PTR [rax],r14
    0x27cfbc4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27cfbc8: lea    eax,[r14+0x1]
    0x27cfbcc: mov    DWORD PTR [rbx+0x48],eax
    0x27cfbcf: mov    rdi,rbx
    0x27cfbd2: call   1f87640 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::UpdateMaxAllocated()@plt>
    0x27cfbd7: jmp    27cfbdf
    0x27cfbd9: mov    r14d,0xffffffff
    0x27cfbdf: mov    eax,r14d
    0x27cfbe2: add    rsp,0x8
    0x27cfbe6: pop    rbx
    0x27cfbe7: pop    r14
    0x27cfbe9: ret
    */
    xp2::unimplemented(0x27cfba0);
}

// XP2 pending 0x27cfc20
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27cfc20: push   r14
    0x27cfc22: push   rbx
    0x27cfc23: push   rax
    0x27cfc24: mov    rbx,rdi
    0x27cfc27: mov    DWORD PTR [rsp+0x4],esi
    0x27cfc2b: add    rbx,0x20
    0x27cfc2f: lea    rsi,[rsp+0x4]
    0x27cfc34: mov    rdi,rbx
    0x27cfc37: call   1ead080 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27cfc3c: mov    r14,rax
    0x27cfc3f: mov    rdi,rbx
    0x27cfc42: call   1e14050 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27cfc47: cmp    r14,rax
    0x27cfc4a: setne  al
    0x27cfc4d: add    rsp,0x8
    0x27cfc51: pop    rbx
    0x27cfc52: pop    r14
    0x27cfc54: ret
    */
    xp2::unimplemented(0x27cfc20);
}

// XP2 pending 0x27cfc60
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27cfc60: push   rax
    0x27cfc61: mov    DWORD PTR [rsp+0x4],esi
    0x27cfc65: add    rdi,0x20
    0x27cfc69: lea    rsi,[rsp+0x4]
    0x27cfc6e: call   1f1dbe0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27cfc73: mov    rax,QWORD PTR [rax+0x8]
    0x27cfc77: pop    rcx
    0x27cfc78: ret
    */
    xp2::unimplemented(0x27cfc60);
}

// XP2 pending 0x27cfcd0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::clear() {
    /* XP2 assembly
    0x27cfcd0: push   r15
    0x27cfcd2: push   r14
    0x27cfcd4: push   r12
    0x27cfcd6: push   rbx
    0x27cfcd7: sub    rsp,0x38
    0x27cfcdb: mov    r14,rdi
    0x27cfcde: call   1f7c6e0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71176, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27cfce3: lea    rbx,[r14+0x20]
    0x27cfce7: mov    rdi,rbx
    0x27cfcea: call   1edb0e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27cfcef: lea    rsi,[rip+0x62bf32]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27cfcf6: mov    r15,rsp
    0x27cfcf9: mov    rdi,r15
    0x27cfcfc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27cfd01: lea    r12,[rsp+0x10]
    0x27cfd06: lea    rsi,[rsp+0x8]
    0x27cfd0b: mov    rdi,r12
    0x27cfd0e: mov    rdx,r15
    0x27cfd11: call   1ecbe40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27cfd16: mov    rdi,rbx
    0x27cfd19: mov    rsi,r12
    0x27cfd1c: call   1f9dee0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27cfd21: lea    rdi,[rsp+0x10]
    0x27cfd26: call   1e25c10 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27cfd2b: mov    QWORD PTR [r14+0x48],0x0
    0x27cfd33: add    rsp,0x38
    0x27cfd37: pop    rbx
    0x27cfd38: pop    r12
    0x27cfd3a: pop    r14
    0x27cfd3c: pop    r15
    0x27cfd3e: ret
    0x27cfd3f: mov    rbx,rax
    0x27cfd42: lea    rdi,[rsp+0x10]
    0x27cfd47: call   1e25c10 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27cfd4c: mov    rdi,rbx
    0x27cfd4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27cfcd0);
}

// XP2 pending 0x27cff70
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27cff70: push   rbx
    0x27cff71: mov    rbx,rdi
    0x27cff74: call   1efb380 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::size() const@plt>
    0x27cff79: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27cff7c: jbe    27cff81
    0x27cff7e: mov    DWORD PTR [rbx+0x4c],eax
    0x27cff81: pop    rbx
    0x27cff82: ret
    */
    xp2::unimplemented(0x27cff70);
}

// XP2 pending 0x27d0b00
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27d0b00: push   rbx
    0x27d0b01: mov    rbx,rdi
    0x27d0b04: call   1ecfac0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::FindAndRemove(unsigned int)@plt>
    0x27d0b09: test   rax,rax
    0x27d0b0c: je     27d0b1a
    0x27d0b0e: mov    rdi,rbx
    0x27d0b11: mov    rsi,rax
    0x27d0b14: pop    rbx
    0x27d0b15: jmp    1f295e0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71176, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*)@plt>
    0x27d0b1a: pop    rbx
    0x27d0b1b: ret
    */
    xp2::unimplemented(0x27d0b00);
}

// XP2 pending 0x27d0b20
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27d0b20: push   rbp
    0x27d0b21: push   rbx
    0x27d0b22: push   rax
    0x27d0b23: mov    ebp,esi
    0x27d0b25: mov    rbx,rdi
    0x27d0b28: call   1efb380 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::size() const@plt>
    0x27d0b2d: test   eax,eax
    0x27d0b2f: je     27d0b38
    0x27d0b31: add    rsp,0x8
    0x27d0b35: pop    rbx
    0x27d0b36: pop    rbp
    0x27d0b37: ret
    0x27d0b38: mov    rdi,rbx
    0x27d0b3b: add    rsp,0x8
    0x27d0b3f: test   ebp,ebp
    0x27d0b41: je     27d0b4a
    0x27d0b43: pop    rbx
    0x27d0b44: pop    rbp
    0x27d0b45: jmp    1ed1f60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::capacity() const@plt>
    0x27d0b4a: pop    rbx
    0x27d0b4b: pop    rbp
    0x27d0b4c: jmp    1f15e80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::destroy()@plt>
    */
    xp2::unimplemented(0x27d0b20);
}

// XP2 pending 0x27d0b60
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27d0b60: push   r15
    0x27d0b62: push   r14
    0x27d0b64: push   rbx
    0x27d0b65: sub    rsp,0x10
    0x27d0b69: mov    rbx,rdi
    0x27d0b6c: mov    DWORD PTR [rsp+0xc],esi
    0x27d0b70: add    rbx,0x20
    0x27d0b74: lea    rsi,[rsp+0xc]
    0x27d0b79: mov    rdi,rbx
    0x27d0b7c: call   1f1dbe0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27d0b81: mov    r14,rax
    0x27d0b84: mov    rdi,rbx
    0x27d0b87: call   1f9e2f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27d0b8c: cmp    r14,rax
    0x27d0b8f: je     27d0ba2
    0x27d0b91: mov    r15,QWORD PTR [r14+0x8]
    0x27d0b95: mov    rdi,rbx
    0x27d0b98: mov    rsi,r14
    0x27d0b9b: call   1e0e840 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>*>*)@plt>
    0x27d0ba0: jmp    27d0ba5
    0x27d0ba2: xor    r15d,r15d
    0x27d0ba5: mov    rax,r15
    0x27d0ba8: add    rsp,0x10
    0x27d0bac: pop    rbx
    0x27d0bad: pop    r14
    0x27d0baf: pop    r15
    0x27d0bb1: ret
    */
    xp2::unimplemented(0x27d0b60);
}

// XP2 pending 0x27d9300
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27d9300: push   r15
    0x27d9302: push   r14
    0x27d9304: push   rbx
    0x27d9305: sub    rsp,0x10
    0x27d9309: mov    rbx,rdi
    0x27d930c: call   1e9b680 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27d9311: lea    r14,[rbx+0x20]
    0x27d9315: lea    rsi,[rip+0x62290c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27d931c: mov    r15,rsp
    0x27d931f: mov    rdi,r15
    0x27d9322: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27d9327: lea    rsi,[rsp+0x8]
    0x27d932c: mov    rdi,r14
    0x27d932f: mov    rdx,r15
    0x27d9332: call   1f8e370 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27d9337: mov    QWORD PTR [rbx+0x48],0x0
    0x27d933f: add    rsp,0x10
    0x27d9343: pop    rbx
    0x27d9344: pop    r14
    0x27d9346: pop    r15
    0x27d9348: ret
    0x27d9349: mov    r14,rax
    0x27d934c: mov    rdi,rbx
    0x27d934f: call   1e3a640 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27d9354: mov    rdi,r14
    0x27d9357: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27d9300);
}

// XP2 pending 0x27d9360
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27d9360: push   rbx
    0x27d9361: mov    rbx,rdi
    0x27d9364: lea    rdi,[rbx+0x20]
    0x27d9368: call   1fa24f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27d936d: mov    rdi,rbx
    0x27d9370: pop    rbx
    0x27d9371: jmp    1e3a640 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27d9360);
}

// XP2 pending 0x27d93a0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::destroy() {
    /* XP2 assembly
    0x27d93a0: jmp    1eca510 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::clear()@plt>
    */
    xp2::unimplemented(0x27d93a0);
}

// XP2 pending 0x27d93b0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::size() const {
    /* XP2 assembly
    0x27d93b0: jmp    1f1def0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27d93b0);
}

// XP2 pending 0x27d93c0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::capacity() const {
    /* XP2 assembly
    0x27d93c0: jmp    1f1ea40 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27d93c0);
}

// XP2 pending 0x27d93d0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::entry_size() const {
    /* XP2 assembly
    0x27d93d0: mov    eax,0x48
    0x27d93d5: ret
    */
    xp2::unimplemented(0x27d93d0);
}

// XP2 pending 0x27d93e0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::max_allocated() const {
    /* XP2 assembly
    0x27d93e0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27d93e3: ret
    */
    xp2::unimplemented(0x27d93e0);
}

// XP2 pending 0x27d9400
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>"> && x) {
    /* XP2 assembly
    0x27d9400: push   r14
    0x27d9402: push   rbx
    0x27d9403: push   rax
    0x27d9404: mov    rbx,rdi
    0x27d9407: call   1f79120 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>&&)@plt>
    0x27d940c: mov    r14,rax
    0x27d940f: test   r14,r14
    0x27d9412: je     27d9439
    0x27d9414: lea    rdi,[rbx+0x20]
    0x27d9418: lea    rsi,[rbx+0x48]
    0x27d941c: call   1f3cdb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27d9421: mov    QWORD PTR [rax],r14
    0x27d9424: mov    r14d,DWORD PTR [rbx+0x48]
    0x27d9428: lea    eax,[r14+0x1]
    0x27d942c: mov    DWORD PTR [rbx+0x48],eax
    0x27d942f: mov    rdi,rbx
    0x27d9432: call   1e8a6b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::UpdateMaxAllocated()@plt>
    0x27d9437: jmp    27d943f
    0x27d9439: mov    r14d,0xffffffff
    0x27d943f: mov    eax,r14d
    0x27d9442: add    rsp,0x8
    0x27d9446: pop    rbx
    0x27d9447: pop    r14
    0x27d9449: ret
    */
    xp2::unimplemented(0x27d9400);
}

// XP2 pending 0x27d9480
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27d9480: push   r14
    0x27d9482: push   rbx
    0x27d9483: push   rax
    0x27d9484: mov    rbx,rdi
    0x27d9487: mov    DWORD PTR [rsp+0x4],esi
    0x27d948b: add    rbx,0x20
    0x27d948f: lea    rsi,[rsp+0x4]
    0x27d9494: mov    rdi,rbx
    0x27d9497: call   1edc640 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27d949c: mov    r14,rax
    0x27d949f: mov    rdi,rbx
    0x27d94a2: call   1e954c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27d94a7: cmp    r14,rax
    0x27d94aa: setne  al
    0x27d94ad: add    rsp,0x8
    0x27d94b1: pop    rbx
    0x27d94b2: pop    r14
    0x27d94b4: ret
    */
    xp2::unimplemented(0x27d9480);
}

// XP2 pending 0x27d94c0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27d94c0: push   rax
    0x27d94c1: mov    DWORD PTR [rsp+0x4],esi
    0x27d94c5: add    rdi,0x20
    0x27d94c9: lea    rsi,[rsp+0x4]
    0x27d94ce: call   1f563e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27d94d3: mov    rax,QWORD PTR [rax+0x8]
    0x27d94d7: pop    rcx
    0x27d94d8: ret
    */
    xp2::unimplemented(0x27d94c0);
}

// XP2 pending 0x27d9530
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::clear() {
    /* XP2 assembly
    0x27d9530: push   r15
    0x27d9532: push   r14
    0x27d9534: push   r12
    0x27d9536: push   rbx
    0x27d9537: sub    rsp,0x38
    0x27d953b: mov    r14,rdi
    0x27d953e: call   1f9dff0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27d9543: lea    rbx,[r14+0x20]
    0x27d9547: mov    rdi,rbx
    0x27d954a: call   1f0ba90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27d954f: lea    rsi,[rip+0x6226d2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27d9556: mov    r15,rsp
    0x27d9559: mov    rdi,r15
    0x27d955c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27d9561: lea    r12,[rsp+0x10]
    0x27d9566: lea    rsi,[rsp+0x8]
    0x27d956b: mov    rdi,r12
    0x27d956e: mov    rdx,r15
    0x27d9571: call   1f8e370 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27d9576: mov    rdi,rbx
    0x27d9579: mov    rsi,r12
    0x27d957c: call   1e253a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27d9581: lea    rdi,[rsp+0x10]
    0x27d9586: call   1fa24f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27d958b: mov    QWORD PTR [r14+0x48],0x0
    0x27d9593: add    rsp,0x38
    0x27d9597: pop    rbx
    0x27d9598: pop    r12
    0x27d959a: pop    r14
    0x27d959c: pop    r15
    0x27d959e: ret
    0x27d959f: mov    rbx,rax
    0x27d95a2: lea    rdi,[rsp+0x10]
    0x27d95a7: call   1fa24f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27d95ac: mov    rdi,rbx
    0x27d95af: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27d9530);
}

// XP2 pending 0x27d97d0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27d97d0: push   rbx
    0x27d97d1: mov    rbx,rdi
    0x27d97d4: call   1faf860 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::size() const@plt>
    0x27d97d9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27d97dc: jbe    27d97e1
    0x27d97de: mov    DWORD PTR [rbx+0x4c],eax
    0x27d97e1: pop    rbx
    0x27d97e2: ret
    */
    xp2::unimplemented(0x27d97d0);
}

// XP2 pending 0x27da4e0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27da4e0: push   rbx
    0x27da4e1: mov    rbx,rdi
    0x27da4e4: call   1eb0f70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::FindAndRemove(unsigned int)@plt>
    0x27da4e9: test   rax,rax
    0x27da4ec: je     27da4fa
    0x27da4ee: mov    rdi,rbx
    0x27da4f1: mov    rsi,rax
    0x27da4f4: pop    rbx
    0x27da4f5: jmp    1f7e5d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*)@plt>
    0x27da4fa: pop    rbx
    0x27da4fb: ret
    */
    xp2::unimplemented(0x27da4e0);
}

// XP2 pending 0x27da500
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27da500: push   rbp
    0x27da501: push   rbx
    0x27da502: push   rax
    0x27da503: mov    ebp,esi
    0x27da505: mov    rbx,rdi
    0x27da508: call   1faf860 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::size() const@plt>
    0x27da50d: test   eax,eax
    0x27da50f: je     27da518
    0x27da511: add    rsp,0x8
    0x27da515: pop    rbx
    0x27da516: pop    rbp
    0x27da517: ret
    0x27da518: mov    rdi,rbx
    0x27da51b: add    rsp,0x8
    0x27da51f: test   ebp,ebp
    0x27da521: je     27da52a
    0x27da523: pop    rbx
    0x27da524: pop    rbp
    0x27da525: jmp    1e1d070 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::capacity() const@plt>
    0x27da52a: pop    rbx
    0x27da52b: pop    rbp
    0x27da52c: jmp    1e997c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::destroy()@plt>
    */
    xp2::unimplemented(0x27da500);
}

// XP2 pending 0x27da540
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27da540: push   r15
    0x27da542: push   r14
    0x27da544: push   rbx
    0x27da545: sub    rsp,0x10
    0x27da549: mov    rbx,rdi
    0x27da54c: mov    DWORD PTR [rsp+0xc],esi
    0x27da550: add    rbx,0x20
    0x27da554: lea    rsi,[rsp+0xc]
    0x27da559: mov    rdi,rbx
    0x27da55c: call   1f563e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27da561: mov    r14,rax
    0x27da564: mov    rdi,rbx
    0x27da567: call   1ec5950 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27da56c: cmp    r14,rax
    0x27da56f: je     27da582
    0x27da571: mov    r15,QWORD PTR [r14+0x8]
    0x27da575: mov    rdi,rbx
    0x27da578: mov    rsi,r14
    0x27da57b: call   1f34980 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>*>*)@plt>
    0x27da580: jmp    27da585
    0x27da582: xor    r15d,r15d
    0x27da585: mov    rax,r15
    0x27da588: add    rsp,0x10
    0x27da58c: pop    rbx
    0x27da58d: pop    r14
    0x27da58f: pop    r15
    0x27da591: ret
    */
    xp2::unimplemented(0x27da540);
}

// XP2 pending 0x27db310
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27db310: push   r15
    0x27db312: push   r14
    0x27db314: push   rbx
    0x27db315: sub    rsp,0x10
    0x27db319: mov    rbx,rdi
    0x27db31c: call   1e8e740 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27db321: lea    r14,[rbx+0x20]
    0x27db325: lea    rsi,[rip+0x6208fc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27db32c: mov    r15,rsp
    0x27db32f: mov    rdi,r15
    0x27db332: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27db337: lea    rsi,[rsp+0x8]
    0x27db33c: mov    rdi,r14
    0x27db33f: mov    rdx,r15
    0x27db342: call   1ec58d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27db347: mov    QWORD PTR [rbx+0x48],0x0
    0x27db34f: add    rsp,0x10
    0x27db353: pop    rbx
    0x27db354: pop    r14
    0x27db356: pop    r15
    0x27db358: ret
    0x27db359: mov    r14,rax
    0x27db35c: mov    rdi,rbx
    0x27db35f: call   1e0e830 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27db364: mov    rdi,r14
    0x27db367: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27db310);
}

// XP2 pending 0x27db370
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27db370: push   rbx
    0x27db371: mov    rbx,rdi
    0x27db374: lea    rdi,[rbx+0x20]
    0x27db378: call   1f4e250 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27db37d: mov    rdi,rbx
    0x27db380: pop    rbx
    0x27db381: jmp    1e0e830 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27db370);
}

// XP2 pending 0x27db3b0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::destroy() {
    /* XP2 assembly
    0x27db3b0: jmp    1eefc00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::clear()@plt>
    */
    xp2::unimplemented(0x27db3b0);
}

// XP2 pending 0x27db3c0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::Alloc() {
    /* XP2 assembly
    0x27db3c0: push   r14
    0x27db3c2: push   rbx
    0x27db3c3: push   rax
    0x27db3c4: mov    rbx,rdi
    0x27db3c7: call   1f52b50 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27db3cc: mov    r14,rax
    0x27db3cf: test   r14,r14
    0x27db3d2: je     27db3f9
    0x27db3d4: lea    rdi,[rbx+0x20]
    0x27db3d8: lea    rsi,[rbx+0x48]
    0x27db3dc: call   1f04780 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27db3e1: mov    QWORD PTR [rax],r14
    0x27db3e4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27db3e8: lea    eax,[r14+0x1]
    0x27db3ec: mov    DWORD PTR [rbx+0x48],eax
    0x27db3ef: mov    rdi,rbx
    0x27db3f2: call   1f485b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::UpdateMaxAllocated()@plt>
    0x27db3f7: jmp    27db3ff
    0x27db3f9: mov    r14d,0xffffffff
    0x27db3ff: mov    eax,r14d
    0x27db402: add    rsp,0x8
    0x27db406: pop    rbx
    0x27db407: pop    r14
    0x27db409: ret
    */
    xp2::unimplemented(0x27db3c0);
}

// XP2 pending 0x27db410
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27db410: push   rax
    0x27db411: mov    DWORD PTR [rsp+0x4],esi
    0x27db415: add    rdi,0x20
    0x27db419: lea    rsi,[rsp+0x4]
    0x27db41e: call   1fa8ea0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27db423: mov    rax,QWORD PTR [rax+0x8]
    0x27db427: pop    rcx
    0x27db428: ret
    */
    xp2::unimplemented(0x27db410);
}

// XP2 pending 0x27db430
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::size() const {
    /* XP2 assembly
    0x27db430: jmp    1e08bb0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27db430);
}

// XP2 pending 0x27db440
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::capacity() const {
    /* XP2 assembly
    0x27db440: jmp    1ede7e0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27db440);
}

// XP2 pending 0x27db450
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::entry_size() const {
    /* XP2 assembly
    0x27db450: mov    eax,0x48
    0x27db455: ret
    */
    xp2::unimplemented(0x27db450);
}

// XP2 pending 0x27db460
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::max_allocated() const {
    /* XP2 assembly
    0x27db460: mov    eax,DWORD PTR [rdi+0x4c]
    0x27db463: ret
    */
    xp2::unimplemented(0x27db460);
}

// XP2 pending 0x27db470
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27db470: push   r14
    0x27db472: push   rbx
    0x27db473: push   rax
    0x27db474: mov    rbx,rdi
    0x27db477: mov    DWORD PTR [rsp+0x4],esi
    0x27db47b: add    rbx,0x20
    0x27db47f: lea    rsi,[rsp+0x4]
    0x27db484: mov    rdi,rbx
    0x27db487: call   1e45bb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27db48c: mov    r14,rax
    0x27db48f: mov    rdi,rbx
    0x27db492: call   1e21890 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27db497: cmp    r14,rax
    0x27db49a: setne  al
    0x27db49d: add    rsp,0x8
    0x27db4a1: pop    rbx
    0x27db4a2: pop    r14
    0x27db4a4: ret
    */
    xp2::unimplemented(0x27db470);
}

// XP2 pending 0x27db500
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::clear() {
    /* XP2 assembly
    0x27db500: push   r15
    0x27db502: push   r14
    0x27db504: push   r12
    0x27db506: push   rbx
    0x27db507: sub    rsp,0x38
    0x27db50b: mov    r14,rdi
    0x27db50e: call   1f79ee0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27db513: lea    rbx,[r14+0x20]
    0x27db517: mov    rdi,rbx
    0x27db51a: call   1e1cf80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27db51f: lea    rsi,[rip+0x620702]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27db526: mov    r15,rsp
    0x27db529: mov    rdi,r15
    0x27db52c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27db531: lea    r12,[rsp+0x10]
    0x27db536: lea    rsi,[rsp+0x8]
    0x27db53b: mov    rdi,r12
    0x27db53e: mov    rdx,r15
    0x27db541: call   1ec58d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27db546: mov    rdi,rbx
    0x27db549: mov    rsi,r12
    0x27db54c: call   1e07630 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27db551: lea    rdi,[rsp+0x10]
    0x27db556: call   1f4e250 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27db55b: mov    QWORD PTR [r14+0x48],0x0
    0x27db563: add    rsp,0x38
    0x27db567: pop    rbx
    0x27db568: pop    r12
    0x27db56a: pop    r14
    0x27db56c: pop    r15
    0x27db56e: ret
    0x27db56f: mov    rbx,rax
    0x27db572: lea    rdi,[rsp+0x10]
    0x27db577: call   1f4e250 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27db57c: mov    rdi,rbx
    0x27db57f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27db500);
}

// XP2 pending 0x27db750
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27db750: push   rbx
    0x27db751: mov    rbx,rdi
    0x27db754: call   1e007d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::size() const@plt>
    0x27db759: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27db75c: jbe    27db761
    0x27db75e: mov    DWORD PTR [rbx+0x4c],eax
    0x27db761: pop    rbx
    0x27db762: ret
    */
    xp2::unimplemented(0x27db750);
}

// XP2 pending 0x27dc0e0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27dc0e0: push   rbx
    0x27dc0e1: mov    rbx,rdi
    0x27dc0e4: call   1fae0e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::FindAndRemove(unsigned int)@plt>
    0x27dc0e9: test   rax,rax
    0x27dc0ec: je     27dc0fa
    0x27dc0ee: mov    rdi,rbx
    0x27dc0f1: mov    rsi,rax
    0x27dc0f4: pop    rbx
    0x27dc0f5: jmp    1e5f8d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*)@plt>
    0x27dc0fa: pop    rbx
    0x27dc0fb: ret
    */
    xp2::unimplemented(0x27dc0e0);
}

// XP2 pending 0x27dc100
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27dc100: push   rbp
    0x27dc101: push   rbx
    0x27dc102: push   rax
    0x27dc103: mov    ebp,esi
    0x27dc105: mov    rbx,rdi
    0x27dc108: call   1e007d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::size() const@plt>
    0x27dc10d: test   eax,eax
    0x27dc10f: je     27dc118
    0x27dc111: add    rsp,0x8
    0x27dc115: pop    rbx
    0x27dc116: pop    rbp
    0x27dc117: ret
    0x27dc118: mov    rdi,rbx
    0x27dc11b: add    rsp,0x8
    0x27dc11f: test   ebp,ebp
    0x27dc121: je     27dc12a
    0x27dc123: pop    rbx
    0x27dc124: pop    rbp
    0x27dc125: jmp    1e64c60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::capacity() const@plt>
    0x27dc12a: pop    rbx
    0x27dc12b: pop    rbp
    0x27dc12c: jmp    1fab320 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::destroy()@plt>
    */
    xp2::unimplemented(0x27dc100);
}

// XP2 pending 0x27dc140
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27dc140: push   r15
    0x27dc142: push   r14
    0x27dc144: push   rbx
    0x27dc145: sub    rsp,0x10
    0x27dc149: mov    rbx,rdi
    0x27dc14c: mov    DWORD PTR [rsp+0xc],esi
    0x27dc150: add    rbx,0x20
    0x27dc154: lea    rsi,[rsp+0xc]
    0x27dc159: mov    rdi,rbx
    0x27dc15c: call   1fa8ea0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27dc161: mov    r14,rax
    0x27dc164: mov    rdi,rbx
    0x27dc167: call   1f571c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27dc16c: cmp    r14,rax
    0x27dc16f: je     27dc182
    0x27dc171: mov    r15,QWORD PTR [r14+0x8]
    0x27dc175: mov    rdi,rbx
    0x27dc178: mov    rsi,r14
    0x27dc17b: call   1faf9f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>*>*)@plt>
    0x27dc180: jmp    27dc185
    0x27dc182: xor    r15d,r15d
    0x27dc185: mov    rax,r15
    0x27dc188: add    rsp,0x10
    0x27dc18c: pop    rbx
    0x27dc18d: pop    r14
    0x27dc18f: pop    r15
    0x27dc191: ret
    */
    xp2::unimplemented(0x27dc140);
}

// XP2 pending 0x27dce50
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27dce50: push   r15
    0x27dce52: push   r14
    0x27dce54: push   rbx
    0x27dce55: sub    rsp,0x10
    0x27dce59: mov    rbx,rdi
    0x27dce5c: call   1e2eea0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27dce61: lea    r14,[rbx+0x20]
    0x27dce65: lea    rsi,[rip+0x61edbc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27dce6c: mov    r15,rsp
    0x27dce6f: mov    rdi,r15
    0x27dce72: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27dce77: lea    rsi,[rsp+0x8]
    0x27dce7c: mov    rdi,r14
    0x27dce7f: mov    rdx,r15
    0x27dce82: call   1e677b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27dce87: mov    QWORD PTR [rbx+0x48],0x0
    0x27dce8f: add    rsp,0x10
    0x27dce93: pop    rbx
    0x27dce94: pop    r14
    0x27dce96: pop    r15
    0x27dce98: ret
    0x27dce99: mov    r14,rax
    0x27dce9c: mov    rdi,rbx
    0x27dce9f: call   1f8fc20 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27dcea4: mov    rdi,r14
    0x27dcea7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27dce50);
}

// XP2 pending 0x27dceb0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27dceb0: push   rbx
    0x27dceb1: mov    rbx,rdi
    0x27dceb4: lea    rdi,[rbx+0x20]
    0x27dceb8: call   1e0a160 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27dcebd: mov    rdi,rbx
    0x27dcec0: pop    rbx
    0x27dcec1: jmp    1f8fc20 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27dceb0);
}

// XP2 pending 0x27dcef0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::destroy() {
    /* XP2 assembly
    0x27dcef0: jmp    1f80e60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::clear()@plt>
    */
    xp2::unimplemented(0x27dcef0);
}

// XP2 pending 0x27dcf00
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::size() const {
    /* XP2 assembly
    0x27dcf00: jmp    1e616a0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27dcf00);
}

// XP2 pending 0x27dcf10
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::capacity() const {
    /* XP2 assembly
    0x27dcf10: jmp    1e7d9d0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27dcf10);
}

// XP2 pending 0x27dcf20
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::entry_size() const {
    /* XP2 assembly
    0x27dcf20: mov    eax,0x30
    0x27dcf25: ret
    */
    xp2::unimplemented(0x27dcf20);
}

// XP2 pending 0x27dcf30
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::max_allocated() const {
    /* XP2 assembly
    0x27dcf30: mov    eax,DWORD PTR [rdi+0x4c]
    0x27dcf33: ret
    */
    xp2::unimplemented(0x27dcf30);
}

// XP2 pending 0x27dcf50
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>"> && x) {
    /* XP2 assembly
    0x27dcf50: push   r14
    0x27dcf52: push   rbx
    0x27dcf53: push   rax
    0x27dcf54: mov    rbx,rdi
    0x27dcf57: call   1f648b0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>&&)@plt>
    0x27dcf5c: mov    r14,rax
    0x27dcf5f: test   r14,r14
    0x27dcf62: je     27dcf89
    0x27dcf64: lea    rdi,[rbx+0x20]
    0x27dcf68: lea    rsi,[rbx+0x48]
    0x27dcf6c: call   1f48300 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27dcf71: mov    QWORD PTR [rax],r14
    0x27dcf74: mov    r14d,DWORD PTR [rbx+0x48]
    0x27dcf78: lea    eax,[r14+0x1]
    0x27dcf7c: mov    DWORD PTR [rbx+0x48],eax
    0x27dcf7f: mov    rdi,rbx
    0x27dcf82: call   1f54b10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::UpdateMaxAllocated()@plt>
    0x27dcf87: jmp    27dcf8f
    0x27dcf89: mov    r14d,0xffffffff
    0x27dcf8f: mov    eax,r14d
    0x27dcf92: add    rsp,0x8
    0x27dcf96: pop    rbx
    0x27dcf97: pop    r14
    0x27dcf99: ret
    */
    xp2::unimplemented(0x27dcf50);
}

// XP2 pending 0x27dcfd0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27dcfd0: push   r14
    0x27dcfd2: push   rbx
    0x27dcfd3: push   rax
    0x27dcfd4: mov    rbx,rdi
    0x27dcfd7: mov    DWORD PTR [rsp+0x4],esi
    0x27dcfdb: add    rbx,0x20
    0x27dcfdf: lea    rsi,[rsp+0x4]
    0x27dcfe4: mov    rdi,rbx
    0x27dcfe7: call   1e33d20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27dcfec: mov    r14,rax
    0x27dcfef: mov    rdi,rbx
    0x27dcff2: call   1f3b8c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27dcff7: cmp    r14,rax
    0x27dcffa: setne  al
    0x27dcffd: add    rsp,0x8
    0x27dd001: pop    rbx
    0x27dd002: pop    r14
    0x27dd004: ret
    */
    xp2::unimplemented(0x27dcfd0);
}

// XP2 pending 0x27dd010
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27dd010: push   rax
    0x27dd011: mov    DWORD PTR [rsp+0x4],esi
    0x27dd015: add    rdi,0x20
    0x27dd019: lea    rsi,[rsp+0x4]
    0x27dd01e: call   1f8c030 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27dd023: mov    rax,QWORD PTR [rax+0x8]
    0x27dd027: pop    rcx
    0x27dd028: ret
    */
    xp2::unimplemented(0x27dd010);
}

// XP2 pending 0x27dd080
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::clear() {
    /* XP2 assembly
    0x27dd080: push   r15
    0x27dd082: push   r14
    0x27dd084: push   r12
    0x27dd086: push   rbx
    0x27dd087: sub    rsp,0x38
    0x27dd08b: mov    r14,rdi
    0x27dd08e: call   1fa3390 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27dd093: lea    rbx,[r14+0x20]
    0x27dd097: mov    rdi,rbx
    0x27dd09a: call   1e64840 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27dd09f: lea    rsi,[rip+0x61eb82]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27dd0a6: mov    r15,rsp
    0x27dd0a9: mov    rdi,r15
    0x27dd0ac: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27dd0b1: lea    r12,[rsp+0x10]
    0x27dd0b6: lea    rsi,[rsp+0x8]
    0x27dd0bb: mov    rdi,r12
    0x27dd0be: mov    rdx,r15
    0x27dd0c1: call   1e677b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27dd0c6: mov    rdi,rbx
    0x27dd0c9: mov    rsi,r12
    0x27dd0cc: call   1e574d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27dd0d1: lea    rdi,[rsp+0x10]
    0x27dd0d6: call   1e0a160 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27dd0db: mov    QWORD PTR [r14+0x48],0x0
    0x27dd0e3: add    rsp,0x38
    0x27dd0e7: pop    rbx
    0x27dd0e8: pop    r12
    0x27dd0ea: pop    r14
    0x27dd0ec: pop    r15
    0x27dd0ee: ret
    0x27dd0ef: mov    rbx,rax
    0x27dd0f2: lea    rdi,[rsp+0x10]
    0x27dd0f7: call   1e0a160 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27dd0fc: mov    rdi,rbx
    0x27dd0ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27dd080);
}

// XP2 pending 0x27dd320
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27dd320: push   rbx
    0x27dd321: mov    rbx,rdi
    0x27dd324: call   1e272f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::size() const@plt>
    0x27dd329: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27dd32c: jbe    27dd331
    0x27dd32e: mov    DWORD PTR [rbx+0x4c],eax
    0x27dd331: pop    rbx
    0x27dd332: ret
    */
    xp2::unimplemented(0x27dd320);
}

// XP2 pending 0x27ddce0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27ddce0: push   rbx
    0x27ddce1: mov    rbx,rdi
    0x27ddce4: call   1e08100 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::FindAndRemove(unsigned int)@plt>
    0x27ddce9: test   rax,rax
    0x27ddcec: je     27ddcfa
    0x27ddcee: mov    rdi,rbx
    0x27ddcf1: mov    rsi,rax
    0x27ddcf4: pop    rbx
    0x27ddcf5: jmp    1f6f900 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*)@plt>
    0x27ddcfa: pop    rbx
    0x27ddcfb: ret
    */
    xp2::unimplemented(0x27ddce0);
}

// XP2 pending 0x27ddd00
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27ddd00: push   rbp
    0x27ddd01: push   rbx
    0x27ddd02: push   rax
    0x27ddd03: mov    ebp,esi
    0x27ddd05: mov    rbx,rdi
    0x27ddd08: call   1e272f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::size() const@plt>
    0x27ddd0d: test   eax,eax
    0x27ddd0f: je     27ddd18
    0x27ddd11: add    rsp,0x8
    0x27ddd15: pop    rbx
    0x27ddd16: pop    rbp
    0x27ddd17: ret
    0x27ddd18: mov    rdi,rbx
    0x27ddd1b: add    rsp,0x8
    0x27ddd1f: test   ebp,ebp
    0x27ddd21: je     27ddd2a
    0x27ddd23: pop    rbx
    0x27ddd24: pop    rbp
    0x27ddd25: jmp    1eac1a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::capacity() const@plt>
    0x27ddd2a: pop    rbx
    0x27ddd2b: pop    rbp
    0x27ddd2c: jmp    1e6eca0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::destroy()@plt>
    */
    xp2::unimplemented(0x27ddd00);
}

// XP2 pending 0x27ddd40
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27ddd40: push   r15
    0x27ddd42: push   r14
    0x27ddd44: push   rbx
    0x27ddd45: sub    rsp,0x10
    0x27ddd49: mov    rbx,rdi
    0x27ddd4c: mov    DWORD PTR [rsp+0xc],esi
    0x27ddd50: add    rbx,0x20
    0x27ddd54: lea    rsi,[rsp+0xc]
    0x27ddd59: mov    rdi,rbx
    0x27ddd5c: call   1f8c030 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27ddd61: mov    r14,rax
    0x27ddd64: mov    rdi,rbx
    0x27ddd67: call   1eeba50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27ddd6c: cmp    r14,rax
    0x27ddd6f: je     27ddd82
    0x27ddd71: mov    r15,QWORD PTR [r14+0x8]
    0x27ddd75: mov    rdi,rbx
    0x27ddd78: mov    rsi,r14
    0x27ddd7b: call   1f9c630 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>*>*)@plt>
    0x27ddd80: jmp    27ddd85
    0x27ddd82: xor    r15d,r15d
    0x27ddd85: mov    rax,r15
    0x27ddd88: add    rsp,0x10
    0x27ddd8c: pop    rbx
    0x27ddd8d: pop    r14
    0x27ddd8f: pop    r15
    0x27ddd91: ret
    */
    xp2::unimplemented(0x27ddd40);
}

// XP2 pending 0x27e08d0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27e08d0: push   r15
    0x27e08d2: push   r14
    0x27e08d4: push   rbx
    0x27e08d5: sub    rsp,0x10
    0x27e08d9: mov    rbx,rdi
    0x27e08dc: call   1f36610 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6152, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27e08e1: lea    r14,[rbx+0x20]
    0x27e08e5: lea    rsi,[rip+0x61b33c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27e08ec: mov    r15,rsp
    0x27e08ef: mov    rdi,r15
    0x27e08f2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27e08f7: lea    rsi,[rsp+0x8]
    0x27e08fc: mov    rdi,r14
    0x27e08ff: mov    rdx,r15
    0x27e0902: call   1f55df0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27e0907: mov    QWORD PTR [rbx+0x48],0x0
    0x27e090f: add    rsp,0x10
    0x27e0913: pop    rbx
    0x27e0914: pop    r14
    0x27e0916: pop    r15
    0x27e0918: ret
    0x27e0919: mov    r14,rax
    0x27e091c: mov    rdi,rbx
    0x27e091f: call   1e21580 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6152, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27e0924: mov    rdi,r14
    0x27e0927: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27e08d0);
}

// XP2 pending 0x27e0930
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27e0930: push   rbx
    0x27e0931: mov    rbx,rdi
    0x27e0934: lea    rdi,[rbx+0x20]
    0x27e0938: call   1f1f790 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27e093d: mov    rdi,rbx
    0x27e0940: pop    rbx
    0x27e0941: jmp    1e21580 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6152, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27e0930);
}

// XP2 pending 0x27e0970
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::destroy() {
    /* XP2 assembly
    0x27e0970: jmp    1f93b30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::clear()@plt>
    */
    xp2::unimplemented(0x27e0970);
}

// XP2 pending 0x27e0980
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::size() const {
    /* XP2 assembly
    0x27e0980: jmp    1f7b5d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6152, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27e0980);
}

// XP2 pending 0x27e0990
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::capacity() const {
    /* XP2 assembly
    0x27e0990: jmp    1f5d840 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6152, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27e0990);
}

// XP2 pending 0x27e09a0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::entry_size() const {
    /* XP2 assembly
    0x27e09a0: mov    eax,0x180
    0x27e09a5: ret
    */
    xp2::unimplemented(0x27e09a0);
}

// XP2 pending 0x27e09b0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::max_allocated() const {
    /* XP2 assembly
    0x27e09b0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27e09b3: ret
    */
    xp2::unimplemented(0x27e09b0);
}

// XP2 pending 0x27e09d0
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>"> && x) {
    /* XP2 assembly
    0x27e09d0: push   r14
    0x27e09d2: push   rbx
    0x27e09d3: push   rax
    0x27e09d4: mov    rbx,rdi
    0x27e09d7: call   1f496f0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6152, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>&&)@plt>
    0x27e09dc: mov    r14,rax
    0x27e09df: test   r14,r14
    0x27e09e2: je     27e0a09
    0x27e09e4: lea    rdi,[rbx+0x20]
    0x27e09e8: lea    rsi,[rbx+0x48]
    0x27e09ec: call   1dffed0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27e09f1: mov    QWORD PTR [rax],r14
    0x27e09f4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27e09f8: lea    eax,[r14+0x1]
    0x27e09fc: mov    DWORD PTR [rbx+0x48],eax
    0x27e09ff: mov    rdi,rbx
    0x27e0a02: call   1fae3a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::UpdateMaxAllocated()@plt>
    0x27e0a07: jmp    27e0a0f
    0x27e0a09: mov    r14d,0xffffffff
    0x27e0a0f: mov    eax,r14d
    0x27e0a12: add    rsp,0x8
    0x27e0a16: pop    rbx
    0x27e0a17: pop    r14
    0x27e0a19: ret
    */
    xp2::unimplemented(0x27e09d0);
}

// XP2 pending 0x27e0a30
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27e0a30: push   r14
    0x27e0a32: push   rbx
    0x27e0a33: push   rax
    0x27e0a34: mov    rbx,rdi
    0x27e0a37: mov    DWORD PTR [rsp+0x4],esi
    0x27e0a3b: add    rbx,0x20
    0x27e0a3f: lea    rsi,[rsp+0x4]
    0x27e0a44: mov    rdi,rbx
    0x27e0a47: call   1e495e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27e0a4c: mov    r14,rax
    0x27e0a4f: mov    rdi,rbx
    0x27e0a52: call   1e481e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27e0a57: cmp    r14,rax
    0x27e0a5a: setne  al
    0x27e0a5d: add    rsp,0x8
    0x27e0a61: pop    rbx
    0x27e0a62: pop    r14
    0x27e0a64: ret
    */
    xp2::unimplemented(0x27e0a30);
}

// XP2 pending 0x27e0a70
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27e0a70: push   rax
    0x27e0a71: mov    DWORD PTR [rsp+0x4],esi
    0x27e0a75: add    rdi,0x20
    0x27e0a79: lea    rsi,[rsp+0x4]
    0x27e0a7e: call   1e57200 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27e0a83: mov    rax,QWORD PTR [rax+0x8]
    0x27e0a87: pop    rcx
    0x27e0a88: ret
    */
    xp2::unimplemented(0x27e0a70);
}

// XP2 pending 0x27e0ae0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::clear() {
    /* XP2 assembly
    0x27e0ae0: push   r15
    0x27e0ae2: push   r14
    0x27e0ae4: push   r12
    0x27e0ae6: push   rbx
    0x27e0ae7: sub    rsp,0x38
    0x27e0aeb: mov    r14,rdi
    0x27e0aee: call   1e0fc30 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6152, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27e0af3: lea    rbx,[r14+0x20]
    0x27e0af7: mov    rdi,rbx
    0x27e0afa: call   1ecb650 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27e0aff: lea    rsi,[rip+0x61b122]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27e0b06: mov    r15,rsp
    0x27e0b09: mov    rdi,r15
    0x27e0b0c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27e0b11: lea    r12,[rsp+0x10]
    0x27e0b16: lea    rsi,[rsp+0x8]
    0x27e0b1b: mov    rdi,r12
    0x27e0b1e: mov    rdx,r15
    0x27e0b21: call   1f55df0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27e0b26: mov    rdi,rbx
    0x27e0b29: mov    rsi,r12
    0x27e0b2c: call   1fb5ac0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27e0b31: lea    rdi,[rsp+0x10]
    0x27e0b36: call   1f1f790 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27e0b3b: mov    QWORD PTR [r14+0x48],0x0
    0x27e0b43: add    rsp,0x38
    0x27e0b47: pop    rbx
    0x27e0b48: pop    r12
    0x27e0b4a: pop    r14
    0x27e0b4c: pop    r15
    0x27e0b4e: ret
    0x27e0b4f: mov    rbx,rax
    0x27e0b52: lea    rdi,[rsp+0x10]
    0x27e0b57: call   1f1f790 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27e0b5c: mov    rdi,rbx
    0x27e0b5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27e0ae0);
}

// XP2 pending 0x27e0d80
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27e0d80: push   rbx
    0x27e0d81: mov    rbx,rdi
    0x27e0d84: call   1f547b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::size() const@plt>
    0x27e0d89: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27e0d8c: jbe    27e0d91
    0x27e0d8e: mov    DWORD PTR [rbx+0x4c],eax
    0x27e0d91: pop    rbx
    0x27e0d92: ret
    */
    xp2::unimplemented(0x27e0d80);
}

// XP2 pending 0x27e17d0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27e17d0: push   rbx
    0x27e17d1: mov    rbx,rdi
    0x27e17d4: call   1e1c350 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::FindAndRemove(unsigned int)@plt>
    0x27e17d9: test   rax,rax
    0x27e17dc: je     27e17ea
    0x27e17de: mov    rdi,rbx
    0x27e17e1: mov    rsi,rax
    0x27e17e4: pop    rbx
    0x27e17e5: jmp    1f94270 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6152, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*)@plt>
    0x27e17ea: pop    rbx
    0x27e17eb: ret
    */
    xp2::unimplemented(0x27e17d0);
}

// XP2 pending 0x27e17f0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27e17f0: push   rbp
    0x27e17f1: push   rbx
    0x27e17f2: push   rax
    0x27e17f3: mov    ebp,esi
    0x27e17f5: mov    rbx,rdi
    0x27e17f8: call   1f547b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::size() const@plt>
    0x27e17fd: test   eax,eax
    0x27e17ff: je     27e1808
    0x27e1801: add    rsp,0x8
    0x27e1805: pop    rbx
    0x27e1806: pop    rbp
    0x27e1807: ret
    0x27e1808: mov    rdi,rbx
    0x27e180b: add    rsp,0x8
    0x27e180f: test   ebp,ebp
    0x27e1811: je     27e181a
    0x27e1813: pop    rbx
    0x27e1814: pop    rbp
    0x27e1815: jmp    1f5d0d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::capacity() const@plt>
    0x27e181a: pop    rbx
    0x27e181b: pop    rbp
    0x27e181c: jmp    1f54bf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::destroy()@plt>
    */
    xp2::unimplemented(0x27e17f0);
}

// XP2 pending 0x27e1830
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27e1830: push   r15
    0x27e1832: push   r14
    0x27e1834: push   rbx
    0x27e1835: sub    rsp,0x10
    0x27e1839: mov    rbx,rdi
    0x27e183c: mov    DWORD PTR [rsp+0xc],esi
    0x27e1840: add    rbx,0x20
    0x27e1844: lea    rsi,[rsp+0xc]
    0x27e1849: mov    rdi,rbx
    0x27e184c: call   1e57200 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27e1851: mov    r14,rax
    0x27e1854: mov    rdi,rbx
    0x27e1857: call   1eee020 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27e185c: cmp    r14,rax
    0x27e185f: je     27e1872
    0x27e1861: mov    r15,QWORD PTR [r14+0x8]
    0x27e1865: mov    rdi,rbx
    0x27e1868: mov    rsi,r14
    0x27e186b: call   1e4f980 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>*>*)@plt>
    0x27e1870: jmp    27e1875
    0x27e1872: xor    r15d,r15d
    0x27e1875: mov    rax,r15
    0x27e1878: add    rsp,0x10
    0x27e187c: pop    rbx
    0x27e187d: pop    r14
    0x27e187f: pop    r15
    0x27e1881: ret
    */
    xp2::unimplemented(0x27e1830);
}

// XP2 pending 0x27decb0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27decb0: push   r15
    0x27decb2: push   r14
    0x27decb4: push   rbx
    0x27decb5: sub    rsp,0x10
    0x27decb9: mov    rbx,rdi
    0x27decbc: call   1ec3dd0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27decc1: lea    r14,[rbx+0x20]
    0x27decc5: lea    rsi,[rip+0x61cf5c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27deccc: mov    r15,rsp
    0x27deccf: mov    rdi,r15
    0x27decd2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27decd7: lea    rsi,[rsp+0x8]
    0x27decdc: mov    rdi,r14
    0x27decdf: mov    rdx,r15
    0x27dece2: call   1ecdf90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27dece7: mov    QWORD PTR [rbx+0x48],0x0
    0x27decef: add    rsp,0x10
    0x27decf3: pop    rbx
    0x27decf4: pop    r14
    0x27decf6: pop    r15
    0x27decf8: ret
    0x27decf9: mov    r14,rax
    0x27decfc: mov    rdi,rbx
    0x27decff: call   1e31180 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27ded04: mov    rdi,r14
    0x27ded07: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27decb0);
}

// XP2 pending 0x27ded10
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27ded10: push   rbx
    0x27ded11: mov    rbx,rdi
    0x27ded14: lea    rdi,[rbx+0x20]
    0x27ded18: call   1e196d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27ded1d: mov    rdi,rbx
    0x27ded20: pop    rbx
    0x27ded21: jmp    1e31180 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27ded10);
}

// XP2 pending 0x27ded50
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::destroy() {
    /* XP2 assembly
    0x27ded50: jmp    1ea7f50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::clear()@plt>
    */
    xp2::unimplemented(0x27ded50);
}

// XP2 pending 0x27ded60
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::size() const {
    /* XP2 assembly
    0x27ded60: jmp    1e319c0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27ded60);
}

// XP2 pending 0x27ded70
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::capacity() const {
    /* XP2 assembly
    0x27ded70: jmp    1f621a0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27ded70);
}

// XP2 pending 0x27ded80
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::entry_size() const {
    /* XP2 assembly
    0x27ded80: mov    eax,0x30
    0x27ded85: ret
    */
    xp2::unimplemented(0x27ded80);
}

// XP2 pending 0x27ded90
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::max_allocated() const {
    /* XP2 assembly
    0x27ded90: mov    eax,DWORD PTR [rdi+0x4c]
    0x27ded93: ret
    */
    xp2::unimplemented(0x27ded90);
}

// XP2 pending 0x27deda0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::Alloc() {
    /* XP2 assembly
    0x27deda0: push   r14
    0x27deda2: push   rbx
    0x27deda3: push   rax
    0x27deda4: mov    rbx,rdi
    0x27deda7: call   1ef1390 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27dedac: mov    r14,rax
    0x27dedaf: test   r14,r14
    0x27dedb2: je     27dedd9
    0x27dedb4: lea    rdi,[rbx+0x20]
    0x27dedb8: lea    rsi,[rbx+0x48]
    0x27dedbc: call   1ec4ed0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27dedc1: mov    QWORD PTR [rax],r14
    0x27dedc4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27dedc8: lea    eax,[r14+0x1]
    0x27dedcc: mov    DWORD PTR [rbx+0x48],eax
    0x27dedcf: mov    rdi,rbx
    0x27dedd2: call   1e408b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::UpdateMaxAllocated()@plt>
    0x27dedd7: jmp    27deddf
    0x27dedd9: mov    r14d,0xffffffff
    0x27deddf: mov    eax,r14d
    0x27dede2: add    rsp,0x8
    0x27dede6: pop    rbx
    0x27dede7: pop    r14
    0x27dede9: ret
    */
    xp2::unimplemented(0x27deda0);
}

// XP2 pending 0x27dedf0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27dedf0: push   rax
    0x27dedf1: mov    DWORD PTR [rsp+0x4],esi
    0x27dedf5: add    rdi,0x20
    0x27dedf9: lea    rsi,[rsp+0x4]
    0x27dedfe: call   1edc4a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27dee03: mov    rax,QWORD PTR [rax+0x8]
    0x27dee07: pop    rcx
    0x27dee08: ret
    */
    xp2::unimplemented(0x27dedf0);
}

// XP2 pending 0x27dee10
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27dee10: push   r14
    0x27dee12: push   rbx
    0x27dee13: push   rax
    0x27dee14: mov    rbx,rdi
    0x27dee17: mov    DWORD PTR [rsp+0x4],esi
    0x27dee1b: add    rbx,0x20
    0x27dee1f: lea    rsi,[rsp+0x4]
    0x27dee24: mov    rdi,rbx
    0x27dee27: call   1e85550 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27dee2c: mov    r14,rax
    0x27dee2f: mov    rdi,rbx
    0x27dee32: call   1e853c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27dee37: cmp    r14,rax
    0x27dee3a: setne  al
    0x27dee3d: add    rsp,0x8
    0x27dee41: pop    rbx
    0x27dee42: pop    r14
    0x27dee44: ret
    */
    xp2::unimplemented(0x27dee10);
}

// XP2 pending 0x27deea0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::clear() {
    /* XP2 assembly
    0x27deea0: push   r15
    0x27deea2: push   r14
    0x27deea4: push   r12
    0x27deea6: push   rbx
    0x27deea7: sub    rsp,0x38
    0x27deeab: mov    r14,rdi
    0x27deeae: call   1e38e80 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27deeb3: lea    rbx,[r14+0x20]
    0x27deeb7: mov    rdi,rbx
    0x27deeba: call   1ede990 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27deebf: lea    rsi,[rip+0x61cd62]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27deec6: mov    r15,rsp
    0x27deec9: mov    rdi,r15
    0x27deecc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27deed1: lea    r12,[rsp+0x10]
    0x27deed6: lea    rsi,[rsp+0x8]
    0x27deedb: mov    rdi,r12
    0x27deede: mov    rdx,r15
    0x27deee1: call   1ecdf90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27deee6: mov    rdi,rbx
    0x27deee9: mov    rsi,r12
    0x27deeec: call   1f3bd10 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27deef1: lea    rdi,[rsp+0x10]
    0x27deef6: call   1e196d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27deefb: mov    QWORD PTR [r14+0x48],0x0
    0x27def03: add    rsp,0x38
    0x27def07: pop    rbx
    0x27def08: pop    r12
    0x27def0a: pop    r14
    0x27def0c: pop    r15
    0x27def0e: ret
    0x27def0f: mov    rbx,rax
    0x27def12: lea    rdi,[rsp+0x10]
    0x27def17: call   1e196d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27def1c: mov    rdi,rbx
    0x27def1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27deea0);
}

// XP2 pending 0x27df130
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27df130: push   rbx
    0x27df131: mov    rbx,rdi
    0x27df134: call   1f13440 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::size() const@plt>
    0x27df139: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27df13c: jbe    27df141
    0x27df13e: mov    DWORD PTR [rbx+0x4c],eax
    0x27df141: pop    rbx
    0x27df142: ret
    */
    xp2::unimplemented(0x27df130);
}

// XP2 pending 0x27dfa80
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27dfa80: push   rbx
    0x27dfa81: mov    rbx,rdi
    0x27dfa84: call   1f55e30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::FindAndRemove(unsigned int)@plt>
    0x27dfa89: test   rax,rax
    0x27dfa8c: je     27dfa9a
    0x27dfa8e: mov    rdi,rbx
    0x27dfa91: mov    rsi,rax
    0x27dfa94: pop    rbx
    0x27dfa95: jmp    1e0fa40 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*)@plt>
    0x27dfa9a: pop    rbx
    0x27dfa9b: ret
    */
    xp2::unimplemented(0x27dfa80);
}

// XP2 pending 0x27dfaa0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27dfaa0: push   rbp
    0x27dfaa1: push   rbx
    0x27dfaa2: push   rax
    0x27dfaa3: mov    ebp,esi
    0x27dfaa5: mov    rbx,rdi
    0x27dfaa8: call   1f13440 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::size() const@plt>
    0x27dfaad: test   eax,eax
    0x27dfaaf: je     27dfab8
    0x27dfab1: add    rsp,0x8
    0x27dfab5: pop    rbx
    0x27dfab6: pop    rbp
    0x27dfab7: ret
    0x27dfab8: mov    rdi,rbx
    0x27dfabb: add    rsp,0x8
    0x27dfabf: test   ebp,ebp
    0x27dfac1: je     27dfaca
    0x27dfac3: pop    rbx
    0x27dfac4: pop    rbp
    0x27dfac5: jmp    1eca840 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::capacity() const@plt>
    0x27dfaca: pop    rbx
    0x27dfacb: pop    rbp
    0x27dfacc: jmp    1f46320 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::destroy()@plt>
    */
    xp2::unimplemented(0x27dfaa0);
}

// XP2 pending 0x27dfae0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27dfae0: push   r15
    0x27dfae2: push   r14
    0x27dfae4: push   rbx
    0x27dfae5: sub    rsp,0x10
    0x27dfae9: mov    rbx,rdi
    0x27dfaec: mov    DWORD PTR [rsp+0xc],esi
    0x27dfaf0: add    rbx,0x20
    0x27dfaf4: lea    rsi,[rsp+0xc]
    0x27dfaf9: mov    rdi,rbx
    0x27dfafc: call   1edc4a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27dfb01: mov    r14,rax
    0x27dfb04: mov    rdi,rbx
    0x27dfb07: call   1f15e10 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27dfb0c: cmp    r14,rax
    0x27dfb0f: je     27dfb22
    0x27dfb11: mov    r15,QWORD PTR [r14+0x8]
    0x27dfb15: mov    rdi,rbx
    0x27dfb18: mov    rsi,r14
    0x27dfb1b: call   1e0a440 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>*>*)@plt>
    0x27dfb20: jmp    27dfb25
    0x27dfb22: xor    r15d,r15d
    0x27dfb25: mov    rax,r15
    0x27dfb28: add    rsp,0x10
    0x27dfb2c: pop    rbx
    0x27dfb2d: pop    r14
    0x27dfb2f: pop    r15
    0x27dfb31: ret
    */
    xp2::unimplemented(0x27dfae0);
}

// XP2 pending 0x27e64d0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27e64d0: push   r15
    0x27e64d2: push   r14
    0x27e64d4: push   rbx
    0x27e64d5: sub    rsp,0x10
    0x27e64d9: mov    rbx,rdi
    0x27e64dc: call   1f975e0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27e64e1: lea    r14,[rbx+0x20]
    0x27e64e5: lea    rsi,[rip+0x61573c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27e64ec: mov    r15,rsp
    0x27e64ef: mov    rdi,r15
    0x27e64f2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27e64f7: lea    rsi,[rsp+0x8]
    0x27e64fc: mov    rdi,r14
    0x27e64ff: mov    rdx,r15
    0x27e6502: call   1fb7470 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27e6507: mov    QWORD PTR [rbx+0x48],0x0
    0x27e650f: add    rsp,0x10
    0x27e6513: pop    rbx
    0x27e6514: pop    r14
    0x27e6516: pop    r15
    0x27e6518: ret
    0x27e6519: mov    r14,rax
    0x27e651c: mov    rdi,rbx
    0x27e651f: call   1f9bb30 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27e6524: mov    rdi,r14
    0x27e6527: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27e64d0);
}

// XP2 pending 0x27e6530
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27e6530: push   rbx
    0x27e6531: mov    rbx,rdi
    0x27e6534: lea    rdi,[rbx+0x20]
    0x27e6538: call   1e50ac0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27e653d: mov    rdi,rbx
    0x27e6540: pop    rbx
    0x27e6541: jmp    1f9bb30 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27e6530);
}

// XP2 pending 0x27e6570
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::destroy() {
    /* XP2 assembly
    0x27e6570: jmp    1ebc370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::clear()@plt>
    */
    xp2::unimplemented(0x27e6570);
}

// XP2 pending 0x27e6580
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::size() const {
    /* XP2 assembly
    0x27e6580: jmp    1e50460 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27e6580);
}

// XP2 pending 0x27e6590
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::capacity() const {
    /* XP2 assembly
    0x27e6590: jmp    1f07f00 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27e6590);
}

// XP2 pending 0x27e65a0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::entry_size() const {
    /* XP2 assembly
    0x27e65a0: mov    eax,0xa8
    0x27e65a5: ret
    */
    xp2::unimplemented(0x27e65a0);
}

// XP2 pending 0x27e65b0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::max_allocated() const {
    /* XP2 assembly
    0x27e65b0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27e65b3: ret
    */
    xp2::unimplemented(0x27e65b0);
}

// XP2 pending 0x27e65c0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::Alloc() {
    /* XP2 assembly
    0x27e65c0: push   r14
    0x27e65c2: push   rbx
    0x27e65c3: push   rax
    0x27e65c4: mov    rbx,rdi
    0x27e65c7: call   1e76c80 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27e65cc: mov    r14,rax
    0x27e65cf: test   r14,r14
    0x27e65d2: je     27e65f9
    0x27e65d4: lea    rdi,[rbx+0x20]
    0x27e65d8: lea    rsi,[rbx+0x48]
    0x27e65dc: call   1f986a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27e65e1: mov    QWORD PTR [rax],r14
    0x27e65e4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27e65e8: lea    eax,[r14+0x1]
    0x27e65ec: mov    DWORD PTR [rbx+0x48],eax
    0x27e65ef: mov    rdi,rbx
    0x27e65f2: call   1e25920 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::UpdateMaxAllocated()@plt>
    0x27e65f7: jmp    27e65ff
    0x27e65f9: mov    r14d,0xffffffff
    0x27e65ff: mov    eax,r14d
    0x27e6602: add    rsp,0x8
    0x27e6606: pop    rbx
    0x27e6607: pop    r14
    0x27e6609: ret
    */
    xp2::unimplemented(0x27e65c0);
}

// XP2 pending 0x27e6610
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27e6610: push   rax
    0x27e6611: mov    DWORD PTR [rsp+0x4],esi
    0x27e6615: add    rdi,0x20
    0x27e6619: lea    rsi,[rsp+0x4]
    0x27e661e: call   1f951e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27e6623: mov    rax,QWORD PTR [rax+0x8]
    0x27e6627: pop    rcx
    0x27e6628: ret
    */
    xp2::unimplemented(0x27e6610);
}

// XP2 pending 0x27e6630
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27e6630: push   r14
    0x27e6632: push   rbx
    0x27e6633: push   rax
    0x27e6634: mov    rbx,rdi
    0x27e6637: mov    DWORD PTR [rsp+0x4],esi
    0x27e663b: add    rbx,0x20
    0x27e663f: lea    rsi,[rsp+0x4]
    0x27e6644: mov    rdi,rbx
    0x27e6647: call   1eb45f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27e664c: mov    r14,rax
    0x27e664f: mov    rdi,rbx
    0x27e6652: call   1e857a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27e6657: cmp    r14,rax
    0x27e665a: setne  al
    0x27e665d: add    rsp,0x8
    0x27e6661: pop    rbx
    0x27e6662: pop    r14
    0x27e6664: ret
    */
    xp2::unimplemented(0x27e6630);
}

// XP2 pending 0x27e66c0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::clear() {
    /* XP2 assembly
    0x27e66c0: push   r15
    0x27e66c2: push   r14
    0x27e66c4: push   r12
    0x27e66c6: push   rbx
    0x27e66c7: sub    rsp,0x38
    0x27e66cb: mov    r14,rdi
    0x27e66ce: call   1f94d00 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27e66d3: lea    rbx,[r14+0x20]
    0x27e66d7: mov    rdi,rbx
    0x27e66da: call   1f9fd90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27e66df: lea    rsi,[rip+0x615542]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27e66e6: mov    r15,rsp
    0x27e66e9: mov    rdi,r15
    0x27e66ec: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27e66f1: lea    r12,[rsp+0x10]
    0x27e66f6: lea    rsi,[rsp+0x8]
    0x27e66fb: mov    rdi,r12
    0x27e66fe: mov    rdx,r15
    0x27e6701: call   1fb7470 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27e6706: mov    rdi,rbx
    0x27e6709: mov    rsi,r12
    0x27e670c: call   1e22890 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27e6711: lea    rdi,[rsp+0x10]
    0x27e6716: call   1e50ac0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27e671b: mov    QWORD PTR [r14+0x48],0x0
    0x27e6723: add    rsp,0x38
    0x27e6727: pop    rbx
    0x27e6728: pop    r12
    0x27e672a: pop    r14
    0x27e672c: pop    r15
    0x27e672e: ret
    0x27e672f: mov    rbx,rax
    0x27e6732: lea    rdi,[rsp+0x10]
    0x27e6737: call   1e50ac0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27e673c: mov    rdi,rbx
    0x27e673f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27e66c0);
}

// XP2 pending 0x27e6950
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27e6950: push   rbx
    0x27e6951: mov    rbx,rdi
    0x27e6954: call   1e63480 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::size() const@plt>
    0x27e6959: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27e695c: jbe    27e6961
    0x27e695e: mov    DWORD PTR [rbx+0x4c],eax
    0x27e6961: pop    rbx
    0x27e6962: ret
    */
    xp2::unimplemented(0x27e6950);
}

// XP2 pending 0x27e72f0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27e72f0: push   rbx
    0x27e72f1: mov    rbx,rdi
    0x27e72f4: call   1f37710 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::FindAndRemove(unsigned int)@plt>
    0x27e72f9: test   rax,rax
    0x27e72fc: je     27e730a
    0x27e72fe: mov    rdi,rbx
    0x27e7301: mov    rsi,rax
    0x27e7304: pop    rbx
    0x27e7305: jmp    1f0d770 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*)@plt>
    0x27e730a: pop    rbx
    0x27e730b: ret
    */
    xp2::unimplemented(0x27e72f0);
}

// XP2 pending 0x27e7310
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27e7310: push   rbp
    0x27e7311: push   rbx
    0x27e7312: push   rax
    0x27e7313: mov    ebp,esi
    0x27e7315: mov    rbx,rdi
    0x27e7318: call   1e63480 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::size() const@plt>
    0x27e731d: test   eax,eax
    0x27e731f: je     27e7328
    0x27e7321: add    rsp,0x8
    0x27e7325: pop    rbx
    0x27e7326: pop    rbp
    0x27e7327: ret
    0x27e7328: mov    rdi,rbx
    0x27e732b: add    rsp,0x8
    0x27e732f: test   ebp,ebp
    0x27e7331: je     27e733a
    0x27e7333: pop    rbx
    0x27e7334: pop    rbp
    0x27e7335: jmp    1ebf810 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::capacity() const@plt>
    0x27e733a: pop    rbx
    0x27e733b: pop    rbp
    0x27e733c: jmp    1e1df50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::destroy()@plt>
    */
    xp2::unimplemented(0x27e7310);
}

// XP2 pending 0x27e7350
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27e7350: push   r15
    0x27e7352: push   r14
    0x27e7354: push   rbx
    0x27e7355: sub    rsp,0x10
    0x27e7359: mov    rbx,rdi
    0x27e735c: mov    DWORD PTR [rsp+0xc],esi
    0x27e7360: add    rbx,0x20
    0x27e7364: lea    rsi,[rsp+0xc]
    0x27e7369: mov    rdi,rbx
    0x27e736c: call   1f951e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27e7371: mov    r14,rax
    0x27e7374: mov    rdi,rbx
    0x27e7377: call   1e3d810 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27e737c: cmp    r14,rax
    0x27e737f: je     27e7392
    0x27e7381: mov    r15,QWORD PTR [r14+0x8]
    0x27e7385: mov    rdi,rbx
    0x27e7388: mov    rsi,r14
    0x27e738b: call   1e4f460 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>*>*)@plt>
    0x27e7390: jmp    27e7395
    0x27e7392: xor    r15d,r15d
    0x27e7395: mov    rax,r15
    0x27e7398: add    rsp,0x10
    0x27e739c: pop    rbx
    0x27e739d: pop    r14
    0x27e739f: pop    r15
    0x27e73a1: ret
    */
    xp2::unimplemented(0x27e7350);
}

// XP2 pending 0x27e8db0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27e8db0: push   r15
    0x27e8db2: push   r14
    0x27e8db4: push   rbx
    0x27e8db5: sub    rsp,0x10
    0x27e8db9: mov    rbx,rdi
    0x27e8dbc: call   1e15560 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4232, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27e8dc1: lea    r14,[rbx+0x20]
    0x27e8dc5: lea    rsi,[rip+0x612e5c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27e8dcc: mov    r15,rsp
    0x27e8dcf: mov    rdi,r15
    0x27e8dd2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27e8dd7: lea    rsi,[rsp+0x8]
    0x27e8ddc: mov    rdi,r14
    0x27e8ddf: mov    rdx,r15
    0x27e8de2: call   1ea7b20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27e8de7: mov    QWORD PTR [rbx+0x48],0x0
    0x27e8def: add    rsp,0x10
    0x27e8df3: pop    rbx
    0x27e8df4: pop    r14
    0x27e8df6: pop    r15
    0x27e8df8: ret
    0x27e8df9: mov    r14,rax
    0x27e8dfc: mov    rdi,rbx
    0x27e8dff: call   1e8a900 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4232, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27e8e04: mov    rdi,r14
    0x27e8e07: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27e8db0);
}

// XP2 pending 0x27e8e10
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27e8e10: push   rbx
    0x27e8e11: mov    rbx,rdi
    0x27e8e14: lea    rdi,[rbx+0x20]
    0x27e8e18: call   1ef3950 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27e8e1d: mov    rdi,rbx
    0x27e8e20: pop    rbx
    0x27e8e21: jmp    1e8a900 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4232, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27e8e10);
}

// XP2 pending 0x27e8e50
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::destroy() {
    /* XP2 assembly
    0x27e8e50: jmp    1f89f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::clear()@plt>
    */
    xp2::unimplemented(0x27e8e50);
}

// XP2 pending 0x27e8e60
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::size() const {
    /* XP2 assembly
    0x27e8e60: jmp    1f108e0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4232, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27e8e60);
}

// XP2 pending 0x27e8e70
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::capacity() const {
    /* XP2 assembly
    0x27e8e70: jmp    1f26140 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4232, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27e8e70);
}

// XP2 pending 0x27e8e80
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::entry_size() const {
    /* XP2 assembly
    0x27e8e80: mov    eax,0x108
    0x27e8e85: ret
    */
    xp2::unimplemented(0x27e8e80);
}

// XP2 pending 0x27e8e90
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::max_allocated() const {
    /* XP2 assembly
    0x27e8e90: mov    eax,DWORD PTR [rdi+0x4c]
    0x27e8e93: ret
    */
    xp2::unimplemented(0x27e8e90);
}

// XP2 pending 0x27e8ea0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::Alloc() {
    /* XP2 assembly
    0x27e8ea0: push   r14
    0x27e8ea2: push   rbx
    0x27e8ea3: push   rax
    0x27e8ea4: mov    rbx,rdi
    0x27e8ea7: call   1f6c250 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4232, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27e8eac: mov    r14,rax
    0x27e8eaf: test   r14,r14
    0x27e8eb2: je     27e8ed9
    0x27e8eb4: lea    rdi,[rbx+0x20]
    0x27e8eb8: lea    rsi,[rbx+0x48]
    0x27e8ebc: call   1f6b8e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27e8ec1: mov    QWORD PTR [rax],r14
    0x27e8ec4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27e8ec8: lea    eax,[r14+0x1]
    0x27e8ecc: mov    DWORD PTR [rbx+0x48],eax
    0x27e8ecf: mov    rdi,rbx
    0x27e8ed2: call   1e378e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::UpdateMaxAllocated()@plt>
    0x27e8ed7: jmp    27e8edf
    0x27e8ed9: mov    r14d,0xffffffff
    0x27e8edf: mov    eax,r14d
    0x27e8ee2: add    rsp,0x8
    0x27e8ee6: pop    rbx
    0x27e8ee7: pop    r14
    0x27e8ee9: ret
    */
    xp2::unimplemented(0x27e8ea0);
}

// XP2 pending 0x27e8ef0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27e8ef0: push   rax
    0x27e8ef1: mov    DWORD PTR [rsp+0x4],esi
    0x27e8ef5: add    rdi,0x20
    0x27e8ef9: lea    rsi,[rsp+0x4]
    0x27e8efe: call   1f175c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27e8f03: mov    rax,QWORD PTR [rax+0x8]
    0x27e8f07: pop    rcx
    0x27e8f08: ret
    */
    xp2::unimplemented(0x27e8ef0);
}

// XP2 pending 0x27e8f10
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27e8f10: push   r14
    0x27e8f12: push   rbx
    0x27e8f13: push   rax
    0x27e8f14: mov    rbx,rdi
    0x27e8f17: mov    DWORD PTR [rsp+0x4],esi
    0x27e8f1b: add    rbx,0x20
    0x27e8f1f: lea    rsi,[rsp+0x4]
    0x27e8f24: mov    rdi,rbx
    0x27e8f27: call   1e0b410 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27e8f2c: mov    r14,rax
    0x27e8f2f: mov    rdi,rbx
    0x27e8f32: call   1e1e4f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27e8f37: cmp    r14,rax
    0x27e8f3a: setne  al
    0x27e8f3d: add    rsp,0x8
    0x27e8f41: pop    rbx
    0x27e8f42: pop    r14
    0x27e8f44: ret
    */
    xp2::unimplemented(0x27e8f10);
}

// XP2 pending 0x27e8fa0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::clear() {
    /* XP2 assembly
    0x27e8fa0: push   r15
    0x27e8fa2: push   r14
    0x27e8fa4: push   r12
    0x27e8fa6: push   rbx
    0x27e8fa7: sub    rsp,0x38
    0x27e8fab: mov    r14,rdi
    0x27e8fae: call   1f0f9a0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4232, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27e8fb3: lea    rbx,[r14+0x20]
    0x27e8fb7: mov    rdi,rbx
    0x27e8fba: call   1edd930 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27e8fbf: lea    rsi,[rip+0x612c62]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27e8fc6: mov    r15,rsp
    0x27e8fc9: mov    rdi,r15
    0x27e8fcc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27e8fd1: lea    r12,[rsp+0x10]
    0x27e8fd6: lea    rsi,[rsp+0x8]
    0x27e8fdb: mov    rdi,r12
    0x27e8fde: mov    rdx,r15
    0x27e8fe1: call   1ea7b20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27e8fe6: mov    rdi,rbx
    0x27e8fe9: mov    rsi,r12
    0x27e8fec: call   1f696c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27e8ff1: lea    rdi,[rsp+0x10]
    0x27e8ff6: call   1ef3950 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27e8ffb: mov    QWORD PTR [r14+0x48],0x0
    0x27e9003: add    rsp,0x38
    0x27e9007: pop    rbx
    0x27e9008: pop    r12
    0x27e900a: pop    r14
    0x27e900c: pop    r15
    0x27e900e: ret
    0x27e900f: mov    rbx,rax
    0x27e9012: lea    rdi,[rsp+0x10]
    0x27e9017: call   1ef3950 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27e901c: mov    rdi,rbx
    0x27e901f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27e8fa0);
}

// XP2 pending 0x27e9230
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27e9230: push   rbx
    0x27e9231: mov    rbx,rdi
    0x27e9234: call   1e892f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::size() const@plt>
    0x27e9239: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27e923c: jbe    27e9241
    0x27e923e: mov    DWORD PTR [rbx+0x4c],eax
    0x27e9241: pop    rbx
    0x27e9242: ret
    */
    xp2::unimplemented(0x27e9230);
}

// XP2 pending 0x27e9b80
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27e9b80: push   rbx
    0x27e9b81: mov    rbx,rdi
    0x27e9b84: call   1f11ef0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::FindAndRemove(unsigned int)@plt>
    0x27e9b89: test   rax,rax
    0x27e9b8c: je     27e9b9a
    0x27e9b8e: mov    rdi,rbx
    0x27e9b91: mov    rsi,rax
    0x27e9b94: pop    rbx
    0x27e9b95: jmp    1e53d10 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4232, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*)@plt>
    0x27e9b9a: pop    rbx
    0x27e9b9b: ret
    */
    xp2::unimplemented(0x27e9b80);
}

// XP2 pending 0x27e9ba0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27e9ba0: push   rbp
    0x27e9ba1: push   rbx
    0x27e9ba2: push   rax
    0x27e9ba3: mov    ebp,esi
    0x27e9ba5: mov    rbx,rdi
    0x27e9ba8: call   1e892f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::size() const@plt>
    0x27e9bad: test   eax,eax
    0x27e9baf: je     27e9bb8
    0x27e9bb1: add    rsp,0x8
    0x27e9bb5: pop    rbx
    0x27e9bb6: pop    rbp
    0x27e9bb7: ret
    0x27e9bb8: mov    rdi,rbx
    0x27e9bbb: add    rsp,0x8
    0x27e9bbf: test   ebp,ebp
    0x27e9bc1: je     27e9bca
    0x27e9bc3: pop    rbx
    0x27e9bc4: pop    rbp
    0x27e9bc5: jmp    1fb3150 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::capacity() const@plt>
    0x27e9bca: pop    rbx
    0x27e9bcb: pop    rbp
    0x27e9bcc: jmp    1f5d800 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::destroy()@plt>
    */
    xp2::unimplemented(0x27e9ba0);
}

// XP2 pending 0x27e9be0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27e9be0: push   r15
    0x27e9be2: push   r14
    0x27e9be4: push   rbx
    0x27e9be5: sub    rsp,0x10
    0x27e9be9: mov    rbx,rdi
    0x27e9bec: mov    DWORD PTR [rsp+0xc],esi
    0x27e9bf0: add    rbx,0x20
    0x27e9bf4: lea    rsi,[rsp+0xc]
    0x27e9bf9: mov    rdi,rbx
    0x27e9bfc: call   1f175c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27e9c01: mov    r14,rax
    0x27e9c04: mov    rdi,rbx
    0x27e9c07: call   1ed2490 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27e9c0c: cmp    r14,rax
    0x27e9c0f: je     27e9c22
    0x27e9c11: mov    r15,QWORD PTR [r14+0x8]
    0x27e9c15: mov    rdi,rbx
    0x27e9c18: mov    rsi,r14
    0x27e9c1b: call   1f41ac0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>*>*)@plt>
    0x27e9c20: jmp    27e9c25
    0x27e9c22: xor    r15d,r15d
    0x27e9c25: mov    rax,r15
    0x27e9c28: add    rsp,0x10
    0x27e9c2c: pop    rbx
    0x27e9c2d: pop    r14
    0x27e9c2f: pop    r15
    0x27e9c31: ret
    */
    xp2::unimplemented(0x27e9be0);
}

// XP2 pending 0x27eada0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27eada0: push   r15
    0x27eada2: push   r14
    0x27eada4: push   rbx
    0x27eada5: sub    rsp,0x10
    0x27eada9: mov    rbx,rdi
    0x27eadac: call   1f3c400 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27eadb1: lea    r14,[rbx+0x20]
    0x27eadb5: lea    rsi,[rip+0x610e6c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27eadbc: mov    r15,rsp
    0x27eadbf: mov    rdi,r15
    0x27eadc2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27eadc7: lea    rsi,[rsp+0x8]
    0x27eadcc: mov    rdi,r14
    0x27eadcf: mov    rdx,r15
    0x27eadd2: call   1ec1500 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27eadd7: mov    QWORD PTR [rbx+0x48],0x0
    0x27eaddf: add    rsp,0x10
    0x27eade3: pop    rbx
    0x27eade4: pop    r14
    0x27eade6: pop    r15
    0x27eade8: ret
    0x27eade9: mov    r14,rax
    0x27eadec: mov    rdi,rbx
    0x27eadef: call   1fb07f0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27eadf4: mov    rdi,r14
    0x27eadf7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27eada0);
}

// XP2 pending 0x27eae00
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27eae00: push   rbx
    0x27eae01: mov    rbx,rdi
    0x27eae04: lea    rdi,[rbx+0x20]
    0x27eae08: call   1fb3720 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27eae0d: mov    rdi,rbx
    0x27eae10: pop    rbx
    0x27eae11: jmp    1fb07f0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27eae00);
}

// XP2 pending 0x27eae40
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::destroy() {
    /* XP2 assembly
    0x27eae40: jmp    1faf370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::clear()@plt>
    */
    xp2::unimplemented(0x27eae40);
}

// XP2 pending 0x27eae50
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::size() const {
    /* XP2 assembly
    0x27eae50: jmp    1f21d00 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27eae50);
}

// XP2 pending 0x27eae60
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::capacity() const {
    /* XP2 assembly
    0x27eae60: jmp    1fa77d0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27eae60);
}

// XP2 pending 0x27eae70
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::entry_size() const {
    /* XP2 assembly
    0x27eae70: mov    eax,0xa8
    0x27eae75: ret
    */
    xp2::unimplemented(0x27eae70);
}

// XP2 pending 0x27eae80
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::max_allocated() const {
    /* XP2 assembly
    0x27eae80: mov    eax,DWORD PTR [rdi+0x4c]
    0x27eae83: ret
    */
    xp2::unimplemented(0x27eae80);
}

// XP2 pending 0x27eaea0
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>"> && x) {
    /* XP2 assembly
    0x27eaea0: push   r14
    0x27eaea2: push   rbx
    0x27eaea3: push   rax
    0x27eaea4: mov    rbx,rdi
    0x27eaea7: call   1fa5db0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>&&)@plt>
    0x27eaeac: mov    r14,rax
    0x27eaeaf: test   r14,r14
    0x27eaeb2: je     27eaed9
    0x27eaeb4: lea    rdi,[rbx+0x20]
    0x27eaeb8: lea    rsi,[rbx+0x48]
    0x27eaebc: call   1e54cc0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27eaec1: mov    QWORD PTR [rax],r14
    0x27eaec4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27eaec8: lea    eax,[r14+0x1]
    0x27eaecc: mov    DWORD PTR [rbx+0x48],eax
    0x27eaecf: mov    rdi,rbx
    0x27eaed2: call   1e60760 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::UpdateMaxAllocated()@plt>
    0x27eaed7: jmp    27eaedf
    0x27eaed9: mov    r14d,0xffffffff
    0x27eaedf: mov    eax,r14d
    0x27eaee2: add    rsp,0x8
    0x27eaee6: pop    rbx
    0x27eaee7: pop    r14
    0x27eaee9: ret
    */
    xp2::unimplemented(0x27eaea0);
}

// XP2 pending 0x27eaf20
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27eaf20: push   r14
    0x27eaf22: push   rbx
    0x27eaf23: push   rax
    0x27eaf24: mov    rbx,rdi
    0x27eaf27: mov    DWORD PTR [rsp+0x4],esi
    0x27eaf2b: add    rbx,0x20
    0x27eaf2f: lea    rsi,[rsp+0x4]
    0x27eaf34: mov    rdi,rbx
    0x27eaf37: call   1f147d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27eaf3c: mov    r14,rax
    0x27eaf3f: mov    rdi,rbx
    0x27eaf42: call   1e291c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27eaf47: cmp    r14,rax
    0x27eaf4a: setne  al
    0x27eaf4d: add    rsp,0x8
    0x27eaf51: pop    rbx
    0x27eaf52: pop    r14
    0x27eaf54: ret
    */
    xp2::unimplemented(0x27eaf20);
}

// XP2 pending 0x27eaf60
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27eaf60: push   rax
    0x27eaf61: mov    DWORD PTR [rsp+0x4],esi
    0x27eaf65: add    rdi,0x20
    0x27eaf69: lea    rsi,[rsp+0x4]
    0x27eaf6e: call   1f717f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27eaf73: mov    rax,QWORD PTR [rax+0x8]
    0x27eaf77: pop    rcx
    0x27eaf78: ret
    */
    xp2::unimplemented(0x27eaf60);
}

// XP2 pending 0x27eafd0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::clear() {
    /* XP2 assembly
    0x27eafd0: push   r15
    0x27eafd2: push   r14
    0x27eafd4: push   r12
    0x27eafd6: push   rbx
    0x27eafd7: sub    rsp,0x38
    0x27eafdb: mov    r14,rdi
    0x27eafde: call   1f59130 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27eafe3: lea    rbx,[r14+0x20]
    0x27eafe7: mov    rdi,rbx
    0x27eafea: call   1f6ae40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27eafef: lea    rsi,[rip+0x610c32]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27eaff6: mov    r15,rsp
    0x27eaff9: mov    rdi,r15
    0x27eaffc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27eb001: lea    r12,[rsp+0x10]
    0x27eb006: lea    rsi,[rsp+0x8]
    0x27eb00b: mov    rdi,r12
    0x27eb00e: mov    rdx,r15
    0x27eb011: call   1ec1500 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27eb016: mov    rdi,rbx
    0x27eb019: mov    rsi,r12
    0x27eb01c: call   1e5c040 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27eb021: lea    rdi,[rsp+0x10]
    0x27eb026: call   1fb3720 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27eb02b: mov    QWORD PTR [r14+0x48],0x0
    0x27eb033: add    rsp,0x38
    0x27eb037: pop    rbx
    0x27eb038: pop    r12
    0x27eb03a: pop    r14
    0x27eb03c: pop    r15
    0x27eb03e: ret
    0x27eb03f: mov    rbx,rax
    0x27eb042: lea    rdi,[rsp+0x10]
    0x27eb047: call   1fb3720 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27eb04c: mov    rdi,rbx
    0x27eb04f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27eafd0);
}

// XP2 pending 0x27eb270
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27eb270: push   rbx
    0x27eb271: mov    rbx,rdi
    0x27eb274: call   1e9cf40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::size() const@plt>
    0x27eb279: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27eb27c: jbe    27eb281
    0x27eb27e: mov    DWORD PTR [rbx+0x4c],eax
    0x27eb281: pop    rbx
    0x27eb282: ret
    */
    xp2::unimplemented(0x27eb270);
}

// XP2 pending 0x27ebd00
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27ebd00: push   rbx
    0x27ebd01: mov    rbx,rdi
    0x27ebd04: call   1efda30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::FindAndRemove(unsigned int)@plt>
    0x27ebd09: test   rax,rax
    0x27ebd0c: je     27ebd1a
    0x27ebd0e: mov    rdi,rbx
    0x27ebd11: mov    rsi,rax
    0x27ebd14: pop    rbx
    0x27ebd15: jmp    1e99030 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*)@plt>
    0x27ebd1a: pop    rbx
    0x27ebd1b: ret
    */
    xp2::unimplemented(0x27ebd00);
}

// XP2 pending 0x27ebd20
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27ebd20: push   rbp
    0x27ebd21: push   rbx
    0x27ebd22: push   rax
    0x27ebd23: mov    ebp,esi
    0x27ebd25: mov    rbx,rdi
    0x27ebd28: call   1e9cf40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::size() const@plt>
    0x27ebd2d: test   eax,eax
    0x27ebd2f: je     27ebd38
    0x27ebd31: add    rsp,0x8
    0x27ebd35: pop    rbx
    0x27ebd36: pop    rbp
    0x27ebd37: ret
    0x27ebd38: mov    rdi,rbx
    0x27ebd3b: add    rsp,0x8
    0x27ebd3f: test   ebp,ebp
    0x27ebd41: je     27ebd4a
    0x27ebd43: pop    rbx
    0x27ebd44: pop    rbp
    0x27ebd45: jmp    1dffdb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::capacity() const@plt>
    0x27ebd4a: pop    rbx
    0x27ebd4b: pop    rbp
    0x27ebd4c: jmp    1f7aba0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::destroy()@plt>
    */
    xp2::unimplemented(0x27ebd20);
}

// XP2 pending 0x27ebd60
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27ebd60: push   r15
    0x27ebd62: push   r14
    0x27ebd64: push   rbx
    0x27ebd65: sub    rsp,0x10
    0x27ebd69: mov    rbx,rdi
    0x27ebd6c: mov    DWORD PTR [rsp+0xc],esi
    0x27ebd70: add    rbx,0x20
    0x27ebd74: lea    rsi,[rsp+0xc]
    0x27ebd79: mov    rdi,rbx
    0x27ebd7c: call   1f717f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27ebd81: mov    r14,rax
    0x27ebd84: mov    rdi,rbx
    0x27ebd87: call   1e98400 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27ebd8c: cmp    r14,rax
    0x27ebd8f: je     27ebda2
    0x27ebd91: mov    r15,QWORD PTR [r14+0x8]
    0x27ebd95: mov    rdi,rbx
    0x27ebd98: mov    rsi,r14
    0x27ebd9b: call   1edb6a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>*>*)@plt>
    0x27ebda0: jmp    27ebda5
    0x27ebda2: xor    r15d,r15d
    0x27ebda5: mov    rax,r15
    0x27ebda8: add    rsp,0x10
    0x27ebdac: pop    rbx
    0x27ebdad: pop    r14
    0x27ebdaf: pop    r15
    0x27ebdb1: ret
    */
    xp2::unimplemented(0x27ebd60);
}

// XP2 pending 0x27ed6b0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27ed6b0: push   r15
    0x27ed6b2: push   r14
    0x27ed6b4: push   rbx
    0x27ed6b5: sub    rsp,0x10
    0x27ed6b9: mov    rbx,rdi
    0x27ed6bc: call   1f7f8f0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4744, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27ed6c1: lea    r14,[rbx+0x20]
    0x27ed6c5: lea    rsi,[rip+0x60e55c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27ed6cc: mov    r15,rsp
    0x27ed6cf: mov    rdi,r15
    0x27ed6d2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27ed6d7: lea    rsi,[rsp+0x8]
    0x27ed6dc: mov    rdi,r14
    0x27ed6df: mov    rdx,r15
    0x27ed6e2: call   1e1e440 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27ed6e7: mov    QWORD PTR [rbx+0x48],0x0
    0x27ed6ef: add    rsp,0x10
    0x27ed6f3: pop    rbx
    0x27ed6f4: pop    r14
    0x27ed6f6: pop    r15
    0x27ed6f8: ret
    0x27ed6f9: mov    r14,rax
    0x27ed6fc: mov    rdi,rbx
    0x27ed6ff: call   1ea5cb0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4744, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27ed704: mov    rdi,r14
    0x27ed707: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27ed6b0);
}

// XP2 pending 0x27ed710
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27ed710: push   rbx
    0x27ed711: mov    rbx,rdi
    0x27ed714: lea    rdi,[rbx+0x20]
    0x27ed718: call   1e53dd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27ed71d: mov    rdi,rbx
    0x27ed720: pop    rbx
    0x27ed721: jmp    1ea5cb0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4744, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27ed710);
}

// XP2 pending 0x27ed750
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::destroy() {
    /* XP2 assembly
    0x27ed750: jmp    1f00940 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::clear()@plt>
    */
    xp2::unimplemented(0x27ed750);
}

// XP2 pending 0x27ed760
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::size() const {
    /* XP2 assembly
    0x27ed760: jmp    1eaa330 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4744, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27ed760);
}

// XP2 pending 0x27ed770
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::capacity() const {
    /* XP2 assembly
    0x27ed770: jmp    1efa430 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4744, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27ed770);
}

// XP2 pending 0x27ed780
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::entry_size() const {
    /* XP2 assembly
    0x27ed780: mov    eax,0x128
    0x27ed785: ret
    */
    xp2::unimplemented(0x27ed780);
}

// XP2 pending 0x27ed790
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::max_allocated() const {
    /* XP2 assembly
    0x27ed790: mov    eax,DWORD PTR [rdi+0x4c]
    0x27ed793: ret
    */
    xp2::unimplemented(0x27ed790);
}

// XP2 pending 0x27ed7a0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::Alloc() {
    /* XP2 assembly
    0x27ed7a0: push   r14
    0x27ed7a2: push   rbx
    0x27ed7a3: push   rax
    0x27ed7a4: mov    rbx,rdi
    0x27ed7a7: call   1f07fb0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4744, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27ed7ac: mov    r14,rax
    0x27ed7af: test   r14,r14
    0x27ed7b2: je     27ed7d9
    0x27ed7b4: lea    rdi,[rbx+0x20]
    0x27ed7b8: lea    rsi,[rbx+0x48]
    0x27ed7bc: call   1e79840 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27ed7c1: mov    QWORD PTR [rax],r14
    0x27ed7c4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27ed7c8: lea    eax,[r14+0x1]
    0x27ed7cc: mov    DWORD PTR [rbx+0x48],eax
    0x27ed7cf: mov    rdi,rbx
    0x27ed7d2: call   1f47e90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::UpdateMaxAllocated()@plt>
    0x27ed7d7: jmp    27ed7df
    0x27ed7d9: mov    r14d,0xffffffff
    0x27ed7df: mov    eax,r14d
    0x27ed7e2: add    rsp,0x8
    0x27ed7e6: pop    rbx
    0x27ed7e7: pop    r14
    0x27ed7e9: ret
    */
    xp2::unimplemented(0x27ed7a0);
}

// XP2 pending 0x27ed7f0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27ed7f0: push   rax
    0x27ed7f1: mov    DWORD PTR [rsp+0x4],esi
    0x27ed7f5: add    rdi,0x20
    0x27ed7f9: lea    rsi,[rsp+0x4]
    0x27ed7fe: call   1e2df40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27ed803: mov    rax,QWORD PTR [rax+0x8]
    0x27ed807: pop    rcx
    0x27ed808: ret
    */
    xp2::unimplemented(0x27ed7f0);
}

// XP2 pending 0x27ed810
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27ed810: push   r14
    0x27ed812: push   rbx
    0x27ed813: push   rax
    0x27ed814: mov    rbx,rdi
    0x27ed817: mov    DWORD PTR [rsp+0x4],esi
    0x27ed81b: add    rbx,0x20
    0x27ed81f: lea    rsi,[rsp+0x4]
    0x27ed824: mov    rdi,rbx
    0x27ed827: call   1e71250 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27ed82c: mov    r14,rax
    0x27ed82f: mov    rdi,rbx
    0x27ed832: call   1f03820 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27ed837: cmp    r14,rax
    0x27ed83a: setne  al
    0x27ed83d: add    rsp,0x8
    0x27ed841: pop    rbx
    0x27ed842: pop    r14
    0x27ed844: ret
    */
    xp2::unimplemented(0x27ed810);
}

// XP2 pending 0x27ed8a0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::clear() {
    /* XP2 assembly
    0x27ed8a0: push   r15
    0x27ed8a2: push   r14
    0x27ed8a4: push   r12
    0x27ed8a6: push   rbx
    0x27ed8a7: sub    rsp,0x38
    0x27ed8ab: mov    r14,rdi
    0x27ed8ae: call   1e92020 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4744, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27ed8b3: lea    rbx,[r14+0x20]
    0x27ed8b7: mov    rdi,rbx
    0x27ed8ba: call   1ecc3f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27ed8bf: lea    rsi,[rip+0x60e362]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27ed8c6: mov    r15,rsp
    0x27ed8c9: mov    rdi,r15
    0x27ed8cc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27ed8d1: lea    r12,[rsp+0x10]
    0x27ed8d6: lea    rsi,[rsp+0x8]
    0x27ed8db: mov    rdi,r12
    0x27ed8de: mov    rdx,r15
    0x27ed8e1: call   1e1e440 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27ed8e6: mov    rdi,rbx
    0x27ed8e9: mov    rsi,r12
    0x27ed8ec: call   1e0ec60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27ed8f1: lea    rdi,[rsp+0x10]
    0x27ed8f6: call   1e53dd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27ed8fb: mov    QWORD PTR [r14+0x48],0x0
    0x27ed903: add    rsp,0x38
    0x27ed907: pop    rbx
    0x27ed908: pop    r12
    0x27ed90a: pop    r14
    0x27ed90c: pop    r15
    0x27ed90e: ret
    0x27ed90f: mov    rbx,rax
    0x27ed912: lea    rdi,[rsp+0x10]
    0x27ed917: call   1e53dd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27ed91c: mov    rdi,rbx
    0x27ed91f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27ed8a0);
}

// XP2 pending 0x27edb30
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27edb30: push   rbx
    0x27edb31: mov    rbx,rdi
    0x27edb34: call   1e4e4c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::size() const@plt>
    0x27edb39: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27edb3c: jbe    27edb41
    0x27edb3e: mov    DWORD PTR [rbx+0x4c],eax
    0x27edb41: pop    rbx
    0x27edb42: ret
    */
    xp2::unimplemented(0x27edb30);
}

// XP2 pending 0x27ee4a0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27ee4a0: push   rbx
    0x27ee4a1: mov    rbx,rdi
    0x27ee4a4: call   1e52de0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::FindAndRemove(unsigned int)@plt>
    0x27ee4a9: test   rax,rax
    0x27ee4ac: je     27ee4ba
    0x27ee4ae: mov    rdi,rbx
    0x27ee4b1: mov    rsi,rax
    0x27ee4b4: pop    rbx
    0x27ee4b5: jmp    1e25970 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4744, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*)@plt>
    0x27ee4ba: pop    rbx
    0x27ee4bb: ret
    */
    xp2::unimplemented(0x27ee4a0);
}

// XP2 pending 0x27ee4c0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27ee4c0: push   rbp
    0x27ee4c1: push   rbx
    0x27ee4c2: push   rax
    0x27ee4c3: mov    ebp,esi
    0x27ee4c5: mov    rbx,rdi
    0x27ee4c8: call   1e4e4c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::size() const@plt>
    0x27ee4cd: test   eax,eax
    0x27ee4cf: je     27ee4d8
    0x27ee4d1: add    rsp,0x8
    0x27ee4d5: pop    rbx
    0x27ee4d6: pop    rbp
    0x27ee4d7: ret
    0x27ee4d8: mov    rdi,rbx
    0x27ee4db: add    rsp,0x8
    0x27ee4df: test   ebp,ebp
    0x27ee4e1: je     27ee4ea
    0x27ee4e3: pop    rbx
    0x27ee4e4: pop    rbp
    0x27ee4e5: jmp    1e11240 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::capacity() const@plt>
    0x27ee4ea: pop    rbx
    0x27ee4eb: pop    rbp
    0x27ee4ec: jmp    1e1a2b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::destroy()@plt>
    */
    xp2::unimplemented(0x27ee4c0);
}

// XP2 pending 0x27ee500
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27ee500: push   r15
    0x27ee502: push   r14
    0x27ee504: push   rbx
    0x27ee505: sub    rsp,0x10
    0x27ee509: mov    rbx,rdi
    0x27ee50c: mov    DWORD PTR [rsp+0xc],esi
    0x27ee510: add    rbx,0x20
    0x27ee514: lea    rsi,[rsp+0xc]
    0x27ee519: mov    rdi,rbx
    0x27ee51c: call   1e2df40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27ee521: mov    r14,rax
    0x27ee524: mov    rdi,rbx
    0x27ee527: call   1ef38e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27ee52c: cmp    r14,rax
    0x27ee52f: je     27ee542
    0x27ee531: mov    r15,QWORD PTR [r14+0x8]
    0x27ee535: mov    rdi,rbx
    0x27ee538: mov    rsi,r14
    0x27ee53b: call   1f67e00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>*>*)@plt>
    0x27ee540: jmp    27ee545
    0x27ee542: xor    r15d,r15d
    0x27ee545: mov    rax,r15
    0x27ee548: add    rsp,0x10
    0x27ee54c: pop    rbx
    0x27ee54d: pop    r14
    0x27ee54f: pop    r15
    0x27ee551: ret
    */
    xp2::unimplemented(0x27ee500);
}

// XP2 pending 0x27ef3b0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27ef3b0: push   r15
    0x27ef3b2: push   r14
    0x27ef3b4: push   rbx
    0x27ef3b5: sub    rsp,0x10
    0x27ef3b9: mov    rbx,rdi
    0x27ef3bc: call   1e7c9c0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27ef3c1: lea    r14,[rbx+0x20]
    0x27ef3c5: lea    rsi,[rip+0x60c85c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27ef3cc: mov    r15,rsp
    0x27ef3cf: mov    rdi,r15
    0x27ef3d2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27ef3d7: lea    rsi,[rsp+0x8]
    0x27ef3dc: mov    rdi,r14
    0x27ef3df: mov    rdx,r15
    0x27ef3e2: call   1eeaf50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27ef3e7: mov    QWORD PTR [rbx+0x48],0x0
    0x27ef3ef: add    rsp,0x10
    0x27ef3f3: pop    rbx
    0x27ef3f4: pop    r14
    0x27ef3f6: pop    r15
    0x27ef3f8: ret
    0x27ef3f9: mov    r14,rax
    0x27ef3fc: mov    rdi,rbx
    0x27ef3ff: call   1e98f70 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27ef404: mov    rdi,r14
    0x27ef407: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27ef3b0);
}

// XP2 pending 0x27ef410
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27ef410: push   rbx
    0x27ef411: mov    rbx,rdi
    0x27ef414: lea    rdi,[rbx+0x20]
    0x27ef418: call   1e464b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27ef41d: mov    rdi,rbx
    0x27ef420: pop    rbx
    0x27ef421: jmp    1e98f70 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27ef410);
}

// XP2 pending 0x27ef450
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::destroy() {
    /* XP2 assembly
    0x27ef450: jmp    1f986e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::clear()@plt>
    */
    xp2::unimplemented(0x27ef450);
}

// XP2 pending 0x27ef470
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>"> && x) {
    /* XP2 assembly
    0x27ef470: push   r14
    0x27ef472: push   rbx
    0x27ef473: push   rax
    0x27ef474: mov    rbx,rdi
    0x27ef477: call   1e5de20 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>&&)@plt>
    0x27ef47c: mov    r14,rax
    0x27ef47f: test   r14,r14
    0x27ef482: je     27ef4a9
    0x27ef484: lea    rdi,[rbx+0x20]
    0x27ef488: lea    rsi,[rbx+0x48]
    0x27ef48c: call   1f89600 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27ef491: mov    QWORD PTR [rax],r14
    0x27ef494: mov    r14d,DWORD PTR [rbx+0x48]
    0x27ef498: lea    eax,[r14+0x1]
    0x27ef49c: mov    DWORD PTR [rbx+0x48],eax
    0x27ef49f: mov    rdi,rbx
    0x27ef4a2: call   1ec3d90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::UpdateMaxAllocated()@plt>
    0x27ef4a7: jmp    27ef4af
    0x27ef4a9: mov    r14d,0xffffffff
    0x27ef4af: mov    eax,r14d
    0x27ef4b2: add    rsp,0x8
    0x27ef4b6: pop    rbx
    0x27ef4b7: pop    r14
    0x27ef4b9: ret
    */
    xp2::unimplemented(0x27ef470);
}

// XP2 pending 0x27ef4f0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::size() const {
    /* XP2 assembly
    0x27ef4f0: jmp    1e2d180 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27ef4f0);
}

// XP2 pending 0x27ef500
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::capacity() const {
    /* XP2 assembly
    0x27ef500: jmp    1ebe690 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27ef500);
}

// XP2 pending 0x27ef510
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::entry_size() const {
    /* XP2 assembly
    0x27ef510: mov    eax,0x50
    0x27ef515: ret
    */
    xp2::unimplemented(0x27ef510);
}

// XP2 pending 0x27ef520
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::max_allocated() const {
    /* XP2 assembly
    0x27ef520: mov    eax,DWORD PTR [rdi+0x4c]
    0x27ef523: ret
    */
    xp2::unimplemented(0x27ef520);
}

// XP2 pending 0x27ef530
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27ef530: push   r14
    0x27ef532: push   rbx
    0x27ef533: push   rax
    0x27ef534: mov    rbx,rdi
    0x27ef537: mov    DWORD PTR [rsp+0x4],esi
    0x27ef53b: add    rbx,0x20
    0x27ef53f: lea    rsi,[rsp+0x4]
    0x27ef544: mov    rdi,rbx
    0x27ef547: call   1dff2f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27ef54c: mov    r14,rax
    0x27ef54f: mov    rdi,rbx
    0x27ef552: call   1fa6ad0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27ef557: cmp    r14,rax
    0x27ef55a: setne  al
    0x27ef55d: add    rsp,0x8
    0x27ef561: pop    rbx
    0x27ef562: pop    r14
    0x27ef564: ret
    */
    xp2::unimplemented(0x27ef530);
}

// XP2 pending 0x27ef570
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27ef570: push   rax
    0x27ef571: mov    DWORD PTR [rsp+0x4],esi
    0x27ef575: add    rdi,0x20
    0x27ef579: lea    rsi,[rsp+0x4]
    0x27ef57e: call   1f143c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27ef583: mov    rax,QWORD PTR [rax+0x8]
    0x27ef587: pop    rcx
    0x27ef588: ret
    */
    xp2::unimplemented(0x27ef570);
}

// XP2 pending 0x27ef5e0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::clear() {
    /* XP2 assembly
    0x27ef5e0: push   r15
    0x27ef5e2: push   r14
    0x27ef5e4: push   r12
    0x27ef5e6: push   rbx
    0x27ef5e7: sub    rsp,0x38
    0x27ef5eb: mov    r14,rdi
    0x27ef5ee: call   1e44ea0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27ef5f3: lea    rbx,[r14+0x20]
    0x27ef5f7: mov    rdi,rbx
    0x27ef5fa: call   1f93d90 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27ef5ff: lea    rsi,[rip+0x60c622]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27ef606: mov    r15,rsp
    0x27ef609: mov    rdi,r15
    0x27ef60c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27ef611: lea    r12,[rsp+0x10]
    0x27ef616: lea    rsi,[rsp+0x8]
    0x27ef61b: mov    rdi,r12
    0x27ef61e: mov    rdx,r15
    0x27ef621: call   1eeaf50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27ef626: mov    rdi,rbx
    0x27ef629: mov    rsi,r12
    0x27ef62c: call   1eed8e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27ef631: lea    rdi,[rsp+0x10]
    0x27ef636: call   1e464b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27ef63b: mov    QWORD PTR [r14+0x48],0x0
    0x27ef643: add    rsp,0x38
    0x27ef647: pop    rbx
    0x27ef648: pop    r12
    0x27ef64a: pop    r14
    0x27ef64c: pop    r15
    0x27ef64e: ret
    0x27ef64f: mov    rbx,rax
    0x27ef652: lea    rdi,[rsp+0x10]
    0x27ef657: call   1e464b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27ef65c: mov    rdi,rbx
    0x27ef65f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27ef5e0);
}

// XP2 pending 0x27ef840
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27ef840: push   rbx
    0x27ef841: mov    rbx,rdi
    0x27ef844: call   1e1b2c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::size() const@plt>
    0x27ef849: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27ef84c: jbe    27ef851
    0x27ef84e: mov    DWORD PTR [rbx+0x4c],eax
    0x27ef851: pop    rbx
    0x27ef852: ret
    */
    xp2::unimplemented(0x27ef840);
}

// XP2 pending 0x27f0260
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27f0260: push   rbx
    0x27f0261: mov    rbx,rdi
    0x27f0264: call   1e81e80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::FindAndRemove(unsigned int)@plt>
    0x27f0269: test   rax,rax
    0x27f026c: je     27f027a
    0x27f026e: mov    rdi,rbx
    0x27f0271: mov    rsi,rax
    0x27f0274: pop    rbx
    0x27f0275: jmp    1f0d990 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*)@plt>
    0x27f027a: pop    rbx
    0x27f027b: ret
    */
    xp2::unimplemented(0x27f0260);
}

// XP2 pending 0x27f0280
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27f0280: push   rbp
    0x27f0281: push   rbx
    0x27f0282: push   rax
    0x27f0283: mov    ebp,esi
    0x27f0285: mov    rbx,rdi
    0x27f0288: call   1e1b2c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::size() const@plt>
    0x27f028d: test   eax,eax
    0x27f028f: je     27f0298
    0x27f0291: add    rsp,0x8
    0x27f0295: pop    rbx
    0x27f0296: pop    rbp
    0x27f0297: ret
    0x27f0298: mov    rdi,rbx
    0x27f029b: add    rsp,0x8
    0x27f029f: test   ebp,ebp
    0x27f02a1: je     27f02aa
    0x27f02a3: pop    rbx
    0x27f02a4: pop    rbp
    0x27f02a5: jmp    1ef0140 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::capacity() const@plt>
    0x27f02aa: pop    rbx
    0x27f02ab: pop    rbp
    0x27f02ac: jmp    1e8e3f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::destroy()@plt>
    */
    xp2::unimplemented(0x27f0280);
}

// XP2 pending 0x27f02c0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27f02c0: push   r15
    0x27f02c2: push   r14
    0x27f02c4: push   rbx
    0x27f02c5: sub    rsp,0x10
    0x27f02c9: mov    rbx,rdi
    0x27f02cc: mov    DWORD PTR [rsp+0xc],esi
    0x27f02d0: add    rbx,0x20
    0x27f02d4: lea    rsi,[rsp+0xc]
    0x27f02d9: mov    rdi,rbx
    0x27f02dc: call   1f143c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27f02e1: mov    r14,rax
    0x27f02e4: mov    rdi,rbx
    0x27f02e7: call   1ef1070 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27f02ec: cmp    r14,rax
    0x27f02ef: je     27f0302
    0x27f02f1: mov    r15,QWORD PTR [r14+0x8]
    0x27f02f5: mov    rdi,rbx
    0x27f02f8: mov    rsi,r14
    0x27f02fb: call   1eaa930 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>*>*)@plt>
    0x27f0300: jmp    27f0305
    0x27f0302: xor    r15d,r15d
    0x27f0305: mov    rax,r15
    0x27f0308: add    rsp,0x10
    0x27f030c: pop    rbx
    0x27f030d: pop    r14
    0x27f030f: pop    r15
    0x27f0311: ret
    */
    xp2::unimplemented(0x27f02c0);
}

// XP2 pending 0x27f1a80
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27f1a80: push   r15
    0x27f1a82: push   r14
    0x27f1a84: push   rbx
    0x27f1a85: sub    rsp,0x10
    0x27f1a89: mov    rbx,rdi
    0x27f1a8c: call   1e40a90 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3848, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27f1a91: lea    r14,[rbx+0x20]
    0x27f1a95: lea    rsi,[rip+0x60a18c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27f1a9c: mov    r15,rsp
    0x27f1a9f: mov    rdi,r15
    0x27f1aa2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27f1aa7: lea    rsi,[rsp+0x8]
    0x27f1aac: mov    rdi,r14
    0x27f1aaf: mov    rdx,r15
    0x27f1ab2: call   1f81e80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27f1ab7: mov    QWORD PTR [rbx+0x48],0x0
    0x27f1abf: add    rsp,0x10
    0x27f1ac3: pop    rbx
    0x27f1ac4: pop    r14
    0x27f1ac6: pop    r15
    0x27f1ac8: ret
    0x27f1ac9: mov    r14,rax
    0x27f1acc: mov    rdi,rbx
    0x27f1acf: call   1f36380 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3848, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27f1ad4: mov    rdi,r14
    0x27f1ad7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27f1a80);
}

// XP2 pending 0x27f1ae0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27f1ae0: push   rbx
    0x27f1ae1: mov    rbx,rdi
    0x27f1ae4: lea    rdi,[rbx+0x20]
    0x27f1ae8: call   1f8ec20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27f1aed: mov    rdi,rbx
    0x27f1af0: pop    rbx
    0x27f1af1: jmp    1f36380 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3848, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27f1ae0);
}

// XP2 pending 0x27f1b20
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::destroy() {
    /* XP2 assembly
    0x27f1b20: jmp    1e29720 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::clear()@plt>
    */
    xp2::unimplemented(0x27f1b20);
}

// XP2 pending 0x27f1b30
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::size() const {
    /* XP2 assembly
    0x27f1b30: jmp    1ea0a70 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3848, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27f1b30);
}

// XP2 pending 0x27f1b40
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::capacity() const {
    /* XP2 assembly
    0x27f1b40: jmp    1e0a4a0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3848, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27f1b40);
}

// XP2 pending 0x27f1b50
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::entry_size() const {
    /* XP2 assembly
    0x27f1b50: mov    eax,0xf0
    0x27f1b55: ret
    */
    xp2::unimplemented(0x27f1b50);
}

// XP2 pending 0x27f1b60
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::max_allocated() const {
    /* XP2 assembly
    0x27f1b60: mov    eax,DWORD PTR [rdi+0x4c]
    0x27f1b63: ret
    */
    xp2::unimplemented(0x27f1b60);
}

// XP2 pending 0x27f1b70
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::Alloc() {
    /* XP2 assembly
    0x27f1b70: push   r14
    0x27f1b72: push   rbx
    0x27f1b73: push   rax
    0x27f1b74: mov    rbx,rdi
    0x27f1b77: call   1ec62d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3848, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27f1b7c: mov    r14,rax
    0x27f1b7f: test   r14,r14
    0x27f1b82: je     27f1ba9
    0x27f1b84: lea    rdi,[rbx+0x20]
    0x27f1b88: lea    rsi,[rbx+0x48]
    0x27f1b8c: call   1e4cb20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27f1b91: mov    QWORD PTR [rax],r14
    0x27f1b94: mov    r14d,DWORD PTR [rbx+0x48]
    0x27f1b98: lea    eax,[r14+0x1]
    0x27f1b9c: mov    DWORD PTR [rbx+0x48],eax
    0x27f1b9f: mov    rdi,rbx
    0x27f1ba2: call   1e92070 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::UpdateMaxAllocated()@plt>
    0x27f1ba7: jmp    27f1baf
    0x27f1ba9: mov    r14d,0xffffffff
    0x27f1baf: mov    eax,r14d
    0x27f1bb2: add    rsp,0x8
    0x27f1bb6: pop    rbx
    0x27f1bb7: pop    r14
    0x27f1bb9: ret
    */
    xp2::unimplemented(0x27f1b70);
}

// XP2 pending 0x27f1bc0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27f1bc0: push   rax
    0x27f1bc1: mov    DWORD PTR [rsp+0x4],esi
    0x27f1bc5: add    rdi,0x20
    0x27f1bc9: lea    rsi,[rsp+0x4]
    0x27f1bce: call   1f10040 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27f1bd3: mov    rax,QWORD PTR [rax+0x8]
    0x27f1bd7: pop    rcx
    0x27f1bd8: ret
    */
    xp2::unimplemented(0x27f1bc0);
}

// XP2 pending 0x27f1be0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27f1be0: push   r14
    0x27f1be2: push   rbx
    0x27f1be3: push   rax
    0x27f1be4: mov    rbx,rdi
    0x27f1be7: mov    DWORD PTR [rsp+0x4],esi
    0x27f1beb: add    rbx,0x20
    0x27f1bef: lea    rsi,[rsp+0x4]
    0x27f1bf4: mov    rdi,rbx
    0x27f1bf7: call   1e0f2e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27f1bfc: mov    r14,rax
    0x27f1bff: mov    rdi,rbx
    0x27f1c02: call   1fb3640 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27f1c07: cmp    r14,rax
    0x27f1c0a: setne  al
    0x27f1c0d: add    rsp,0x8
    0x27f1c11: pop    rbx
    0x27f1c12: pop    r14
    0x27f1c14: ret
    */
    xp2::unimplemented(0x27f1be0);
}

// XP2 pending 0x27f1c70
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::clear() {
    /* XP2 assembly
    0x27f1c70: push   r15
    0x27f1c72: push   r14
    0x27f1c74: push   r12
    0x27f1c76: push   rbx
    0x27f1c77: sub    rsp,0x38
    0x27f1c7b: mov    r14,rdi
    0x27f1c7e: call   1edca70 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3848, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27f1c83: lea    rbx,[r14+0x20]
    0x27f1c87: mov    rdi,rbx
    0x27f1c8a: call   1e42400 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27f1c8f: lea    rsi,[rip+0x609f92]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27f1c96: mov    r15,rsp
    0x27f1c99: mov    rdi,r15
    0x27f1c9c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27f1ca1: lea    r12,[rsp+0x10]
    0x27f1ca6: lea    rsi,[rsp+0x8]
    0x27f1cab: mov    rdi,r12
    0x27f1cae: mov    rdx,r15
    0x27f1cb1: call   1f81e80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27f1cb6: mov    rdi,rbx
    0x27f1cb9: mov    rsi,r12
    0x27f1cbc: call   1efe1c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27f1cc1: lea    rdi,[rsp+0x10]
    0x27f1cc6: call   1f8ec20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27f1ccb: mov    QWORD PTR [r14+0x48],0x0
    0x27f1cd3: add    rsp,0x38
    0x27f1cd7: pop    rbx
    0x27f1cd8: pop    r12
    0x27f1cda: pop    r14
    0x27f1cdc: pop    r15
    0x27f1cde: ret
    0x27f1cdf: mov    rbx,rax
    0x27f1ce2: lea    rdi,[rsp+0x10]
    0x27f1ce7: call   1f8ec20 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27f1cec: mov    rdi,rbx
    0x27f1cef: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27f1c70);
}

// XP2 pending 0x27f1f00
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27f1f00: push   rbx
    0x27f1f01: mov    rbx,rdi
    0x27f1f04: call   1f22b90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::size() const@plt>
    0x27f1f09: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27f1f0c: jbe    27f1f11
    0x27f1f0e: mov    DWORD PTR [rbx+0x4c],eax
    0x27f1f11: pop    rbx
    0x27f1f12: ret
    */
    xp2::unimplemented(0x27f1f00);
}

// XP2 pending 0x27f28e0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27f28e0: push   rbx
    0x27f28e1: mov    rbx,rdi
    0x27f28e4: call   1e45a50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::FindAndRemove(unsigned int)@plt>
    0x27f28e9: test   rax,rax
    0x27f28ec: je     27f28fa
    0x27f28ee: mov    rdi,rbx
    0x27f28f1: mov    rsi,rax
    0x27f28f4: pop    rbx
    0x27f28f5: jmp    1e0b3d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3848, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*)@plt>
    0x27f28fa: pop    rbx
    0x27f28fb: ret
    */
    xp2::unimplemented(0x27f28e0);
}

// XP2 pending 0x27f2900
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27f2900: push   rbp
    0x27f2901: push   rbx
    0x27f2902: push   rax
    0x27f2903: mov    ebp,esi
    0x27f2905: mov    rbx,rdi
    0x27f2908: call   1f22b90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::size() const@plt>
    0x27f290d: test   eax,eax
    0x27f290f: je     27f2918
    0x27f2911: add    rsp,0x8
    0x27f2915: pop    rbx
    0x27f2916: pop    rbp
    0x27f2917: ret
    0x27f2918: mov    rdi,rbx
    0x27f291b: add    rsp,0x8
    0x27f291f: test   ebp,ebp
    0x27f2921: je     27f292a
    0x27f2923: pop    rbx
    0x27f2924: pop    rbp
    0x27f2925: jmp    1eeb860 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::capacity() const@plt>
    0x27f292a: pop    rbx
    0x27f292b: pop    rbp
    0x27f292c: jmp    1e91ca0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::destroy()@plt>
    */
    xp2::unimplemented(0x27f2900);
}

// XP2 pending 0x27f2940
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27f2940: push   r15
    0x27f2942: push   r14
    0x27f2944: push   rbx
    0x27f2945: sub    rsp,0x10
    0x27f2949: mov    rbx,rdi
    0x27f294c: mov    DWORD PTR [rsp+0xc],esi
    0x27f2950: add    rbx,0x20
    0x27f2954: lea    rsi,[rsp+0xc]
    0x27f2959: mov    rdi,rbx
    0x27f295c: call   1f10040 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27f2961: mov    r14,rax
    0x27f2964: mov    rdi,rbx
    0x27f2967: call   1ec43d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27f296c: cmp    r14,rax
    0x27f296f: je     27f2982
    0x27f2971: mov    r15,QWORD PTR [r14+0x8]
    0x27f2975: mov    rdi,rbx
    0x27f2978: mov    rsi,r14
    0x27f297b: call   1f59d30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>*>*)@plt>
    0x27f2980: jmp    27f2985
    0x27f2982: xor    r15d,r15d
    0x27f2985: mov    rax,r15
    0x27f2988: add    rsp,0x10
    0x27f298c: pop    rbx
    0x27f298d: pop    r14
    0x27f298f: pop    r15
    0x27f2991: ret
    */
    xp2::unimplemented(0x27f2940);
}

// XP2 pending 0x27f6690
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27f6690: push   r15
    0x27f6692: push   r14
    0x27f6694: push   rbx
    0x27f6695: sub    rsp,0x10
    0x27f6699: mov    rbx,rdi
    0x27f669c: call   1ebdae0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27f66a1: lea    r14,[rbx+0x20]
    0x27f66a5: lea    rsi,[rip+0x60557c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27f66ac: mov    r15,rsp
    0x27f66af: mov    rdi,r15
    0x27f66b2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27f66b7: lea    rsi,[rsp+0x8]
    0x27f66bc: mov    rdi,r14
    0x27f66bf: mov    rdx,r15
    0x27f66c2: call   1e77910 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27f66c7: mov    QWORD PTR [rbx+0x48],0x0
    0x27f66cf: add    rsp,0x10
    0x27f66d3: pop    rbx
    0x27f66d4: pop    r14
    0x27f66d6: pop    r15
    0x27f66d8: ret
    0x27f66d9: mov    r14,rax
    0x27f66dc: mov    rdi,rbx
    0x27f66df: call   1e5b650 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27f66e4: mov    rdi,r14
    0x27f66e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27f6690);
}

// XP2 pending 0x27f66f0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27f66f0: push   rbx
    0x27f66f1: mov    rbx,rdi
    0x27f66f4: lea    rdi,[rbx+0x20]
    0x27f66f8: call   1f11980 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27f66fd: mov    rdi,rbx
    0x27f6700: pop    rbx
    0x27f6701: jmp    1e5b650 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27f66f0);
}

// XP2 pending 0x27f6730
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::destroy() {
    /* XP2 assembly
    0x27f6730: jmp    1f1e1d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::clear()@plt>
    */
    xp2::unimplemented(0x27f6730);
}

// XP2 pending 0x27f6740
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::size() const {
    /* XP2 assembly
    0x27f6740: jmp    1e7c930 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27f6740);
}

// XP2 pending 0x27f6750
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::capacity() const {
    /* XP2 assembly
    0x27f6750: jmp    1f33a60 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27f6750);
}

// XP2 pending 0x27f6760
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::entry_size() const {
    /* XP2 assembly
    0x27f6760: mov    eax,0x30
    0x27f6765: ret
    */
    xp2::unimplemented(0x27f6760);
}

// XP2 pending 0x27f6770
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::max_allocated() const {
    /* XP2 assembly
    0x27f6770: mov    eax,DWORD PTR [rdi+0x4c]
    0x27f6773: ret
    */
    xp2::unimplemented(0x27f6770);
}

// XP2 pending 0x27f6790
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>"> && x) {
    /* XP2 assembly
    0x27f6790: push   r14
    0x27f6792: push   rbx
    0x27f6793: push   rax
    0x27f6794: mov    rbx,rdi
    0x27f6797: call   1f30fc0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>&&)@plt>
    0x27f679c: mov    r14,rax
    0x27f679f: test   r14,r14
    0x27f67a2: je     27f67c9
    0x27f67a4: lea    rdi,[rbx+0x20]
    0x27f67a8: lea    rsi,[rbx+0x48]
    0x27f67ac: call   1e57020 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27f67b1: mov    QWORD PTR [rax],r14
    0x27f67b4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27f67b8: lea    eax,[r14+0x1]
    0x27f67bc: mov    DWORD PTR [rbx+0x48],eax
    0x27f67bf: mov    rdi,rbx
    0x27f67c2: call   1ef6870 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::UpdateMaxAllocated()@plt>
    0x27f67c7: jmp    27f67cf
    0x27f67c9: mov    r14d,0xffffffff
    0x27f67cf: mov    eax,r14d
    0x27f67d2: add    rsp,0x8
    0x27f67d6: pop    rbx
    0x27f67d7: pop    r14
    0x27f67d9: ret
    */
    xp2::unimplemented(0x27f6790);
}

// XP2 pending 0x27f6810
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27f6810: push   r14
    0x27f6812: push   rbx
    0x27f6813: push   rax
    0x27f6814: mov    rbx,rdi
    0x27f6817: mov    DWORD PTR [rsp+0x4],esi
    0x27f681b: add    rbx,0x20
    0x27f681f: lea    rsi,[rsp+0x4]
    0x27f6824: mov    rdi,rbx
    0x27f6827: call   1eb0120 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27f682c: mov    r14,rax
    0x27f682f: mov    rdi,rbx
    0x27f6832: call   1fa47d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27f6837: cmp    r14,rax
    0x27f683a: setne  al
    0x27f683d: add    rsp,0x8
    0x27f6841: pop    rbx
    0x27f6842: pop    r14
    0x27f6844: ret
    */
    xp2::unimplemented(0x27f6810);
}

// XP2 pending 0x27f6850
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27f6850: push   rax
    0x27f6851: mov    DWORD PTR [rsp+0x4],esi
    0x27f6855: add    rdi,0x20
    0x27f6859: lea    rsi,[rsp+0x4]
    0x27f685e: call   1f85060 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27f6863: mov    rax,QWORD PTR [rax+0x8]
    0x27f6867: pop    rcx
    0x27f6868: ret
    */
    xp2::unimplemented(0x27f6850);
}

// XP2 pending 0x27f68c0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::clear() {
    /* XP2 assembly
    0x27f68c0: push   r15
    0x27f68c2: push   r14
    0x27f68c4: push   r12
    0x27f68c6: push   rbx
    0x27f68c7: sub    rsp,0x38
    0x27f68cb: mov    r14,rdi
    0x27f68ce: call   1f5cc70 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27f68d3: lea    rbx,[r14+0x20]
    0x27f68d7: mov    rdi,rbx
    0x27f68da: call   1f5eda0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27f68df: lea    rsi,[rip+0x605342]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27f68e6: mov    r15,rsp
    0x27f68e9: mov    rdi,r15
    0x27f68ec: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27f68f1: lea    r12,[rsp+0x10]
    0x27f68f6: lea    rsi,[rsp+0x8]
    0x27f68fb: mov    rdi,r12
    0x27f68fe: mov    rdx,r15
    0x27f6901: call   1e77910 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27f6906: mov    rdi,rbx
    0x27f6909: mov    rsi,r12
    0x27f690c: call   1ef5ee0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27f6911: lea    rdi,[rsp+0x10]
    0x27f6916: call   1f11980 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27f691b: mov    QWORD PTR [r14+0x48],0x0
    0x27f6923: add    rsp,0x38
    0x27f6927: pop    rbx
    0x27f6928: pop    r12
    0x27f692a: pop    r14
    0x27f692c: pop    r15
    0x27f692e: ret
    0x27f692f: mov    rbx,rax
    0x27f6932: lea    rdi,[rsp+0x10]
    0x27f6937: call   1f11980 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27f693c: mov    rdi,rbx
    0x27f693f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27f68c0);
}

// XP2 pending 0x27f6b60
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27f6b60: push   rbx
    0x27f6b61: mov    rbx,rdi
    0x27f6b64: call   1fb37f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::size() const@plt>
    0x27f6b69: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27f6b6c: jbe    27f6b71
    0x27f6b6e: mov    DWORD PTR [rbx+0x4c],eax
    0x27f6b71: pop    rbx
    0x27f6b72: ret
    */
    xp2::unimplemented(0x27f6b60);
}

// XP2 pending 0x27f7520
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27f7520: push   rbx
    0x27f7521: mov    rbx,rdi
    0x27f7524: call   1e109d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::FindAndRemove(unsigned int)@plt>
    0x27f7529: test   rax,rax
    0x27f752c: je     27f753a
    0x27f752e: mov    rdi,rbx
    0x27f7531: mov    rsi,rax
    0x27f7534: pop    rbx
    0x27f7535: jmp    1f5bb70 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*)@plt>
    0x27f753a: pop    rbx
    0x27f753b: ret
    */
    xp2::unimplemented(0x27f7520);
}

// XP2 pending 0x27f7540
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27f7540: push   rbp
    0x27f7541: push   rbx
    0x27f7542: push   rax
    0x27f7543: mov    ebp,esi
    0x27f7545: mov    rbx,rdi
    0x27f7548: call   1fb37f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::size() const@plt>
    0x27f754d: test   eax,eax
    0x27f754f: je     27f7558
    0x27f7551: add    rsp,0x8
    0x27f7555: pop    rbx
    0x27f7556: pop    rbp
    0x27f7557: ret
    0x27f7558: mov    rdi,rbx
    0x27f755b: add    rsp,0x8
    0x27f755f: test   ebp,ebp
    0x27f7561: je     27f756a
    0x27f7563: pop    rbx
    0x27f7564: pop    rbp
    0x27f7565: jmp    1eb92c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::capacity() const@plt>
    0x27f756a: pop    rbx
    0x27f756b: pop    rbp
    0x27f756c: jmp    1f3d2b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::destroy()@plt>
    */
    xp2::unimplemented(0x27f7540);
}

// XP2 pending 0x27f7580
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27f7580: push   r15
    0x27f7582: push   r14
    0x27f7584: push   rbx
    0x27f7585: sub    rsp,0x10
    0x27f7589: mov    rbx,rdi
    0x27f758c: mov    DWORD PTR [rsp+0xc],esi
    0x27f7590: add    rbx,0x20
    0x27f7594: lea    rsi,[rsp+0xc]
    0x27f7599: mov    rdi,rbx
    0x27f759c: call   1f85060 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27f75a1: mov    r14,rax
    0x27f75a4: mov    rdi,rbx
    0x27f75a7: call   1e40c30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27f75ac: cmp    r14,rax
    0x27f75af: je     27f75c2
    0x27f75b1: mov    r15,QWORD PTR [r14+0x8]
    0x27f75b5: mov    rdi,rbx
    0x27f75b8: mov    rsi,r14
    0x27f75bb: call   1e6f710 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>*>*)@plt>
    0x27f75c0: jmp    27f75c5
    0x27f75c2: xor    r15d,r15d
    0x27f75c5: mov    rax,r15
    0x27f75c8: add    rsp,0x10
    0x27f75cc: pop    rbx
    0x27f75cd: pop    r14
    0x27f75cf: pop    r15
    0x27f75d1: ret
    */
    xp2::unimplemented(0x27f7580);
}

// XP2 pending 0x27ff9f0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27ff9f0: push   r15
    0x27ff9f2: push   r14
    0x27ff9f4: push   rbx
    0x27ff9f5: sub    rsp,0x10
    0x27ff9f9: mov    rbx,rdi
    0x27ff9fc: call   1f877a0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 5000, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27ffa01: lea    r14,[rbx+0x20]
    0x27ffa05: lea    rsi,[rip+0x5fc21c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27ffa0c: mov    r15,rsp
    0x27ffa0f: mov    rdi,r15
    0x27ffa12: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27ffa17: lea    rsi,[rsp+0x8]
    0x27ffa1c: mov    rdi,r14
    0x27ffa1f: mov    rdx,r15
    0x27ffa22: call   1f78f40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27ffa27: mov    QWORD PTR [rbx+0x48],0x0
    0x27ffa2f: add    rsp,0x10
    0x27ffa33: pop    rbx
    0x27ffa34: pop    r14
    0x27ffa36: pop    r15
    0x27ffa38: ret
    0x27ffa39: mov    r14,rax
    0x27ffa3c: mov    rdi,rbx
    0x27ffa3f: call   1e538d0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 5000, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27ffa44: mov    rdi,r14
    0x27ffa47: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27ff9f0);
}

// XP2 pending 0x27ffa50
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27ffa50: push   rbx
    0x27ffa51: mov    rbx,rdi
    0x27ffa54: lea    rdi,[rbx+0x20]
    0x27ffa58: call   1f3f860 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27ffa5d: mov    rdi,rbx
    0x27ffa60: pop    rbx
    0x27ffa61: jmp    1e538d0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 5000, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27ffa50);
}

// XP2 pending 0x27ffa90
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::destroy() {
    /* XP2 assembly
    0x27ffa90: jmp    1e214b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::clear()@plt>
    */
    xp2::unimplemented(0x27ffa90);
}

// XP2 pending 0x27ffaa0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::size() const {
    /* XP2 assembly
    0x27ffaa0: jmp    1e59e10 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 5000, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27ffaa0);
}

// XP2 pending 0x27ffab0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::capacity() const {
    /* XP2 assembly
    0x27ffab0: jmp    1fb5440 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 5000, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27ffab0);
}

// XP2 pending 0x27ffac0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::entry_size() const {
    /* XP2 assembly
    0x27ffac0: mov    eax,0x138
    0x27ffac5: ret
    */
    xp2::unimplemented(0x27ffac0);
}

// XP2 pending 0x27ffad0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::max_allocated() const {
    /* XP2 assembly
    0x27ffad0: mov    eax,DWORD PTR [rdi+0x4c]
    0x27ffad3: ret
    */
    xp2::unimplemented(0x27ffad0);
}

// XP2 pending 0x27ffb20
xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>"> && x) {
    /* XP2 assembly
    0x27ffb20: push   r14
    0x27ffb22: push   rbx
    0x27ffb23: push   rax
    0x27ffb24: mov    rbx,rdi
    0x27ffb27: call   1e7a900 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 5000, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>&&)@plt>
    0x27ffb2c: mov    r14,rax
    0x27ffb2f: test   r14,r14
    0x27ffb32: je     27ffb59
    0x27ffb34: lea    rdi,[rbx+0x20]
    0x27ffb38: lea    rsi,[rbx+0x48]
    0x27ffb3c: call   1f12ee0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27ffb41: mov    QWORD PTR [rax],r14
    0x27ffb44: mov    r14d,DWORD PTR [rbx+0x48]
    0x27ffb48: lea    eax,[r14+0x1]
    0x27ffb4c: mov    DWORD PTR [rbx+0x48],eax
    0x27ffb4f: mov    rdi,rbx
    0x27ffb52: call   1f357c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::UpdateMaxAllocated()@plt>
    0x27ffb57: jmp    27ffb5f
    0x27ffb59: mov    r14d,0xffffffff
    0x27ffb5f: mov    eax,r14d
    0x27ffb62: add    rsp,0x8
    0x27ffb66: pop    rbx
    0x27ffb67: pop    r14
    0x27ffb69: ret
    */
    xp2::unimplemented(0x27ffb20);
}

// XP2 pending 0x27ffbb0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27ffbb0: push   r14
    0x27ffbb2: push   rbx
    0x27ffbb3: push   rax
    0x27ffbb4: mov    rbx,rdi
    0x27ffbb7: mov    DWORD PTR [rsp+0x4],esi
    0x27ffbbb: add    rbx,0x20
    0x27ffbbf: lea    rsi,[rsp+0x4]
    0x27ffbc4: mov    rdi,rbx
    0x27ffbc7: call   1f6bac0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27ffbcc: mov    r14,rax
    0x27ffbcf: mov    rdi,rbx
    0x27ffbd2: call   1ef98e0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27ffbd7: cmp    r14,rax
    0x27ffbda: setne  al
    0x27ffbdd: add    rsp,0x8
    0x27ffbe1: pop    rbx
    0x27ffbe2: pop    r14
    0x27ffbe4: ret
    */
    xp2::unimplemented(0x27ffbb0);
}

// XP2 pending 0x27ffbf0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27ffbf0: push   rax
    0x27ffbf1: mov    DWORD PTR [rsp+0x4],esi
    0x27ffbf5: add    rdi,0x20
    0x27ffbf9: lea    rsi,[rsp+0x4]
    0x27ffbfe: call   1e1b870 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27ffc03: mov    rax,QWORD PTR [rax+0x8]
    0x27ffc07: pop    rcx
    0x27ffc08: ret
    */
    xp2::unimplemented(0x27ffbf0);
}

// XP2 pending 0x27ffc60
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::clear() {
    /* XP2 assembly
    0x27ffc60: push   r15
    0x27ffc62: push   r14
    0x27ffc64: push   r12
    0x27ffc66: push   rbx
    0x27ffc67: sub    rsp,0x38
    0x27ffc6b: mov    r14,rdi
    0x27ffc6e: call   1f43150 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 5000, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27ffc73: lea    rbx,[r14+0x20]
    0x27ffc77: mov    rdi,rbx
    0x27ffc7a: call   1ee1fd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27ffc7f: lea    rsi,[rip+0x5fbfa2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27ffc86: mov    r15,rsp
    0x27ffc89: mov    rdi,r15
    0x27ffc8c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27ffc91: lea    r12,[rsp+0x10]
    0x27ffc96: lea    rsi,[rsp+0x8]
    0x27ffc9b: mov    rdi,r12
    0x27ffc9e: mov    rdx,r15
    0x27ffca1: call   1f78f40 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27ffca6: mov    rdi,rbx
    0x27ffca9: mov    rsi,r12
    0x27ffcac: call   1f7f910 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27ffcb1: lea    rdi,[rsp+0x10]
    0x27ffcb6: call   1f3f860 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27ffcbb: mov    QWORD PTR [r14+0x48],0x0
    0x27ffcc3: add    rsp,0x38
    0x27ffcc7: pop    rbx
    0x27ffcc8: pop    r12
    0x27ffcca: pop    r14
    0x27ffccc: pop    r15
    0x27ffcce: ret
    0x27ffccf: mov    rbx,rax
    0x27ffcd2: lea    rdi,[rsp+0x10]
    0x27ffcd7: call   1f3f860 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27ffcdc: mov    rdi,rbx
    0x27ffcdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27ffc60);
}

// XP2 pending 0x27fff70
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27fff70: push   rbx
    0x27fff71: mov    rbx,rdi
    0x27fff74: call   1e7fea0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::size() const@plt>
    0x27fff79: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27fff7c: jbe    27fff81
    0x27fff7e: mov    DWORD PTR [rbx+0x4c],eax
    0x27fff81: pop    rbx
    0x27fff82: ret
    */
    xp2::unimplemented(0x27fff70);
}

// XP2 pending 0x2800b60
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2800b60: push   rbx
    0x2800b61: mov    rbx,rdi
    0x2800b64: call   1f326f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::FindAndRemove(unsigned int)@plt>
    0x2800b69: test   rax,rax
    0x2800b6c: je     2800b7a
    0x2800b6e: mov    rdi,rbx
    0x2800b71: mov    rsi,rax
    0x2800b74: pop    rbx
    0x2800b75: jmp    1e117d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 5000, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*)@plt>
    0x2800b7a: pop    rbx
    0x2800b7b: ret
    */
    xp2::unimplemented(0x2800b60);
}

// XP2 pending 0x2800b80
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2800b80: push   rbp
    0x2800b81: push   rbx
    0x2800b82: push   rax
    0x2800b83: mov    ebp,esi
    0x2800b85: mov    rbx,rdi
    0x2800b88: call   1e7fea0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::size() const@plt>
    0x2800b8d: test   eax,eax
    0x2800b8f: je     2800b98
    0x2800b91: add    rsp,0x8
    0x2800b95: pop    rbx
    0x2800b96: pop    rbp
    0x2800b97: ret
    0x2800b98: mov    rdi,rbx
    0x2800b9b: add    rsp,0x8
    0x2800b9f: test   ebp,ebp
    0x2800ba1: je     2800baa
    0x2800ba3: pop    rbx
    0x2800ba4: pop    rbp
    0x2800ba5: jmp    1f7c580 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::capacity() const@plt>
    0x2800baa: pop    rbx
    0x2800bab: pop    rbp
    0x2800bac: jmp    1e21470 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::destroy()@plt>
    */
    xp2::unimplemented(0x2800b80);
}

// XP2 pending 0x2800bc0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2800bc0: push   r15
    0x2800bc2: push   r14
    0x2800bc4: push   rbx
    0x2800bc5: sub    rsp,0x10
    0x2800bc9: mov    rbx,rdi
    0x2800bcc: mov    DWORD PTR [rsp+0xc],esi
    0x2800bd0: add    rbx,0x20
    0x2800bd4: lea    rsi,[rsp+0xc]
    0x2800bd9: mov    rdi,rbx
    0x2800bdc: call   1e1b870 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2800be1: mov    r14,rax
    0x2800be4: mov    rdi,rbx
    0x2800be7: call   1e79c30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x2800bec: cmp    r14,rax
    0x2800bef: je     2800c02
    0x2800bf1: mov    r15,QWORD PTR [r14+0x8]
    0x2800bf5: mov    rdi,rbx
    0x2800bf8: mov    rsi,r14
    0x2800bfb: call   1f1d250 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>*>*)@plt>
    0x2800c00: jmp    2800c05
    0x2800c02: xor    r15d,r15d
    0x2800c05: mov    rax,r15
    0x2800c08: add    rsp,0x10
    0x2800c0c: pop    rbx
    0x2800c0d: pop    r14
    0x2800c0f: pop    r15
    0x2800c11: ret
    */
    xp2::unimplemented(0x2800bc0);
}

// XP2 pending 0x27fb5a0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27fb5a0: push   r15
    0x27fb5a2: push   r14
    0x27fb5a4: push   rbx
    0x27fb5a5: sub    rsp,0x10
    0x27fb5a9: mov    rbx,rdi
    0x27fb5ac: call   1ef0fc0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27fb5b1: lea    r14,[rbx+0x20]
    0x27fb5b5: lea    rsi,[rip+0x60066c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27fb5bc: mov    r15,rsp
    0x27fb5bf: mov    rdi,r15
    0x27fb5c2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27fb5c7: lea    rsi,[rsp+0x8]
    0x27fb5cc: mov    rdi,r14
    0x27fb5cf: mov    rdx,r15
    0x27fb5d2: call   1f8ff30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27fb5d7: mov    QWORD PTR [rbx+0x48],0x0
    0x27fb5df: add    rsp,0x10
    0x27fb5e3: pop    rbx
    0x27fb5e4: pop    r14
    0x27fb5e6: pop    r15
    0x27fb5e8: ret
    0x27fb5e9: mov    r14,rax
    0x27fb5ec: mov    rdi,rbx
    0x27fb5ef: call   1e10b40 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27fb5f4: mov    rdi,r14
    0x27fb5f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27fb5a0);
}

// XP2 pending 0x27fb600
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27fb600: push   rbx
    0x27fb601: mov    rbx,rdi
    0x27fb604: lea    rdi,[rbx+0x20]
    0x27fb608: call   1eef450 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27fb60d: mov    rdi,rbx
    0x27fb610: pop    rbx
    0x27fb611: jmp    1e10b40 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27fb600);
}

// XP2 pending 0x27fb640
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::destroy() {
    /* XP2 assembly
    0x27fb640: jmp    1fa07e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::clear()@plt>
    */
    xp2::unimplemented(0x27fb640);
}

// XP2 pending 0x27fb650
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::size() const {
    /* XP2 assembly
    0x27fb650: jmp    1e64860 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27fb650);
}

// XP2 pending 0x27fb660
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::capacity() const {
    /* XP2 assembly
    0x27fb660: jmp    1e5a0d0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27fb660);
}

// XP2 pending 0x27fb670
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::entry_size() const {
    /* XP2 assembly
    0x27fb670: mov    eax,0x30
    0x27fb675: ret
    */
    xp2::unimplemented(0x27fb670);
}

// XP2 pending 0x27fb680
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::max_allocated() const {
    /* XP2 assembly
    0x27fb680: mov    eax,DWORD PTR [rdi+0x4c]
    0x27fb683: ret
    */
    xp2::unimplemented(0x27fb680);
}

// XP2 pending 0x27fb690
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::Alloc() {
    /* XP2 assembly
    0x27fb690: push   r14
    0x27fb692: push   rbx
    0x27fb693: push   rax
    0x27fb694: mov    rbx,rdi
    0x27fb697: call   1f13e20 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27fb69c: mov    r14,rax
    0x27fb69f: test   r14,r14
    0x27fb6a2: je     27fb6c9
    0x27fb6a4: lea    rdi,[rbx+0x20]
    0x27fb6a8: lea    rsi,[rbx+0x48]
    0x27fb6ac: call   1e20870 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27fb6b1: mov    QWORD PTR [rax],r14
    0x27fb6b4: mov    r14d,DWORD PTR [rbx+0x48]
    0x27fb6b8: lea    eax,[r14+0x1]
    0x27fb6bc: mov    DWORD PTR [rbx+0x48],eax
    0x27fb6bf: mov    rdi,rbx
    0x27fb6c2: call   1e31b00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::UpdateMaxAllocated()@plt>
    0x27fb6c7: jmp    27fb6cf
    0x27fb6c9: mov    r14d,0xffffffff
    0x27fb6cf: mov    eax,r14d
    0x27fb6d2: add    rsp,0x8
    0x27fb6d6: pop    rbx
    0x27fb6d7: pop    r14
    0x27fb6d9: ret
    */
    xp2::unimplemented(0x27fb690);
}

// XP2 pending 0x27fb6e0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27fb6e0: push   rax
    0x27fb6e1: mov    DWORD PTR [rsp+0x4],esi
    0x27fb6e5: add    rdi,0x20
    0x27fb6e9: lea    rsi,[rsp+0x4]
    0x27fb6ee: call   1eeb650 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27fb6f3: mov    rax,QWORD PTR [rax+0x8]
    0x27fb6f7: pop    rcx
    0x27fb6f8: ret
    */
    xp2::unimplemented(0x27fb6e0);
}

// XP2 pending 0x27fb700
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27fb700: push   r14
    0x27fb702: push   rbx
    0x27fb703: push   rax
    0x27fb704: mov    rbx,rdi
    0x27fb707: mov    DWORD PTR [rsp+0x4],esi
    0x27fb70b: add    rbx,0x20
    0x27fb70f: lea    rsi,[rsp+0x4]
    0x27fb714: mov    rdi,rbx
    0x27fb717: call   1f133d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27fb71c: mov    r14,rax
    0x27fb71f: mov    rdi,rbx
    0x27fb722: call   1f96420 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27fb727: cmp    r14,rax
    0x27fb72a: setne  al
    0x27fb72d: add    rsp,0x8
    0x27fb731: pop    rbx
    0x27fb732: pop    r14
    0x27fb734: ret
    */
    xp2::unimplemented(0x27fb700);
}

// XP2 pending 0x27fb790
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::clear() {
    /* XP2 assembly
    0x27fb790: push   r15
    0x27fb792: push   r14
    0x27fb794: push   r12
    0x27fb796: push   rbx
    0x27fb797: sub    rsp,0x38
    0x27fb79b: mov    r14,rdi
    0x27fb79e: call   1ef1f00 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27fb7a3: lea    rbx,[r14+0x20]
    0x27fb7a7: mov    rdi,rbx
    0x27fb7aa: call   1f90130 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27fb7af: lea    rsi,[rip+0x600472]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27fb7b6: mov    r15,rsp
    0x27fb7b9: mov    rdi,r15
    0x27fb7bc: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27fb7c1: lea    r12,[rsp+0x10]
    0x27fb7c6: lea    rsi,[rsp+0x8]
    0x27fb7cb: mov    rdi,r12
    0x27fb7ce: mov    rdx,r15
    0x27fb7d1: call   1f8ff30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27fb7d6: mov    rdi,rbx
    0x27fb7d9: mov    rsi,r12
    0x27fb7dc: call   1f308a0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27fb7e1: lea    rdi,[rsp+0x10]
    0x27fb7e6: call   1eef450 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27fb7eb: mov    QWORD PTR [r14+0x48],0x0
    0x27fb7f3: add    rsp,0x38
    0x27fb7f7: pop    rbx
    0x27fb7f8: pop    r12
    0x27fb7fa: pop    r14
    0x27fb7fc: pop    r15
    0x27fb7fe: ret
    0x27fb7ff: mov    rbx,rax
    0x27fb802: lea    rdi,[rsp+0x10]
    0x27fb807: call   1eef450 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27fb80c: mov    rdi,rbx
    0x27fb80f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27fb790);
}

// XP2 pending 0x27fba20
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27fba20: push   rbx
    0x27fba21: mov    rbx,rdi
    0x27fba24: call   1eee1e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::size() const@plt>
    0x27fba29: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27fba2c: jbe    27fba31
    0x27fba2e: mov    DWORD PTR [rbx+0x4c],eax
    0x27fba31: pop    rbx
    0x27fba32: ret
    */
    xp2::unimplemented(0x27fba20);
}

// XP2 pending 0x27fc370
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27fc370: push   rbx
    0x27fc371: mov    rbx,rdi
    0x27fc374: call   1f75310 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::FindAndRemove(unsigned int)@plt>
    0x27fc379: test   rax,rax
    0x27fc37c: je     27fc38a
    0x27fc37e: mov    rdi,rbx
    0x27fc381: mov    rsi,rax
    0x27fc384: pop    rbx
    0x27fc385: jmp    1ebef60 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*)@plt>
    0x27fc38a: pop    rbx
    0x27fc38b: ret
    */
    xp2::unimplemented(0x27fc370);
}

// XP2 pending 0x27fc390
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27fc390: push   rbp
    0x27fc391: push   rbx
    0x27fc392: push   rax
    0x27fc393: mov    ebp,esi
    0x27fc395: mov    rbx,rdi
    0x27fc398: call   1eee1e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::size() const@plt>
    0x27fc39d: test   eax,eax
    0x27fc39f: je     27fc3a8
    0x27fc3a1: add    rsp,0x8
    0x27fc3a5: pop    rbx
    0x27fc3a6: pop    rbp
    0x27fc3a7: ret
    0x27fc3a8: mov    rdi,rbx
    0x27fc3ab: add    rsp,0x8
    0x27fc3af: test   ebp,ebp
    0x27fc3b1: je     27fc3ba
    0x27fc3b3: pop    rbx
    0x27fc3b4: pop    rbp
    0x27fc3b5: jmp    1fae7c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::capacity() const@plt>
    0x27fc3ba: pop    rbx
    0x27fc3bb: pop    rbp
    0x27fc3bc: jmp    1e74a80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::destroy()@plt>
    */
    xp2::unimplemented(0x27fc390);
}

// XP2 pending 0x27fc3d0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27fc3d0: push   r15
    0x27fc3d2: push   r14
    0x27fc3d4: push   rbx
    0x27fc3d5: sub    rsp,0x10
    0x27fc3d9: mov    rbx,rdi
    0x27fc3dc: mov    DWORD PTR [rsp+0xc],esi
    0x27fc3e0: add    rbx,0x20
    0x27fc3e4: lea    rsi,[rsp+0xc]
    0x27fc3e9: mov    rdi,rbx
    0x27fc3ec: call   1eeb650 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27fc3f1: mov    r14,rax
    0x27fc3f4: mov    rdi,rbx
    0x27fc3f7: call   1e650c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27fc3fc: cmp    r14,rax
    0x27fc3ff: je     27fc412
    0x27fc401: mov    r15,QWORD PTR [r14+0x8]
    0x27fc405: mov    rdi,rbx
    0x27fc408: mov    rsi,r14
    0x27fc40b: call   1f5c730 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>*>*)@plt>
    0x27fc410: jmp    27fc415
    0x27fc412: xor    r15d,r15d
    0x27fc415: mov    rax,r15
    0x27fc418: add    rsp,0x10
    0x27fc41c: pop    rbx
    0x27fc41d: pop    r14
    0x27fc41f: pop    r15
    0x27fc421: ret
    */
    xp2::unimplemented(0x27fc3d0);
}

// XP2 pending 0x27fd180
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x27fd180: push   r15
    0x27fd182: push   r14
    0x27fd184: push   rbx
    0x27fd185: sub    rsp,0x10
    0x27fd189: mov    rbx,rdi
    0x27fd18c: call   1e18f60 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x27fd191: lea    r14,[rbx+0x20]
    0x27fd195: lea    rsi,[rip+0x5fea8c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27fd19c: mov    r15,rsp
    0x27fd19f: mov    rdi,r15
    0x27fd1a2: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27fd1a7: lea    rsi,[rsp+0x8]
    0x27fd1ac: mov    rdi,r14
    0x27fd1af: mov    rdx,r15
    0x27fd1b2: call   1e84410 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27fd1b7: mov    QWORD PTR [rbx+0x48],0x0
    0x27fd1bf: add    rsp,0x10
    0x27fd1c3: pop    rbx
    0x27fd1c4: pop    r14
    0x27fd1c6: pop    r15
    0x27fd1c8: ret
    0x27fd1c9: mov    r14,rax
    0x27fd1cc: mov    rdi,rbx
    0x27fd1cf: call   1e32c40 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x27fd1d4: mov    rdi,r14
    0x27fd1d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27fd180);
}

// XP2 pending 0x27fd1e0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x27fd1e0: push   rbx
    0x27fd1e1: mov    rbx,rdi
    0x27fd1e4: lea    rdi,[rbx+0x20]
    0x27fd1e8: call   1e92ef0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27fd1ed: mov    rdi,rbx
    0x27fd1f0: pop    rbx
    0x27fd1f1: jmp    1e32c40 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x27fd1e0);
}

// XP2 pending 0x27fd220
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::destroy() {
    /* XP2 assembly
    0x27fd220: jmp    1e03480 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::clear()@plt>
    */
    xp2::unimplemented(0x27fd220);
}

// XP2 pending 0x27fd230
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::size() const {
    /* XP2 assembly
    0x27fd230: jmp    1f3e000 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x27fd230);
}

// XP2 pending 0x27fd240
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::capacity() const {
    /* XP2 assembly
    0x27fd240: jmp    1f5ab60 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x27fd240);
}

// XP2 pending 0x27fd250
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::entry_size() const {
    /* XP2 assembly
    0x27fd250: mov    eax,0x30
    0x27fd255: ret
    */
    xp2::unimplemented(0x27fd250);
}

// XP2 pending 0x27fd260
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::max_allocated() const {
    /* XP2 assembly
    0x27fd260: mov    eax,DWORD PTR [rdi+0x4c]
    0x27fd263: ret
    */
    xp2::unimplemented(0x27fd260);
}

// XP2 pending 0x27fd270
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::Alloc() {
    /* XP2 assembly
    0x27fd270: push   r14
    0x27fd272: push   rbx
    0x27fd273: push   rax
    0x27fd274: mov    rbx,rdi
    0x27fd277: call   1e5d470 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x27fd27c: mov    r14,rax
    0x27fd27f: test   r14,r14
    0x27fd282: je     27fd2a9
    0x27fd284: lea    rdi,[rbx+0x20]
    0x27fd288: lea    rsi,[rbx+0x48]
    0x27fd28c: call   1e2b070 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x27fd291: mov    QWORD PTR [rax],r14
    0x27fd294: mov    r14d,DWORD PTR [rbx+0x48]
    0x27fd298: lea    eax,[r14+0x1]
    0x27fd29c: mov    DWORD PTR [rbx+0x48],eax
    0x27fd29f: mov    rdi,rbx
    0x27fd2a2: call   1f41de0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::UpdateMaxAllocated()@plt>
    0x27fd2a7: jmp    27fd2af
    0x27fd2a9: mov    r14d,0xffffffff
    0x27fd2af: mov    eax,r14d
    0x27fd2b2: add    rsp,0x8
    0x27fd2b6: pop    rbx
    0x27fd2b7: pop    r14
    0x27fd2b9: ret
    */
    xp2::unimplemented(0x27fd270);
}

// XP2 pending 0x27fd2c0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27fd2c0: push   rax
    0x27fd2c1: mov    DWORD PTR [rsp+0x4],esi
    0x27fd2c5: add    rdi,0x20
    0x27fd2c9: lea    rsi,[rsp+0x4]
    0x27fd2ce: call   1ebfda0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27fd2d3: mov    rax,QWORD PTR [rax+0x8]
    0x27fd2d7: pop    rcx
    0x27fd2d8: ret
    */
    xp2::unimplemented(0x27fd2c0);
}

// XP2 pending 0x27fd2e0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x27fd2e0: push   r14
    0x27fd2e2: push   rbx
    0x27fd2e3: push   rax
    0x27fd2e4: mov    rbx,rdi
    0x27fd2e7: mov    DWORD PTR [rsp+0x4],esi
    0x27fd2eb: add    rbx,0x20
    0x27fd2ef: lea    rsi,[rsp+0x4]
    0x27fd2f4: mov    rdi,rbx
    0x27fd2f7: call   1f37a30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x27fd2fc: mov    r14,rax
    0x27fd2ff: mov    rdi,rbx
    0x27fd302: call   1e7d330 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x27fd307: cmp    r14,rax
    0x27fd30a: setne  al
    0x27fd30d: add    rsp,0x8
    0x27fd311: pop    rbx
    0x27fd312: pop    r14
    0x27fd314: ret
    */
    xp2::unimplemented(0x27fd2e0);
}

// XP2 pending 0x27fd370
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::clear() {
    /* XP2 assembly
    0x27fd370: push   r15
    0x27fd372: push   r14
    0x27fd374: push   r12
    0x27fd376: push   rbx
    0x27fd377: sub    rsp,0x38
    0x27fd37b: mov    r14,rdi
    0x27fd37e: call   1f68b60 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x27fd383: lea    rbx,[r14+0x20]
    0x27fd387: mov    rdi,rbx
    0x27fd38a: call   1e5c9d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x27fd38f: lea    rsi,[rip+0x5fe892]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x27fd396: mov    r15,rsp
    0x27fd399: mov    rdi,r15
    0x27fd39c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27fd3a1: lea    r12,[rsp+0x10]
    0x27fd3a6: lea    rsi,[rsp+0x8]
    0x27fd3ab: mov    rdi,r12
    0x27fd3ae: mov    rdx,r15
    0x27fd3b1: call   1e84410 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x27fd3b6: mov    rdi,rbx
    0x27fd3b9: mov    rsi,r12
    0x27fd3bc: call   1f18720 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x27fd3c1: lea    rdi,[rsp+0x10]
    0x27fd3c6: call   1e92ef0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27fd3cb: mov    QWORD PTR [r14+0x48],0x0
    0x27fd3d3: add    rsp,0x38
    0x27fd3d7: pop    rbx
    0x27fd3d8: pop    r12
    0x27fd3da: pop    r14
    0x27fd3dc: pop    r15
    0x27fd3de: ret
    0x27fd3df: mov    rbx,rax
    0x27fd3e2: lea    rdi,[rsp+0x10]
    0x27fd3e7: call   1e92ef0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x27fd3ec: mov    rdi,rbx
    0x27fd3ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27fd370);
}

// XP2 pending 0x27fd600
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x27fd600: push   rbx
    0x27fd601: mov    rbx,rdi
    0x27fd604: call   1f9a8c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::size() const@plt>
    0x27fd609: cmp    eax,DWORD PTR [rbx+0x4c]
    0x27fd60c: jbe    27fd611
    0x27fd60e: mov    DWORD PTR [rbx+0x4c],eax
    0x27fd611: pop    rbx
    0x27fd612: ret
    */
    xp2::unimplemented(0x27fd600);
}

// XP2 pending 0x27fdf40
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27fdf40: push   rbx
    0x27fdf41: mov    rbx,rdi
    0x27fdf44: call   1f540f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::FindAndRemove(unsigned int)@plt>
    0x27fdf49: test   rax,rax
    0x27fdf4c: je     27fdf5a
    0x27fdf4e: mov    rdi,rbx
    0x27fdf51: mov    rsi,rax
    0x27fdf54: pop    rbx
    0x27fdf55: jmp    1f26ac0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*)@plt>
    0x27fdf5a: pop    rbx
    0x27fdf5b: ret
    */
    xp2::unimplemented(0x27fdf40);
}

// XP2 pending 0x27fdf60
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x27fdf60: push   rbp
    0x27fdf61: push   rbx
    0x27fdf62: push   rax
    0x27fdf63: mov    ebp,esi
    0x27fdf65: mov    rbx,rdi
    0x27fdf68: call   1f9a8c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::size() const@plt>
    0x27fdf6d: test   eax,eax
    0x27fdf6f: je     27fdf78
    0x27fdf71: add    rsp,0x8
    0x27fdf75: pop    rbx
    0x27fdf76: pop    rbp
    0x27fdf77: ret
    0x27fdf78: mov    rdi,rbx
    0x27fdf7b: add    rsp,0x8
    0x27fdf7f: test   ebp,ebp
    0x27fdf81: je     27fdf8a
    0x27fdf83: pop    rbx
    0x27fdf84: pop    rbp
    0x27fdf85: jmp    1f89620 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::capacity() const@plt>
    0x27fdf8a: pop    rbx
    0x27fdf8b: pop    rbp
    0x27fdf8c: jmp    1f6c720 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::destroy()@plt>
    */
    xp2::unimplemented(0x27fdf60);
}

// XP2 pending 0x27fdfa0
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x27fdfa0: push   r15
    0x27fdfa2: push   r14
    0x27fdfa4: push   rbx
    0x27fdfa5: sub    rsp,0x10
    0x27fdfa9: mov    rbx,rdi
    0x27fdfac: mov    DWORD PTR [rsp+0xc],esi
    0x27fdfb0: add    rbx,0x20
    0x27fdfb4: lea    rsi,[rsp+0xc]
    0x27fdfb9: mov    rdi,rbx
    0x27fdfbc: call   1ebfda0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x27fdfc1: mov    r14,rax
    0x27fdfc4: mov    rdi,rbx
    0x27fdfc7: call   1e56290 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x27fdfcc: cmp    r14,rax
    0x27fdfcf: je     27fdfe2
    0x27fdfd1: mov    r15,QWORD PTR [r14+0x8]
    0x27fdfd5: mov    rdi,rbx
    0x27fdfd8: mov    rsi,r14
    0x27fdfdb: call   1e27810 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>*>*)@plt>
    0x27fdfe0: jmp    27fdfe5
    0x27fdfe2: xor    r15d,r15d
    0x27fdfe5: mov    rax,r15
    0x27fdfe8: add    rsp,0x10
    0x27fdfec: pop    rbx
    0x27fdfed: pop    r14
    0x27fdfef: pop    r15
    0x27fdff1: ret
    */
    xp2::unimplemented(0x27fdfa0);
}

// XP2 pending 0x2801a40
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2801a40: push   r15
    0x2801a42: push   r14
    0x2801a44: push   rbx
    0x2801a45: sub    rsp,0x10
    0x2801a49: mov    rbx,rdi
    0x2801a4c: call   1ebe400 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x2801a51: lea    r14,[rbx+0x20]
    0x2801a55: lea    rsi,[rip+0x5fa1cc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2801a5c: mov    r15,rsp
    0x2801a5f: mov    rdi,r15
    0x2801a62: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2801a67: lea    rsi,[rsp+0x8]
    0x2801a6c: mov    rdi,r14
    0x2801a6f: mov    rdx,r15
    0x2801a72: call   1f2fe00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2801a77: mov    QWORD PTR [rbx+0x48],0x0
    0x2801a7f: add    rsp,0x10
    0x2801a83: pop    rbx
    0x2801a84: pop    r14
    0x2801a86: pop    r15
    0x2801a88: ret
    0x2801a89: mov    r14,rax
    0x2801a8c: mov    rdi,rbx
    0x2801a8f: call   1f987a0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2801a94: mov    rdi,r14
    0x2801a97: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2801a40);
}

// XP2 pending 0x2801aa0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2801aa0: push   rbx
    0x2801aa1: mov    rbx,rdi
    0x2801aa4: lea    rdi,[rbx+0x20]
    0x2801aa8: call   1e25270 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2801aad: mov    rdi,rbx
    0x2801ab0: pop    rbx
    0x2801ab1: jmp    1f987a0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2801aa0);
}

// XP2 pending 0x2801ae0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::destroy() {
    /* XP2 assembly
    0x2801ae0: jmp    1ed1c80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::clear()@plt>
    */
    xp2::unimplemented(0x2801ae0);
}

// XP2 pending 0x2801af0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::size() const {
    /* XP2 assembly
    0x2801af0: jmp    1e4fa20 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x2801af0);
}

// XP2 pending 0x2801b00
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::capacity() const {
    /* XP2 assembly
    0x2801b00: jmp    1f26d80 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x2801b00);
}

// XP2 pending 0x2801b10
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::entry_size() const {
    /* XP2 assembly
    0x2801b10: mov    eax,0x48
    0x2801b15: ret
    */
    xp2::unimplemented(0x2801b10);
}

// XP2 pending 0x2801b20
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::max_allocated() const {
    /* XP2 assembly
    0x2801b20: mov    eax,DWORD PTR [rdi+0x4c]
    0x2801b23: ret
    */
    xp2::unimplemented(0x2801b20);
}

// XP2 pending 0x2801b30
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::Alloc() {
    /* XP2 assembly
    0x2801b30: push   r14
    0x2801b32: push   rbx
    0x2801b33: push   rax
    0x2801b34: mov    rbx,rdi
    0x2801b37: call   1e5ed40 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x2801b3c: mov    r14,rax
    0x2801b3f: test   r14,r14
    0x2801b42: je     2801b69
    0x2801b44: lea    rdi,[rbx+0x20]
    0x2801b48: lea    rsi,[rbx+0x48]
    0x2801b4c: call   1f12cf0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2801b51: mov    QWORD PTR [rax],r14
    0x2801b54: mov    r14d,DWORD PTR [rbx+0x48]
    0x2801b58: lea    eax,[r14+0x1]
    0x2801b5c: mov    DWORD PTR [rbx+0x48],eax
    0x2801b5f: mov    rdi,rbx
    0x2801b62: call   1f5d1f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::UpdateMaxAllocated()@plt>
    0x2801b67: jmp    2801b6f
    0x2801b69: mov    r14d,0xffffffff
    0x2801b6f: mov    eax,r14d
    0x2801b72: add    rsp,0x8
    0x2801b76: pop    rbx
    0x2801b77: pop    r14
    0x2801b79: ret
    */
    xp2::unimplemented(0x2801b30);
}

// XP2 pending 0x2801b80
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2801b80: push   rax
    0x2801b81: mov    DWORD PTR [rsp+0x4],esi
    0x2801b85: add    rdi,0x20
    0x2801b89: lea    rsi,[rsp+0x4]
    0x2801b8e: call   1f3bfa0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2801b93: mov    rax,QWORD PTR [rax+0x8]
    0x2801b97: pop    rcx
    0x2801b98: ret
    */
    xp2::unimplemented(0x2801b80);
}

// XP2 pending 0x2801ba0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2801ba0: push   r14
    0x2801ba2: push   rbx
    0x2801ba3: push   rax
    0x2801ba4: mov    rbx,rdi
    0x2801ba7: mov    DWORD PTR [rsp+0x4],esi
    0x2801bab: add    rbx,0x20
    0x2801baf: lea    rsi,[rsp+0x4]
    0x2801bb4: mov    rdi,rbx
    0x2801bb7: call   1e05190 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x2801bbc: mov    r14,rax
    0x2801bbf: mov    rdi,rbx
    0x2801bc2: call   1f6c490 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x2801bc7: cmp    r14,rax
    0x2801bca: setne  al
    0x2801bcd: add    rsp,0x8
    0x2801bd1: pop    rbx
    0x2801bd2: pop    r14
    0x2801bd4: ret
    */
    xp2::unimplemented(0x2801ba0);
}

// XP2 pending 0x2801c30
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::clear() {
    /* XP2 assembly
    0x2801c30: push   r15
    0x2801c32: push   r14
    0x2801c34: push   r12
    0x2801c36: push   rbx
    0x2801c37: sub    rsp,0x38
    0x2801c3b: mov    r14,rdi
    0x2801c3e: call   1eedfc0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2801c43: lea    rbx,[r14+0x20]
    0x2801c47: mov    rdi,rbx
    0x2801c4a: call   1e41f50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x2801c4f: lea    rsi,[rip+0x5f9fd2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2801c56: mov    r15,rsp
    0x2801c59: mov    rdi,r15
    0x2801c5c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2801c61: lea    r12,[rsp+0x10]
    0x2801c66: lea    rsi,[rsp+0x8]
    0x2801c6b: mov    rdi,r12
    0x2801c6e: mov    rdx,r15
    0x2801c71: call   1f2fe00 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2801c76: mov    rdi,rbx
    0x2801c79: mov    rsi,r12
    0x2801c7c: call   1f85be0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2801c81: lea    rdi,[rsp+0x10]
    0x2801c86: call   1e25270 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2801c8b: mov    QWORD PTR [r14+0x48],0x0
    0x2801c93: add    rsp,0x38
    0x2801c97: pop    rbx
    0x2801c98: pop    r12
    0x2801c9a: pop    r14
    0x2801c9c: pop    r15
    0x2801c9e: ret
    0x2801c9f: mov    rbx,rax
    0x2801ca2: lea    rdi,[rsp+0x10]
    0x2801ca7: call   1e25270 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2801cac: mov    rdi,rbx
    0x2801caf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2801c30);
}

// XP2 pending 0x2801ec0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2801ec0: push   rbx
    0x2801ec1: mov    rbx,rdi
    0x2801ec4: call   1f781b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::size() const@plt>
    0x2801ec9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x2801ecc: jbe    2801ed1
    0x2801ece: mov    DWORD PTR [rbx+0x4c],eax
    0x2801ed1: pop    rbx
    0x2801ed2: ret
    */
    xp2::unimplemented(0x2801ec0);
}

// XP2 pending 0x2802810
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2802810: push   rbx
    0x2802811: mov    rbx,rdi
    0x2802814: call   1f2ff10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::FindAndRemove(unsigned int)@plt>
    0x2802819: test   rax,rax
    0x280281c: je     280282a
    0x280281e: mov    rdi,rbx
    0x2802821: mov    rsi,rax
    0x2802824: pop    rbx
    0x2802825: jmp    1ed3970 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*)@plt>
    0x280282a: pop    rbx
    0x280282b: ret
    */
    xp2::unimplemented(0x2802810);
}

// XP2 pending 0x2802830
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2802830: push   rbp
    0x2802831: push   rbx
    0x2802832: push   rax
    0x2802833: mov    ebp,esi
    0x2802835: mov    rbx,rdi
    0x2802838: call   1f781b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::size() const@plt>
    0x280283d: test   eax,eax
    0x280283f: je     2802848
    0x2802841: add    rsp,0x8
    0x2802845: pop    rbx
    0x2802846: pop    rbp
    0x2802847: ret
    0x2802848: mov    rdi,rbx
    0x280284b: add    rsp,0x8
    0x280284f: test   ebp,ebp
    0x2802851: je     280285a
    0x2802853: pop    rbx
    0x2802854: pop    rbp
    0x2802855: jmp    1ee3930 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::capacity() const@plt>
    0x280285a: pop    rbx
    0x280285b: pop    rbp
    0x280285c: jmp    1e17820 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::destroy()@plt>
    */
    xp2::unimplemented(0x2802830);
}

// XP2 pending 0x2802870
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2802870: push   r15
    0x2802872: push   r14
    0x2802874: push   rbx
    0x2802875: sub    rsp,0x10
    0x2802879: mov    rbx,rdi
    0x280287c: mov    DWORD PTR [rsp+0xc],esi
    0x2802880: add    rbx,0x20
    0x2802884: lea    rsi,[rsp+0xc]
    0x2802889: mov    rdi,rbx
    0x280288c: call   1f3bfa0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2802891: mov    r14,rax
    0x2802894: mov    rdi,rbx
    0x2802897: call   1efdb50 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x280289c: cmp    r14,rax
    0x280289f: je     28028b2
    0x28028a1: mov    r15,QWORD PTR [r14+0x8]
    0x28028a5: mov    rdi,rbx
    0x28028a8: mov    rsi,r14
    0x28028ab: call   1e97860 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>*>*)@plt>
    0x28028b0: jmp    28028b5
    0x28028b2: xor    r15d,r15d
    0x28028b5: mov    rax,r15
    0x28028b8: add    rsp,0x10
    0x28028bc: pop    rbx
    0x28028bd: pop    r14
    0x28028bf: pop    r15
    0x28028c1: ret
    */
    xp2::unimplemented(0x2802870);
}

// XP2 pending 0x2803850
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2803850: push   r15
    0x2803852: push   r14
    0x2803854: push   rbx
    0x2803855: sub    rsp,0x10
    0x2803859: mov    rbx,rdi
    0x280385c: call   1e06840 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x2803861: lea    r14,[rbx+0x20]
    0x2803865: lea    rsi,[rip+0x5f83bc]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x280386c: mov    r15,rsp
    0x280386f: mov    rdi,r15
    0x2803872: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2803877: lea    rsi,[rsp+0x8]
    0x280387c: mov    rdi,r14
    0x280387f: mov    rdx,r15
    0x2803882: call   1e5b010 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2803887: mov    QWORD PTR [rbx+0x48],0x0
    0x280388f: add    rsp,0x10
    0x2803893: pop    rbx
    0x2803894: pop    r14
    0x2803896: pop    r15
    0x2803898: ret
    0x2803899: mov    r14,rax
    0x280389c: mov    rdi,rbx
    0x280389f: call   1e388b0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x28038a4: mov    rdi,r14
    0x28038a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2803850);
}

// XP2 pending 0x28038b0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x28038b0: push   rbx
    0x28038b1: mov    rbx,rdi
    0x28038b4: lea    rdi,[rbx+0x20]
    0x28038b8: call   1e66420 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x28038bd: mov    rdi,rbx
    0x28038c0: pop    rbx
    0x28038c1: jmp    1e388b0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x28038b0);
}

// XP2 pending 0x28038f0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::destroy() {
    /* XP2 assembly
    0x28038f0: jmp    1f0d950 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::clear()@plt>
    */
    xp2::unimplemented(0x28038f0);
}

// XP2 pending 0x2803900
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::size() const {
    /* XP2 assembly
    0x2803900: jmp    1e79990 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x2803900);
}

// XP2 pending 0x2803910
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::capacity() const {
    /* XP2 assembly
    0x2803910: jmp    1e43740 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x2803910);
}

// XP2 pending 0x2803920
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::entry_size() const {
    /* XP2 assembly
    0x2803920: mov    eax,0x38
    0x2803925: ret
    */
    xp2::unimplemented(0x2803920);
}

// XP2 pending 0x2803930
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::max_allocated() const {
    /* XP2 assembly
    0x2803930: mov    eax,DWORD PTR [rdi+0x4c]
    0x2803933: ret
    */
    xp2::unimplemented(0x2803930);
}

// XP2 pending 0x2803940
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::Alloc() {
    /* XP2 assembly
    0x2803940: push   r14
    0x2803942: push   rbx
    0x2803943: push   rax
    0x2803944: mov    rbx,rdi
    0x2803947: call   1f29af0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x280394c: mov    r14,rax
    0x280394f: test   r14,r14
    0x2803952: je     2803979
    0x2803954: lea    rdi,[rbx+0x20]
    0x2803958: lea    rsi,[rbx+0x48]
    0x280395c: call   1e67150 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2803961: mov    QWORD PTR [rax],r14
    0x2803964: mov    r14d,DWORD PTR [rbx+0x48]
    0x2803968: lea    eax,[r14+0x1]
    0x280396c: mov    DWORD PTR [rbx+0x48],eax
    0x280396f: mov    rdi,rbx
    0x2803972: call   1f8ea20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::UpdateMaxAllocated()@plt>
    0x2803977: jmp    280397f
    0x2803979: mov    r14d,0xffffffff
    0x280397f: mov    eax,r14d
    0x2803982: add    rsp,0x8
    0x2803986: pop    rbx
    0x2803987: pop    r14
    0x2803989: ret
    */
    xp2::unimplemented(0x2803940);
}

// XP2 pending 0x2803990
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2803990: push   rax
    0x2803991: mov    DWORD PTR [rsp+0x4],esi
    0x2803995: add    rdi,0x20
    0x2803999: lea    rsi,[rsp+0x4]
    0x280399e: call   1f80150 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x28039a3: mov    rax,QWORD PTR [rax+0x8]
    0x28039a7: pop    rcx
    0x28039a8: ret
    */
    xp2::unimplemented(0x2803990);
}

// XP2 pending 0x28039b0
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x28039b0: push   r14
    0x28039b2: push   rbx
    0x28039b3: push   rax
    0x28039b4: mov    rbx,rdi
    0x28039b7: mov    DWORD PTR [rsp+0x4],esi
    0x28039bb: add    rbx,0x20
    0x28039bf: lea    rsi,[rsp+0x4]
    0x28039c4: mov    rdi,rbx
    0x28039c7: call   1fad750 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x28039cc: mov    r14,rax
    0x28039cf: mov    rdi,rbx
    0x28039d2: call   1e23eb0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x28039d7: cmp    r14,rax
    0x28039da: setne  al
    0x28039dd: add    rsp,0x8
    0x28039e1: pop    rbx
    0x28039e2: pop    r14
    0x28039e4: ret
    */
    xp2::unimplemented(0x28039b0);
}

// XP2 pending 0x2803a40
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::clear() {
    /* XP2 assembly
    0x2803a40: push   r15
    0x2803a42: push   r14
    0x2803a44: push   r12
    0x2803a46: push   rbx
    0x2803a47: sub    rsp,0x38
    0x2803a4b: mov    r14,rdi
    0x2803a4e: call   1f961e0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2803a53: lea    rbx,[r14+0x20]
    0x2803a57: mov    rdi,rbx
    0x2803a5a: call   1eec6d0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x2803a5f: lea    rsi,[rip+0x5f81c2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2803a66: mov    r15,rsp
    0x2803a69: mov    rdi,r15
    0x2803a6c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2803a71: lea    r12,[rsp+0x10]
    0x2803a76: lea    rsi,[rsp+0x8]
    0x2803a7b: mov    rdi,r12
    0x2803a7e: mov    rdx,r15
    0x2803a81: call   1e5b010 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2803a86: mov    rdi,rbx
    0x2803a89: mov    rsi,r12
    0x2803a8c: call   1e740f0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2803a91: lea    rdi,[rsp+0x10]
    0x2803a96: call   1e66420 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2803a9b: mov    QWORD PTR [r14+0x48],0x0
    0x2803aa3: add    rsp,0x38
    0x2803aa7: pop    rbx
    0x2803aa8: pop    r12
    0x2803aaa: pop    r14
    0x2803aac: pop    r15
    0x2803aae: ret
    0x2803aaf: mov    rbx,rax
    0x2803ab2: lea    rdi,[rsp+0x10]
    0x2803ab7: call   1e66420 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x2803abc: mov    rdi,rbx
    0x2803abf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2803a40);
}

// XP2 pending 0x2803cd0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x2803cd0: push   rbx
    0x2803cd1: mov    rbx,rdi
    0x2803cd4: call   1f38a00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::size() const@plt>
    0x2803cd9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x2803cdc: jbe    2803ce1
    0x2803cde: mov    DWORD PTR [rbx+0x4c],eax
    0x2803ce1: pop    rbx
    0x2803ce2: ret
    */
    xp2::unimplemented(0x2803cd0);
}

// XP2 pending 0x2804620
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2804620: push   rbx
    0x2804621: mov    rbx,rdi
    0x2804624: call   1e68d10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::FindAndRemove(unsigned int)@plt>
    0x2804629: test   rax,rax
    0x280462c: je     280463a
    0x280462e: mov    rdi,rbx
    0x2804631: mov    rsi,rax
    0x2804634: pop    rbx
    0x2804635: jmp    1eac5e0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*)@plt>
    0x280463a: pop    rbx
    0x280463b: ret
    */
    xp2::unimplemented(0x2804620);
}

// XP2 pending 0x2804640
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2804640: push   rbp
    0x2804641: push   rbx
    0x2804642: push   rax
    0x2804643: mov    ebp,esi
    0x2804645: mov    rbx,rdi
    0x2804648: call   1f38a00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::size() const@plt>
    0x280464d: test   eax,eax
    0x280464f: je     2804658
    0x2804651: add    rsp,0x8
    0x2804655: pop    rbx
    0x2804656: pop    rbp
    0x2804657: ret
    0x2804658: mov    rdi,rbx
    0x280465b: add    rsp,0x8
    0x280465f: test   ebp,ebp
    0x2804661: je     280466a
    0x2804663: pop    rbx
    0x2804664: pop    rbp
    0x2804665: jmp    1e3b040 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::capacity() const@plt>
    0x280466a: pop    rbx
    0x280466b: pop    rbp
    0x280466c: jmp    1f9b830 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::destroy()@plt>
    */
    xp2::unimplemented(0x2804640);
}

// XP2 pending 0x2804680
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2804680: push   r15
    0x2804682: push   r14
    0x2804684: push   rbx
    0x2804685: sub    rsp,0x10
    0x2804689: mov    rbx,rdi
    0x280468c: mov    DWORD PTR [rsp+0xc],esi
    0x2804690: add    rbx,0x20
    0x2804694: lea    rsi,[rsp+0xc]
    0x2804699: mov    rdi,rbx
    0x280469c: call   1f80150 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x28046a1: mov    r14,rax
    0x28046a4: mov    rdi,rbx
    0x28046a7: call   1e1b350 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x28046ac: cmp    r14,rax
    0x28046af: je     28046c2
    0x28046b1: mov    r15,QWORD PTR [r14+0x8]
    0x28046b5: mov    rdi,rbx
    0x28046b8: mov    rsi,r14
    0x28046bb: call   1eb3850 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>*>*)@plt>
    0x28046c0: jmp    28046c5
    0x28046c2: xor    r15d,r15d
    0x28046c5: mov    rax,r15
    0x28046c8: add    rsp,0x10
    0x28046cc: pop    rbx
    0x28046cd: pop    r14
    0x28046cf: pop    r15
    0x28046d1: ret
    */
    xp2::unimplemented(0x2804680);
}

// XP2 pending 0x2808520
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2808520: push   r15
    0x2808522: push   r14
    0x2808524: push   rbx
    0x2808525: sub    rsp,0x10
    0x2808529: mov    rbx,rdi
    0x280852c: call   1ec3dc0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x2808531: lea    r14,[rbx+0x20]
    0x2808535: lea    rsi,[rip+0x5f36ec]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x280853c: mov    r15,rsp
    0x280853f: mov    rdi,r15
    0x2808542: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2808547: lea    rsi,[rsp+0x8]
    0x280854c: mov    rdi,r14
    0x280854f: mov    rdx,r15
    0x2808552: call   1e02330 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2808557: mov    QWORD PTR [rbx+0x48],0x0
    0x280855f: add    rsp,0x10
    0x2808563: pop    rbx
    0x2808564: pop    r14
    0x2808566: pop    r15
    0x2808568: ret
    0x2808569: mov    r14,rax
    0x280856c: mov    rdi,rbx
    0x280856f: call   1e9c670 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x2808574: mov    rdi,r14
    0x2808577: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2808520);
}

// XP2 pending 0x2808580
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x2808580: push   rbx
    0x2808581: mov    rbx,rdi
    0x2808584: lea    rdi,[rbx+0x20]
    0x2808588: call   1ec8cc0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x280858d: mov    rdi,rbx
    0x2808590: pop    rbx
    0x2808591: jmp    1e9c670 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x2808580);
}

// XP2 pending 0x28085c0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::destroy() {
    /* XP2 assembly
    0x28085c0: jmp    1f3f600 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::clear()@plt>
    */
    xp2::unimplemented(0x28085c0);
}

// XP2 pending 0x28085d0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::size() const {
    /* XP2 assembly
    0x28085d0: jmp    1ec1100 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x28085d0);
}

// XP2 pending 0x28085e0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::capacity() const {
    /* XP2 assembly
    0x28085e0: jmp    1e2f050 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x28085e0);
}

// XP2 pending 0x28085f0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::entry_size() const {
    /* XP2 assembly
    0x28085f0: mov    eax,0x28
    0x28085f5: ret
    */
    xp2::unimplemented(0x28085f0);
}

// XP2 pending 0x2808600
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::max_allocated() const {
    /* XP2 assembly
    0x2808600: mov    eax,DWORD PTR [rdi+0x4c]
    0x2808603: ret
    */
    xp2::unimplemented(0x2808600);
}

// XP2 pending 0x2808610
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::Alloc() {
    /* XP2 assembly
    0x2808610: push   r14
    0x2808612: push   rbx
    0x2808613: push   rax
    0x2808614: mov    rbx,rdi
    0x2808617: call   1e5c960 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x280861c: mov    r14,rax
    0x280861f: test   r14,r14
    0x2808622: je     2808649
    0x2808624: lea    rdi,[rbx+0x20]
    0x2808628: lea    rsi,[rbx+0x48]
    0x280862c: call   1f82350 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x2808631: mov    QWORD PTR [rax],r14
    0x2808634: mov    r14d,DWORD PTR [rbx+0x48]
    0x2808638: lea    eax,[r14+0x1]
    0x280863c: mov    DWORD PTR [rbx+0x48],eax
    0x280863f: mov    rdi,rbx
    0x2808642: call   1f3b7c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::UpdateMaxAllocated()@plt>
    0x2808647: jmp    280864f
    0x2808649: mov    r14d,0xffffffff
    0x280864f: mov    eax,r14d
    0x2808652: add    rsp,0x8
    0x2808656: pop    rbx
    0x2808657: pop    r14
    0x2808659: ret
    */
    xp2::unimplemented(0x2808610);
}

// XP2 pending 0x2808660
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2808660: push   rax
    0x2808661: mov    DWORD PTR [rsp+0x4],esi
    0x2808665: add    rdi,0x20
    0x2808669: lea    rsi,[rsp+0x4]
    0x280866e: call   1f53180 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2808673: mov    rax,QWORD PTR [rax+0x8]
    0x2808677: pop    rcx
    0x2808678: ret
    */
    xp2::unimplemented(0x2808660);
}

// XP2 pending 0x2808680
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x2808680: push   r14
    0x2808682: push   rbx
    0x2808683: push   rax
    0x2808684: mov    rbx,rdi
    0x2808687: mov    DWORD PTR [rsp+0x4],esi
    0x280868b: add    rbx,0x20
    0x280868f: lea    rsi,[rsp+0x4]
    0x2808694: mov    rdi,rbx
    0x2808697: call   1ead4c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x280869c: mov    r14,rax
    0x280869f: mov    rdi,rbx
    0x28086a2: call   1eec5c0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x28086a7: cmp    r14,rax
    0x28086aa: setne  al
    0x28086ad: add    rsp,0x8
    0x28086b1: pop    rbx
    0x28086b2: pop    r14
    0x28086b4: ret
    */
    xp2::unimplemented(0x2808680);
}

// XP2 pending 0x2808710
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::clear() {
    /* XP2 assembly
    0x2808710: push   r15
    0x2808712: push   r14
    0x2808714: push   r12
    0x2808716: push   rbx
    0x2808717: sub    rsp,0x38
    0x280871b: mov    r14,rdi
    0x280871e: call   1e69330 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x2808723: lea    rbx,[r14+0x20]
    0x2808727: mov    rdi,rbx
    0x280872a: call   1e0d130 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x280872f: lea    rsi,[rip+0x5f34f2]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x2808736: mov    r15,rsp
    0x2808739: mov    rdi,r15
    0x280873c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x2808741: lea    r12,[rsp+0x10]
    0x2808746: lea    rsi,[rsp+0x8]
    0x280874b: mov    rdi,r12
    0x280874e: mov    rdx,r15
    0x2808751: call   1e02330 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x2808756: mov    rdi,rbx
    0x2808759: mov    rsi,r12
    0x280875c: call   1ea4d60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x2808761: lea    rdi,[rsp+0x10]
    0x2808766: call   1ec8cc0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x280876b: mov    QWORD PTR [r14+0x48],0x0
    0x2808773: add    rsp,0x38
    0x2808777: pop    rbx
    0x2808778: pop    r12
    0x280877a: pop    r14
    0x280877c: pop    r15
    0x280877e: ret
    0x280877f: mov    rbx,rax
    0x2808782: lea    rdi,[rsp+0x10]
    0x2808787: call   1ec8cc0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x280878c: mov    rdi,rbx
    0x280878f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2808710);
}

// XP2 pending 0x28089a0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x28089a0: push   rbx
    0x28089a1: mov    rbx,rdi
    0x28089a4: call   1e94a00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::size() const@plt>
    0x28089a9: cmp    eax,DWORD PTR [rbx+0x4c]
    0x28089ac: jbe    28089b1
    0x28089ae: mov    DWORD PTR [rbx+0x4c],eax
    0x28089b1: pop    rbx
    0x28089b2: ret
    */
    xp2::unimplemented(0x28089a0);
}

// XP2 pending 0x28092f0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x28092f0: push   rbx
    0x28092f1: mov    rbx,rdi
    0x28092f4: call   1eeca10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::FindAndRemove(unsigned int)@plt>
    0x28092f9: test   rax,rax
    0x28092fc: je     280930a
    0x28092fe: mov    rdi,rbx
    0x2809301: mov    rsi,rax
    0x2809304: pop    rbx
    0x2809305: jmp    1e7b1e0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*)@plt>
    0x280930a: pop    rbx
    0x280930b: ret
    */
    xp2::unimplemented(0x28092f0);
}

// XP2 pending 0x2809310
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x2809310: push   rbp
    0x2809311: push   rbx
    0x2809312: push   rax
    0x2809313: mov    ebp,esi
    0x2809315: mov    rbx,rdi
    0x2809318: call   1e94a00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::size() const@plt>
    0x280931d: test   eax,eax
    0x280931f: je     2809328
    0x2809321: add    rsp,0x8
    0x2809325: pop    rbx
    0x2809326: pop    rbp
    0x2809327: ret
    0x2809328: mov    rdi,rbx
    0x280932b: add    rsp,0x8
    0x280932f: test   ebp,ebp
    0x2809331: je     280933a
    0x2809333: pop    rbx
    0x2809334: pop    rbp
    0x2809335: jmp    1f8e4b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::capacity() const@plt>
    0x280933a: pop    rbx
    0x280933b: pop    rbp
    0x280933c: jmp    1e35d10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::destroy()@plt>
    */
    xp2::unimplemented(0x2809310);
}

// XP2 pending 0x2809350
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x2809350: push   r15
    0x2809352: push   r14
    0x2809354: push   rbx
    0x2809355: sub    rsp,0x10
    0x2809359: mov    rbx,rdi
    0x280935c: mov    DWORD PTR [rsp+0xc],esi
    0x2809360: add    rbx,0x20
    0x2809364: lea    rsi,[rsp+0xc]
    0x2809369: mov    rdi,rbx
    0x280936c: call   1f53180 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x2809371: mov    r14,rax
    0x2809374: mov    rdi,rbx
    0x2809377: call   1fa8740 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x280937c: cmp    r14,rax
    0x280937f: je     2809392
    0x2809381: mov    r15,QWORD PTR [r14+0x8]
    0x2809385: mov    rdi,rbx
    0x2809388: mov    rsi,r14
    0x280938b: call   1e15450 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>*>*)@plt>
    0x2809390: jmp    2809395
    0x2809392: xor    r15d,r15d
    0x2809395: mov    rax,r15
    0x2809398: add    rsp,0x10
    0x280939c: pop    rbx
    0x280939d: pop    r14
    0x280939f: pop    r15
    0x28093a1: ret
    */
    xp2::unimplemented(0x2809350);
}

// XP2 pending 0x2809ff0
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::KeyedBlockContainer() {
    /* XP2 assembly
    0x2809ff0: push   r15
    0x2809ff2: push   r14
    0x2809ff4: push   rbx
    0x2809ff5: sub    rsp,0x10
    0x2809ff9: mov    rbx,rdi
    0x2809ffc: call   1f56940 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::CustomIterableBlockAllocator(Platform::StaticHeapAllocator<51, 1005375309>)@plt>
    0x280a001: lea    r14,[rbx+0x20]
    0x280a005: lea    rsi,[rip+0x5f1c1c]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x280a00c: mov    r15,rsp
    0x280a00f: mov    rdi,r15
    0x280a012: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x280a017: lea    rsi,[rsp+0x8]
    0x280a01c: mov    rdi,r14
    0x280a01f: mov    rdx,r15
    0x280a022: call   1e89a30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x280a027: mov    QWORD PTR [rbx+0x48],0x0
    0x280a02f: add    rsp,0x10
    0x280a033: pop    rbx
    0x280a034: pop    r14
    0x280a036: pop    r15
    0x280a038: ret
    0x280a039: mov    r14,rax
    0x280a03c: mov    rdi,rbx
    0x280a03f: call   1f693f0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    0x280a044: mov    rdi,r14
    0x280a047: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2809ff0);
}

// XP2 pending 0x280a050
KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::~KeyedBlockContainer() {
    /* XP2 assembly
    0x280a050: push   rbx
    0x280a051: mov    rbx,rdi
    0x280a054: lea    rdi,[rbx+0x20]
    0x280a058: call   1eda430 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x280a05d: mov    rdi,rbx
    0x280a060: pop    rbx
    0x280a061: jmp    1f693f0 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::~CustomBlockAllocator()@plt>
    */
    xp2::unimplemented(0x280a050);
}

// XP2 pending 0x280a090
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::destroy() {
    /* XP2 assembly
    0x280a090: jmp    1f0bca0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::clear()@plt>
    */
    xp2::unimplemented(0x280a090);
}

// XP2 pending 0x280a0a0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::size() const {
    /* XP2 assembly
    0x280a0a0: jmp    1e58200 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::size() const@plt>
    */
    xp2::unimplemented(0x280a0a0);
}

// XP2 pending 0x280a0b0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::capacity() const {
    /* XP2 assembly
    0x280a0b0: jmp    1e23700 <Types::CustomBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Capacity() const@plt>
    */
    xp2::unimplemented(0x280a0b0);
}

// XP2 pending 0x280a0c0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::entry_size() const {
    /* XP2 assembly
    0x280a0c0: mov    eax,0x28
    0x280a0c5: ret
    */
    xp2::unimplemented(0x280a0c0);
}

// XP2 pending 0x280a0d0
unsigned int KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::max_allocated() const {
    /* XP2 assembly
    0x280a0d0: mov    eax,DWORD PTR [rdi+0x4c]
    0x280a0d3: ret
    */
    xp2::unimplemented(0x280a0d0);
}

// XP2 pending 0x280a0e0
xp2::Type<"KeyType"> KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::Alloc() {
    /* XP2 assembly
    0x280a0e0: push   r14
    0x280a0e2: push   rbx
    0x280a0e3: push   rax
    0x280a0e4: mov    rbx,rdi
    0x280a0e7: call   1f8d2d0 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Alloc()@plt>
    0x280a0ec: mov    r14,rax
    0x280a0ef: test   r14,r14
    0x280a0f2: je     280a119
    0x280a0f4: lea    rdi,[rbx+0x20]
    0x280a0f8: lea    rsi,[rbx+0x48]
    0x280a0fc: call   1f5cea0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x280a101: mov    QWORD PTR [rax],r14
    0x280a104: mov    r14d,DWORD PTR [rbx+0x48]
    0x280a108: lea    eax,[r14+0x1]
    0x280a10c: mov    DWORD PTR [rbx+0x48],eax
    0x280a10f: mov    rdi,rbx
    0x280a112: call   1fb8710 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::UpdateMaxAllocated()@plt>
    0x280a117: jmp    280a11f
    0x280a119: mov    r14d,0xffffffff
    0x280a11f: mov    eax,r14d
    0x280a122: add    rsp,0x8
    0x280a126: pop    rbx
    0x280a127: pop    r14
    0x280a129: ret
    */
    xp2::unimplemented(0x280a0e0);
}

// XP2 pending 0x280a130
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>"> & KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::operator[](xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x280a130: push   rax
    0x280a131: mov    DWORD PTR [rsp+0x4],esi
    0x280a135: add    rdi,0x20
    0x280a139: lea    rsi,[rsp+0x4]
    0x280a13e: call   1e54fd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x280a143: mov    rax,QWORD PTR [rax+0x8]
    0x280a147: pop    rcx
    0x280a148: ret
    */
    xp2::unimplemented(0x280a130);
}

// XP2 pending 0x280a150
bool KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::is_element_valid(xp2::Type<"KeyType"> key) const {
    /* XP2 assembly
    0x280a150: push   r14
    0x280a152: push   rbx
    0x280a153: push   rax
    0x280a154: mov    rbx,rdi
    0x280a157: mov    DWORD PTR [rsp+0x4],esi
    0x280a15b: add    rbx,0x20
    0x280a15f: lea    rsi,[rsp+0x4]
    0x280a164: mov    rdi,rbx
    0x280a167: call   1fb3a60 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&) const@plt>
    0x280a16c: mov    r14,rax
    0x280a16f: mov    rdi,rbx
    0x280a172: call   1ea97b0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end() const@plt>
    0x280a177: cmp    r14,rax
    0x280a17a: setne  al
    0x280a17d: add    rsp,0x8
    0x280a181: pop    rbx
    0x280a182: pop    r14
    0x280a184: ret
    */
    xp2::unimplemented(0x280a150);
}

// XP2 pending 0x280a1e0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::clear() {
    /* XP2 assembly
    0x280a1e0: push   r15
    0x280a1e2: push   r14
    0x280a1e4: push   r12
    0x280a1e6: push   rbx
    0x280a1e7: sub    rsp,0x38
    0x280a1eb: mov    r14,rdi
    0x280a1ee: call   1e5e000 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Clear()@plt>
    0x280a1f3: lea    rbx,[r14+0x20]
    0x280a1f7: mov    rdi,rbx
    0x280a1fa: call   1e9bea0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::clear()@plt>
    0x280a1ff: lea    rsi,[rip+0x5f1a22]        # 2dfbc28 <RecycledIDContainerVersion_Current+0x4>
    0x280a206: mov    r15,rsp
    0x280a209: mov    rdi,r15
    0x280a20c: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x280a211: lea    r12,[rsp+0x10]
    0x280a216: lea    rsi,[rsp+0x8]
    0x280a21b: mov    rdi,r12
    0x280a21e: mov    rdx,r15
    0x280a221: call   1e89a30 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::vector_map(eastl::less<unsigned int> const&, eastl::allocator const&)@plt>
    0x280a226: mov    rdi,rbx
    0x280a229: mov    rsi,r12
    0x280a22c: call   1ea2e10 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::operator=(eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator> const&)@plt>
    0x280a231: lea    rdi,[rsp+0x10]
    0x280a236: call   1eda430 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x280a23b: mov    QWORD PTR [r14+0x48],0x0
    0x280a243: add    rsp,0x38
    0x280a247: pop    rbx
    0x280a248: pop    r12
    0x280a24a: pop    r14
    0x280a24c: pop    r15
    0x280a24e: ret
    0x280a24f: mov    rbx,rax
    0x280a252: lea    rdi,[rsp+0x10]
    0x280a257: call   1eda430 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::~vector_map()@plt>
    0x280a25c: mov    rdi,rbx
    0x280a25f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x280a1e0);
}

// XP2 pending 0x280a470
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::UpdateMaxAllocated() {
    /* XP2 assembly
    0x280a470: push   rbx
    0x280a471: mov    rbx,rdi
    0x280a474: call   1e7fba0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::size() const@plt>
    0x280a479: cmp    eax,DWORD PTR [rbx+0x4c]
    0x280a47c: jbe    280a481
    0x280a47e: mov    DWORD PTR [rbx+0x4c],eax
    0x280a481: pop    rbx
    0x280a482: ret
    */
    xp2::unimplemented(0x280a470);
}

// XP2 pending 0x280adc0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::Free(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x280adc0: push   rbx
    0x280adc1: mov    rbx,rdi
    0x280adc4: call   1f05290 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::FindAndRemove(unsigned int)@plt>
    0x280adc9: test   rax,rax
    0x280adcc: je     280adda
    0x280adce: mov    rdi,rbx
    0x280add1: mov    rsi,rax
    0x280add4: pop    rbx
    0x280add5: jmp    1e19910 <Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>::Free(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*)@plt>
    0x280adda: pop    rbx
    0x280addb: ret
    */
    xp2::unimplemented(0x280adc0);
}

// XP2 pending 0x280ade0
void KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::max_reserve(unsigned int uiMaxReservedEntries) {
    /* XP2 assembly
    0x280ade0: push   rbp
    0x280ade1: push   rbx
    0x280ade2: push   rax
    0x280ade3: mov    ebp,esi
    0x280ade5: mov    rbx,rdi
    0x280ade8: call   1e7fba0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::size() const@plt>
    0x280aded: test   eax,eax
    0x280adef: je     280adf8
    0x280adf1: add    rsp,0x8
    0x280adf5: pop    rbx
    0x280adf6: pop    rbp
    0x280adf7: ret
    0x280adf8: mov    rdi,rbx
    0x280adfb: add    rsp,0x8
    0x280adff: test   ebp,ebp
    0x280ae01: je     280ae0a
    0x280ae03: pop    rbx
    0x280ae04: pop    rbp
    0x280ae05: jmp    1e9b470 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::capacity() const@plt>
    0x280ae0a: pop    rbx
    0x280ae0b: pop    rbp
    0x280ae0c: jmp    1e90000 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::destroy()@plt>
    */
    xp2::unimplemented(0x280ade0);
}

// XP2 pending 0x280ae20
xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>"> * KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">>::FindAndRemove(xp2::Type<"KeyType"> key) {
    /* XP2 assembly
    0x280ae20: push   r15
    0x280ae22: push   r14
    0x280ae24: push   rbx
    0x280ae25: sub    rsp,0x10
    0x280ae29: mov    rbx,rdi
    0x280ae2c: mov    DWORD PTR [rsp+0xc],esi
    0x280ae30: add    rbx,0x20
    0x280ae34: lea    rsi,[rsp+0xc]
    0x280ae39: mov    rdi,rbx
    0x280ae3c: call   1e54fd0 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::find(unsigned int const&)@plt>
    0x280ae41: mov    r14,rax
    0x280ae44: mov    rdi,rbx
    0x280ae47: call   1f95f10 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::end()@plt>
    0x280ae4c: cmp    r14,rax
    0x280ae4f: je     280ae62
    0x280ae51: mov    r15,QWORD PTR [r14+0x8]
    0x280ae55: mov    rdi,rbx
    0x280ae58: mov    rsi,r14
    0x280ae5b: call   1e67e80 <eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*, eastl::less<unsigned int>, eastl::allocator>::erase(eastl::pair<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>*>*)@plt>
    0x280ae60: jmp    280ae65
    0x280ae62: xor    r15d,r15d
    0x280ae65: mov    rax,r15
    0x280ae68: add    rsp,0x10
    0x280ae6c: pop    rbx
    0x280ae6d: pop    r14
    0x280ae6f: pop    r15
    0x280ae71: ret
    */
    xp2::unimplemented(0x280ae20);
}

} // namespace xp2::GameCore::Cache
