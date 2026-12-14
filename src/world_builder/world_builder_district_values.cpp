
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::District::PillagedHandler
// XP2 pending 0x2d5dfa0
GameCore::WorldBuilder::District::PillagedHandler::~PillagedHandler() {
    /* XP2 assembly
    0x2d5dfa0: push   rbx
    0x2d5dfa1: mov    rbx,rdi
    0x2d5dfa4: call   1ea6b50 <GameCore::WorldBuilder::ValueChangeHandler::~ValueChangeHandler()@plt>
    0x2d5dfa9: mov    rdi,rbx
    0x2d5dfac: pop    rbx
    0x2d5dfad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d5dfa0";
}
// XP2 pending 0x2d5dec0
bool GameCore::WorldBuilder::District::PillagedHandler::SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry) {
    /* XP2 assembly
    0x2d5dec0: push   r14
    0x2d5dec2: push   rbx
    0x2d5dec3: sub    rsp,0x18
    0x2d5dec7: mov    rbx,rdx
    0x2d5deca: mov    rdi,rsi
    0x2d5decd: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2d5ded2: test   rax,rax
    0x2d5ded5: je     2d5df04
    0x2d5ded7: mov    rdi,rax
    0x2d5deda: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x2d5dedf: movzx  esi,al
    0x2d5dee2: mov    r14,rsp
    0x2d5dee5: mov    rdi,r14
    0x2d5dee8: call   1e20140 <Data::TypedVariant::TypedVariant(bool)@plt>
    0x2d5deed: mov    rdi,rbx
    0x2d5def0: mov    rsi,r14
    0x2d5def3: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d5def8: mov    rdi,rsp
    0x2d5defb: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d5df00: mov    cl,0x1
    0x2d5df02: jmp    2d5df06
    0x2d5df04: xor    ecx,ecx
    0x2d5df06: mov    eax,ecx
    0x2d5df08: add    rsp,0x18
    0x2d5df0c: pop    rbx
    0x2d5df0d: pop    r14
    0x2d5df0f: ret
    0x2d5df10: mov    rbx,rax
    0x2d5df13: mov    rdi,rsp
    0x2d5df16: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d5df1b: mov    rdi,rbx
    0x2d5df1e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5dec0";
}
// XP2 pending 0x2d5df30
bool GameCore::WorldBuilder::District::PillagedHandler::SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry) {
    /* XP2 assembly
    0x2d5df30: push   rbp
    0x2d5df31: push   r14
    0x2d5df33: push   rbx
    0x2d5df34: mov    rbp,rdx
    0x2d5df37: mov    rdi,rsi
    0x2d5df3a: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2d5df3f: mov    rbx,rax
    0x2d5df42: test   rbx,rbx
    0x2d5df45: je     2d5df8e
    0x2d5df47: mov    rdi,rbp
    0x2d5df4a: call   1f342d0 <GameCore::WorldBuilder::ValueEntry::GetValue() const@plt>
    0x2d5df4f: mov    rdi,rax
    0x2d5df52: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x2d5df57: mov    r14d,eax
    0x2d5df5a: mov    rdi,rbx
    0x2d5df5d: call   1e5bee0 <GameCore::District::Instance::EditCity()@plt>
    0x2d5df62: mov    bpl,0x1
    0x2d5df65: test   rax,rax
    0x2d5df68: je     2d5df90
    0x2d5df6a: mov    rdi,rax
    0x2d5df6d: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2d5df72: movzx  edx,r14b
    0x2d5df76: mov    ecx,0xffffffff
    0x2d5df7b: mov    r8d,0xffffffff
    0x2d5df81: mov    rdi,rax
    0x2d5df84: mov    rsi,rbx
    0x2d5df87: call   1f19b20 <GameCore::City::Districts::SetPillaged(GameCore::District::Instance*, bool, GameCore::PlayerTypes, GameCore::CityTransferTypes)@plt>
    0x2d5df8c: jmp    2d5df90
    0x2d5df8e: xor    ebp,ebp
    0x2d5df90: mov    eax,ebp
    0x2d5df92: pop    rbx
    0x2d5df93: pop    r14
    0x2d5df95: pop    rbp
    0x2d5df96: ret
    */
    throw "TODO: reconstruct 0x2d5df30";
}
// XP2 pending 0x2d5deb0
bool GameCore::WorldBuilder::District::PillagedHandler::Validate(const GameCore::Player::ComponentID & kID, uint uiType) {
    /* XP2 assembly
    0x2d5deb0: cmp    edx,0x6e76f86b
    0x2d5deb6: sete   al
    0x2d5deb9: ret
    */
    throw "TODO: reconstruct 0x2d5deb0";
}
// XP2 pending 0x2d5a640
GameCore::WorldBuilder::District::PillagedHandler::PillagedHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects) {
    /* XP2 assembly
    0x2d5a640: push   rbx
    0x2d5a641: mov    rbx,rdi
    0x2d5a644: call   1ee69b0 <GameCore::WorldBuilder::ValueChangeHandler::ValueChangeHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d5a649: mov    rax,QWORD PTR [rip+0xdc4bf0]        # 3b1f240 <vtable for GameCore::WorldBuilder::District::PillagedHandler+0x277b0>
    0x2d5a650: add    rax,0x10
    0x2d5a654: mov    QWORD PTR [rbx],rax
    0x2d5a657: pop    rbx
    0x2d5a658: ret
    */
    throw "TODO: reconstruct 0x2d5a640";
}
#endif // XP2 scaffold
