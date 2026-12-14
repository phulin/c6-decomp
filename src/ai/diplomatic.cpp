
#if 0 // XP2 scaffold
// GameCore::AI::DealItemEval
// XP2 pending 0x20835e0
GameCore::AI::DealItemEval::DealItemEval(GameCore::AI::DealItemEval &&) {
    /* XP2 assembly
    0x20835e0: push   r14
    0x20835e2: push   rbx
    0x20835e3: push   rax
    0x20835e4: mov    rbx,rsi
    0x20835e7: mov    r14,rdi
    0x20835ea: mov    eax,DWORD PTR [rbx]
    0x20835ec: mov    DWORD PTR [r14],eax
    0x20835ef: lea    rdi,[r14+0x4]
    0x20835f3: lea    rsi,[rbx+0x4]
    0x20835f7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20835fc: mov    eax,DWORD PTR [rbx+0x8]
    0x20835ff: mov    DWORD PTR [r14+0x8],eax
    0x2083603: add    rsp,0x8
    0x2083607: pop    rbx
    0x2083608: pop    r14
    0x208360a: ret
    */
    throw "TODO: reconstruct 0x20835e0";
}
// XP2 pending 0x2083620
GameCore::AI::DealItemEval & GameCore::AI::DealItemEval::operator=(const GameCore::AI::DealItemEval &) {
    /* XP2 assembly
    0x2083620: push   r14
    0x2083622: push   rbx
    0x2083623: push   rax
    0x2083624: mov    r14,rsi
    0x2083627: mov    rbx,rdi
    0x208362a: mov    eax,DWORD PTR [r14]
    0x208362d: mov    DWORD PTR [rbx],eax
    0x208362f: lea    rdi,[rbx+0x4]
    0x2083633: lea    rsi,[r14+0x4]
    0x2083637: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208363c: mov    eax,DWORD PTR [r14+0x8]
    0x2083640: mov    DWORD PTR [rbx+0x8],eax
    0x2083643: mov    rax,rbx
    0x2083646: add    rsp,0x8
    0x208364a: pop    rbx
    0x208364b: pop    r14
    0x208364d: ret
    */
    throw "TODO: reconstruct 0x2083620";
}
// XP2 pending 0x2083780
GameCore::AI::DealItemEval::DealItemEval(const GameCore::AI::DealItemEval &) {
    /* XP2 assembly
    0x2083780: push   r14
    0x2083782: push   rbx
    0x2083783: push   rax
    0x2083784: mov    rbx,rsi
    0x2083787: mov    r14,rdi
    0x208378a: mov    eax,DWORD PTR [rbx]
    0x208378c: mov    DWORD PTR [r14],eax
    0x208378f: lea    rdi,[r14+0x4]
    0x2083793: lea    rsi,[rbx+0x4]
    0x2083797: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208379c: mov    eax,DWORD PTR [rbx+0x8]
    0x208379f: mov    DWORD PTR [r14+0x8],eax
    0x20837a3: add    rsp,0x8
    0x20837a7: pop    rbx
    0x20837a8: pop    r14
    0x20837aa: ret
    */
    throw "TODO: reconstruct 0x2083780";
}
// XP2 pending 0x20837b0
GameCore::AI::DealItemEval & GameCore::AI::DealItemEval::operator=(GameCore::AI::DealItemEval &&) {
    /* XP2 assembly
    0x20837b0: push   r14
    0x20837b2: push   rbx
    0x20837b3: push   rax
    0x20837b4: mov    r14,rsi
    0x20837b7: mov    rbx,rdi
    0x20837ba: mov    eax,DWORD PTR [r14]
    0x20837bd: mov    DWORD PTR [rbx],eax
    0x20837bf: lea    rdi,[rbx+0x4]
    0x20837c3: lea    rsi,[r14+0x4]
    0x20837c7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20837cc: mov    eax,DWORD PTR [r14+0x8]
    0x20837d0: mov    DWORD PTR [rbx+0x8],eax
    0x20837d3: mov    rax,rbx
    0x20837d6: add    rsp,0x8
    0x20837da: pop    rbx
    0x20837db: pop    r14
    0x20837dd: ret
    */
    throw "TODO: reconstruct 0x20837b0";
}
// XP2 pending 0x206f570
GameCore::AI::DealItemEval::DealItemEval(int itemIndex, GameCore::FixedPoint val) {
    /* XP2 assembly
    0x206f570: push   rbx
    0x206f571: mov    rbx,rdi
    0x206f574: mov    DWORD PTR [rbx],esi
    0x206f576: lea    rdi,[rbx+0x4]
    0x206f57a: mov    rsi,rdx
    0x206f57d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x206f582: mov    DWORD PTR [rbx+0x8],0x1
    0x206f589: pop    rbx
    0x206f58a: ret
    */
    throw "TODO: reconstruct 0x206f570";
}
// XP2 pending 0x206f3b0
GameCore::AI::DealItemEval::DealItemEval() {
    /* XP2 assembly
    0x206f3b0: push   rbx
    0x206f3b1: mov    rbx,rdi
    0x206f3b4: mov    DWORD PTR [rbx],0x0
    0x206f3ba: lea    rdi,[rbx+0x4]
    0x206f3be: xor    esi,esi
    0x206f3c0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206f3c5: mov    DWORD PTR [rbx+0x8],0x0
    0x206f3cc: pop    rbx
    0x206f3cd: ret
    */
    throw "TODO: reconstruct 0x206f3b0";
}
// XP2 pending 0x2065540
GameCore::AI::DealItemEval GameCore::AI::DealItemEval::operator+(const GameCore::AI::DealItemEval & rhs) const {
    /* XP2 assembly
    0x2065540: push   rbp
    0x2065541: push   r15
    0x2065543: push   r14
    0x2065545: push   r13
    0x2065547: push   r12
    0x2065549: push   rbx
    0x206554a: sub    rsp,0x18
    0x206554e: mov    rbp,rdx
    0x2065551: mov    r15,rsi
    0x2065554: mov    r12,rdi
    0x2065557: call   1e6cfb0 <GameCore::AI::DealItemEval::DealItemEval()@plt>
    0x206555c: lea    rbx,[r15+0x4]
    0x2065560: lea    r13,[rbp+0x4]
    0x2065564: mov    rdi,rsp
    0x2065567: mov    rsi,rbx
    0x206556a: mov    rdx,r13
    0x206556d: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2065572: lea    r14,[rsp+0x10]
    0x2065577: mov    esi,0x64
    0x206557c: mov    rdi,r14
    0x206557f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065584: mov    rdi,rsp
    0x2065587: mov    rsi,r14
    0x206558a: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x206558f: test   al,al
    0x2065591: je     20655bc
    0x2065593: lea    r14,[rsp+0x8]
    0x2065598: mov    rdi,r14
    0x206559b: mov    rsi,rbx
    0x206559e: mov    rdx,r13
    0x20655a1: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20655a6: lea    rdi,[r12+0x4]
    0x20655ab: mov    rsi,r14
    0x20655ae: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20655b3: mov    eax,DWORD PTR [rbp+0x8]
    0x20655b6: add    eax,DWORD PTR [r15+0x8]
    0x20655ba: jmp    20655e9
    0x20655bc: mov    rdi,rbx
    0x20655bf: mov    rsi,r13
    0x20655c2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20655c7: lea    rdi,[r12+0x4]
    0x20655cc: test   al,al
    0x20655ce: je     20655de
    0x20655d0: mov    rsi,rbx
    0x20655d3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20655d8: mov    eax,DWORD PTR [r15+0x8]
    0x20655dc: jmp    20655e9
    0x20655de: mov    rsi,r13
    0x20655e1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20655e6: mov    eax,DWORD PTR [rbp+0x8]
    0x20655e9: mov    DWORD PTR [r12+0x8],eax
    0x20655ee: mov    rax,r12
    0x20655f1: add    rsp,0x18
    0x20655f5: pop    rbx
    0x20655f6: pop    r12
    0x20655f8: pop    r13
    0x20655fa: pop    r14
    0x20655fc: pop    r15
    0x20655fe: pop    rbp
    0x20655ff: ret
    */
    throw "TODO: reconstruct 0x2065540";
}
// XP2 pending 0x2065600
bool GameCore::AI::DealItemEval::operator>(const GameCore::AI::DealItemEval & rhs) const {
    /* XP2 assembly
    0x2065600: cmp    DWORD PTR [rdi+0x8],0x3
    0x2065604: mov    ecx,DWORD PTR [rsi+0x8]
    0x2065607: jb     2065611
    0x2065609: cmp    ecx,0x3
    0x206560c: jae    2065619
    0x206560e: xor    eax,eax
    0x2065610: ret
    0x2065611: mov    al,0x1
    0x2065613: cmp    ecx,0x2
    0x2065616: jbe    2065619
    0x2065618: ret
    0x2065619: add    rdi,0x4
    0x206561d: add    rsi,0x4
    0x2065621: jmp    1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    */
    throw "TODO: reconstruct 0x2065600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TradeItem
// XP2 pending 0x206e250
GameCore::AI::TradeItem::TradeItem() {
    /* XP2 assembly
    0x206e250: mov    DWORD PTR [rdi],0x0
    0x206e256: pcmpeqd xmm0,xmm0
    0x206e25a: movdqu XMMWORD PTR [rdi+0x4],xmm0
    0x206e25f: ret
    */
    throw "TODO: reconstruct 0x206e250";
}
#endif // XP2 scaffold
