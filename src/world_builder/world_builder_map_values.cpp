
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::PlotFeatureHandler
// XP2 pending 0x2d672f0
GameCore::WorldBuilder::Map::PlotFeatureHandler::~PlotFeatureHandler() {
    /* XP2 assembly
    0x2d672f0: push   rbx
    0x2d672f1: mov    rbx,rdi
    0x2d672f4: call   1ea6b50 <GameCore::WorldBuilder::ValueChangeHandler::~ValueChangeHandler()@plt>
    0x2d672f9: mov    rdi,rbx
    0x2d672fc: pop    rbx
    0x2d672fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d672f0";
}
// XP2 pending 0x2d67180
bool GameCore::WorldBuilder::Map::PlotFeatureHandler::SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry) {
    /* XP2 assembly
    0x2d67180: push   rbp
    0x2d67181: push   r15
    0x2d67183: push   r14
    0x2d67185: push   rbx
    0x2d67186: sub    rsp,0x18
    0x2d6718a: mov    r14,rdx
    0x2d6718d: mov    rbp,rsi
    0x2d67190: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d67195: mov    rbx,rax
    0x2d67198: mov    rax,QWORD PTR [rbx]
    0x2d6719b: mov    r15,QWORD PTR [rax+0x48]
    0x2d6719f: mov    rdi,rbp
    0x2d671a2: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d671a7: mov    rdi,rbx
    0x2d671aa: mov    esi,eax
    0x2d671ac: call   r15
    0x2d671af: test   rax,rax
    0x2d671b2: je     2d67226
    0x2d671b4: mov    rdi,rax
    0x2d671b7: call   1e802f0 <GameCore::Map::Plot::Instance::GetFeature() const@plt>
    0x2d671bc: mov    QWORD PTR [rsp],rax
    0x2d671c0: mov    rdi,rsp
    0x2d671c3: call   1f087a0 <GameCore::Map::Feature::Instance::GetProperties() const@plt>
    0x2d671c8: mov    rbx,rax
    0x2d671cb: mov    rax,QWORD PTR [rbx]
    0x2d671ce: mov    rdi,rbx
    0x2d671d1: call   QWORD PTR [rax+0x28]
    0x2d671d4: mov    rbp,rax
    0x2d671d7: mov    rax,QWORD PTR [rbp+0x0]
    0x2d671db: mov    r15,QWORD PTR [rax+0x10]
    0x2d671df: mov    rdi,r14
    0x2d671e2: call   1f90550 <GameCore::WorldBuilder::ValueEntry::GetName() const@plt>
    0x2d671e7: mov    rdi,rbp
    0x2d671ea: mov    rsi,rax
    0x2d671ed: call   r15
    0x2d671f0: mov    rcx,QWORD PTR [rbx]
    0x2d671f3: mov    rdi,rbx
    0x2d671f6: mov    esi,eax
    0x2d671f8: call   QWORD PTR [rcx+0x60]
    0x2d671fb: mov    bpl,0x1
    0x2d671fe: test   rax,rax
    0x2d67201: je     2d67228
    0x2d67203: mov    rbx,rsp
    0x2d67206: mov    rdi,rbx
    0x2d67209: mov    rsi,rax
    0x2d6720c: call   1f196b0 <Data::TypedVariant::TypedVariant(Data::TypedVariant const&)@plt>
    0x2d67211: mov    rdi,r14
    0x2d67214: mov    rsi,rbx
    0x2d67217: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d6721c: mov    rdi,rsp
    0x2d6721f: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d67224: jmp    2d67228
    0x2d67226: xor    ebp,ebp
    0x2d67228: mov    eax,ebp
    0x2d6722a: add    rsp,0x18
    0x2d6722e: pop    rbx
    0x2d6722f: pop    r14
    0x2d67231: pop    r15
    0x2d67233: pop    rbp
    0x2d67234: ret
    0x2d67235: mov    rbx,rax
    0x2d67238: mov    rdi,rsp
    0x2d6723b: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d67240: mov    rdi,rbx
    0x2d67243: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d67180";
}
// XP2 pending 0x2d67250
bool GameCore::WorldBuilder::Map::PlotFeatureHandler::SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry) {
    /* XP2 assembly
    0x2d67250: push   rbp
    0x2d67251: push   r15
    0x2d67253: push   r14
    0x2d67255: push   rbx
    0x2d67256: push   rax
    0x2d67257: mov    r14,rdx
    0x2d6725a: mov    r15,rsi
    0x2d6725d: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d67262: mov    rbx,rax
    0x2d67265: mov    rax,QWORD PTR [rbx]
    0x2d67268: mov    rbp,QWORD PTR [rax+0x40]
    0x2d6726c: mov    rdi,r15
    0x2d6726f: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d67274: mov    rdi,rbx
    0x2d67277: mov    esi,eax
    0x2d67279: call   rbp
    0x2d6727b: test   rax,rax
    0x2d6727e: je     2d672d9
    0x2d67280: mov    rdi,rax
    0x2d67283: call   1ec1df0 <GameCore::Map::Plot::Instance::EditFeature()@plt>
    0x2d67288: mov    QWORD PTR [rsp],rax
    0x2d6728c: mov    rdi,rsp
    0x2d6728f: call   1f125d0 <GameCore::Map::Feature::Instance::EditProperties()@plt>
    0x2d67294: mov    rbx,rax
    0x2d67297: mov    rax,QWORD PTR [rbx]
    0x2d6729a: mov    rdi,rbx
    0x2d6729d: call   QWORD PTR [rax+0x20]
    0x2d672a0: mov    r15,rax
    0x2d672a3: mov    rdi,r14
    0x2d672a6: call   1f90550 <GameCore::WorldBuilder::ValueEntry::GetName() const@plt>
    0x2d672ab: mov    rdi,r15
    0x2d672ae: mov    rsi,rax
    0x2d672b1: call   1f2c5c0 <Data::VariantManager::RegisterKey(char const*)@plt>
    0x2d672b6: mov    ebp,eax
    0x2d672b8: mov    rax,QWORD PTR [rbx]
    0x2d672bb: mov    r15,QWORD PTR [rax+0x138]
    0x2d672c2: mov    rdi,r14
    0x2d672c5: call   1f342d0 <GameCore::WorldBuilder::ValueEntry::GetValue() const@plt>
    0x2d672ca: mov    rdi,rbx
    0x2d672cd: mov    esi,ebp
    0x2d672cf: mov    rdx,rax
    0x2d672d2: call   r15
    0x2d672d5: mov    al,0x1
    0x2d672d7: jmp    2d672db
    0x2d672d9: xor    eax,eax
    0x2d672db: add    rsp,0x8
    0x2d672df: pop    rbx
    0x2d672e0: pop    r14
    0x2d672e2: pop    r15
    0x2d672e4: pop    rbp
    0x2d672e5: ret
    */
    throw "TODO: reconstruct 0x2d67250";
}
// XP2 pending 0x2d67170
bool GameCore::WorldBuilder::Map::PlotFeatureHandler::Validate(const GameCore::Player::ComponentID & kID, uint uiType) {
    /* XP2 assembly
    0x2d67170: mov    al,0x1
    0x2d67172: ret
    */
    throw "TODO: reconstruct 0x2d67170";
}
// XP2 pending 0x2d61520
GameCore::WorldBuilder::Map::PlotFeatureHandler::PlotFeatureHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects) {
    /* XP2 assembly
    0x2d61520: push   rbx
    0x2d61521: mov    rbx,rdi
    0x2d61524: call   1ee69b0 <GameCore::WorldBuilder::ValueChangeHandler::ValueChangeHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d61529: mov    rax,QWORD PTR [rip+0xdb31a8]        # 3b146d8 <vtable for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x1c2a8>
    0x2d61530: add    rax,0x10
    0x2d61534: mov    QWORD PTR [rbx],rax
    0x2d61537: pop    rbx
    0x2d61538: ret
    */
    throw "TODO: reconstruct 0x2d61520";
}
#endif // XP2 scaffold
