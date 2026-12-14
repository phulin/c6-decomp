
#if 0 // XP2 scaffold
// GameCore::Player::CapturedSpy
// XP2 pending 0x2af4cd0
GameCore::Player::CapturedSpy::~CapturedSpy() {
    /* XP2 assembly
    0x2af4cd0: add    rdi,0x18
    0x2af4cd4: jmp    1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2af4cd0";
}
// XP2 pending 0x2af72e0
GameCore::Player::CapturedSpy::CapturedSpy(GameCore::Player::CapturedSpy &&) {
    /* XP2 assembly
    0x2af72e0: mov    eax,DWORD PTR [rsi+0x10]
    0x2af72e3: mov    DWORD PTR [rdi+0x10],eax
    0x2af72e6: movups xmm0,XMMWORD PTR [rsi]
    0x2af72e9: movups XMMWORD PTR [rdi],xmm0
    0x2af72ec: add    rdi,0x18
    0x2af72f0: add    rsi,0x18
    0x2af72f4: jmp    1e6e2e0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    */
    throw "TODO: reconstruct 0x2af72e0";
}
// XP2 pending 0x2af7490
GameCore::Player::CapturedSpy & GameCore::Player::CapturedSpy::operator=(GameCore::Player::CapturedSpy &&) {
    /* XP2 assembly
    0x2af7490: push   rbx
    0x2af7491: mov    rbx,rdi
    0x2af7494: mov    eax,DWORD PTR [rsi+0x10]
    0x2af7497: mov    DWORD PTR [rbx+0x10],eax
    0x2af749a: movups xmm0,XMMWORD PTR [rsi]
    0x2af749d: movups XMMWORD PTR [rbx],xmm0
    0x2af74a0: lea    rdi,[rbx+0x18]
    0x2af74a4: add    rsi,0x18
    0x2af74a8: call   1f055d0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2af74ad: mov    rax,rbx
    0x2af74b0: pop    rbx
    0x2af74b1: ret
    */
    throw "TODO: reconstruct 0x2af7490";
}
// XP2 pending 0x2afe230
GameCore::Player::CapturedSpy & GameCore::Player::CapturedSpy::operator=(const GameCore::Player::CapturedSpy &) {
    /* XP2 assembly
    0x2afe230: push   rbx
    0x2afe231: mov    rbx,rdi
    0x2afe234: mov    eax,DWORD PTR [rsi+0x10]
    0x2afe237: mov    DWORD PTR [rbx+0x10],eax
    0x2afe23a: movups xmm0,XMMWORD PTR [rsi]
    0x2afe23d: movups XMMWORD PTR [rbx],xmm0
    0x2afe240: lea    rdi,[rbx+0x18]
    0x2afe244: add    rsi,0x18
    0x2afe248: call   1f4f580 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2afe24d: mov    rax,rbx
    0x2afe250: pop    rbx
    0x2afe251: ret
    */
    throw "TODO: reconstruct 0x2afe230";
}
// XP2 pending 0x2afe2f0
GameCore::Player::CapturedSpy::CapturedSpy(const GameCore::Player::CapturedSpy &) {
    /* XP2 assembly
    0x2afe2f0: mov    eax,DWORD PTR [rsi+0x10]
    0x2afe2f3: mov    DWORD PTR [rdi+0x10],eax
    0x2afe2f6: movups xmm0,XMMWORD PTR [rsi]
    0x2afe2f9: movups XMMWORD PTR [rdi],xmm0
    0x2afe2fc: add    rdi,0x18
    0x2afe300: add    rsi,0x18
    0x2afe304: jmp    1f93310 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    throw "TODO: reconstruct 0x2afe2f0";
}
// XP2 pending 0x2af4c80
GameCore::Player::CapturedSpy::CapturedSpy() {
    /* XP2 assembly
    0x2af4c80: movaps xmm0,XMMWORD PTR [rip+0x469349]        # 2f5dfd0 <typeinfo name for FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>+0x50>
    0x2af4c87: movups XMMWORD PTR [rdi],xmm0
    0x2af4c8a: mov    DWORD PTR [rdi+0x10],0xffffffff
    0x2af4c91: add    rdi,0x18
    0x2af4c95: jmp    1eef2a0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x2af4c80";
}
// XP2 pending 0x2af5290
AutoVariableString GameCore::Player::CapturedSpy::toString() const {
    /* XP2 assembly
    0x2af5290: push   r15
    0x2af5292: push   r14
    0x2af5294: push   r12
    0x2af5296: push   rbx
    0x2af5297: push   rax
    0x2af5298: mov    r15,rsi
    0x2af529b: mov    r14,rdi
    0x2af529e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af52a3: mov    esi,0x100
    0x2af52a8: mov    rdi,r14
    0x2af52ab: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af52b0: mov    edx,DWORD PTR [r15]
    0x2af52b3: mov    ecx,DWORD PTR [r15+0x4]
    0x2af52b7: mov    r8d,DWORD PTR [r15+0x8]
    0x2af52bb: mov    r9d,DWORD PTR [r15+0xc]
    0x2af52bf: lea    rsi,[rip+0x468e5c]        # 2f5e122 <GameCore::INVALID_ID+0x13e>
    0x2af52c6: xor    eax,eax
    0x2af52c8: mov    rdi,r14
    0x2af52cb: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af52d0: add    r15,0x18
    0x2af52d4: mov    rdi,r15
    0x2af52d7: call   1fb7610 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2af52dc: mov    rbx,rax
    0x2af52df: mov    rdi,r15
    0x2af52e2: call   1f6a4e0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2af52e7: mov    r15,rax
    0x2af52ea: cmp    rbx,r15
    0x2af52ed: je     2af5318
    0x2af52ef: lea    r12,[rip+0x468e70]        # 2f5e166 <GameCore::INVALID_ID+0x182>
    0x2af52f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2af5300: mov    edx,DWORD PTR [rbx]
    0x2af5302: xor    eax,eax
    0x2af5304: mov    rdi,r14
    0x2af5307: mov    rsi,r12
    0x2af530a: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2af530f: add    rbx,0x4
    0x2af5313: cmp    r15,rbx
    0x2af5316: jne    2af5300
    0x2af5318: mov    rax,r14
    0x2af531b: add    rsp,0x8
    0x2af531f: pop    rbx
    0x2af5320: pop    r12
    0x2af5322: pop    r14
    0x2af5324: pop    r15
    0x2af5326: ret
    0x2af5327: jmp    2af532b
    0x2af5329: jmp    2af532b
    0x2af532b: mov    rbx,rax
    0x2af532e: mov    rdi,r14
    0x2af5331: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af5336: mov    rdi,rbx
    0x2af5339: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2af5290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::CityWithSources
// XP2 pending 0x2af4de0
GameCore::Player::CityWithSources::CityWithSources() {
    /* XP2 assembly
    0x2af4de0: mov    eax,0xffffffff
    0x2af4de5: mov    QWORD PTR [rdi],rax
    0x2af4de8: mov    DWORD PTR [rdi+0x8],0x0
    0x2af4def: ret
    */
    throw "TODO: reconstruct 0x2af4de0";
}
// XP2 pending 0x2af5400
AutoVariableString GameCore::Player::CityWithSources::toString() const {
    /* XP2 assembly
    0x2af5400: push   r14
    0x2af5402: push   rbx
    0x2af5403: push   rax
    0x2af5404: mov    rbx,rsi
    0x2af5407: mov    r14,rdi
    0x2af540a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af540f: mov    esi,0x100
    0x2af5414: mov    rdi,r14
    0x2af5417: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af541c: mov    edx,DWORD PTR [rbx]
    0x2af541e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2af5421: mov    r8d,DWORD PTR [rbx+0x8]
    0x2af5425: lea    rsi,[rip+0x468db4]        # 2f5e1e0 <GameCore::INVALID_ID+0x1fc>
    0x2af542c: xor    eax,eax
    0x2af542e: mov    rdi,r14
    0x2af5431: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af5436: mov    rax,r14
    0x2af5439: add    rsp,0x8
    0x2af543d: pop    rbx
    0x2af543e: pop    r14
    0x2af5440: ret
    0x2af5441: mov    rbx,rax
    0x2af5444: mov    rdi,r14
    0x2af5447: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af544c: mov    rdi,rbx
    0x2af544f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2af5400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::CounterSpyYieldAward
// XP2 pending 0x2af54f0
AutoVariableString GameCore::Player::CounterSpyYieldAward::toString() const {
    /* XP2 assembly
    0x2af54f0: push   r14
    0x2af54f2: push   rbx
    0x2af54f3: push   rax
    0x2af54f4: mov    rbx,rsi
    0x2af54f7: mov    r14,rdi
    0x2af54fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af54ff: mov    esi,0x100
    0x2af5504: mov    rdi,r14
    0x2af5507: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af550c: mov    edx,DWORD PTR [rbx]
    0x2af550e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2af5511: mov    r8d,DWORD PTR [rbx+0x8]
    0x2af5515: lea    rsi,[rip+0x468db7]        # 2f5e2d3 <GameCore::INVALID_ID+0x2ef>
    0x2af551c: xor    eax,eax
    0x2af551e: mov    rdi,r14
    0x2af5521: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af5526: mov    rax,r14
    0x2af5529: add    rsp,0x8
    0x2af552d: pop    rbx
    0x2af552e: pop    r14
    0x2af5530: ret
    0x2af5531: mov    rbx,rax
    0x2af5534: mov    rdi,r14
    0x2af5537: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af553c: mov    rdi,rbx
    0x2af553f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2af54f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::OffMapSpy
// XP2 pending 0x2af4b60
GameCore::Player::OffMapSpy::~OffMapSpy() {
    /* XP2 assembly
    0x2af4b60: add    rdi,0x28
    0x2af4b64: jmp    1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2af4b60";
}
// XP2 pending 0x2af8990
GameCore::Player::OffMapSpy & GameCore::Player::OffMapSpy::operator=(GameCore::Player::OffMapSpy &&) {
    /* XP2 assembly
    0x2af8990: push   r14
    0x2af8992: push   rbx
    0x2af8993: push   rax
    0x2af8994: mov    r14,rsi
    0x2af8997: mov    rbx,rdi
    0x2af899a: mov    rax,QWORD PTR [r14+0x10]
    0x2af899e: mov    QWORD PTR [rbx+0x10],rax
    0x2af89a2: movups xmm0,XMMWORD PTR [r14]
    0x2af89a6: movups XMMWORD PTR [rbx],xmm0
    0x2af89a9: mov    rax,QWORD PTR [r14+0x18]
    0x2af89ad: mov    QWORD PTR [rbx+0x18],rax
    0x2af89b1: mov    eax,DWORD PTR [r14+0x20]
    0x2af89b5: mov    DWORD PTR [rbx+0x20],eax
    0x2af89b8: lea    rdi,[rbx+0x28]
    0x2af89bc: lea    rsi,[r14+0x28]
    0x2af89c0: call   1f055d0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2af89c5: mov    eax,DWORD PTR [r14+0x40]
    0x2af89c9: mov    DWORD PTR [rbx+0x40],eax
    0x2af89cc: mov    rax,rbx
    0x2af89cf: add    rsp,0x8
    0x2af89d3: pop    rbx
    0x2af89d4: pop    r14
    0x2af89d6: ret
    */
    throw "TODO: reconstruct 0x2af8990";
}
// XP2 pending 0x2afe670
GameCore::Player::OffMapSpy & GameCore::Player::OffMapSpy::operator=(const GameCore::Player::OffMapSpy &) {
    /* XP2 assembly
    0x2afe670: push   r14
    0x2afe672: push   rbx
    0x2afe673: push   rax
    0x2afe674: mov    r14,rsi
    0x2afe677: mov    rbx,rdi
    0x2afe67a: mov    eax,DWORD PTR [r14+0x20]
    0x2afe67e: mov    DWORD PTR [rbx+0x20],eax
    0x2afe681: movups xmm0,XMMWORD PTR [r14]
    0x2afe685: movups xmm1,XMMWORD PTR [r14+0x10]
    0x2afe68a: movups XMMWORD PTR [rbx+0x10],xmm1
    0x2afe68e: movups XMMWORD PTR [rbx],xmm0
    0x2afe691: lea    rdi,[rbx+0x28]
    0x2afe695: lea    rsi,[r14+0x28]
    0x2afe699: call   1f4f580 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2afe69e: mov    eax,DWORD PTR [r14+0x40]
    0x2afe6a2: mov    DWORD PTR [rbx+0x40],eax
    0x2afe6a5: mov    rax,rbx
    0x2afe6a8: add    rsp,0x8
    0x2afe6ac: pop    rbx
    0x2afe6ad: pop    r14
    0x2afe6af: ret
    */
    throw "TODO: reconstruct 0x2afe670";
}
// XP2 pending 0x2af5340
AutoVariableString GameCore::Player::OffMapSpy::toString() const {
    /* XP2 assembly
    0x2af5340: push   r15
    0x2af5342: push   r14
    0x2af5344: push   r12
    0x2af5346: push   rbx
    0x2af5347: push   rax
    0x2af5348: mov    r15,rsi
    0x2af534b: mov    r14,rdi
    0x2af534e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af5353: mov    esi,0x100
    0x2af5358: mov    rdi,r14
    0x2af535b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af5360: mov    edx,DWORD PTR [r15+0x4]
    0x2af5364: mov    ecx,DWORD PTR [r15+0x8]
    0x2af5368: mov    r8d,DWORD PTR [r15+0xc]
    0x2af536c: mov    r9d,DWORD PTR [r15+0x10]
    0x2af5370: mov    r10d,DWORD PTR [r15+0x14]
    0x2af5374: mov    ebx,DWORD PTR [r15+0x40]
    0x2af5378: lea    rsi,[rip+0x468df6]        # 2f5e175 <GameCore::INVALID_ID+0x191>
    0x2af537f: mov    eax,0x0
    0x2af5384: mov    rdi,r14
    0x2af5387: push   rbx
    0x2af5388: push   r10
    0x2af538a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af538f: add    rsp,0x10
    0x2af5393: add    r15,0x28
    0x2af5397: mov    rdi,r15
    0x2af539a: call   1fb7610 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2af539f: mov    rbx,rax
    0x2af53a2: mov    rdi,r15
    0x2af53a5: call   1f6a4e0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2af53aa: mov    r15,rax
    0x2af53ad: cmp    rbx,r15
    0x2af53b0: je     2af53d8
    0x2af53b2: lea    r12,[rip+0x468dad]        # 2f5e166 <GameCore::INVALID_ID+0x182>
    0x2af53b9: nop    DWORD PTR [rax+0x0]
    0x2af53c0: mov    edx,DWORD PTR [rbx]
    0x2af53c2: xor    eax,eax
    0x2af53c4: mov    rdi,r14
    0x2af53c7: mov    rsi,r12
    0x2af53ca: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2af53cf: add    rbx,0x4
    0x2af53d3: cmp    r15,rbx
    0x2af53d6: jne    2af53c0
    0x2af53d8: mov    rax,r14
    0x2af53db: add    rsp,0x8
    0x2af53df: pop    rbx
    0x2af53e0: pop    r12
    0x2af53e2: pop    r14
    0x2af53e4: pop    r15
    0x2af53e6: ret
    0x2af53e7: jmp    2af53eb
    0x2af53e9: jmp    2af53eb
    0x2af53eb: mov    rbx,rax
    0x2af53ee: mov    rdi,r14
    0x2af53f1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af53f6: mov    rdi,rbx
    0x2af53f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2af5340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::TargetCitySpyYieldPercent
// XP2 pending 0x2af5550
AutoVariableString GameCore::Player::TargetCitySpyYieldPercent::toString() const {
    /* XP2 assembly
    0x2af5550: push   r14
    0x2af5552: push   rbx
    0x2af5553: push   rax
    0x2af5554: mov    r14,rsi
    0x2af5557: mov    rbx,rdi
    0x2af555a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af555f: mov    esi,0x100
    0x2af5564: mov    rdi,rbx
    0x2af5567: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af556c: mov    edx,DWORD PTR [r14]
    0x2af556f: mov    ecx,DWORD PTR [r14+0x4]
    0x2af5573: lea    rsi,[rip+0x468d88]        # 2f5e302 <GameCore::INVALID_ID+0x31e>
    0x2af557a: xor    eax,eax
    0x2af557c: mov    rdi,rbx
    0x2af557f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af5584: mov    rax,rbx
    0x2af5587: add    rsp,0x8
    0x2af558b: pop    rbx
    0x2af558c: pop    r14
    0x2af558e: ret
    0x2af558f: mov    r14,rax
    0x2af5592: mov    rdi,rbx
    0x2af5595: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af559a: mov    rdi,r14
    0x2af559d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2af5550";
}
#endif // XP2 scaffold
