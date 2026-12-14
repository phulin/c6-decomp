
#if 0 // XP2 scaffold
// GameCore::Messages::GenericUnitMessage
// XP2 pending 0x2d238f0
GameCore::Messages::GenericUnitMessage::~GenericUnitMessage() {
    /* XP2 assembly
    0x2d238f0: ud2
    */
    throw "TODO: reconstruct 0x2d238f0";
}
// XP2 pending 0x2dcb3a0
GameCore::Messages::GenericUnitMessage::GenericUnitMessage(uint msgHash, const char * msgName) {
    /* XP2 assembly
    0x2dcb3a0: push   rbx
    0x2dcb3a1: mov    rbx,rdi
    0x2dcb3a4: call   1f33ef0 <GameCore::Messages::BaseMessage::BaseMessage(unsigned int, char const*)@plt>
    0x2dcb3a9: mov    rax,QWORD PTR [rip+0xd4e8d0]        # 3b19c80 <vtable for GameCore::Messages::GenericUnitMessage+0x25980>
    0x2dcb3b0: add    rax,0x10
    0x2dcb3b4: mov    QWORD PTR [rbx],rax
    0x2dcb3b7: add    rbx,0x18
    0x2dcb3bb: mov    rdi,rbx
    0x2dcb3be: pop    rbx
    0x2dcb3bf: jmp    1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    */
    throw "TODO: reconstruct 0x2dcb3a0";
}
// XP2 pending 0x2d237e0
void GameCore::Messages::GenericUnitMessage::Init(const GameCore::Player::ComponentID & kUnit, int iX, int iY) {
    /* XP2 assembly
    0x2d237e0: push   rbp
    0x2d237e1: push   r14
    0x2d237e3: push   rbx
    0x2d237e4: mov    r14d,ecx
    0x2d237e7: mov    ebp,edx
    0x2d237e9: mov    rbx,rdi
    0x2d237ec: lea    rdi,[rbx+0x18]
    0x2d237f0: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2d237f5: mov    DWORD PTR [rbx+0x20],ebp
    0x2d237f8: mov    DWORD PTR [rbx+0x24],r14d
    0x2d237fc: pop    rbx
    0x2d237fd: pop    r14
    0x2d237ff: pop    rbp
    0x2d23800: ret
    */
    throw "TODO: reconstruct 0x2d237e0";
}
// XP2 pending 0x2d23900
bool GameCore::Messages::GenericUnitMessage::GetUnreadiesTurn() const {
    /* XP2 assembly
    0x2d23900: mov    al,0x1
    0x2d23902: ret
    */
    throw "TODO: reconstruct 0x2d23900";
}
// XP2 pending 0x2d23810
void GameCore::Messages::GenericUnitMessage::PutInBufferBody(Serialization::OStream & kStream) const {
    /* XP2 assembly
    0x2d23810: push   r14
    0x2d23812: push   rbx
    0x2d23813: push   rax
    0x2d23814: mov    r14,rsi
    0x2d23817: mov    rbx,rdi
    0x2d2381a: lea    rsi,[rbx+0x18]
    0x2d2381e: mov    rdi,r14
    0x2d23821: call   1f446f0 <Serialization::operator<<(Serialization::OStream&, GameCore::Player::ComponentID const&)@plt>
    0x2d23826: lea    rsi,[rbx+0x20]
    0x2d2382a: mov    rdi,r14
    0x2d2382d: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d23832: lea    rsi,[rbx+0x24]
    0x2d23836: mov    rdi,r14
    0x2d23839: add    rsp,0x8
    0x2d2383d: pop    rbx
    0x2d2383e: pop    r14
    0x2d23840: jmp    1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    */
    throw "TODO: reconstruct 0x2d23810";
}
// XP2 pending 0x2d23850
void GameCore::Messages::GenericUnitMessage::SetFromBufferBody(Serialization::IStream & kStream) {
    /* XP2 assembly
    0x2d23850: push   r14
    0x2d23852: push   rbx
    0x2d23853: push   rax
    0x2d23854: mov    r14,rsi
    0x2d23857: mov    rbx,rdi
    0x2d2385a: lea    rsi,[rbx+0x18]
    0x2d2385e: mov    rdi,r14
    0x2d23861: call   1fa2730 <Serialization::operator>>(Serialization::IStream&, GameCore::Player::ComponentID&)@plt>
    0x2d23866: lea    rsi,[rbx+0x20]
    0x2d2386a: mov    rdi,r14
    0x2d2386d: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d23872: lea    rsi,[rbx+0x24]
    0x2d23876: mov    rdi,r14
    0x2d23879: add    rsp,0x8
    0x2d2387d: pop    rbx
    0x2d2387e: pop    r14
    0x2d23880: jmp    1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    */
    throw "TODO: reconstruct 0x2d23850";
}
// XP2 pending 0x2d23890
void GameCore::Messages::GenericUnitMessage::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d23890: push   rbp
    0x2d23891: push   r15
    0x2d23893: push   r14
    0x2d23895: push   r13
    0x2d23897: push   r12
    0x2d23899: push   rbx
    0x2d2389a: push   rax
    0x2d2389b: mov    r14,rdx
    0x2d2389e: mov    r15,rsi
    0x2d238a1: mov    rbx,rdi
    0x2d238a4: lea    r12,[rbx+0x18]
    0x2d238a8: mov    rdi,r12
    0x2d238ab: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d238b0: mov    r13d,eax
    0x2d238b3: mov    rdi,r12
    0x2d238b6: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d238bb: mov    ebp,eax
    0x2d238bd: mov    r9d,DWORD PTR [rbx+0x20]
    0x2d238c1: mov    eax,DWORD PTR [rbx+0x24]
    0x2d238c4: mov    DWORD PTR [rsp],eax
    0x2d238c7: lea    rdx,[rip+0x261583]        # 2f84e51 <typeinfo name for GameCore::Messages::GameUpdate+0x21>
    0x2d238ce: xor    eax,eax
    0x2d238d0: mov    rdi,r15
    0x2d238d3: mov    rsi,r14
    0x2d238d6: mov    ecx,r13d
    0x2d238d9: mov    r8d,ebp
    0x2d238dc: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d238e1: add    rsp,0x8
    0x2d238e5: pop    rbx
    0x2d238e6: pop    r12
    0x2d238e8: pop    r13
    0x2d238ea: pop    r14
    0x2d238ec: pop    r15
    0x2d238ee: pop    rbp
    0x2d238ef: ret
    */
    throw "TODO: reconstruct 0x2d23890";
}
#endif // XP2 scaffold
