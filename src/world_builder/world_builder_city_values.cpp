
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::PopulationHandler
// XP2 pending 0x2d5ccf0
GameCore::WorldBuilder::City::PopulationHandler::~PopulationHandler() {
    /* XP2 assembly
    0x2d5ccf0: push   rbx
    0x2d5ccf1: mov    rbx,rdi
    0x2d5ccf4: call   1ea6b50 <GameCore::WorldBuilder::ValueChangeHandler::~ValueChangeHandler()@plt>
    0x2d5ccf9: mov    rdi,rbx
    0x2d5ccfc: pop    rbx
    0x2d5ccfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d5ccf0";
}
// XP2 pending 0x2d5cc20
bool GameCore::WorldBuilder::City::PopulationHandler::SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry) {
    /* XP2 assembly
    0x2d5cc20: push   r14
    0x2d5cc22: push   rbx
    0x2d5cc23: sub    rsp,0x18
    0x2d5cc27: mov    rbx,rdx
    0x2d5cc2a: mov    rdi,rsi
    0x2d5cc2d: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5cc32: test   rax,rax
    0x2d5cc35: je     2d5cc63
    0x2d5cc37: mov    rdi,rax
    0x2d5cc3a: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2d5cc3f: mov    r14,rsp
    0x2d5cc42: mov    rdi,r14
    0x2d5cc45: mov    esi,eax
    0x2d5cc47: call   1f7a610 <Data::TypedVariant::TypedVariant(int)@plt>
    0x2d5cc4c: mov    rdi,rbx
    0x2d5cc4f: mov    rsi,r14
    0x2d5cc52: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d5cc57: mov    rdi,rsp
    0x2d5cc5a: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d5cc5f: mov    al,0x1
    0x2d5cc61: jmp    2d5cc65
    0x2d5cc63: xor    eax,eax
    0x2d5cc65: add    rsp,0x18
    0x2d5cc69: pop    rbx
    0x2d5cc6a: pop    r14
    0x2d5cc6c: ret
    0x2d5cc6d: mov    rbx,rax
    0x2d5cc70: mov    rdi,rsp
    0x2d5cc73: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d5cc78: mov    rdi,rbx
    0x2d5cc7b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5cc20";
}
// XP2 pending 0x2d5cc80
bool GameCore::WorldBuilder::City::PopulationHandler::SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry) {
    /* XP2 assembly
    0x2d5cc80: push   rbp
    0x2d5cc81: push   r14
    0x2d5cc83: push   rbx
    0x2d5cc84: mov    r14,rdx
    0x2d5cc87: mov    rdi,rsi
    0x2d5cc8a: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5cc8f: mov    rbx,rax
    0x2d5cc92: test   rbx,rbx
    0x2d5cc95: je     2d5ccc1
    0x2d5cc97: mov    rdi,r14
    0x2d5cc9a: call   1f342d0 <GameCore::WorldBuilder::ValueEntry::GetValue() const@plt>
    0x2d5cc9f: mov    rdi,rax
    0x2d5cca2: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d5cca7: mov    ebp,eax
    0x2d5cca9: mov    rdi,rbx
    0x2d5ccac: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2d5ccb1: sub    ebp,eax
    0x2d5ccb3: mov    rdi,rbx
    0x2d5ccb6: mov    esi,ebp
    0x2d5ccb8: call   1fb89e0 <GameCore::City::Instance::ChangePopulation(int)@plt>
    0x2d5ccbd: mov    al,0x1
    0x2d5ccbf: jmp    2d5ccc3
    0x2d5ccc1: xor    eax,eax
    0x2d5ccc3: pop    rbx
    0x2d5ccc4: pop    r14
    0x2d5ccc6: pop    rbp
    0x2d5ccc7: ret
    */
    throw "TODO: reconstruct 0x2d5cc80";
}
// XP2 pending 0x2d5cc10
bool GameCore::WorldBuilder::City::PopulationHandler::Validate(const GameCore::Player::ComponentID & kID, uint uiType) {
    /* XP2 assembly
    0x2d5cc10: cmp    edx,0x4eb5c27
    0x2d5cc16: sete   al
    0x2d5cc19: ret
    */
    throw "TODO: reconstruct 0x2d5cc10";
}
// XP2 pending 0x2d5a620
GameCore::WorldBuilder::City::PopulationHandler::PopulationHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects) {
    /* XP2 assembly
    0x2d5a620: push   rbx
    0x2d5a621: mov    rbx,rdi
    0x2d5a624: call   1ee69b0 <GameCore::WorldBuilder::ValueChangeHandler::ValueChangeHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d5a629: mov    rax,QWORD PTR [rip+0xdc6ae0]        # 3b21110 <vtable for GameCore::WorldBuilder::City::PopulationHandler+0x29990>
    0x2d5a630: add    rax,0x10
    0x2d5a634: mov    QWORD PTR [rbx],rax
    0x2d5a637: pop    rbx
    0x2d5a638: ret
    */
    throw "TODO: reconstruct 0x2d5a620";
}
#endif // XP2 scaffold
