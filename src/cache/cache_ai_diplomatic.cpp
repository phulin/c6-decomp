
#if 0 // XP2 scaffold
// GameCore::Cache::AI::Diplomatic
// XP2 pending 0x2706050
GameCore::Cache::AI::Diplomatic::Diplomatic(GameCore::Cache::Player::Instance * pkParent) {
    /* XP2 assembly
    0x2706050: mov    QWORD PTR [rdi],rsi
    0x2706053: ret
    */
    throw "TODO: reconstruct 0x2706050";
}
// XP2 pending 0x2706060
void GameCore::Cache::AI::Diplomatic::Initialize(const GameCore::AI::Diplomatic * pkDiplomaticAI, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x2706060: xor    edx,edx
    0x2706062: jmp    1f8db40 <GameCore::Cache::AI::Diplomatic::Update(GameCore::AI::Diplomatic const*, bool)@plt>
    */
    throw "TODO: reconstruct 0x2706060";
}
// XP2 pending 0x27060b0
void GameCore::Cache::AI::Diplomatic::Uninitialize() {
    /* XP2 assembly
    0x27060b0: ret
    */
    throw "TODO: reconstruct 0x27060b0";
}
// XP2 pending 0x2706070
void GameCore::Cache::AI::Diplomatic::Update(const GameCore::AI::Diplomatic * pkDiplomaticAI, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2706070: push   r14
    0x2706072: push   rbx
    0x2706073: push   rax
    0x2706074: mov    r14,rsi
    0x2706077: mov    rbx,rdi
    0x270607a: mov    rdi,QWORD PTR [rbx]
    0x270607d: call   1f6b0a0 <GameCore::Cache::Player::Instance::WasEverAlive() const@plt>
    0x2706082: test   al,al
    0x2706084: je     270609c
    0x2706086: add    rbx,0x8
    0x270608a: mov    rdi,r14
    0x270608d: mov    rsi,rbx
    0x2706090: add    rsp,0x8
    0x2706094: pop    rbx
    0x2706095: pop    r14
    0x2706097: jmp    1e0bd40 <GameCore::Cache::AI::Diplomatic::Fill(GameCore::AI::Diplomatic const*, GameCore::Cache::AI::Diplomatic::Values&)@plt>
    0x270609c: add    rsp,0x8
    0x27060a0: pop    rbx
    0x27060a1: pop    r14
    0x27060a3: ret
    */
    throw "TODO: reconstruct 0x2706070";
}
// XP2 pending 0x27061b0
void GameCore::Cache::AI::Diplomatic::Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27061b0: add    rsi,0xd50
    0x27061b7: add    rdi,0x8
    0x27061bb: mov    edx,0x400
    0x27061c0: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x27061b0";
}
// XP2 pending 0x27060c0
void GameCore::Cache::AI::Diplomatic::Fill(const GameCore::AI::Diplomatic * pkDiplomaticAI, GameCore::Cache::AI::Diplomatic::Values & kValues) {
    /* XP2 assembly
    0x27060c0: push   rbp
    0x27060c1: push   r15
    0x27060c3: push   r14
    0x27060c5: push   r13
    0x27060c7: push   r12
    0x27060c9: push   rbx
    0x27060ca: push   rax
    0x27060cb: mov    r14,rsi
    0x27060ce: mov    r15,rdi
    0x27060d1: call   1fb51f0 <GameCore::AI::Diplomatic::GetPlayer() const@plt>
    0x27060d6: test   rax,rax
    0x27060d9: je     2706199
    0x27060df: mov    rdi,r15
    0x27060e2: call   1fb51f0 <GameCore::AI::Diplomatic::GetPlayer() const@plt>
    0x27060e7: mov    rdi,rax
    0x27060ea: call   1e220a0 <GameCore::Player::Instance::IsInitialized() const@plt>
    0x27060ef: test   al,al
    0x27060f1: je     2706199
    0x27060f7: lea    rax,[r14+0x100]
    0x27060fe: mov    QWORD PTR [rsp],rax
    0x2706102: lea    r12,[r14+0x200]
    0x2706109: lea    r13,[r14+0x300]
    0x2706110: xor    ebp,ebp
    0x2706112: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2706120: mov    rax,QWORD PTR [r15]
    0x2706123: mov    rdi,r15
    0x2706126: mov    esi,ebp
    0x2706128: call   QWORD PTR [rax+0x58]
    0x270612b: mov    rbx,r14
    0x270612e: mov    r14d,eax
    0x2706131: mov    rdi,QWORD PTR [rsp]
    0x2706135: mov    rsi,rbp
    0x2706138: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x270613d: mov    DWORD PTR [rax],r14d
    0x2706140: mov    r14,rbx
    0x2706143: mov    rax,QWORD PTR [r15]
    0x2706146: mov    rdi,r15
    0x2706149: mov    esi,ebp
    0x270614b: call   QWORD PTR [rax+0x18]
    0x270614e: mov    ebx,eax
    0x2706150: mov    rdi,r14
    0x2706153: mov    rsi,rbp
    0x2706156: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x270615b: mov    DWORD PTR [rax],ebx
    0x270615d: mov    rdi,r15
    0x2706160: mov    esi,ebp
    0x2706162: call   1e24000 <GameCore::AI::Diplomatic::GetOpponentThreatRatingOfMe(GameCore::PlayerTypes) const@plt>
    0x2706167: mov    ebx,eax
    0x2706169: mov    rdi,r12
    0x270616c: mov    rsi,rbp
    0x270616f: call   1ef21c0 <Types::StaticArray<GameCore::AI::DiplomaticThreat, 64ul>::operator[](unsigned long)@plt>
    0x2706174: mov    DWORD PTR [rax],ebx
    0x2706176: mov    rdi,r15
    0x2706179: mov    esi,ebp
    0x270617b: call   1e27320 <GameCore::AI::Diplomatic::GetOpponentTrustRatingOfMe(GameCore::PlayerTypes) const@plt>
    0x2706180: mov    ebx,eax
    0x2706182: mov    rdi,r13
    0x2706185: mov    rsi,rbp
    0x2706188: call   1f747e0 <Types::StaticArray<GameCore::AI::DiplomaticTrust, 64ul>::operator[](unsigned long)@plt>
    0x270618d: mov    DWORD PTR [rax],ebx
    0x270618f: add    rbp,0x1
    0x2706193: cmp    rbp,0x40
    0x2706197: jne    2706120
    0x2706199: add    rsp,0x8
    0x270619d: pop    rbx
    0x270619e: pop    r12
    0x27061a0: pop    r13
    0x27061a2: pop    r14
    0x27061a4: pop    r15
    0x27061a6: pop    rbp
    0x27061a7: ret
    */
    throw "TODO: reconstruct 0x27060c0";
}
// XP2 pending 0x27061d0
int GameCore::Cache::AI::Diplomatic::GetDiplomaticStateIndex(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27061d0: push   rax
    0x27061d1: add    rdi,0x8
    0x27061d5: movsxd rsi,esi
    0x27061d8: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x27061dd: mov    eax,DWORD PTR [rax]
    0x27061df: pop    rcx
    0x27061e0: ret
    */
    throw "TODO: reconstruct 0x27061d0";
}
// XP2 pending 0x27061f0
int GameCore::Cache::AI::Diplomatic::GetDiplomaticScore(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27061f0: push   rax
    0x27061f1: add    rdi,0x108
    0x27061f8: movsxd rsi,esi
    0x27061fb: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x2706200: mov    eax,DWORD PTR [rax]
    0x2706202: pop    rcx
    0x2706203: ret
    */
    throw "TODO: reconstruct 0x27061f0";
}
// XP2 pending 0x2706210
std::__1::vector<std::__1::pair<FixedPointT<8>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8>, Localization::String> > > GameCore::Cache::AI::Diplomatic::GetDiplomaticModifiers(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2706210: push   rbp
    0x2706211: push   r14
    0x2706213: push   rbx
    0x2706214: mov    r14d,edx
    0x2706217: mov    rbp,rsi
    0x270621a: mov    rbx,rdi
    0x270621d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2706222: mov    rcx,QWORD PTR [rax]
    0x2706225: mov    rdi,rax
    0x2706228: call   QWORD PTR [rcx+0x40]
    0x270622b: mov    rdi,QWORD PTR [rbp+0x0]
    0x270622f: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x2706234: mov    edi,eax
    0x2706236: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x270623b: mov    rdi,rax
    0x270623e: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x2706243: mov    rcx,QWORD PTR [rax]
    0x2706246: mov    rdi,rbx
    0x2706249: mov    rsi,rax
    0x270624c: mov    edx,r14d
    0x270624f: call   QWORD PTR [rcx+0x40]
    0x2706252: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2706257: mov    rcx,QWORD PTR [rax]
    0x270625a: mov    rdi,rax
    0x270625d: call   QWORD PTR [rcx+0x38]
    0x2706260: mov    rax,rbx
    0x2706263: pop    rbx
    0x2706264: pop    r14
    0x2706266: pop    rbp
    0x2706267: ret
    0x2706268: mov    rbp,rax
    0x270626b: mov    rdi,rbx
    0x270626e: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x2706273: mov    rdi,rbp
    0x2706276: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2706210";
}
// XP2 pending 0x2706280
GameCore::AI::DiplomaticThreat GameCore::Cache::AI::Diplomatic::GetThreatFrom(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2706280: push   rax
    0x2706281: add    rdi,0x208
    0x2706288: movsxd rsi,esi
    0x270628b: call   1f840b0 <Types::StaticArray<GameCore::AI::DiplomaticThreat, 64ul>::operator[](unsigned long) const@plt>
    0x2706290: mov    eax,DWORD PTR [rax]
    0x2706292: pop    rcx
    0x2706293: ret
    */
    throw "TODO: reconstruct 0x2706280";
}
// XP2 pending 0x27062a0
GameCore::AI::DiplomaticTrust GameCore::Cache::AI::Diplomatic::GetTrustFrom(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27062a0: push   rax
    0x27062a1: add    rdi,0x308
    0x27062a8: movsxd rsi,esi
    0x27062ab: call   1e2e910 <Types::StaticArray<GameCore::AI::DiplomaticTrust, 64ul>::operator[](unsigned long) const@plt>
    0x27062b0: mov    eax,DWORD PTR [rax]
    0x27062b2: pop    rcx
    0x27062b3: ret
    */
    throw "TODO: reconstruct 0x27062a0";
}
// XP2 pending 0x27062c0
const char * GameCore::Cache::AI::Diplomatic::GetThreatString(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x27062c0: push   rax
    0x27062c1: add    rdi,0x208
    0x27062c8: movsxd rsi,esi
    0x27062cb: call   1f840b0 <Types::StaticArray<GameCore::AI::DiplomaticThreat, 64ul>::operator[](unsigned long) const@plt>
    0x27062d0: mov    eax,DWORD PTR [rax]
    0x27062d2: add    eax,0xffffffff
    0x27062d5: cmp    eax,0x3
    0x27062d8: ja     27062e9
    0x27062da: cdqe
    0x27062dc: lea    rcx,[rip+0x13ae59d]        # 3ab4880 <typeinfo for GameCore::City::Commands::XP2::Purchase+0x20>
    0x27062e3: mov    rax,QWORD PTR [rcx+rax*8]
    0x27062e7: pop    rcx
    0x27062e8: ret
    0x27062e9: lea    rax,[rip+0x80159d]        # 2f0788d <typeinfo name for GameCore::City::Commands::XP2::Purchase+0x1ed>
    0x27062f0: pop    rcx
    0x27062f1: ret
    */
    throw "TODO: reconstruct 0x27062c0";
}
// XP2 pending 0x2706300
const char * GameCore::Cache::AI::Diplomatic::GetTrustString(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2706300: push   rax
    0x2706301: add    rdi,0x308
    0x2706308: movsxd rsi,esi
    0x270630b: call   1e2e910 <Types::StaticArray<GameCore::AI::DiplomaticTrust, 64ul>::operator[](unsigned long) const@plt>
    0x2706310: mov    eax,DWORD PTR [rax]
    0x2706312: add    eax,0xffffffff
    0x2706315: cmp    eax,0x5
    0x2706318: ja     2706329
    0x270631a: cdqe
    0x270631c: lea    rcx,[rip+0x13ae57d]        # 3ab48a0 <typeinfo for GameCore::City::Commands::XP2::Purchase+0x40>
    0x2706323: mov    rax,QWORD PTR [rcx+rax*8]
    0x2706327: pop    rcx
    0x2706328: ret
    0x2706329: lea    rax,[rip+0x80167d]        # 2f079ad <typeinfo name for GameCore::City::Commands::XP2::Purchase+0x30d>
    0x2706330: pop    rcx
    0x2706331: ret
    */
    throw "TODO: reconstruct 0x2706300";
}
// XP2 pending 0x2706340
GameCore::AI::TradeItemDesirability GameCore::Cache::AI::Diplomatic::GetDealItemDesirability(const GameCore::Diplomacy::Deal::Item::Instance & dealItem) const {
    /* XP2 assembly
    0x2706340: push   rbx
    0x2706341: mov    rbx,rsi
    0x2706344: mov    rdi,QWORD PTR [rdi]
    0x2706347: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x270634c: mov    edi,eax
    0x270634e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2706353: mov    rdi,rax
    0x2706356: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x270635b: mov    rdi,rax
    0x270635e: mov    rsi,rbx
    0x2706361: pop    rbx
    0x2706362: jmp    1f26670 <GameCore::AI::Diplomatic::EvaluateDealItemDesirability(GameCore::Diplomacy::Deal::Item::Instance const&) const@plt>
    */
    throw "TODO: reconstruct 0x2706340";
}
#endif // XP2 scaffold
