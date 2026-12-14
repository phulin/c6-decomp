
#if 0 // XP2 scaffold
// GameEffects::CombatProposals
// XP2 pending 0x23ca3a0
c6::combat::CombatProposals::~CombatProposals() {
    /* XP2 assembly
    0x23ca3a0: push   r15
    0x23ca3a2: push   r14
    0x23ca3a4: push   r13
    0x23ca3a6: push   r12
    0x23ca3a8: push   rbx
    0x23ca3a9: mov    rbx,rdi
    0x23ca3ac: lea    r14,[rbx+0x58]
    0x23ca3b0: mov    rdi,r14
    0x23ca3b3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23ca3b8: lea    r15,[rbx+0x68]
    0x23ca3bc: mov    rdi,r15
    0x23ca3bf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23ca3c4: lea    r12,[rbx+0x28]
    0x23ca3c8: mov    rdi,r12
    0x23ca3cb: call   1f24f40 <std::__1::__tree<std::__1::__value_type<GameCore::PlayerTypes, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > >, std::__1::__map_value_compare<GameCore::PlayerTypes, std::__1::__value_type<GameCore::PlayerTypes, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > >, std::__1::less<GameCore::PlayerTypes>, true>, std::__1::allocator<std::__1::__value_type<GameCore::PlayerTypes, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > > > >::clear()@plt>
    0x23ca3d0: lea    r13,[rbx+0x40]
    0x23ca3d4: mov    rdi,r13
    0x23ca3d7: call   1e31c90 <std::__1::__tree<std::__1::__value_type<GameCore::Player::ComponentID, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > >, std::__1::__map_value_compare<GameCore::Player::ComponentID, std::__1::__value_type<GameCore::Player::ComponentID, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > >, std::__1::less<GameCore::Player::ComponentID>, true>, std::__1::allocator<std::__1::__value_type<GameCore::Player::ComponentID, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > > > >::clear()@plt>
    0x23ca3dc: lea    rdi,[rbx+0x90]
    0x23ca3e3: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23ca3e8: lea    rdi,[rbx+0x78]
    0x23ca3ec: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x23ca3f1: mov    rdi,r15
    0x23ca3f4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23ca3f9: mov    rdi,r14
    0x23ca3fc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23ca401: mov    rdi,r13
    0x23ca404: call   1f914b0 <std::__1::map<GameCore::Player::ComponentID, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::less<GameCore::Player::ComponentID>, std::__1::allocator<std::__1::pair<GameCore::Player::ComponentID const, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > > > >::~map()@plt>
    0x23ca409: mov    rdi,r12
    0x23ca40c: call   1f20e70 <std::__1::map<GameCore::PlayerTypes, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::less<GameCore::PlayerTypes>, std::__1::allocator<std::__1::pair<GameCore::PlayerTypes const, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > > > >::~map()@plt>
    0x23ca411: add    rbx,0x10
    0x23ca415: mov    rdi,rbx
    0x23ca418: pop    rbx
    0x23ca419: pop    r12
    0x23ca41b: pop    r13
    0x23ca41d: pop    r14
    0x23ca41f: pop    r15
    0x23ca421: jmp    1e962d0 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x23ca426: mov    r15,rax
    0x23ca429: lea    rdi,[rbx+0x90]
    0x23ca430: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23ca435: lea    rdi,[rbx+0x78]
    0x23ca439: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x23ca43e: lea    rdi,[rbx+0x68]
    0x23ca442: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23ca447: mov    rdi,r14
    0x23ca44a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23ca44f: lea    rdi,[rbx+0x40]
    0x23ca453: call   1f914b0 <std::__1::map<GameCore::Player::ComponentID, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::less<GameCore::Player::ComponentID>, std::__1::allocator<std::__1::pair<GameCore::Player::ComponentID const, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > > > >::~map()@plt>
    0x23ca458: lea    rdi,[rbx+0x28]
    0x23ca45c: call   1f20e70 <std::__1::map<GameCore::PlayerTypes, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::less<GameCore::PlayerTypes>, std::__1::allocator<std::__1::pair<GameCore::PlayerTypes const, GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> > > > >::~map()@plt>
    0x23ca461: add    rbx,0x10
    0x23ca465: mov    rdi,rbx
    0x23ca468: call   1e962d0 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x23ca46d: mov    rdi,r15
    0x23ca470: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23ca3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFlankingBonusModifier
// XP2 pending 0x2432f90
c6::combat::AdjustUnitFlankingBonusModifier::~AdjustUnitFlankingBonusModifier() {
    /* XP2 assembly
    0x2432f90: push   rbx
    0x2432f91: mov    rbx,rdi
    0x2432f94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432f99: mov    rdi,rbx
    0x2432f9c: pop    rbx
    0x2432f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432f90";
}
// XP2 pending 0x24b9270
c6::combat::AdjustUnitFlankingBonusModifier::AdjustUnitFlankingBonusModifier() {
    /* XP2 assembly
    0x24b9270: push   rbx
    0x24b9271: mov    rbx,rdi
    0x24b9274: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b9279: mov    rax,QWORD PTR [rip+0x165b0e0]        # 3b14360 <vtable for GameEffects::Effects::AdjustUnitFlankingBonusModifier+0xd16e8>
    0x24b9280: add    rax,0x10
    0x24b9284: mov    QWORD PTR [rbx],rax
    0x24b9287: pop    rbx
    0x24b9288: ret
    */
    throw "TODO: reconstruct 0x24b9270";
}
// XP2 pending 0x2357750
const char * c6::combat::AdjustUnitFlankingBonusModifier::GetTypeName() {
    /* XP2 assembly
    0x2357750: lea    rax,[rip+0xb41684]        # 2e98ddb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x36ab>
    0x2357757: ret
    */
    throw "TODO: reconstruct 0x2357750";
}
// XP2 pending 0x2357760
void c6::combat::AdjustUnitFlankingBonusModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357760: ret
    */
    throw "TODO: reconstruct 0x2357760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSupportBonusModifier
// XP2 pending 0x2433750
c6::combat::AdjustUnitSupportBonusModifier::~AdjustUnitSupportBonusModifier() {
    /* XP2 assembly
    0x2433750: push   rbx
    0x2433751: mov    rbx,rdi
    0x2433754: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433759: mov    rdi,rbx
    0x243375c: pop    rbx
    0x243375d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433750";
}
// XP2 pending 0x24ca070
c6::combat::AdjustUnitSupportBonusModifier::AdjustUnitSupportBonusModifier() {
    /* XP2 assembly
    0x24ca070: push   rbx
    0x24ca071: mov    rbx,rdi
    0x24ca074: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ca079: mov    rax,QWORD PTR [rip+0x1640588]        # 3b0a608 <vtable for GameEffects::Effects::AdjustUnitSupportBonusModifier+0xc5a60>
    0x24ca080: add    rax,0x10
    0x24ca084: mov    QWORD PTR [rbx],rax
    0x24ca087: pop    rbx
    0x24ca088: ret
    */
    throw "TODO: reconstruct 0x24ca070";
}
// XP2 pending 0x235b850
const char * c6::combat::AdjustUnitSupportBonusModifier::GetTypeName() {
    /* XP2 assembly
    0x235b850: lea    rax,[rip+0xb3dc34]        # 2e9948b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d5b>
    0x235b857: ret
    */
    throw "TODO: reconstruct 0x235b850";
}
// XP2 pending 0x235b860
void c6::combat::AdjustUnitSupportBonusModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b860: ret
    */
    throw "TODO: reconstruct 0x235b860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::ProposedCombat
// XP2 pending 0x23ef200
c6::combat::ProposalObject::~ProposalObject() {
    /* XP2 assembly
    0x23ef200: push   rbx
    0x23ef201: mov    rbx,rdi
    0x23ef204: mov    rax,QWORD PTR [rip+0x17318dd]        # 3b20ae8 <vtable for GameEffects::Objects::ProposedCombat+0xe95b8>
    0x23ef20b: lea    rcx,[rax+0x10]
    0x23ef20f: mov    QWORD PTR [rbx],rcx
    0x23ef212: lea    rcx,[rax+0x130]
    0x23ef219: mov    QWORD PTR [rbx+0xf8],rcx
    0x23ef220: lea    rcx,[rax+0x150]
    0x23ef227: mov    QWORD PTR [rbx+0x100],rcx
    0x23ef22e: add    rax,0x170
    0x23ef234: mov    QWORD PTR [rbx+0x108],rax
    0x23ef23b: lea    rdi,[rbx+0x110]
    0x23ef242: call   1e2dd50 <GameEffects::ProposedCombat::~ProposedCombat()@plt>
    0x23ef247: mov    rdi,rbx
    0x23ef24a: pop    rbx
    0x23ef24b: jmp    1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    */
    throw "TODO: reconstruct 0x23ef200";
}
// XP2 pending 0x23ef250
c6::combat::ProposalObject::~ProposalObject() {
    /* XP2 assembly
    0x23ef250: push   rbx
    0x23ef251: mov    rbx,rdi
    0x23ef254: call   1e6ef40 <GameEffects::Objects::ProposedCombat::~ProposedCombat()@plt>
    0x23ef259: mov    rdi,rbx
    0x23ef25c: pop    rbx
    0x23ef25d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23ef250";
}
// XP2 pending 0x23ef400
std::__1::string c6::combat::ProposalObject::ToString() const {
    /* XP2 assembly
    0x23ef400: push   r15
    0x23ef402: push   r14
    0x23ef404: push   r13
    0x23ef406: push   r12
    0x23ef408: push   rbx
    0x23ef409: sub    rsp,0x120
    0x23ef410: mov    r12,rdi
    0x23ef413: lea    r14,[rsp+0x88]
    0x23ef41b: mov    rbx,QWORD PTR [rip+0x172de96]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23ef422: lea    r13,[rbx+0x40]
    0x23ef426: mov    QWORD PTR [rsp+0x18],r13
    0x23ef42b: lea    r15,[rsp+0x20]
    0x23ef430: mov    rax,QWORD PTR [rip+0x1728e11]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23ef437: lea    rcx,[rax+0x18]
    0x23ef43b: mov    QWORD PTR [rsp+0x8],rcx
    0x23ef440: add    rax,0x40
    0x23ef444: mov    QWORD PTR [rsp+0x88],rax
    0x23ef44c: mov    QWORD PTR [rsp+0x10],0x0
    0x23ef455: mov    rdi,r14
    0x23ef458: mov    rsi,r15
    0x23ef45b: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23ef460: mov    QWORD PTR [rsp+0x110],0x0
    0x23ef46c: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23ef471: mov    DWORD PTR [rsp+0x118],eax
    0x23ef478: lea    rax,[rbx+0x18]
    0x23ef47c: mov    QWORD PTR [rsp+0x8],rax
    0x23ef481: add    rbx,0x68
    0x23ef485: mov    QWORD PTR [rsp+0x88],rbx
    0x23ef48d: mov    QWORD PTR [rsp+0x18],r13
    0x23ef492: mov    rdi,r15
    0x23ef495: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23ef49a: mov    rax,QWORD PTR [rip+0x171d837]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23ef4a1: add    rax,0x10
    0x23ef4a5: mov    QWORD PTR [rsp+0x20],rax
    0x23ef4aa: xorps  xmm0,xmm0
    0x23ef4ad: movups XMMWORD PTR [rsp+0x70],xmm0
    0x23ef4b2: movups XMMWORD PTR [rsp+0x60],xmm0
    0x23ef4b7: mov    DWORD PTR [rsp+0x80],0x18
    0x23ef4c2: lea    rdi,[rsp+0x18]
    0x23ef4c7: lea    rsi,[rip+0xab5da6]        # 2ea5274 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb44>
    0x23ef4ce: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ef4d3: mov    rdi,r12
    0x23ef4d6: mov    rsi,r15
    0x23ef4d9: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23ef4de: lea    rdi,[rsp+0x8]
    0x23ef4e3: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ef4e8: mov    rax,r12
    0x23ef4eb: add    rsp,0x120
    0x23ef4f2: pop    rbx
    0x23ef4f3: pop    r12
    0x23ef4f5: pop    r13
    0x23ef4f7: pop    r14
    0x23ef4f9: pop    r15
    0x23ef4fb: ret
    0x23ef4fc: mov    rbx,rax
    0x23ef4ff: mov    rsi,QWORD PTR [rip+0x171fb32]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23ef506: add    rsi,0x8
    0x23ef50a: lea    rdi,[rsp+0x8]
    0x23ef50f: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23ef514: jmp    23ef519
    0x23ef516: mov    rbx,rax
    0x23ef519: mov    rdi,r14
    0x23ef51c: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23ef521: mov    rdi,rbx
    0x23ef524: call   1f76d40 <_Unwind_Resume@plt>
    0x23ef529: mov    rbx,rax
    0x23ef52c: lea    rdi,[rsp+0x8]
    0x23ef531: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ef536: mov    rdi,rbx
    0x23ef539: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23ef400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ProposedCombat
// XP2 pending 0x242ffd0
c6::combat::StrengthProposal::~StrengthProposal() {
    /* XP2 assembly
    0x242ffd0: push   rbx
    0x242ffd1: mov    rbx,rdi
    0x242ffd4: lea    rdi,[rbx+0x60]
    0x242ffd8: call   1ee5690 <eastl::vector<GameEffects::ProposedCombat::PostCombatYield, eastl::allocator>::~vector()@plt>
    0x242ffdd: add    rbx,0x40
    0x242ffe1: mov    rdi,rbx
    0x242ffe4: pop    rbx
    0x242ffe5: jmp    1ee5690 <eastl::vector<GameEffects::ProposedCombat::PostCombatYield, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x242ffd0";
}
#endif // XP2 scaffold
