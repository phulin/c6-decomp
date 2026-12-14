
#if 0 // XP2 scaffold
// GameCore::AI::AdjustGovernmentSlotsAllPlayersEffect
// XP2 pending 0x20c6690
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustGovernmentSlotsAllPlayersEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c6690: push   rbp
    0x20c6691: push   rbx
    0x20c6692: sub    rsp,0x68
    0x20c6696: xorps  xmm0,xmm0
    0x20c6699: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c669e: lea    rdi,[rsp+0x48]
    0x20c66a3: lea    rdx,[rsp+0x10]
    0x20c66a8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c66ad: lea    rdi,[rsp+0x10]
    0x20c66b2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c66b7: lea    rsi,[rip+0xdd8f1a]        # 2e9f5d8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ea8>
    0x20c66be: lea    rdi,[rsp+0x38]
    0x20c66c3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c66c8: call   1e74ef0 <GameCore::Definitions::GetGovernmentSlotDefinitions()@plt>
    0x20c66cd: mov    rsi,QWORD PTR [rsp+0x38]
    0x20c66d2: mov    rdx,QWORD PTR [rsp+0x40]
    0x20c66d7: lea    rdi,[rsp+0x48]
    0x20c66dc: mov    r8d,0xffffffff
    0x20c66e2: mov    rcx,rax
    0x20c66e5: call   1e183c0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> const&, unsigned int) const@plt>
    0x20c66ea: mov    ebp,eax
    0x20c66ec: cmp    ebp,0xffffffff
    0x20c66ef: je     20c676f
    0x20c66f1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c66f6: lea    rdx,[rip+0xd446eb]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c66fd: mov    edi,0x10
    0x20c6702: mov    ecx,0xbc4
    0x20c6707: mov    r8d,0x33
    0x20c670d: xor    r9d,r9d
    0x20c6710: mov    esi,eax
    0x20c6712: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c6717: mov    rbx,rax
    0x20c671a: mov    rdi,rbx
    0x20c671d: call   1fa6bf0 <GameCore::AI::AdjustGovernmentSlotsAllPlayersEffect::GovernmentData::GovernmentData()@plt>
    0x20c6722: mov    DWORD PTR [rbx+0xc],ebp
    0x20c6725: lea    rsi,[rip+0xdd248a]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c672c: lea    rdi,[rsp+0x28]
    0x20c6731: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6736: lea    rdi,[rsp+0x8]
    0x20c673b: xor    esi,esi
    0x20c673d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c6742: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c6747: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c674c: lea    rdi,[rsp+0x10]
    0x20c6751: lea    rsi,[rsp+0x48]
    0x20c6756: lea    r8,[rsp+0x8]
    0x20c675b: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c6760: lea    rdi,[rsp+0x10]
    0x20c6765: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c676a: mov    DWORD PTR [rbx+0x8],eax
    0x20c676d: jmp    20c6771
    0x20c676f: xor    ebx,ebx
    0x20c6771: lea    rdi,[rsp+0x48]
    0x20c6776: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c677b: mov    rax,rbx
    0x20c677e: add    rsp,0x68
    0x20c6782: pop    rbx
    0x20c6783: pop    rbp
    0x20c6784: ret
    0x20c6785: jmp    20c679e
    0x20c6787: mov    rbx,rax
    0x20c678a: lea    rdi,[rsp+0x10]
    0x20c678f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c6794: mov    rdi,rbx
    0x20c6797: call   1f76d40 <_Unwind_Resume@plt>
    0x20c679c: jmp    20c679e
    0x20c679e: mov    rbx,rax
    0x20c67a1: lea    rdi,[rsp+0x48]
    0x20c67a6: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c67ab: mov    rdi,rbx
    0x20c67ae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c6690";
}
// XP2 pending 0x20c67c0
bool GameCore::AI::AdjustGovernmentSlotsAllPlayersEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c67c0: push   rbp
    0x20c67c1: push   r15
    0x20c67c3: push   r14
    0x20c67c5: push   r13
    0x20c67c7: push   r12
    0x20c67c9: push   rbx
    0x20c67ca: sub    rsp,0x28
    0x20c67ce: mov    r15,rdx
    0x20c67d1: mov    r13,rsi
    0x20c67d4: test   r15,r15
    0x20c67d7: je     20c682f
    0x20c67d9: mov    rdi,QWORD PTR [r13+0x80]
    0x20c67e0: mov    al,0x1
    0x20c67e2: test   rdi,rdi
    0x20c67e5: je     20c6a1e
    0x20c67eb: cmp    DWORD PTR [r13+0x28],0xffffffff
    0x20c67f0: je     20c6a1e
    0x20c67f6: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20c67fb: mov    rdi,rax
    0x20c67fe: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x20c6803: mov    r14d,eax
    0x20c6806: mov    rdi,QWORD PTR [r13+0x80]
    0x20c680d: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20c6812: mov    rbp,rax
    0x20c6815: lea    rdi,[rsp+0x10]
    0x20c681a: xor    esi,esi
    0x20c681c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c6821: mov    eax,DWORD PTR [r15+0x8]
    0x20c6825: test   eax,eax
    0x20c6827: js     20c6836
    0x20c6829: test   eax,eax
    0x20c682b: jg     20c6868
    0x20c682d: jmp    20c6882
    0x20c682f: xor    eax,eax
    0x20c6831: jmp    20c6a1e
    0x20c6836: mov    ebx,DWORD PTR [r13+0x40]
    0x20c683a: mov    rdi,QWORD PTR [r13+0x80]
    0x20c6841: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c6846: cmp    ebx,eax
    0x20c6848: jne    20c6860
    0x20c684a: cmp    r14d,DWORD PTR [r13+0x28]
    0x20c684e: jne    20c6860
    0x20c6850: mov    DWORD PTR [r13+0xc0],0x0
    0x20c685b: jmp    20c69fd
    0x20c6860: mov    eax,DWORD PTR [r15+0x8]
    0x20c6864: test   eax,eax
    0x20c6866: jle    20c6882
    0x20c6868: mov    ebx,DWORD PTR [r13+0x40]
    0x20c686c: mov    rdi,QWORD PTR [r13+0x80]
    0x20c6873: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c6878: cmp    ebx,eax
    0x20c687a: jne    20c6882
    0x20c687c: cmp    r14d,DWORD PTR [r13+0x28]
    0x20c6880: je     20c6897
    0x20c6882: cmp    DWORD PTR [r15+0x8],0x0
    0x20c6887: jns    20c69fd
    0x20c688d: cmp    r14d,DWORD PTR [r13+0x28]
    0x20c6891: jne    20c69fd
    0x20c6897: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x20c689c: mov    r14,rax
    0x20c689f: call   1e74ef0 <GameCore::Definitions::GetGovernmentSlotDefinitions()@plt>
    0x20c68a4: mov    esi,DWORD PTR [r15+0xc]
    0x20c68a8: mov    rdi,rax
    0x20c68ab: call   1f41240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::At(unsigned int) const@plt>
    0x20c68b0: mov    rdi,rax
    0x20c68b3: call   1e059e0 <GameCore::Definition::GovernmentSlot::IsAllowsAnyPolicy() const@plt>
    0x20c68b8: mov    BYTE PTR [rsp+0xf],al
    0x20c68bc: mov    rdi,r14
    0x20c68bf: call   1e0e7d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::begin() const@plt>
    0x20c68c4: mov    rbx,rax
    0x20c68c7: mov    rdi,r14
    0x20c68ca: call   1ecadc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::end() const@plt>
    0x20c68cf: mov    r12,rax
    0x20c68d2: cmp    rbx,r12
    0x20c68d5: je     20c69fd
    0x20c68db: nop    DWORD PTR [rax+rax*1+0x0]
    0x20c68e0: mov    rdi,QWORD PTR [rbx]
    0x20c68e3: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x20c68e8: mov    r14d,eax
    0x20c68eb: mov    rdi,rbp
    0x20c68ee: mov    esi,r14d
    0x20c68f1: call   1fb94d8 <GameCore::Player::Culture::IsPolicyObsolete(GameCore::PolicyTypes) const@plt>
    0x20c68f6: test   al,al
    0x20c68f8: jne    20c69f0
    0x20c68fe: mov    rdi,rbp
    0x20c6901: mov    esi,r14d
    0x20c6904: call   1e5c3f0 <GameCore::Player::Culture::IsPolicyBanned(GameCore::PolicyTypes) const@plt>
    0x20c6909: test   al,al
    0x20c690b: jne    20c69f0
    0x20c6911: mov    rdi,rbp
    0x20c6914: mov    esi,r14d
    0x20c6917: call   1fb9250 <GameCore::Player::Culture::IsPolicyUnlocked(GameCore::PolicyTypes) const@plt>
    0x20c691c: test   al,al
    0x20c691e: je     20c69f0
    0x20c6924: mov    rdi,rbp
    0x20c6927: mov    esi,r14d
    0x20c692a: call   1fb8b60 <GameCore::Player::Culture::IsPolicyActive(GameCore::PolicyTypes) const@plt>
    0x20c692f: test   al,al
    0x20c6931: jne    20c69f0
    0x20c6937: cmp    BYTE PTR [rsp+0xf],0x0
    0x20c693c: jne    20c6958
    0x20c693e: mov    rdi,QWORD PTR [rbx]
    0x20c6941: call   1f77df0 <GameCore::Definition::Policy::GetSlotReference() const@plt>
    0x20c6946: mov    rdi,rax
    0x20c6949: call   1e31510 <GameCore::Definition::GovernmentSlot::GetCollectionIndex() const@plt>
    0x20c694e: cmp    eax,DWORD PTR [r15+0xc]
    0x20c6952: jne    20c69f0
    0x20c6958: mov    rdi,QWORD PTR [r13+0x80]
    0x20c695f: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x20c6964: mov    r14,rax
    0x20c6967: mov    rdi,QWORD PTR [rbx]
    0x20c696a: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x20c696f: lea    rcx,[rsp+0x20]
    0x20c6974: mov    rdi,rcx
    0x20c6977: mov    rsi,r14
    0x20c697a: mov    edx,eax
    0x20c697c: call   1e72320 <GameCore::AI::CultureAi::GetValueOfPolicy(GameCore::PolicyTypes) const@plt>
    0x20c6981: lea    r14,[rsp+0x10]
    0x20c6986: mov    rdi,r14
    0x20c6989: lea    rsi,[rsp+0x20]
    0x20c698e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20c6993: test   al,al
    0x20c6995: je     20c69a9
    0x20c6997: lea    rax,[rsp+0x18]
    0x20c699c: mov    rdi,rax
    0x20c699f: mov    rsi,r14
    0x20c69a2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c69a7: jmp    20c69d7
    0x20c69a9: mov    rdi,QWORD PTR [r13+0x80]
    0x20c69b0: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x20c69b5: mov    r14,rax
    0x20c69b8: mov    rdi,QWORD PTR [rbx]
    0x20c69bb: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x20c69c0: lea    rcx,[rsp+0x18]
    0x20c69c5: mov    rdi,rcx
    0x20c69c8: mov    rsi,r14
    0x20c69cb: lea    r14,[rsp+0x10]
    0x20c69d0: mov    edx,eax
    0x20c69d2: call   1e72320 <GameCore::AI::CultureAi::GetValueOfPolicy(GameCore::PolicyTypes) const@plt>
    0x20c69d7: mov    rdi,r14
    0x20c69da: lea    rsi,[rsp+0x18]
    0x20c69df: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20c69e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c69f0: add    rbx,0x8
    0x20c69f4: cmp    r12,rbx
    0x20c69f7: jne    20c68e0
    0x20c69fd: lea    rdi,[rsp+0x10]
    0x20c6a02: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c6a07: mov    ecx,DWORD PTR [r15+0x8]
    0x20c6a0b: mov    edx,ecx
    0x20c6a0d: neg    edx
    0x20c6a0f: cmovl  edx,ecx
    0x20c6a12: imul   edx,eax
    0x20c6a15: add    DWORD PTR [r13+0xc0],edx
    0x20c6a1c: mov    al,0x1
    0x20c6a1e: add    rsp,0x28
    0x20c6a22: pop    rbx
    0x20c6a23: pop    r12
    0x20c6a25: pop    r13
    0x20c6a27: pop    r14
    0x20c6a29: pop    r15
    0x20c6a2b: pop    rbp
    0x20c6a2c: ret
    */
    throw "TODO: reconstruct 0x20c67c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGovernmentSlotsAllPlayersEffect::GovernmentData
// XP2 pending 0x20de850
GameCore::AI::AdjustGovernmentSlotsAllPlayersEffect::GovernmentData::GovernmentData() {
    /* XP2 assembly
    0x20de850: push   rbx
    0x20de851: mov    rbx,rdi
    0x20de854: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de859: mov    rax,QWORD PTR [rip+0x1a38e58]        # 3b176b8 <vtable for GameCore::AI::AdjustGovernmentSlotsAllPlayersEffect::GovernmentData+0x1057b0>
    0x20de860: add    rax,0x10
    0x20de864: mov    QWORD PTR [rbx],rax
    0x20de867: pop    rbx
    0x20de868: ret
    */
    throw "TODO: reconstruct 0x20de850";
}
// XP2 pending 0x20e14f0
GameCore::AI::AdjustGovernmentSlotsAllPlayersEffect::GovernmentData::~GovernmentData() {
    /* XP2 assembly
    0x20e14f0: push   rbx
    0x20e14f1: mov    rbx,rdi
    0x20e14f4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e14f9: mov    rdi,rbx
    0x20e14fc: pop    rbx
    0x20e14fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e14f0";
}
#endif // XP2 scaffold
