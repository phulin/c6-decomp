
#if 0 // XP2 scaffold
// GameCore::PlayerInfluence::Reflection::Variants1
// XP2 pending 0x27de950
GameCore::PlayerInfluence::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x27de950: push   rbx
    0x27de951: mov    rbx,rdi
    0x27de954: lea    rdi,[rbx+0x4]
    0x27de958: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27de95d: add    rbx,0x8
    0x27de961: mov    rdi,rbx
    0x27de964: pop    rbx
    0x27de965: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x27de950";
}
// XP2 pending 0x27de970
GameCore::PlayerInfluence::Reflection::Variants1 & GameCore::PlayerInfluence::Reflection::Variants1::operator=(const GameCore::PlayerInfluence::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27de970: push   r14
    0x27de972: push   rbx
    0x27de973: push   rax
    0x27de974: mov    rbx,rsi
    0x27de977: mov    r14,rdi
    0x27de97a: movzx  eax,WORD PTR [rbx]
    0x27de97d: mov    WORD PTR [r14],ax
    0x27de981: lea    rdi,[r14+0x4]
    0x27de985: lea    rsi,[rbx+0x4]
    0x27de989: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27de98e: lea    rdi,[r14+0x8]
    0x27de992: lea    rsi,[rbx+0x8]
    0x27de996: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27de99b: lea    rdi,[r14+0xc]
    0x27de99f: add    rbx,0xc
    0x27de9a3: mov    edx,0x160
    0x27de9a8: mov    rsi,rbx
    0x27de9ab: call   1e25e30 <memcpy@plt>
    0x27de9b0: mov    rax,r14
    0x27de9b3: add    rsp,0x8
    0x27de9b7: pop    rbx
    0x27de9b8: pop    r14
    0x27de9ba: ret
    */
    throw "TODO: reconstruct 0x27de970";
}
// XP2 pending 0x27e0f60
GameCore::PlayerInfluence::Reflection::Variants1::Variants1(GameCore::PlayerInfluence::Reflection::Variants1 &&) {
    /* XP2 assembly
    0x27e0f60: push   r14
    0x27e0f62: push   rbx
    0x27e0f63: push   rax
    0x27e0f64: mov    r14,rsi
    0x27e0f67: mov    rbx,rdi
    0x27e0f6a: movzx  eax,WORD PTR [r14]
    0x27e0f6e: mov    WORD PTR [rbx],ax
    0x27e0f71: lea    rdi,[rbx+0x4]
    0x27e0f75: lea    rsi,[r14+0x4]
    0x27e0f79: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27e0f7e: lea    rdi,[rbx+0x8]
    0x27e0f82: lea    rsi,[r14+0x8]
    0x27e0f86: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27e0f8b: add    rbx,0xc
    0x27e0f8f: add    r14,0xc
    0x27e0f93: mov    edx,0x160
    0x27e0f98: mov    rdi,rbx
    0x27e0f9b: mov    rsi,r14
    0x27e0f9e: add    rsp,0x8
    0x27e0fa2: pop    rbx
    0x27e0fa3: pop    r14
    0x27e0fa5: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x27e0f60";
}
// XP2 pending 0x27e1590
GameCore::PlayerInfluence::Reflection::Variants1::Variants1(const GameCore::PlayerInfluence::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27e1590: push   r14
    0x27e1592: push   rbx
    0x27e1593: push   rax
    0x27e1594: mov    r14,rsi
    0x27e1597: mov    rbx,rdi
    0x27e159a: movzx  eax,WORD PTR [r14]
    0x27e159e: mov    WORD PTR [rbx],ax
    0x27e15a1: lea    rdi,[rbx+0x4]
    0x27e15a5: lea    rsi,[r14+0x4]
    0x27e15a9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27e15ae: lea    rdi,[rbx+0x8]
    0x27e15b2: lea    rsi,[r14+0x8]
    0x27e15b6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27e15bb: add    rbx,0xc
    0x27e15bf: add    r14,0xc
    0x27e15c3: mov    edx,0x160
    0x27e15c8: mov    rdi,rbx
    0x27e15cb: mov    rsi,r14
    0x27e15ce: add    rsp,0x8
    0x27e15d2: pop    rbx
    0x27e15d3: pop    r14
    0x27e15d5: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x27e1590";
}
#endif // XP2 scaffold
