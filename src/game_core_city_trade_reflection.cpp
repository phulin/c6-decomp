
#if 0 // XP2 scaffold
// GameCore::CityTrade::Reflection::CityRouteInfo1
// XP2 pending 0x27185a0
GameCore::CityTrade::Reflection::CityRouteInfo1::~CityRouteInfo1() {
    /* XP2 assembly
    0x27185a0: push   rbx
    0x27185a1: mov    rbx,rdi
    0x27185a4: lea    rdi,[rbx+0x38]
    0x27185a8: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x27185ad: add    rbx,0x18
    0x27185b1: mov    rdi,rbx
    0x27185b4: pop    rbx
    0x27185b5: jmp    1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x27185a0";
}
// XP2 pending 0x2721640
GameCore::CityTrade::Reflection::CityRouteInfo1 & GameCore::CityTrade::Reflection::CityRouteInfo1::operator=(const GameCore::CityTrade::Reflection::CityRouteInfo1 &) {
    /* XP2 assembly
    0x2721640: push   r14
    0x2721642: push   rbx
    0x2721643: push   rax
    0x2721644: mov    rbx,rsi
    0x2721647: mov    r14,rdi
    0x272164a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x272164f: lea    rdi,[r14+0x8]
    0x2721653: lea    rsi,[rbx+0x8]
    0x2721657: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x272165c: lea    rdi,[r14+0x10]
    0x2721660: lea    rsi,[rbx+0x10]
    0x2721664: call   1ee1df0 <GameCore::Player::UnitID::operator=(GameCore::Player::UnitID const&)@plt>
    0x2721669: lea    rdi,[r14+0x18]
    0x272166d: lea    rsi,[rbx+0x18]
    0x2721671: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x2721676: lea    rdi,[r14+0x38]
    0x272167a: add    rbx,0x38
    0x272167e: mov    rsi,rbx
    0x2721681: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x2721686: mov    rax,r14
    0x2721689: add    rsp,0x8
    0x272168d: pop    rbx
    0x272168e: pop    r14
    0x2721690: ret
    */
    throw "TODO: reconstruct 0x2721640";
}
// XP2 pending 0x2721790
GameCore::CityTrade::Reflection::CityRouteInfo1::CityRouteInfo1(const GameCore::CityTrade::Reflection::CityRouteInfo1 &) {
    /* XP2 assembly
    0x2721790: push   r15
    0x2721792: push   r14
    0x2721794: push   rbx
    0x2721795: mov    r15,rsi
    0x2721798: mov    rbx,rdi
    0x272179b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27217a0: lea    rdi,[rbx+0x8]
    0x27217a4: lea    rsi,[r15+0x8]
    0x27217a8: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27217ad: lea    rdi,[rbx+0x10]
    0x27217b1: lea    rsi,[r15+0x10]
    0x27217b5: call   1f2d3a0 <GameCore::Player::UnitID::UnitID(GameCore::Player::UnitID const&)@plt>
    0x27217ba: lea    r14,[rbx+0x18]
    0x27217be: lea    rsi,[r15+0x18]
    0x27217c2: mov    rdi,r14
    0x27217c5: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x27217ca: add    rbx,0x38
    0x27217ce: add    r15,0x38
    0x27217d2: mov    rdi,rbx
    0x27217d5: mov    rsi,r15
    0x27217d8: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x27217dd: pop    rbx
    0x27217de: pop    r14
    0x27217e0: pop    r15
    0x27217e2: ret
    0x27217e3: mov    rbx,rax
    0x27217e6: mov    rdi,r14
    0x27217e9: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x27217ee: mov    rdi,rbx
    0x27217f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2721790";
}
// XP2 pending 0x2721960
GameCore::CityTrade::Reflection::CityRouteInfo1::CityRouteInfo1(GameCore::CityTrade::Reflection::CityRouteInfo1 &&) {
    /* XP2 assembly
    0x2721960: push   r15
    0x2721962: push   r14
    0x2721964: push   rbx
    0x2721965: mov    r15,rsi
    0x2721968: mov    rbx,rdi
    0x272196b: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x2721970: lea    rdi,[rbx+0x8]
    0x2721974: lea    rsi,[r15+0x8]
    0x2721978: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x272197d: lea    rdi,[rbx+0x10]
    0x2721981: lea    rsi,[r15+0x10]
    0x2721985: call   1e253c0 <GameCore::Player::UnitID::UnitID(GameCore::Player::UnitID&&)@plt>
    0x272198a: lea    r14,[rbx+0x18]
    0x272198e: lea    rsi,[r15+0x18]
    0x2721992: mov    rdi,r14
    0x2721995: call   1e05670 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    0x272199a: add    rbx,0x38
    0x272199e: add    r15,0x38
    0x27219a2: mov    rdi,rbx
    0x27219a5: mov    rsi,r15
    0x27219a8: call   1e05670 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    0x27219ad: pop    rbx
    0x27219ae: pop    r14
    0x27219b0: pop    r15
    0x27219b2: ret
    0x27219b3: mov    rbx,rax
    0x27219b6: mov    rdi,r14
    0x27219b9: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x27219be: mov    rdi,rbx
    0x27219c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2721960";
}
// XP2 pending 0x2721a80
GameCore::CityTrade::Reflection::CityRouteInfo1::CityRouteInfo1() {
    /* XP2 assembly
    0x2721a80: push   r14
    0x2721a82: push   rbx
    0x2721a83: push   rax
    0x2721a84: mov    rbx,rdi
    0x2721a87: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2721a8c: lea    rdi,[rbx+0x8]
    0x2721a90: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2721a95: lea    rdi,[rbx+0x10]
    0x2721a99: call   1f3c1d0 <GameCore::Player::UnitID::UnitID()@plt>
    0x2721a9e: lea    r14,[rbx+0x18]
    0x2721aa2: mov    rdi,r14
    0x2721aa5: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x2721aaa: add    rbx,0x38
    0x2721aae: mov    rdi,rbx
    0x2721ab1: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x2721ab6: add    rsp,0x8
    0x2721aba: pop    rbx
    0x2721abb: pop    r14
    0x2721abd: ret
    0x2721abe: mov    rbx,rax
    0x2721ac1: mov    rdi,r14
    0x2721ac4: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2721ac9: mov    rdi,rbx
    0x2721acc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2721a80";
}
// XP2 pending 0x2721c10
GameCore::CityTrade::Reflection::CityRouteInfo1 & GameCore::CityTrade::Reflection::CityRouteInfo1::operator=(GameCore::CityTrade::Reflection::CityRouteInfo1 &&) {
    /* XP2 assembly
    0x2721c10: push   r14
    0x2721c12: push   rbx
    0x2721c13: push   rax
    0x2721c14: mov    rbx,rsi
    0x2721c17: mov    r14,rdi
    0x2721c1a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2721c1f: lea    rdi,[r14+0x8]
    0x2721c23: lea    rsi,[rbx+0x8]
    0x2721c27: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2721c2c: lea    rdi,[r14+0x10]
    0x2721c30: lea    rsi,[rbx+0x10]
    0x2721c34: call   1f1e760 <GameCore::Player::UnitID::operator=(GameCore::Player::UnitID&&)@plt>
    0x2721c39: lea    rdi,[r14+0x18]
    0x2721c3d: lea    rsi,[rbx+0x18]
    0x2721c41: call   1f8e360 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    0x2721c46: lea    rdi,[r14+0x38]
    0x2721c4a: add    rbx,0x38
    0x2721c4e: mov    rsi,rbx
    0x2721c51: call   1f8e360 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    0x2721c56: mov    rax,r14
    0x2721c59: add    rsp,0x8
    0x2721c5d: pop    rbx
    0x2721c5e: pop    r14
    0x2721c60: ret
    */
    throw "TODO: reconstruct 0x2721c10";
}
#endif // XP2 scaffold
