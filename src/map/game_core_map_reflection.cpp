
#if 0 // XP2 scaffold
// GameCore::Map::Reflection::Resources1
// XP2 pending 0x27c40b0
GameCore::Map::Reflection::Resources1::Resources1() {
    /* XP2 assembly
    0x27c40b0: push   r14
    0x27c40b2: push   rbx
    0x27c40b3: push   rax
    0x27c40b4: mov    rbx,rdi
    0x27c40b7: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x27c40bc: lea    rdi,[rbx+0x20]
    0x27c40c0: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x27c40c5: add    rsp,0x8
    0x27c40c9: pop    rbx
    0x27c40ca: pop    r14
    0x27c40cc: ret
    0x27c40cd: mov    r14,rax
    0x27c40d0: mov    rdi,rbx
    0x27c40d3: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x27c40d8: mov    rdi,r14
    0x27c40db: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27c40b0";
}
// XP2 pending 0x27c4150
GameCore::Map::Reflection::Resources1::~Resources1() {
    /* XP2 assembly
    0x27c4150: push   rbx
    0x27c4151: mov    rbx,rdi
    0x27c4154: lea    rdi,[rbx+0x20]
    0x27c4158: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x27c415d: mov    rdi,rbx
    0x27c4160: pop    rbx
    0x27c4161: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x27c4150";
}
#endif // XP2 scaffold
