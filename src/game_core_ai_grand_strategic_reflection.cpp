
#if 0 // XP2 scaffold
// GameCore::AiGrandStrategic::Reflection::Variants1
// XP2 pending 0x2706640
GameCore::AiGrandStrategic::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x2706640: push   rbp
    0x2706641: push   r15
    0x2706643: push   r14
    0x2706645: push   r13
    0x2706647: push   r12
    0x2706649: push   rbx
    0x270664a: push   rax
    0x270664b: mov    rbx,rdi
    0x270664e: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2706653: lea    r14,[rbx+0x18]
    0x2706657: mov    rdi,r14
    0x270665a: call   1e40d00 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270665f: lea    r15,[rbx+0x30]
    0x2706663: mov    rdi,r15
    0x2706666: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270666b: lea    r13,[rbx+0x48]
    0x270666f: mov    rdi,r13
    0x2706672: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2706677: lea    rbp,[rbx+0x60]
    0x270667b: mov    rdi,rbp
    0x270667e: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2706683: lea    rdi,[rbx+0x78]
    0x2706687: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270668c: add    rsp,0x8
    0x2706690: pop    rbx
    0x2706691: pop    r12
    0x2706693: pop    r13
    0x2706695: pop    r14
    0x2706697: pop    r15
    0x2706699: pop    rbp
    0x270669a: ret
    0x270669b: mov    r12,rax
    0x270669e: mov    rdi,rbp
    0x27066a1: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27066a6: jmp    27066ab
    0x27066a8: mov    r12,rax
    0x27066ab: mov    rdi,r13
    0x27066ae: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27066b3: jmp    27066b8
    0x27066b5: mov    r12,rax
    0x27066b8: mov    rdi,r15
    0x27066bb: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27066c0: jmp    27066c5
    0x27066c2: mov    r12,rax
    0x27066c5: mov    rdi,r14
    0x27066c8: call   1fa3e50 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27066cd: jmp    27066d2
    0x27066cf: mov    r12,rax
    0x27066d2: mov    rdi,rbx
    0x27066d5: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27066da: mov    rdi,r12
    0x27066dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2706640";
}
// XP2 pending 0x2706750
GameCore::AiGrandStrategic::Reflection::Variants1::~Variants1() {
    /* XP2 assembly
    0x2706750: push   rbx
    0x2706751: mov    rbx,rdi
    0x2706754: lea    rdi,[rbx+0x78]
    0x2706758: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270675d: lea    rdi,[rbx+0x60]
    0x2706761: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2706766: lea    rdi,[rbx+0x48]
    0x270676a: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270676f: lea    rdi,[rbx+0x30]
    0x2706773: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2706778: lea    rdi,[rbx+0x18]
    0x270677c: call   1fa3e50 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2706781: mov    rdi,rbx
    0x2706784: pop    rbx
    0x2706785: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2706750";
}
// XP2 pending 0x2706790
GameCore::AiGrandStrategic::Reflection::Variants1 & GameCore::AiGrandStrategic::Reflection::Variants1::operator=(const GameCore::AiGrandStrategic::Reflection::Variants1 &) {
    /* XP2 assembly
    0x2706790: push   r14
    0x2706792: push   rbx
    0x2706793: push   rax
    0x2706794: mov    rbx,rsi
    0x2706797: mov    r14,rdi
    0x270679a: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270679f: lea    rdi,[r14+0x18]
    0x27067a3: lea    rsi,[rbx+0x18]
    0x27067a7: call   1e47960 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27067ac: lea    rdi,[r14+0x30]
    0x27067b0: lea    rsi,[rbx+0x30]
    0x27067b4: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27067b9: lea    rdi,[r14+0x48]
    0x27067bd: lea    rsi,[rbx+0x48]
    0x27067c1: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27067c6: lea    rdi,[r14+0x60]
    0x27067ca: lea    rsi,[rbx+0x60]
    0x27067ce: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27067d3: lea    rdi,[r14+0x78]
    0x27067d7: add    rbx,0x78
    0x27067db: mov    rsi,rbx
    0x27067de: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27067e3: mov    rax,r14
    0x27067e6: add    rsp,0x8
    0x27067ea: pop    rbx
    0x27067eb: pop    r14
    0x27067ed: ret
    */
    throw "TODO: reconstruct 0x2706790";
}
// XP2 pending 0x27c7780
GameCore::AiGrandStrategic::Reflection::Variants1::Variants1(GameCore::AiGrandStrategic::Reflection::Variants1 &&) {
    /* XP2 assembly
    0x27c7780: push   rbp
    0x27c7781: push   r15
    0x27c7783: push   r14
    0x27c7785: push   r13
    0x27c7787: push   r12
    0x27c7789: push   rbx
    0x27c778a: push   rax
    0x27c778b: mov    rbx,rsi
    0x27c778e: mov    r12,rdi
    0x27c7791: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c7796: lea    r14,[r12+0x18]
    0x27c779b: lea    rsi,[rbx+0x18]
    0x27c779f: mov    rdi,r14
    0x27c77a2: call   1e56840 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c77a7: lea    r15,[r12+0x30]
    0x27c77ac: lea    rsi,[rbx+0x30]
    0x27c77b0: mov    rdi,r15
    0x27c77b3: call   1f13020 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c77b8: lea    r13,[r12+0x48]
    0x27c77bd: lea    rsi,[rbx+0x48]
    0x27c77c1: mov    rdi,r13
    0x27c77c4: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c77c9: lea    rbp,[r12+0x60]
    0x27c77ce: lea    rsi,[rbx+0x60]
    0x27c77d2: mov    rdi,rbp
    0x27c77d5: call   1f13020 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c77da: lea    rdi,[r12+0x78]
    0x27c77df: add    rbx,0x78
    0x27c77e3: mov    rsi,rbx
    0x27c77e6: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c77eb: add    rsp,0x8
    0x27c77ef: pop    rbx
    0x27c77f0: pop    r12
    0x27c77f2: pop    r13
    0x27c77f4: pop    r14
    0x27c77f6: pop    r15
    0x27c77f8: pop    rbp
    0x27c77f9: ret
    0x27c77fa: mov    rbx,rax
    0x27c77fd: mov    rdi,rbp
    0x27c7800: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c7805: jmp    27c780a
    0x27c7807: mov    rbx,rax
    0x27c780a: mov    rdi,r13
    0x27c780d: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c7812: jmp    27c7817
    0x27c7814: mov    rbx,rax
    0x27c7817: mov    rdi,r15
    0x27c781a: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c781f: jmp    27c7824
    0x27c7821: mov    rbx,rax
    0x27c7824: mov    rdi,r14
    0x27c7827: call   1fa3e50 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c782c: jmp    27c7831
    0x27c782e: mov    rbx,rax
    0x27c7831: mov    rdi,r12
    0x27c7834: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c7839: mov    rdi,rbx
    0x27c783c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27c7780";
}
// XP2 pending 0x27c8240
GameCore::AiGrandStrategic::Reflection::Variants1::Variants1(const GameCore::AiGrandStrategic::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27c8240: push   rbp
    0x27c8241: push   r15
    0x27c8243: push   r14
    0x27c8245: push   r13
    0x27c8247: push   r12
    0x27c8249: push   rbx
    0x27c824a: push   rax
    0x27c824b: mov    rbx,rsi
    0x27c824e: mov    r12,rdi
    0x27c8251: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c8256: lea    r14,[r12+0x18]
    0x27c825b: lea    rsi,[rbx+0x18]
    0x27c825f: mov    rdi,r14
    0x27c8262: call   1e35690 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c8267: lea    r15,[r12+0x30]
    0x27c826c: lea    rsi,[rbx+0x30]
    0x27c8270: mov    rdi,r15
    0x27c8273: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c8278: lea    r13,[r12+0x48]
    0x27c827d: lea    rsi,[rbx+0x48]
    0x27c8281: mov    rdi,r13
    0x27c8284: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c8289: lea    rbp,[r12+0x60]
    0x27c828e: lea    rsi,[rbx+0x60]
    0x27c8292: mov    rdi,rbp
    0x27c8295: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c829a: lea    rdi,[r12+0x78]
    0x27c829f: add    rbx,0x78
    0x27c82a3: mov    rsi,rbx
    0x27c82a6: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c82ab: add    rsp,0x8
    0x27c82af: pop    rbx
    0x27c82b0: pop    r12
    0x27c82b2: pop    r13
    0x27c82b4: pop    r14
    0x27c82b6: pop    r15
    0x27c82b8: pop    rbp
    0x27c82b9: ret
    0x27c82ba: mov    rbx,rax
    0x27c82bd: mov    rdi,rbp
    0x27c82c0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c82c5: jmp    27c82ca
    0x27c82c7: mov    rbx,rax
    0x27c82ca: mov    rdi,r13
    0x27c82cd: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c82d2: jmp    27c82d7
    0x27c82d4: mov    rbx,rax
    0x27c82d7: mov    rdi,r15
    0x27c82da: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c82df: jmp    27c82e4
    0x27c82e1: mov    rbx,rax
    0x27c82e4: mov    rdi,r14
    0x27c82e7: call   1fa3e50 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c82ec: jmp    27c82f1
    0x27c82ee: mov    rbx,rax
    0x27c82f1: mov    rdi,r12
    0x27c82f4: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c82f9: mov    rdi,rbx
    0x27c82fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27c8240";
}
#endif // XP2 scaffold
