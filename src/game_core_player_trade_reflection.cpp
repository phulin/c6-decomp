
#if 0 // XP2 scaffold
// GameCore::PlayerTrade::Reflection::Variants1
// XP2 pending 0x27eefd0
GameCore::PlayerTrade::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x27eefd0: add    rdi,0x18
    0x27eefd4: jmp    1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x27eefd0";
}
// XP2 pending 0x27eefe0
GameCore::PlayerTrade::Reflection::Variants1::~Variants1() {
    /* XP2 assembly
    0x27eefe0: add    rdi,0x18
    0x27eefe4: jmp    1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x27eefe0";
}
// XP2 pending 0x27eeff0
GameCore::PlayerTrade::Reflection::Variants1 & GameCore::PlayerTrade::Reflection::Variants1::operator=(const GameCore::PlayerTrade::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27eeff0: push   rbx
    0x27eeff1: mov    rbx,rdi
    0x27eeff4: mov    eax,DWORD PTR [rsi+0x10]
    0x27eeff7: mov    DWORD PTR [rbx+0x10],eax
    0x27eeffa: movups xmm0,XMMWORD PTR [rsi]
    0x27eeffd: movups XMMWORD PTR [rbx],xmm0
    0x27ef000: lea    rdi,[rbx+0x18]
    0x27ef004: add    rsi,0x18
    0x27ef008: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x27ef00d: mov    rax,rbx
    0x27ef010: pop    rbx
    0x27ef011: ret
    */
    throw "TODO: reconstruct 0x27eeff0";
}
// XP2 pending 0x27efa10
GameCore::PlayerTrade::Reflection::Variants1::Variants1(GameCore::PlayerTrade::Reflection::Variants1 &&) {
    /* XP2 assembly
    0x27efa10: mov    eax,DWORD PTR [rsi+0x10]
    0x27efa13: mov    DWORD PTR [rdi+0x10],eax
    0x27efa16: movups xmm0,XMMWORD PTR [rsi]
    0x27efa19: movups XMMWORD PTR [rdi],xmm0
    0x27efa1c: add    rdi,0x18
    0x27efa20: add    rsi,0x18
    0x27efa24: jmp    1e05670 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    */
    throw "TODO: reconstruct 0x27efa10";
}
// XP2 pending 0x27f0010
GameCore::PlayerTrade::Reflection::Variants1::Variants1(const GameCore::PlayerTrade::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27f0010: mov    eax,DWORD PTR [rsi+0x10]
    0x27f0013: mov    DWORD PTR [rdi+0x10],eax
    0x27f0016: movups xmm0,XMMWORD PTR [rsi]
    0x27f0019: movups XMMWORD PTR [rdi],xmm0
    0x27f001c: add    rdi,0x18
    0x27f0020: add    rsi,0x18
    0x27f0024: jmp    1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x27f0010";
}
#endif // XP2 scaffold
