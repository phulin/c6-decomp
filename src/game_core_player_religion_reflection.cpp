
#if 0 // XP2 scaffold
// GameCore::PlayerReligion::Reflection::Variants1
// XP2 pending 0x27e5a80
GameCore::PlayerReligion::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x27e5a80: push   rbx
    0x27e5a81: mov    rbx,rdi
    0x27e5a84: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27e5a89: lea    rdi,[rbx+0x4]
    0x27e5a8d: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27e5a92: add    rbx,0x20
    0x27e5a96: mov    rdi,rbx
    0x27e5a99: pop    rbx
    0x27e5a9a: jmp    1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    */
    throw "TODO: reconstruct 0x27e5a80";
}
// XP2 pending 0x27e5aa0
GameCore::PlayerReligion::Reflection::Variants1 & GameCore::PlayerReligion::Reflection::Variants1::operator=(const GameCore::PlayerReligion::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27e5aa0: push   r14
    0x27e5aa2: push   rbx
    0x27e5aa3: push   rax
    0x27e5aa4: mov    r14,rsi
    0x27e5aa7: mov    rbx,rdi
    0x27e5aaa: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27e5aaf: lea    rdi,[rbx+0x4]
    0x27e5ab3: lea    rsi,[r14+0x4]
    0x27e5ab7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27e5abc: movups xmm0,XMMWORD PTR [r14+0x8]
    0x27e5ac1: movups XMMWORD PTR [rbx+0x8],xmm0
    0x27e5ac5: mov    eax,DWORD PTR [r14+0x18]
    0x27e5ac9: mov    DWORD PTR [rbx+0x18],eax
    0x27e5acc: lea    rdi,[rbx+0x20]
    0x27e5ad0: lea    rsi,[r14+0x20]
    0x27e5ad4: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x27e5ad9: mov    al,BYTE PTR [r14+0x28]
    0x27e5add: mov    BYTE PTR [rbx+0x28],al
    0x27e5ae0: mov    rax,rbx
    0x27e5ae3: add    rsp,0x8
    0x27e5ae7: pop    rbx
    0x27e5ae8: pop    r14
    0x27e5aea: ret
    */
    throw "TODO: reconstruct 0x27e5aa0";
}
#endif // XP2 scaffold
