
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaHammurabiDistricts
// XP2 pending 0x2433dd0
GameEffects::Effects::DiplomacyAgendaHammurabiDistricts::~DiplomacyAgendaHammurabiDistricts() {
    /* XP2 assembly
    0x2433dd0: push   rbx
    0x2433dd1: mov    rbx,rdi
    0x2433dd4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433dd9: mov    rdi,rbx
    0x2433ddc: pop    rbx
    0x2433ddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433dd0";
}
// XP2 pending 0x24d73a0
GameEffects::Effects::DiplomacyAgendaHammurabiDistricts::DiplomacyAgendaHammurabiDistricts() {
    /* XP2 assembly
    0x24d73a0: push   rbx
    0x24d73a1: mov    rbx,rdi
    0x24d73a4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d73a9: mov    rax,QWORD PTR [rip+0x16466e8]        # 3b1da98 <vtable for GameEffects::Effects::DiplomacyAgendaHammurabiDistricts+0xd7540>
    0x24d73b0: add    rax,0x10
    0x24d73b4: mov    QWORD PTR [rbx],rax
    0x24d73b7: pop    rbx
    0x24d73b8: ret
    */
    throw "TODO: reconstruct 0x24d73a0";
}
// XP2 pending 0x23623a0
const char * GameEffects::Effects::DiplomacyAgendaHammurabiDistricts::GetTypeName() {
    /* XP2 assembly
    0x23623a0: lea    rax,[rip+0xb37c11]        # 2e99fb8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4888>
    0x23623a7: ret
    */
    throw "TODO: reconstruct 0x23623a0";
}
// XP2 pending 0x23623b0
void GameEffects::Effects::DiplomacyAgendaHammurabiDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23623b0: ret
    */
    throw "TODO: reconstruct 0x23623b0";
}
// XP2 pending 0x2362530
bool GameEffects::Effects::DiplomacyAgendaHammurabiDistricts::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2362530: push   rbp
    0x2362531: push   r15
    0x2362533: push   r14
    0x2362535: push   r13
    0x2362537: push   r12
    0x2362539: push   rbx
    0x236253a: sub    rsp,0x58
    0x236253e: mov    r14d,edx
    0x2362541: mov    r13,rsi
    0x2362544: mov    r15,rdi
    0x2362547: mov    DWORD PTR [rsp+0xc],0x0
    0x236254f: mov    DWORD PTR [rsp+0x10],0x0
    0x2362557: lea    rdi,[rsp+0x38]
    0x236255c: lea    rsi,[rsp+0x10]
    0x2362561: call   1e18da0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::IndexList(int const&)@plt>
    0x2362566: mov    rdi,QWORD PTR [r13+0x0]
    0x236256a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x236256f: mov    rbx,rax
    0x2362572: mov    rdi,rbx
    0x2362575: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x236257a: mov    QWORD PTR [rsp+0x10],rax
    0x236257f: mov    rdi,rbx
    0x2362582: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2362587: mov    QWORD PTR [rsp+0x28],rax
    0x236258c: lea    rdi,[rsp+0x10]
    0x2362591: lea    rsi,[rsp+0x28]
    0x2362596: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x236259b: test   al,al
    0x236259d: mov    DWORD PTR [rsp+0x1c],r14d
    0x23625a2: je     2362642
    0x23625a8: mov    r12d,DWORD PTR [rsp+0xc]
    0x23625ad: lea    rbp,[rsp+0x10]
    0x23625b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23625c0: mov    rdi,rbp
    0x23625c3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x23625c8: mov    rbx,rax
    0x23625cb: mov    rdi,rbx
    0x23625ce: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x23625d3: mov    esi,0x1
    0x23625d8: mov    edx,0x1
    0x23625dd: mov    ecx,0x1
    0x23625e2: xor    r8d,r8d
    0x23625e5: xor    r9d,r9d
    0x23625e8: mov    rdi,rax
    0x23625eb: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x23625f0: mov    r14d,eax
    0x23625f3: mov    rdi,rbx
    0x23625f6: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x23625fb: mov    rdi,rax
    0x23625fe: call   1ece160 <GameCore::City::Districts::GetNumAllowedDistricts() const@plt>
    0x2362603: add    r14d,0x1
    0x2362607: cmp    r14d,eax
    0x236260a: jge    2362620
    0x236260c: sub    r12d,DWORD PTR [r15+0x7c]
    0x2362610: jmp    2362624
    0x2362612: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2362620: add    r12d,DWORD PTR [r15+0x78]
    0x2362624: mov    rdi,rbp
    0x2362627: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x236262c: mov    rdi,rbp
    0x236262f: lea    rsi,[rsp+0x28]
    0x2362634: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2362639: test   al,al
    0x236263b: jne    23625c0
    0x236263d: mov    DWORD PTR [rsp+0xc],r12d
    0x2362642: mov    rdi,QWORD PTR [r13+0x0]
    0x2362646: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x236264b: mov    rdi,rax
    0x236264e: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2362653: mov    r12d,eax
    0x2362656: mov    QWORD PTR [rsp+0x30],r15
    0x236265b: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2362660: mov    rbx,rax
    0x2362663: mov    rdi,rbx
    0x2362666: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x236266b: mov    rbp,rax
    0x236266e: mov    rdi,rbx
    0x2362671: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x2362676: mov    r14,rax
    0x2362679: cmp    rbp,r14
    0x236267c: je     2362708
    0x2362682: cvtsi2ss xmm0,r12d
    0x2362687: movss  xmm1,DWORD PTR [rip+0xaa8749]        # 2e0add8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x38>
    0x236268f: mulss  xmm1,xmm0
    0x2362693: movss  DWORD PTR [rsp+0x20],xmm1
    0x2362699: mulss  xmm0,DWORD PTR [rip+0xa99cb3]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x23626a1: movss  DWORD PTR [rsp+0x24],xmm0
    0x23626a7: xor    r15d,r15d
    0x23626aa: xor    r12d,r12d
    0x23626ad: nop    DWORD PTR [rax]
    0x23626b0: mov    rdi,QWORD PTR [r13+0x0]
    0x23626b4: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x23626b9: mov    rbx,rax
    0x23626bc: mov    rdi,QWORD PTR [rbp+0x0]
    0x23626c0: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x23626c5: mov    edx,0x1
    0x23626ca: xor    ecx,ecx
    0x23626cc: mov    rdi,rbx
    0x23626cf: mov    esi,eax
    0x23626d1: call   1e72460 <GameCore::Player::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x23626d6: test   eax,eax
    0x23626d8: jle    23626fd
    0x23626da: xorps  xmm0,xmm0
    0x23626dd: cvtsi2ss xmm0,eax
    0x23626e1: xor    eax,eax
    0x23626e3: ucomiss xmm0,DWORD PTR [rsp+0x20]
    0x23626e8: setae  al
    0x23626eb: add    r15d,eax
    0x23626ee: movss  xmm1,DWORD PTR [rsp+0x24]
    0x23626f4: ucomiss xmm1,xmm0
    0x23626f7: jbe    23626fd
    0x23626f9: add    r12d,0x1
    0x23626fd: add    rbp,0x8
    0x2362701: cmp    r14,rbp
    0x2362704: jne    23626b0
    0x2362706: jmp    236270e
    0x2362708: xor    r12d,r12d
    0x236270b: xor    r15d,r15d
    0x236270e: mov    rbx,QWORD PTR [rsp+0x30]
    0x2362713: mov    eax,DWORD PTR [rbx+0x84]
    0x2362719: imul   eax,r15d
    0x236271d: mov    ecx,DWORD PTR [rsp+0xc]
    0x2362721: sub    ecx,eax
    0x2362723: mov    DWORD PTR [rsp+0xc],ecx
    0x2362727: test   r15d,r15d
    0x236272a: jne    236273c
    0x236272c: imul   r12d,DWORD PTR [rbx+0x80]
    0x2362734: add    r12d,ecx
    0x2362737: mov    DWORD PTR [rsp+0xc],r12d
    0x236273c: mov    eax,DWORD PTR [rsp+0xc]
    0x2362740: cmp    eax,0xfffffff0
    0x2362743: mov    ecx,0xfffffff1
    0x2362748: cmovg  ecx,eax
    0x236274b: cmp    ecx,0x10
    0x236274e: mov    esi,0xf
    0x2362753: cmovl  esi,ecx
    0x2362756: mov    DWORD PTR [rsp+0xc],esi
    0x236275a: mov    rdi,rbx
    0x236275d: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2362762: mov    rdi,rbx
    0x2362765: mov    rsi,r13
    0x2362768: mov    edx,DWORD PTR [rsp+0x1c]
    0x236276c: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2362771: lea    rdi,[rsp+0x38]
    0x2362776: call   1e7a680 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::~IndexList()@plt>
    0x236277b: mov    al,0x1
    0x236277d: add    rsp,0x58
    0x2362781: pop    rbx
    0x2362782: pop    r12
    0x2362784: pop    r13
    0x2362786: pop    r14
    0x2362788: pop    r15
    0x236278a: pop    rbp
    0x236278b: ret
    0x236278c: jmp    2362796
    0x236278e: jmp    2362796
    0x2362790: jmp    2362796
    0x2362792: jmp    2362796
    0x2362794: jmp    2362796
    0x2362796: mov    rbx,rax
    0x2362799: jmp    23627a3
    0x236279b: mov    rbx,rax
    0x236279e: mov    DWORD PTR [rsp+0xc],r12d
    0x23627a3: lea    rdi,[rsp+0x38]
    0x23627a8: call   1e7a680 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::~IndexList()@plt>
    0x23627ad: mov    rdi,rbx
    0x23627b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2362530";
}
// XP2 pending 0x23627c0
bool GameEffects::Effects::DiplomacyAgendaHammurabiDistricts::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23627c0: mov    al,0x1
    0x23627c2: ret
    */
    throw "TODO: reconstruct 0x23627c0";
}
// XP2 pending 0x23627d0
bool GameEffects::Effects::DiplomacyAgendaHammurabiDistricts::SupportsRemove() const {
    /* XP2 assembly
    0x23627d0: xor    eax,eax
    0x23627d2: ret
    */
    throw "TODO: reconstruct 0x23627d0";
}
// XP2 pending 0x23627e0
void GameEffects::Effects::DiplomacyAgendaHammurabiDistricts::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23627e0: push   rbx
    0x23627e1: sub    rsp,0x10
    0x23627e5: mov    rax,QWORD PTR [rcx]
    0x23627e8: mov    QWORD PTR [rsp],rax
    0x23627ec: mov    rax,QWORD PTR [rcx+0x8]
    0x23627f0: mov    QWORD PTR [rsp+0x8],rax
    0x23627f5: test   rax,rax
    0x23627f8: je     2362803
    0x23627fa: lock add QWORD PTR [rax+0x8],0x1
    0x2362803: mov    rcx,rsp
    0x2362806: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236280b: mov    rdi,rsp
    0x236280e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2362813: add    rsp,0x10
    0x2362817: pop    rbx
    0x2362818: ret
    0x2362819: mov    rbx,rax
    0x236281c: mov    rdi,rsp
    0x236281f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2362824: mov    rdi,rbx
    0x2362827: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23627e0";
}
// XP2 pending 0x2362830
const char * GameEffects::Effects::DiplomacyAgendaHammurabiDistricts::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2362830: push   rax
    0x2362831: cmp    esi,0xffffffff
    0x2362834: je     2362853
    0x2362836: call   1f46140 <GameEffects::Effects::DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes) const@plt>
    0x236283b: test   eax,eax
    0x236283d: js     236285c
    0x236283f: lea    rcx,[rip+0xb3785f]        # 2e9a0a5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4975>
    0x2362846: lea    rax,[rip+0xb377e6]        # 2e9a033 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4903>
    0x236284d: cmove  rax,rcx
    0x2362851: pop    rcx
    0x2362852: ret
    0x2362853: lea    rax,[rip+0xb3784b]        # 2e9a0a5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4975>
    0x236285a: pop    rcx
    0x236285b: ret
    0x236285c: lea    rax,[rip+0xb37809]        # 2e9a06c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x493c>
    0x2362863: pop    rcx
    0x2362864: ret
    */
    throw "TODO: reconstruct 0x2362830";
}
// XP2 pending 0x23623c0
bool GameEffects::Effects::DiplomacyAgendaHammurabiDistricts::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23623c0: push   rbx
    0x23623c1: sub    rsp,0x70
    0x23623c5: mov    rbx,rdi
    0x23623c8: lea    rdi,[rsp+0x10]
    0x23623cd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23623d2: lea    rsi,[rip+0xb37c0e]        # 2e99fe7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x48b7>
    0x23623d9: lea    rdi,[rsp+0x60]
    0x23623de: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23623e3: mov    rdi,rsp
    0x23623e6: mov    esi,0x5
    0x23623eb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23623f0: mov    rdx,QWORD PTR [rsp+0x60]
    0x23623f5: mov    rcx,QWORD PTR [rsp+0x68]
    0x23623fa: lea    rdi,[rsp+0x8]
    0x23623ff: lea    rsi,[rsp+0x10]
    0x2362404: mov    r8,rsp
    0x2362407: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236240c: lea    rdi,[rsp+0x8]
    0x2362411: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2362416: mov    DWORD PTR [rbx+0x78],eax
    0x2362419: lea    rsi,[rip+0xb37bd8]        # 2e99ff8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x48c8>
    0x2362420: lea    rdi,[rsp+0x50]
    0x2362425: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236242a: mov    rdi,rsp
    0x236242d: mov    esi,0x2
    0x2362432: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2362437: mov    rdx,QWORD PTR [rsp+0x50]
    0x236243c: mov    rcx,QWORD PTR [rsp+0x58]
    0x2362441: lea    rdi,[rsp+0x8]
    0x2362446: lea    rsi,[rsp+0x10]
    0x236244b: mov    r8,rsp
    0x236244e: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2362453: lea    rdi,[rsp+0x8]
    0x2362458: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236245d: mov    DWORD PTR [rbx+0x7c],eax
    0x2362460: lea    rsi,[rip+0xb37ba5]        # 2e9a00c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x48dc>
    0x2362467: lea    rdi,[rsp+0x40]
    0x236246c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2362471: mov    rdi,rsp
    0x2362474: mov    esi,0x2
    0x2362479: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236247e: mov    rdx,QWORD PTR [rsp+0x40]
    0x2362483: mov    rcx,QWORD PTR [rsp+0x48]
    0x2362488: lea    rdi,[rsp+0x8]
    0x236248d: lea    rsi,[rsp+0x10]
    0x2362492: mov    r8,rsp
    0x2362495: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236249a: lea    rdi,[rsp+0x8]
    0x236249f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23624a4: mov    DWORD PTR [rbx+0x80],eax
    0x23624aa: lea    rsi,[rip+0xb37b6e]        # 2e9a01f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x48ef>
    0x23624b1: lea    rdi,[rsp+0x30]
    0x23624b6: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23624bb: mov    rdi,rsp
    0x23624be: mov    esi,0x8
    0x23624c3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23624c8: mov    rdx,QWORD PTR [rsp+0x30]
    0x23624cd: mov    rcx,QWORD PTR [rsp+0x38]
    0x23624d2: lea    rdi,[rsp+0x8]
    0x23624d7: lea    rsi,[rsp+0x10]
    0x23624dc: mov    r8,rsp
    0x23624df: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23624e4: lea    rdi,[rsp+0x8]
    0x23624e9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23624ee: mov    DWORD PTR [rbx+0x84],eax
    0x23624f4: lea    rdi,[rsp+0x10]
    0x23624f9: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23624fe: mov    al,0x1
    0x2362500: add    rsp,0x70
    0x2362504: pop    rbx
    0x2362505: ret
    0x2362506: jmp    2362514
    0x2362508: jmp    2362514
    0x236250a: jmp    2362514
    0x236250c: jmp    2362514
    0x236250e: jmp    2362514
    0x2362510: jmp    2362514
    0x2362512: jmp    2362514
    0x2362514: mov    rbx,rax
    0x2362517: lea    rdi,[rsp+0x10]
    0x236251c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2362521: mov    rdi,rbx
    0x2362524: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23623c0";
}
#endif // XP2 scaffold
