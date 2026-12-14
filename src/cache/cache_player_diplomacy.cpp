
#if 0 // XP2 scaffold
// GameCore::Cache::Player::Diplomacy
// XP2 pending 0x27cde40
GameCore::Cache::Player::Diplomacy::Diplomacy(GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27cde40: mov    QWORD PTR [rdi],rsi
    0x27cde43: add    rdi,0x8
    0x27cde47: jmp    1e5cec0 <GameCore::PlayerDiplomacy::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27cde40";
}
// XP2 pending 0x27cde50
GameCore::Cache::Player::Diplomacy::~Diplomacy() {
    /* XP2 assembly
    0x27cde50: add    rdi,0x8
    0x27cde54: jmp    1f5d340 <GameCore::PlayerDiplomacy::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27cde50";
}
// XP2 pending 0x27cde60
void GameCore::Cache::Player::Diplomacy::Initialize(const GameCore::Player::Diplomacy * pkDiplomacy, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27cde60: xor    edx,edx
    0x27cde62: xor    ecx,ecx
    0x27cde64: jmp    1ebb7a0 <GameCore::Cache::Player::Diplomacy::Update(GameCore::Player::Diplomacy const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27cde60";
}
// XP2 pending 0x27cdee0
void GameCore::Cache::Player::Diplomacy::Uninitialize() {
    /* XP2 assembly
    0x27cdee0: ret
    */
    throw "TODO: reconstruct 0x27cdee0";
}
// XP2 pending 0x27cde70
void GameCore::Cache::Player::Diplomacy::Update(const GameCore::Player::Diplomacy * pkDiplomacy, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27cde70: push   r15
    0x27cde72: push   r14
    0x27cde74: push   rbx
    0x27cde75: sub    rsp,0xd50
    0x27cde7c: mov    r14,rsi
    0x27cde7f: mov    rbx,rdi
    0x27cde82: test   ecx,ecx
    0x27cde84: je     27cdea8
    0x27cde86: lea    r15,[rsp+0x8]
    0x27cde8b: mov    rdi,r15
    0x27cde8e: call   1e5cec0 <GameCore::PlayerDiplomacy::Reflection::Variants1::Variants1()@plt>
    0x27cde93: mov    rdi,r14
    0x27cde96: mov    rsi,r15
    0x27cde99: call   1ecb010 <GameCore::Cache::Player::Diplomacy::Fill(GameCore::Player::Diplomacy const*, GameCore::PlayerDiplomacy::Reflection::Variants1*)@plt>
    0x27cde9e: lea    rdi,[rsp+0x8]
    0x27cdea3: call   1f5d340 <GameCore::PlayerDiplomacy::Reflection::Variants1::~Variants1()@plt>
    0x27cdea8: add    rbx,0x8
    0x27cdeac: mov    rdi,r14
    0x27cdeaf: mov    rsi,rbx
    0x27cdeb2: call   1ecb010 <GameCore::Cache::Player::Diplomacy::Fill(GameCore::Player::Diplomacy const*, GameCore::PlayerDiplomacy::Reflection::Variants1*)@plt>
    0x27cdeb7: add    rsp,0xd50
    0x27cdebe: pop    rbx
    0x27cdebf: pop    r14
    0x27cdec1: pop    r15
    0x27cdec3: ret
    0x27cdec4: mov    rbx,rax
    0x27cdec7: lea    rdi,[rsp+0x8]
    0x27cdecc: call   1f5d340 <GameCore::PlayerDiplomacy::Reflection::Variants1::~Variants1()@plt>
    0x27cded1: mov    rdi,rbx
    0x27cded4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27cde70";
}
// XP2 pending 0x27ce620
void GameCore::Cache::Player::Diplomacy::Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27ce620: add    rsi,0x8
    0x27ce624: add    rdi,0x8
    0x27ce628: jmp    1f381d0 <GameCore::PlayerDiplomacy::Reflection::Variants1::operator=(GameCore::PlayerDiplomacy::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27ce620";
}
// XP2 pending 0x27ce640
bool GameCore::Cache::Player::Diplomacy::IsAtWarWithHumans() const {
    /* XP2 assembly
    0x27ce640: push   rbp
    0x27ce641: push   r15
    0x27ce643: push   r14
    0x27ce645: push   r12
    0x27ce647: push   rbx
    0x27ce648: mov    r14,rdi
    0x27ce64b: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ce650: mov    rdi,rax
    0x27ce653: call   1e536e0 <GameCore::Cache::Player::Manager::GetAlive() const@plt>
    0x27ce658: mov    r15,rax
    0x27ce65b: mov    rdi,r15
    0x27ce65e: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27ce663: mov    rbx,rax
    0x27ce666: mov    rdi,r15
    0x27ce669: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27ce66e: mov    r15,rax
    0x27ce671: cmp    rbx,r15
    0x27ce674: je     27ce6c4
    0x27ce676: cs nop WORD PTR [rax+rax*1+0x0]
    0x27ce680: mov    r12,QWORD PTR [rbx]
    0x27ce683: mov    rdi,r12
    0x27ce686: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ce68b: mov    ebp,eax
    0x27ce68d: mov    rdi,QWORD PTR [r14]
    0x27ce690: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ce695: cmp    ebp,eax
    0x27ce697: je     27ce6bb
    0x27ce699: mov    rdi,r12
    0x27ce69c: call   1f6d1d0 <GameCore::Cache::Player::Instance::IsHuman() const@plt>
    0x27ce6a1: test   al,al
    0x27ce6a3: je     27ce6bb
    0x27ce6a5: mov    rdi,r12
    0x27ce6a8: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ce6ad: mov    rdi,r14
    0x27ce6b0: mov    esi,eax
    0x27ce6b2: call   1fb8ee0 <GameCore::Cache::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x27ce6b7: test   al,al
    0x27ce6b9: jne    27ce6cf
    0x27ce6bb: add    rbx,0x8
    0x27ce6bf: cmp    r15,rbx
    0x27ce6c2: jne    27ce680
    0x27ce6c4: xor    eax,eax
    0x27ce6c6: pop    rbx
    0x27ce6c7: pop    r12
    0x27ce6c9: pop    r14
    0x27ce6cb: pop    r15
    0x27ce6cd: pop    rbp
    0x27ce6ce: ret
    0x27ce6cf: mov    al,0x1
    0x27ce6d1: jmp    27ce6c6
    */
    throw "TODO: reconstruct 0x27ce640";
}
// XP2 pending 0x27ce6e0
bool GameCore::Cache::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ce6e0: push   rbp
    0x27ce6e1: push   rbx
    0x27ce6e2: push   rax
    0x27ce6e3: mov    ebp,esi
    0x27ce6e5: mov    rbx,rdi
    0x27ce6e8: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ce6ed: mov    rdi,rax
    0x27ce6f0: mov    esi,ebp
    0x27ce6f2: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ce6f7: test   al,al
    0x27ce6f9: je     27ce712
    0x27ce6fb: add    rbx,0x8
    0x27ce6ff: movsxd rsi,ebp
    0x27ce702: mov    rdi,rbx
    0x27ce705: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x27ce70a: cmp    BYTE PTR [rax],0x0
    0x27ce70d: setne  al
    0x27ce710: jmp    27ce714
    0x27ce712: xor    eax,eax
    0x27ce714: add    rsp,0x8
    0x27ce718: pop    rbx
    0x27ce719: pop    rbp
    0x27ce71a: ret
    */
    throw "TODO: reconstruct 0x27ce6e0";
}
// XP2 pending 0x27ce7e0
bool GameCore::Cache::Player::Diplomacy::IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ce7e0: push   rbp
    0x27ce7e1: push   rbx
    0x27ce7e2: push   rax
    0x27ce7e3: mov    ebp,esi
    0x27ce7e5: mov    rbx,rdi
    0x27ce7e8: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ce7ed: mov    rdi,rax
    0x27ce7f0: mov    esi,ebp
    0x27ce7f2: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ce7f7: test   al,al
    0x27ce7f9: je     27ce815
    0x27ce7fb: add    rbx,0x208
    0x27ce802: movsxd rsi,ebp
    0x27ce805: mov    rdi,rbx
    0x27ce808: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x27ce80d: cmp    BYTE PTR [rax],0x0
    0x27ce810: setne  al
    0x27ce813: jmp    27ce817
    0x27ce815: xor    eax,eax
    0x27ce817: add    rsp,0x8
    0x27ce81b: pop    rbx
    0x27ce81c: pop    rbp
    0x27ce81d: ret
    */
    throw "TODO: reconstruct 0x27ce7e0";
}
// XP2 pending 0x27ce820
bool GameCore::Cache::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eTargetPlayer, Data::TypedVariantMap * pkResults) {
    /* XP2 assembly
    0x27ce820: push   rbp
    0x27ce821: push   r14
    0x27ce823: push   rbx
    0x27ce824: mov    r14,rcx
    0x27ce827: mov    ebp,edx
    0x27ce829: mov    ebx,esi
    0x27ce82b: mov    rdi,QWORD PTR [rdi]
    0x27ce82e: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ce833: mov    edi,eax
    0x27ce835: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ce83a: mov    rdi,rax
    0x27ce83d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27ce842: mov    ecx,0x1
    0x27ce847: mov    r8d,0x0
    0x27ce84d: mov    r9d,0x0
    0x27ce853: mov    rdi,rax
    0x27ce856: mov    esi,ebx
    0x27ce858: mov    edx,ebp
    0x27ce85a: push   0x1
    0x27ce85c: push   r14
    0x27ce85e: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x27ce863: add    rsp,0x10
    0x27ce867: pop    rbx
    0x27ce868: pop    r14
    0x27ce86a: pop    rbp
    0x27ce86b: ret
    */
    throw "TODO: reconstruct 0x27ce820";
}
// XP2 pending 0x27ce720
bool GameCore::Cache::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ce720: push   rbp
    0x27ce721: push   rbx
    0x27ce722: push   rax
    0x27ce723: mov    ebp,esi
    0x27ce725: mov    rbx,rdi
    0x27ce728: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ce72d: mov    rdi,rax
    0x27ce730: mov    esi,ebp
    0x27ce732: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ce737: test   al,al
    0x27ce739: je     27ce755
    0x27ce73b: add    rbx,0x148
    0x27ce742: movsxd rsi,ebp
    0x27ce745: mov    rdi,rbx
    0x27ce748: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x27ce74d: cmp    BYTE PTR [rax],0x0
    0x27ce750: setne  al
    0x27ce753: jmp    27ce757
    0x27ce755: xor    eax,eax
    0x27ce757: add    rsp,0x8
    0x27ce75b: pop    rbx
    0x27ce75c: pop    rbp
    0x27ce75d: ret
    */
    throw "TODO: reconstruct 0x27ce720";
}
// XP2 pending 0x27ce760
bool GameCore::Cache::Player::Diplomacy::CanLiberateCityTo(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ce760: push   rbp
    0x27ce761: push   rbx
    0x27ce762: push   rax
    0x27ce763: mov    ebp,esi
    0x27ce765: mov    rbx,rdi
    0x27ce768: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ce76d: mov    rdi,rax
    0x27ce770: mov    esi,ebp
    0x27ce772: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ce777: test   al,al
    0x27ce779: je     27ce795
    0x27ce77b: add    rbx,0x188
    0x27ce782: movsxd rsi,ebp
    0x27ce785: mov    rdi,rbx
    0x27ce788: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x27ce78d: cmp    BYTE PTR [rax],0x0
    0x27ce790: setne  al
    0x27ce793: jmp    27ce797
    0x27ce795: xor    eax,eax
    0x27ce797: add    rsp,0x8
    0x27ce79b: pop    rbx
    0x27ce79c: pop    rbp
    0x27ce79d: ret
    */
    throw "TODO: reconstruct 0x27ce760";
}
// XP2 pending 0x27ce7a0
bool GameCore::Cache::Player::Diplomacy::CanMakePeaceWith(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ce7a0: push   rbp
    0x27ce7a1: push   rbx
    0x27ce7a2: push   rax
    0x27ce7a3: mov    ebp,esi
    0x27ce7a5: mov    rbx,rdi
    0x27ce7a8: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ce7ad: mov    rdi,rax
    0x27ce7b0: mov    esi,ebp
    0x27ce7b2: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ce7b7: test   al,al
    0x27ce7b9: je     27ce7d5
    0x27ce7bb: add    rbx,0x1c8
    0x27ce7c2: movsxd rsi,ebp
    0x27ce7c5: mov    rdi,rbx
    0x27ce7c8: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x27ce7cd: cmp    BYTE PTR [rax],0x0
    0x27ce7d0: setne  al
    0x27ce7d3: jmp    27ce7d7
    0x27ce7d5: xor    eax,eax
    0x27ce7d7: add    rsp,0x8
    0x27ce7db: pop    rbx
    0x27ce7dc: pop    rbp
    0x27ce7dd: ret
    */
    throw "TODO: reconstruct 0x27ce7a0";
}
// XP2 pending 0x27ce9a0
int GameCore::Cache::Player::Diplomacy::GetAtWarChangeTurn(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ce9a0: push   rbp
    0x27ce9a1: push   rbx
    0x27ce9a2: push   rax
    0x27ce9a3: mov    ebp,esi
    0x27ce9a5: mov    rbx,rdi
    0x27ce9a8: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ce9ad: mov    rdi,rax
    0x27ce9b0: mov    esi,ebp
    0x27ce9b2: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ce9b7: mov    ecx,eax
    0x27ce9b9: mov    eax,0xffffffff
    0x27ce9be: test   cl,cl
    0x27ce9c0: je     27ce9d6
    0x27ce9c2: add    rbx,0x248
    0x27ce9c9: movsxd rsi,ebp
    0x27ce9cc: mov    rdi,rbx
    0x27ce9cf: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x27ce9d4: mov    eax,DWORD PTR [rax]
    0x27ce9d6: add    rsp,0x8
    0x27ce9da: pop    rbx
    0x27ce9db: pop    rbp
    0x27ce9dc: ret
    */
    throw "TODO: reconstruct 0x27ce9a0";
}
// XP2 pending 0x27ce9e0
int GameCore::Cache::Player::Diplomacy::GetDenounceTurn(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ce9e0: push   rbx
    0x27ce9e1: mov    ebx,esi
    0x27ce9e3: mov    rdi,QWORD PTR [rdi]
    0x27ce9e6: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ce9eb: mov    edi,eax
    0x27ce9ed: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ce9f2: mov    rdi,rax
    0x27ce9f5: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27ce9fa: mov    rdi,rax
    0x27ce9fd: mov    esi,ebx
    0x27ce9ff: pop    rbx
    0x27cea00: jmp    1faee20 <GameCore::Player::Diplomacy::GetDenouncedTurn(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27ce9e0";
}
// XP2 pending 0x27cea10
int GameCore::Cache::Player::Diplomacy::GetDeclaredFriendshipTurn(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27cea10: push   rbx
    0x27cea11: mov    ebx,esi
    0x27cea13: mov    rdi,QWORD PTR [rdi]
    0x27cea16: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cea1b: mov    edi,eax
    0x27cea1d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cea22: mov    rdi,rax
    0x27cea25: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27cea2a: mov    rdi,rax
    0x27cea2d: mov    esi,ebx
    0x27cea2f: pop    rbx
    0x27cea30: jmp    1e89d00 <GameCore::Player::Diplomacy::GetDeclaredFriendshipTurn(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27cea10";
}
// XP2 pending 0x27cea40
bool GameCore::Cache::Player::Diplomacy::HasMet(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27cea40: push   rbp
    0x27cea41: push   rbx
    0x27cea42: push   rax
    0x27cea43: mov    ebp,esi
    0x27cea45: mov    rbx,rdi
    0x27cea48: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27cea4d: mov    rdi,rax
    0x27cea50: mov    esi,ebp
    0x27cea52: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27cea57: test   al,al
    0x27cea59: je     27cea72
    0x27cea5b: add    rbx,0x48
    0x27cea5f: movsxd rsi,ebp
    0x27cea62: mov    rdi,rbx
    0x27cea65: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x27cea6a: cmp    DWORD PTR [rax],0xffffffff
    0x27cea6d: setne  al
    0x27cea70: jmp    27cea74
    0x27cea72: xor    eax,eax
    0x27cea74: add    rsp,0x8
    0x27cea78: pop    rbx
    0x27cea79: pop    rbp
    0x27cea7a: ret
    */
    throw "TODO: reconstruct 0x27cea40";
}
// XP2 pending 0x27cea80
int GameCore::Cache::Player::Diplomacy::GetMetTurn(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27cea80: push   rbp
    0x27cea81: push   rbx
    0x27cea82: push   rax
    0x27cea83: mov    ebp,esi
    0x27cea85: mov    rbx,rdi
    0x27cea88: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27cea8d: mov    rdi,rax
    0x27cea90: mov    esi,ebp
    0x27cea92: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27cea97: mov    ecx,eax
    0x27cea99: mov    eax,0xffffffff
    0x27cea9e: test   cl,cl
    0x27ceaa0: je     27ceab3
    0x27ceaa2: add    rbx,0x48
    0x27ceaa6: movsxd rsi,ebp
    0x27ceaa9: mov    rdi,rbx
    0x27ceaac: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x27ceab1: mov    eax,DWORD PTR [rax]
    0x27ceab3: add    rsp,0x8
    0x27ceab7: pop    rbx
    0x27ceab8: pop    rbp
    0x27ceab9: ret
    */
    throw "TODO: reconstruct 0x27cea80";
}
// XP2 pending 0x27ceac0
int GameCore::Cache::Player::Diplomacy::GetNumPlayersMet() const {
    /* XP2 assembly
    0x27ceac0: push   rbp
    0x27ceac1: push   r15
    0x27ceac3: push   r14
    0x27ceac5: push   r12
    0x27ceac7: push   rbx
    0x27ceac8: mov    r14,rdi
    0x27ceacb: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27cead0: mov    rdi,rax
    0x27cead3: call   1f63650 <GameCore::Cache::Player::Manager::GetAliveIDs() const@plt>
    0x27cead8: mov    rbp,rax
    0x27ceadb: mov    rdi,rbp
    0x27ceade: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27ceae3: mov    rbx,rax
    0x27ceae6: mov    rdi,rbp
    0x27ceae9: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27ceaee: mov    r12,rax
    0x27ceaf1: xor    r15d,r15d
    0x27ceaf4: cmp    rbx,r12
    0x27ceaf7: je     27ceb3c
    0x27ceaf9: nop    DWORD PTR [rax+0x0]
    0x27ceb00: mov    ebp,DWORD PTR [rbx]
    0x27ceb02: mov    rdi,QWORD PTR [r14]
    0x27ceb05: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ceb0a: cmp    ebp,eax
    0x27ceb0c: je     27ceb33
    0x27ceb0e: mov    rdi,r14
    0x27ceb11: mov    esi,ebp
    0x27ceb13: call   1fb9190 <GameCore::Cache::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x27ceb18: test   al,al
    0x27ceb1a: je     27ceb33
    0x27ceb1c: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ceb21: mov    rdi,rax
    0x27ceb24: mov    esi,ebp
    0x27ceb26: call   1fb92c0 <GameCore::Cache::Player::Manager::IsBarbarian(GameCore::PlayerTypes) const@plt>
    0x27ceb2b: xor    al,0x1
    0x27ceb2d: movzx  eax,al
    0x27ceb30: add    r15d,eax
    0x27ceb33: add    rbx,0x4
    0x27ceb37: cmp    r12,rbx
    0x27ceb3a: jne    27ceb00
    0x27ceb3c: mov    eax,r15d
    0x27ceb3f: pop    rbx
    0x27ceb40: pop    r12
    0x27ceb42: pop    r14
    0x27ceb44: pop    r15
    0x27ceb46: pop    rbp
    0x27ceb47: ret
    */
    throw "TODO: reconstruct 0x27ceac0";
}
// XP2 pending 0x27ceb50
int GameCore::Cache::Player::Diplomacy::GetAllianceLevel(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ceb50: push   rbp
    0x27ceb51: push   rbx
    0x27ceb52: push   rax
    0x27ceb53: mov    ebp,esi
    0x27ceb55: mov    rbx,rdi
    0x27ceb58: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ceb5d: mov    rdi,rax
    0x27ceb60: mov    esi,ebp
    0x27ceb62: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ceb67: mov    ecx,eax
    0x27ceb69: mov    eax,0xffffffff
    0x27ceb6e: test   cl,cl
    0x27ceb70: je     27ceb86
    0x27ceb72: add    rbx,0x448
    0x27ceb79: movsxd rsi,ebp
    0x27ceb7c: mov    rdi,rbx
    0x27ceb7f: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x27ceb84: mov    eax,DWORD PTR [rax]
    0x27ceb86: add    rsp,0x8
    0x27ceb8a: pop    rbx
    0x27ceb8b: pop    rbp
    0x27ceb8c: ret
    */
    throw "TODO: reconstruct 0x27ceb50";
}
// XP2 pending 0x27ceb90
int GameCore::Cache::Player::Diplomacy::GetAllianceType(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ceb90: push   rbp
    0x27ceb91: push   rbx
    0x27ceb92: push   rax
    0x27ceb93: mov    ebp,esi
    0x27ceb95: mov    rbx,rdi
    0x27ceb98: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ceb9d: mov    rdi,rax
    0x27ceba0: mov    esi,ebp
    0x27ceba2: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ceba7: mov    ecx,eax
    0x27ceba9: mov    eax,0xffffffff
    0x27cebae: test   cl,cl
    0x27cebb0: je     27cebc6
    0x27cebb2: add    rbx,0x848
    0x27cebb9: movsxd rsi,ebp
    0x27cebbc: mov    rdi,rbx
    0x27cebbf: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x27cebc4: mov    eax,DWORD PTR [rax]
    0x27cebc6: add    rsp,0x8
    0x27cebca: pop    rbx
    0x27cebcb: pop    rbp
    0x27cebcc: ret
    */
    throw "TODO: reconstruct 0x27ceb90";
}
// XP2 pending 0x27cebd0
int GameCore::Cache::Player::Diplomacy::GetAllianceTurnsToNextLevel(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27cebd0: push   rbp
    0x27cebd1: push   rbx
    0x27cebd2: push   rax
    0x27cebd3: mov    ebp,esi
    0x27cebd5: mov    rbx,rdi
    0x27cebd8: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27cebdd: mov    rdi,rax
    0x27cebe0: mov    esi,ebp
    0x27cebe2: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27cebe7: mov    ecx,eax
    0x27cebe9: mov    eax,0xffffffff
    0x27cebee: test   cl,cl
    0x27cebf0: je     27cec06
    0x27cebf2: add    rbx,0x648
    0x27cebf9: movsxd rsi,ebp
    0x27cebfc: mov    rdi,rbx
    0x27cebff: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x27cec04: mov    eax,DWORD PTR [rax]
    0x27cec06: add    rsp,0x8
    0x27cec0a: pop    rbx
    0x27cec0b: pop    rbp
    0x27cec0c: ret
    */
    throw "TODO: reconstruct 0x27cebd0";
}
// XP2 pending 0x27cec10
int GameCore::Cache::Player::Diplomacy::GetAllianceTurnsThisLevel(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27cec10: push   rbp
    0x27cec11: push   rbx
    0x27cec12: push   rax
    0x27cec13: mov    ebp,esi
    0x27cec15: mov    rbx,rdi
    0x27cec18: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27cec1d: mov    rdi,rax
    0x27cec20: mov    esi,ebp
    0x27cec22: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27cec27: mov    ecx,eax
    0x27cec29: mov    eax,0xffffffff
    0x27cec2e: test   cl,cl
    0x27cec30: je     27cec46
    0x27cec32: add    rbx,0x548
    0x27cec39: movsxd rsi,ebp
    0x27cec3c: mov    rdi,rbx
    0x27cec3f: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x27cec44: mov    eax,DWORD PTR [rax]
    0x27cec46: add    rsp,0x8
    0x27cec4a: pop    rbx
    0x27cec4b: pop    rbp
    0x27cec4c: ret
    */
    throw "TODO: reconstruct 0x27cec10";
}
// XP2 pending 0x27ced30
int GameCore::Cache::Player::Diplomacy::GetAllianceTurnsUntilExpiration(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ced30: push   rbp
    0x27ced31: push   rbx
    0x27ced32: push   rax
    0x27ced33: mov    ebp,esi
    0x27ced35: mov    rbx,rdi
    0x27ced38: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ced3d: mov    rdi,rax
    0x27ced40: mov    esi,ebp
    0x27ced42: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ced47: mov    ecx,eax
    0x27ced49: mov    eax,0xffffffff
    0x27ced4e: test   cl,cl
    0x27ced50: je     27ced66
    0x27ced52: add    rbx,0x948
    0x27ced59: movsxd rsi,ebp
    0x27ced5c: mov    rdi,rbx
    0x27ced5f: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x27ced64: mov    eax,DWORD PTR [rax]
    0x27ced66: add    rsp,0x8
    0x27ced6a: pop    rbx
    0x27ced6b: pop    rbp
    0x27ced6c: ret
    */
    throw "TODO: reconstruct 0x27ced30";
}
// XP2 pending 0x27cec50
int GameCore::Cache::Player::Diplomacy::GetAlliancePointsPerTurn(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27cec50: push   rbp
    0x27cec51: push   rbx
    0x27cec52: push   rax
    0x27cec53: mov    ebp,esi
    0x27cec55: mov    rbx,rdi
    0x27cec58: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27cec5d: mov    rdi,rax
    0x27cec60: mov    esi,ebp
    0x27cec62: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27cec67: mov    ecx,eax
    0x27cec69: mov    eax,0xffffffff
    0x27cec6e: test   cl,cl
    0x27cec70: je     27cec86
    0x27cec72: add    rbx,0x748
    0x27cec79: movsxd rsi,ebp
    0x27cec7c: mov    rdi,rbx
    0x27cec7f: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x27cec84: mov    eax,DWORD PTR [rax]
    0x27cec86: add    rsp,0x8
    0x27cec8a: pop    rbx
    0x27cec8b: pop    rbp
    0x27cec8c: ret
    */
    throw "TODO: reconstruct 0x27cec50";
}
// XP2 pending 0x27cec90
String::Basic GameCore::Cache::Player::Diplomacy::GetAlliancePointsTooltip(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27cec90: push   rbp
    0x27cec91: push   r14
    0x27cec93: push   rbx
    0x27cec94: mov    ebp,edx
    0x27cec96: mov    rbx,rsi
    0x27cec99: mov    r14,rdi
    0x27cec9c: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ceca1: mov    rdi,rax
    0x27ceca4: mov    esi,ebp
    0x27ceca6: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27cecab: test   al,al
    0x27cecad: je     27cecce
    0x27cecaf: add    rbx,0xa48
    0x27cecb6: movsxd rsi,ebp
    0x27cecb9: mov    rdi,rbx
    0x27cecbc: call   1f1c260 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long) const@plt>
    0x27cecc1: mov    rdi,r14
    0x27cecc4: mov    rsi,rax
    0x27cecc7: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27ceccc: jmp    27cecdd
    0x27cecce: lea    rsi,[rip+0x62e07d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x27cecd5: mov    rdi,r14
    0x27cecd8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x27cecdd: mov    rax,r14
    0x27cece0: pop    rbx
    0x27cece1: pop    r14
    0x27cece3: pop    rbp
    0x27cece4: ret
    */
    throw "TODO: reconstruct 0x27cec90";
}
// XP2 pending 0x27cecf0
int GameCore::Cache::Player::Diplomacy::GetGrievancesWithPlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27cecf0: push   rbp
    0x27cecf1: push   rbx
    0x27cecf2: push   rax
    0x27cecf3: mov    ebp,esi
    0x27cecf5: mov    rbx,rdi
    0x27cecf8: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27cecfd: mov    rdi,rax
    0x27ced00: mov    esi,ebp
    0x27ced02: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ced07: mov    ecx,eax
    0x27ced09: mov    eax,0xffffffff
    0x27ced0e: test   cl,cl
    0x27ced10: je     27ced26
    0x27ced12: add    rbx,0xc48
    0x27ced19: movsxd rsi,ebp
    0x27ced1c: mov    rdi,rbx
    0x27ced1f: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x27ced24: mov    eax,DWORD PTR [rax]
    0x27ced26: add    rsp,0x8
    0x27ced2a: pop    rbx
    0x27ced2b: pop    rbp
    0x27ced2c: ret
    */
    throw "TODO: reconstruct 0x27cecf0";
}
// XP2 pending 0x27ce870
bool GameCore::Cache::Player::Diplomacy::HasDelegationAt(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ce870: push   rbx
    0x27ce871: mov    ebx,esi
    0x27ce873: mov    rdi,QWORD PTR [rdi]
    0x27ce876: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ce87b: mov    edi,eax
    0x27ce87d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ce882: mov    rdi,rax
    0x27ce885: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27ce88a: mov    rdi,rax
    0x27ce88d: mov    esi,ebx
    0x27ce88f: pop    rbx
    0x27ce890: jmp    1fb8800 <GameCore::Player::Diplomacy::HasDelegationAt(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27ce870";
}
// XP2 pending 0x27ce8a0
bool GameCore::Cache::Player::Diplomacy::HasEmbassyAt(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ce8a0: push   rbx
    0x27ce8a1: mov    ebx,esi
    0x27ce8a3: mov    rdi,QWORD PTR [rdi]
    0x27ce8a6: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ce8ab: mov    edi,eax
    0x27ce8ad: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ce8b2: mov    rdi,rax
    0x27ce8b5: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27ce8ba: mov    rdi,rax
    0x27ce8bd: mov    esi,ebx
    0x27ce8bf: pop    rbx
    0x27ce8c0: jmp    1fb9180 <GameCore::Player::Diplomacy::HasEmbassyAt(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27ce8a0";
}
// XP2 pending 0x27ce970
bool GameCore::Cache::Player::Diplomacy::HasOpenBordersFrom(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ce970: push   rbx
    0x27ce971: mov    ebx,esi
    0x27ce973: mov    rdi,QWORD PTR [rdi]
    0x27ce976: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ce97b: mov    edi,eax
    0x27ce97d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ce982: mov    rdi,rax
    0x27ce985: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27ce98a: mov    rdi,rax
    0x27ce98d: mov    esi,ebx
    0x27ce98f: pop    rbx
    0x27ce990: jmp    1f39730 <GameCore::Player::Diplomacy::HasOpenBordersFrom(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27ce970";
}
// XP2 pending 0x27ce8d0
bool GameCore::Cache::Player::Diplomacy::HasDefensivePact(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ce8d0: push   rbx
    0x27ce8d1: mov    ebx,esi
    0x27ce8d3: mov    rdi,QWORD PTR [rdi]
    0x27ce8d6: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ce8db: mov    edi,eax
    0x27ce8dd: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ce8e2: mov    rdi,rax
    0x27ce8e5: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27ce8ea: mov    rdi,rax
    0x27ce8ed: mov    esi,ebx
    0x27ce8ef: pop    rbx
    0x27ce8f0: jmp    1e300f0 <GameCore::Player::Diplomacy::HasDefensivePact(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27ce8d0";
}
// XP2 pending 0x27ce900
bool GameCore::Cache::Player::Diplomacy::IsFightingJointWarAgainst(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes ePartner) const {
    /* XP2 assembly
    0x27ce900: push   rbp
    0x27ce901: push   rbx
    0x27ce902: push   rax
    0x27ce903: mov    ebx,edx
    0x27ce905: mov    ebp,esi
    0x27ce907: mov    rdi,QWORD PTR [rdi]
    0x27ce90a: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ce90f: mov    edi,eax
    0x27ce911: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ce916: mov    rdi,rax
    0x27ce919: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27ce91e: mov    rdi,rax
    0x27ce921: mov    esi,ebp
    0x27ce923: call   1fb2e90 <GameCore::Player::Diplomacy::IsFightingJointWarAgainst(GameCore::PlayerTypes) const@plt>
    0x27ce928: cmp    eax,ebx
    0x27ce92a: sete   al
    0x27ce92d: add    rsp,0x8
    0x27ce931: pop    rbx
    0x27ce932: pop    rbp
    0x27ce933: ret
    */
    throw "TODO: reconstruct 0x27ce900";
}
// XP2 pending 0x27ce940
bool GameCore::Cache::Player::Diplomacy::IsFightingAnyJointWarWith(GameCore::PlayerTypes ePartner) const {
    /* XP2 assembly
    0x27ce940: push   rbx
    0x27ce941: mov    ebx,esi
    0x27ce943: mov    rdi,QWORD PTR [rdi]
    0x27ce946: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ce94b: mov    edi,eax
    0x27ce94d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ce952: mov    rdi,rax
    0x27ce955: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27ce95a: mov    rdi,rax
    0x27ce95d: mov    esi,ebx
    0x27ce95f: pop    rbx
    0x27ce960: jmp    1f5daf0 <GameCore::Player::Diplomacy::IsFightingAnyJointWarWith(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27ce940";
}
// XP2 pending 0x27ced70
GameCore::DiplomaticVisibilityTypes GameCore::Cache::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ced70: push   rbp
    0x27ced71: push   rbx
    0x27ced72: push   rax
    0x27ced73: mov    ebp,esi
    0x27ced75: mov    rbx,rdi
    0x27ced78: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27ced7d: mov    rdi,rax
    0x27ced80: mov    esi,ebp
    0x27ced82: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ced87: mov    ecx,eax
    0x27ced89: mov    eax,0xffffffff
    0x27ced8e: test   cl,cl
    0x27ced90: je     27ceda6
    0x27ced92: add    rbx,0x348
    0x27ced99: movsxd rsi,ebp
    0x27ced9c: mov    rdi,rbx
    0x27ced9f: call   1efc360 <Types::StaticArray<GameCore::DiplomaticVisibilityTypes, 64ul>::operator[](unsigned long) const@plt>
    0x27ceda4: mov    eax,DWORD PTR [rax]
    0x27ceda6: add    rsp,0x8
    0x27cedaa: pop    rbx
    0x27cedab: pop    rbp
    0x27cedac: ret
    */
    throw "TODO: reconstruct 0x27ced70";
}
// XP2 pending 0x27cedb0
bool GameCore::Cache::Player::Diplomacy::IsVisibilitySourceActive(GameCore::PlayerTypes eTargetPlayer, GameCore::DiplomaticVisibilitySources eSource) {
    /* XP2 assembly
    0x27cedb0: push   rbp
    0x27cedb1: push   rbx
    0x27cedb2: push   rax
    0x27cedb3: mov    ebx,edx
    0x27cedb5: mov    ebp,esi
    0x27cedb7: mov    rdi,QWORD PTR [rdi]
    0x27cedba: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cedbf: mov    edi,eax
    0x27cedc1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cedc6: mov    rdi,rax
    0x27cedc9: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27cedce: mov    rdi,rax
    0x27cedd1: mov    esi,ebp
    0x27cedd3: mov    edx,ebx
    0x27cedd5: add    rsp,0x8
    0x27cedd9: pop    rbx
    0x27cedda: pop    rbp
    0x27ceddb: jmp    1fb8928 <GameCore::Player::Diplomacy::IsVisibilitySourceActive(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources) const@plt>
    */
    throw "TODO: reconstruct 0x27cedb0";
}
// XP2 pending 0x27cede0
uint GameCore::Cache::Player::Diplomacy::GetNextEscapingSpyID() {
    /* XP2 assembly
    0x27cede0: push   rax
    0x27cede1: mov    rdi,QWORD PTR [rdi]
    0x27cede4: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cede9: mov    edi,eax
    0x27cedeb: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cedf0: mov    rdi,rax
    0x27cedf3: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x27cedf8: mov    rdi,rax
    0x27cedfb: call   1e6f840 <GameCore::Player::Espionage::GetNextEscapingSpy() const@plt>
    0x27cee00: mov    rdi,rax
    0x27cee03: pop    rax
    0x27cee04: jmp    1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    */
    throw "TODO: reconstruct 0x27cede0";
}
// XP2 pending 0x27cee10
uint GameCore::Cache::Player::Diplomacy::GetNextPursuedSpyID() {
    /* XP2 assembly
    0x27cee10: push   rax
    0x27cee11: mov    rdi,QWORD PTR [rdi]
    0x27cee14: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cee19: mov    edi,eax
    0x27cee1b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cee20: mov    rdi,rax
    0x27cee23: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x27cee28: mov    rdi,rax
    0x27cee2b: call   1e9eab0 <GameCore::Player::Espionage::GetNextPursuedSpy() const@plt>
    0x27cee30: mov    rdi,rax
    0x27cee33: pop    rax
    0x27cee34: jmp    1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    */
    throw "TODO: reconstruct 0x27cee10";
}
// XP2 pending 0x27cee40
int GameCore::Cache::Player::Diplomacy::GetNumSpiesCaptured() const {
    /* XP2 assembly
    0x27cee40: push   rax
    0x27cee41: mov    rdi,QWORD PTR [rdi]
    0x27cee44: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cee49: mov    edi,eax
    0x27cee4b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cee50: mov    rdi,rax
    0x27cee53: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x27cee58: mov    rdi,rax
    0x27cee5b: pop    rax
    0x27cee5c: jmp    1e38200 <GameCore::Player::Espionage::GetNumSpiesCaptured() const@plt>
    */
    throw "TODO: reconstruct 0x27cee40";
}
// XP2 pending 0x27cee70
const GameCore::Player::CapturedSpy * GameCore::Cache::Player::Diplomacy::GetNthCapturedSpy(int iIndex) {
    /* XP2 assembly
    0x27cee70: push   rbx
    0x27cee71: mov    ebx,esi
    0x27cee73: mov    rdi,QWORD PTR [rdi]
    0x27cee76: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cee7b: mov    edi,eax
    0x27cee7d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cee82: mov    rdi,rax
    0x27cee85: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x27cee8a: mov    rdi,rax
    0x27cee8d: mov    esi,ebx
    0x27cee8f: pop    rbx
    0x27cee90: jmp    1e09590 <GameCore::Player::Espionage::GetNthCapturedSpy(int) const@plt>
    */
    throw "TODO: reconstruct 0x27cee70";
}
// XP2 pending 0x27ceea0
int GameCore::Cache::Player::Diplomacy::GetNumSpiesOffMap() const {
    /* XP2 assembly
    0x27ceea0: push   rax
    0x27ceea1: mov    rdi,QWORD PTR [rdi]
    0x27ceea4: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ceea9: mov    edi,eax
    0x27ceeab: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ceeb0: mov    rdi,rax
    0x27ceeb3: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x27ceeb8: mov    rdi,rax
    0x27ceebb: pop    rax
    0x27ceebc: jmp    1e92210 <GameCore::Player::Espionage::GetNumSpiesOffMap() const@plt>
    */
    throw "TODO: reconstruct 0x27ceea0";
}
// XP2 pending 0x27ceed0
const GameCore::Player::OffMapSpy * GameCore::Cache::Player::Diplomacy::GetNthOffMapSpy(int iIndex) {
    /* XP2 assembly
    0x27ceed0: push   rbx
    0x27ceed1: mov    ebx,esi
    0x27ceed3: mov    rdi,QWORD PTR [rdi]
    0x27ceed6: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ceedb: mov    edi,eax
    0x27ceedd: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ceee2: mov    rdi,rax
    0x27ceee5: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x27ceeea: mov    rdi,rax
    0x27ceeed: mov    esi,ebx
    0x27ceeef: pop    rbx
    0x27ceef0: jmp    1e1ad40 <GameCore::Player::Espionage::GetNthOffMapSpy(int) const@plt>
    */
    throw "TODO: reconstruct 0x27ceed0";
}
// XP2 pending 0x27cef00
int GameCore::Cache::Player::Diplomacy::GetSourceTurnsRemaining(GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x27cef00: push   rbx
    0x27cef01: mov    rbx,rsi
    0x27cef04: mov    rdi,QWORD PTR [rdi]
    0x27cef07: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cef0c: mov    edi,eax
    0x27cef0e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cef13: mov    rdi,rax
    0x27cef16: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x27cef1b: mov    rdi,rax
    0x27cef1e: mov    rsi,rbx
    0x27cef21: pop    rbx
    0x27cef22: jmp    1f48f20 <GameCore::Player::Espionage::GetSourceTurnsRemaining(GameCore::City::Instance*) const@plt>
    */
    throw "TODO: reconstruct 0x27cef00";
}
// XP2 pending 0x27cef30
int GameCore::Cache::Player::Diplomacy::GetSpyCapacity() const {
    /* XP2 assembly
    0x27cef30: mov    eax,DWORD PTR [rdi+0xd48]
    0x27cef36: ret
    */
    throw "TODO: reconstruct 0x27cef30";
}
// XP2 pending 0x27cef40
int GameCore::Cache::Player::Diplomacy::GetCountSpyMissions() const {
    /* XP2 assembly
    0x27cef40: push   rax
    0x27cef41: mov    rdi,QWORD PTR [rdi]
    0x27cef44: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cef49: mov    edi,eax
    0x27cef4b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cef50: mov    rdi,rax
    0x27cef53: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x27cef58: mov    rdi,rax
    0x27cef5b: call   1f605b0 <GameCore::Player::Espionage::GetMissionHistories() const@plt>
    0x27cef60: mov    rdi,rax
    0x27cef63: pop    rax
    0x27cef64: jmp    1ed3f40 <eastl::vector<GameCore::Player::MissionHistoryRecord, eastl::allocator>::size() const@plt>
    */
    throw "TODO: reconstruct 0x27cef40";
}
// XP2 pending 0x27cef70
const GameCore::Player::MissionHistoryRecord * GameCore::Cache::Player::Diplomacy::GetNthSpyMission(int iIndex) const {
    /* XP2 assembly
    0x27cef70: push   rbp
    0x27cef71: push   rbx
    0x27cef72: push   rax
    0x27cef73: mov    ebp,esi
    0x27cef75: mov    rbx,rdi
    0x27cef78: call   1efdd10 <GameCore::Cache::Player::Diplomacy::GetCountSpyMissions() const@plt>
    0x27cef7d: cmp    eax,ebp
    0x27cef7f: jle    27cefac
    0x27cef81: mov    rdi,QWORD PTR [rbx]
    0x27cef84: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cef89: mov    edi,eax
    0x27cef8b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cef90: mov    rdi,rax
    0x27cef93: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x27cef98: mov    rdi,rax
    0x27cef9b: call   1f605b0 <GameCore::Player::Espionage::GetMissionHistories() const@plt>
    0x27cefa0: mov    rdi,rax
    0x27cefa3: mov    esi,ebp
    0x27cefa5: call   1eec830 <eastl::vector<GameCore::Player::MissionHistoryRecord, eastl::allocator>::operator[](unsigned int) const@plt>
    0x27cefaa: jmp    27cefae
    0x27cefac: xor    eax,eax
    0x27cefae: add    rsp,0x8
    0x27cefb2: pop    rbx
    0x27cefb3: pop    rbp
    0x27cefb4: ret
    */
    throw "TODO: reconstruct 0x27cef70";
}
// XP2 pending 0x27cefc0
GameCore::TechTypes GameCore::Cache::Player::Diplomacy::GetResearchAgreementTech(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27cefc0: push   rbx
    0x27cefc1: mov    ebx,esi
    0x27cefc3: mov    rdi,QWORD PTR [rdi]
    0x27cefc6: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cefcb: mov    edi,eax
    0x27cefcd: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cefd2: mov    rdi,rax
    0x27cefd5: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27cefda: mov    rdi,rax
    0x27cefdd: mov    esi,ebx
    0x27cefdf: pop    rbx
    0x27cefe0: jmp    1f3ad50 <GameCore::Player::Diplomacy::GetResearchAgreementTech(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27cefc0";
}
// XP2 pending 0x27ceff0
int GameCore::Cache::Player::Diplomacy::ComputeResearchAgreementTurns(GameCore::PlayerTypes eOtherPlayer, GameCore::TechTypes eTech) {
    /* XP2 assembly
    0x27ceff0: push   rbp
    0x27ceff1: push   rbx
    0x27ceff2: push   rax
    0x27ceff3: mov    ebx,edx
    0x27ceff5: mov    ebp,esi
    0x27ceff7: mov    rdi,QWORD PTR [rdi]
    0x27ceffa: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cefff: mov    edi,eax
    0x27cf001: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cf006: mov    rdi,rax
    0x27cf009: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27cf00e: mov    rdi,rax
    0x27cf011: mov    esi,ebp
    0x27cf013: mov    edx,ebx
    0x27cf015: add    rsp,0x8
    0x27cf019: pop    rbx
    0x27cf01a: pop    rbp
    0x27cf01b: jmp    1f55c20 <GameCore::Player::Diplomacy::ComputeResearchAgreementTurns(GameCore::PlayerTypes, GameCore::TechTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27ceff0";
}
// XP2 pending 0x27cf0b0
int GameCore::Cache::Player::Diplomacy::ComputeDOWWarmongerPoints(GameCore::PlayerTypes eWarRecipient, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x27cf0b0: push   rbp
    0x27cf0b1: push   rbx
    0x27cf0b2: push   rax
    0x27cf0b3: mov    ebx,edx
    0x27cf0b5: mov    ebp,esi
    0x27cf0b7: mov    rdi,QWORD PTR [rdi]
    0x27cf0ba: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cf0bf: mov    edi,eax
    0x27cf0c1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cf0c6: mov    rdi,rax
    0x27cf0c9: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27cf0ce: mov    rdi,rax
    0x27cf0d1: mov    esi,ebp
    0x27cf0d3: mov    edx,ebx
    0x27cf0d5: add    rsp,0x8
    0x27cf0d9: pop    rbx
    0x27cf0da: pop    rbp
    0x27cf0db: jmp    1f9c2d0 <GameCore::Player::Diplomacy::ComputeDOWWarmongerPoints(GameCore::PlayerTypes, GameCore::WarTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27cf0b0";
}
// XP2 pending 0x27cf020
int GameCore::Cache::Player::Diplomacy::ComputeCityWarmongerPoints(GameCore::Player::ComponentID kCityID, GameCore::PlayerTypes ePreviousOwner, bool bRazeCity) {
    /* XP2 assembly
    0x27cf020: push   rbp
    0x27cf021: push   r15
    0x27cf023: push   r14
    0x27cf025: push   rbx
    0x27cf026: push   rax
    0x27cf027: mov    r14d,ecx
    0x27cf02a: mov    r15d,edx
    0x27cf02d: mov    rbx,rdi
    0x27cf030: mov    rdi,rsi
    0x27cf033: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x27cf038: mov    rbp,rax
    0x27cf03b: mov    rdi,QWORD PTR [rbx]
    0x27cf03e: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cf043: mov    edi,eax
    0x27cf045: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cf04a: mov    rdi,rax
    0x27cf04d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27cf052: mov    ecx,0xffffffff
    0x27cf057: mov    rdi,rax
    0x27cf05a: mov    rsi,rbp
    0x27cf05d: mov    edx,r15d
    0x27cf060: mov    r8d,r14d
    0x27cf063: add    rsp,0x8
    0x27cf067: pop    rbx
    0x27cf068: pop    r14
    0x27cf06a: pop    r15
    0x27cf06c: pop    rbp
    0x27cf06d: jmp    1f93c70 <GameCore::Player::Diplomacy::ComputeCityWarmongerPoints(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::WarTypes, bool) const@plt>
    */
    throw "TODO: reconstruct 0x27cf020";
}
// XP2 pending 0x27cf080
int GameCore::Cache::Player::Diplomacy::CalcFavorPerTurnFromAlliances() const {
    /* XP2 assembly
    0x27cf080: push   rax
    0x27cf081: mov    rdi,QWORD PTR [rdi]
    0x27cf084: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cf089: mov    edi,eax
    0x27cf08b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cf090: mov    rdi,rax
    0x27cf093: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27cf098: mov    rdi,rax
    0x27cf09b: pop    rax
    0x27cf09c: jmp    1fb9550 <GameCore::Player::Diplomacy::CalcFavorPerTurnFromAlliances() const@plt>
    */
    throw "TODO: reconstruct 0x27cf080";
}
// XP2 pending 0x27cf0e0
bool GameCore::Cache::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType) {
    /* XP2 assembly
    0x27cf0e0: push   rbp
    0x27cf0e1: push   rbx
    0x27cf0e2: push   rax
    0x27cf0e3: mov    ebx,edx
    0x27cf0e5: mov    ebp,esi
    0x27cf0e7: mov    rdi,QWORD PTR [rdi]
    0x27cf0ea: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cf0ef: mov    edi,eax
    0x27cf0f1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cf0f6: mov    rdi,rax
    0x27cf0f9: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27cf0fe: xor    ecx,ecx
    0x27cf100: xor    r8d,r8d
    0x27cf103: xor    r9d,r9d
    0x27cf106: mov    rdi,rax
    0x27cf109: mov    esi,ebp
    0x27cf10b: mov    edx,ebx
    0x27cf10d: add    rsp,0x8
    0x27cf111: pop    rbx
    0x27cf112: pop    rbp
    0x27cf113: jmp    1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    */
    throw "TODO: reconstruct 0x27cf0e0";
}
// XP2 pending 0x27ce210
void GameCore::Cache::Player::Diplomacy::Fill(const GameCore::Player::Diplomacy * pkDiplomacy, GameCore::PlayerDiplomacy::Reflection::Variants1 * pkVariants) {
    /* XP2 assembly
    0x27ce210: push   rbp
    0x27ce211: push   r15
    0x27ce213: push   r14
    0x27ce215: push   r13
    0x27ce217: push   r12
    0x27ce219: push   rbx
    0x27ce21a: sub    rsp,0xa8
    0x27ce221: mov    QWORD PTR [rsp+0x10],rsi
    0x27ce226: mov    r15,rdi
    0x27ce229: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27ce22e: mov    rdi,rax
    0x27ce231: call   1e8f900 <GameCore::Player::Manager::GetWasEverAliveIDs() const@plt>
    0x27ce236: mov    rbp,rax
    0x27ce239: mov    rdi,rbp
    0x27ce23c: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27ce241: mov    rbx,rax
    0x27ce244: mov    rdi,rbp
    0x27ce247: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27ce24c: mov    QWORD PTR [rsp+0x98],rax
    0x27ce254: cmp    rbx,rax
    0x27ce257: je     27ce5e5
    0x27ce25d: mov    rax,QWORD PTR [rsp+0x10]
    0x27ce262: lea    rcx,[rax+0x40]
    0x27ce266: mov    QWORD PTR [rsp+0x90],rcx
    0x27ce26e: lea    rcx,[rax+0x240]
    0x27ce275: mov    QWORD PTR [rsp+0x88],rcx
    0x27ce27d: lea    rcx,[rax+0x140]
    0x27ce284: mov    QWORD PTR [rsp+0x80],rcx
    0x27ce28c: lea    rcx,[rax+0x180]
    0x27ce293: mov    QWORD PTR [rsp+0x78],rcx
    0x27ce298: lea    rcx,[rax+0x1c0]
    0x27ce29f: mov    QWORD PTR [rsp+0x70],rcx
    0x27ce2a4: lea    rcx,[rax+0x200]
    0x27ce2ab: mov    QWORD PTR [rsp+0x68],rcx
    0x27ce2b0: lea    rcx,[rax+0x340]
    0x27ce2b7: mov    QWORD PTR [rsp+0x60],rcx
    0x27ce2bc: lea    rcx,[rax+0x440]
    0x27ce2c3: mov    QWORD PTR [rsp+0x58],rcx
    0x27ce2c8: lea    rcx,[rax+0x540]
    0x27ce2cf: mov    QWORD PTR [rsp+0x50],rcx
    0x27ce2d4: lea    rcx,[rax+0x640]
    0x27ce2db: mov    QWORD PTR [rsp+0x48],rcx
    0x27ce2e0: lea    rcx,[rax+0xa40]
    0x27ce2e7: mov    QWORD PTR [rsp+0x40],rcx
    0x27ce2ec: lea    rcx,[rax+0x740]
    0x27ce2f3: mov    QWORD PTR [rsp+0x38],rcx
    0x27ce2f8: lea    rcx,[rax+0xc40]
    0x27ce2ff: mov    QWORD PTR [rsp+0x30],rcx
    0x27ce304: lea    rcx,[rax+0x940]
    0x27ce30b: mov    QWORD PTR [rsp+0x28],rcx
    0x27ce310: lea    rax,[rax+0x840]
    0x27ce317: mov    QWORD PTR [rsp+0x20],rax
    0x27ce31c: nop    DWORD PTR [rax+0x0]
    0x27ce320: mov    QWORD PTR [rsp+0xa0],rbx
    0x27ce328: mov    r14d,DWORD PTR [rbx]
    0x27ce32b: movsxd r12,r14d
    0x27ce32e: mov    rdi,r15
    0x27ce331: mov    esi,r12d
    0x27ce334: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x27ce339: mov    ebp,0xffffffff
    0x27ce33e: test   al,al
    0x27ce340: je     27ce34f
    0x27ce342: mov    rdi,r15
    0x27ce345: mov    esi,r14d
    0x27ce348: call   1fb8ed0 <GameCore::Player::Diplomacy::GetMetTurn(GameCore::PlayerTypes) const@plt>
    0x27ce34d: mov    ebp,eax
    0x27ce34f: mov    rdi,QWORD PTR [rsp+0x90]
    0x27ce357: mov    rsi,r12
    0x27ce35a: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x27ce35f: mov    DWORD PTR [rax],ebp
    0x27ce361: mov    rdi,r15
    0x27ce364: mov    esi,r14d
    0x27ce367: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x27ce36c: mov    ebx,eax
    0x27ce36e: mov    rdi,QWORD PTR [rsp+0x10]
    0x27ce373: mov    rsi,r12
    0x27ce376: call   1f5d0b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long)@plt>
    0x27ce37b: mov    BYTE PTR [rax],bl
    0x27ce37d: mov    rdi,r15
    0x27ce380: mov    esi,r14d
    0x27ce383: call   1fac6a0 <GameCore::Player::Diplomacy::GetAtWarChangeTurn(GameCore::PlayerTypes) const@plt>
    0x27ce388: mov    ebx,eax
    0x27ce38a: mov    rdi,QWORD PTR [rsp+0x88]
    0x27ce392: mov    rsi,r12
    0x27ce395: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x27ce39a: mov    DWORD PTR [rax],ebx
    0x27ce39c: mov    QWORD PTR [rsp],0x0
    0x27ce3a4: xor    eax,eax
    0x27ce3a6: mov    QWORD PTR [rsp+0x18],rax
    0x27ce3ab: mov    edx,0x4396d725
    0x27ce3b0: xor    ecx,ecx
    0x27ce3b2: xor    r8d,r8d
    0x27ce3b5: mov    r9d,0xffffffff
    0x27ce3bb: mov    rdi,r15
    0x27ce3be: mov    esi,r14d
    0x27ce3c1: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x27ce3c6: mov    ebx,eax
    0x27ce3c8: mov    rdi,QWORD PTR [rsp+0x80]
    0x27ce3d0: mov    rsi,r12
    0x27ce3d3: call   1f5d0b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long)@plt>
    0x27ce3d8: mov    BYTE PTR [rax],bl
    0x27ce3da: mov    rdi,r15
    0x27ce3dd: mov    esi,r14d
    0x27ce3e0: call   1f0b890 <GameCore::Player::Diplomacy::CanLiberateCityTo(GameCore::PlayerTypes) const@plt>
    0x27ce3e5: mov    ebx,eax
    0x27ce3e7: mov    rdi,QWORD PTR [rsp+0x78]
    0x27ce3ec: mov    rsi,r12
    0x27ce3ef: call   1f5d0b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long)@plt>
    0x27ce3f4: mov    BYTE PTR [rax],bl
    0x27ce3f6: xor    edx,edx
    0x27ce3f8: xor    ecx,ecx
    0x27ce3fa: mov    rdi,r15
    0x27ce3fd: mov    esi,r14d
    0x27ce400: call   1fab360 <GameCore::Player::Diplomacy::CanMakePeaceWith(GameCore::PlayerTypes, bool, Data::TypedVariantMap*) const@plt>
    0x27ce405: mov    ebx,eax
    0x27ce407: mov    rdi,QWORD PTR [rsp+0x70]
    0x27ce40c: mov    rsi,r12
    0x27ce40f: call   1f5d0b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long)@plt>
    0x27ce414: mov    BYTE PTR [rax],bl
    0x27ce416: mov    rdi,r15
    0x27ce419: mov    esi,r14d
    0x27ce41c: call   1f928c0 <GameCore::Player::Diplomacy::IsEnforcingBorders(GameCore::PlayerTypes) const@plt>
    0x27ce421: mov    ebx,eax
    0x27ce423: mov    rdi,QWORD PTR [rsp+0x68]
    0x27ce428: mov    rsi,r12
    0x27ce42b: call   1f5d0b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long)@plt>
    0x27ce430: mov    BYTE PTR [rax],bl
    0x27ce432: mov    rdi,r15
    0x27ce435: mov    esi,r14d
    0x27ce438: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x27ce43d: mov    ebx,eax
    0x27ce43f: mov    rdi,QWORD PTR [rsp+0x60]
    0x27ce444: mov    rsi,r12
    0x27ce447: call   1f8dfe0 <Types::StaticArray<GameCore::DiplomaticVisibilityTypes, 64ul>::operator[](unsigned long)@plt>
    0x27ce44c: mov    DWORD PTR [rax],ebx
    0x27ce44e: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x27ce453: mov    r13,rax
    0x27ce456: mov    rdi,r15
    0x27ce459: mov    esi,r14d
    0x27ce45c: call   1e1cb80 <GameCore::Player::Diplomacy::GetAllianceLevelWithPlayer(GameCore::PlayerTypes) const@plt>
    0x27ce461: mov    ebx,eax
    0x27ce463: mov    rbp,QWORD PTR [rsp+0x58]
    0x27ce468: mov    rdi,rbp
    0x27ce46b: mov    rsi,r12
    0x27ce46e: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x27ce473: mov    DWORD PTR [rax],ebx
    0x27ce475: mov    rdi,rbp
    0x27ce478: mov    rsi,r12
    0x27ce47b: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x27ce480: mov    eax,DWORD PTR [rax]
    0x27ce482: cmp    eax,0x2
    0x27ce485: je     27ce4a0
    0x27ce487: cmp    eax,0x1
    0x27ce48a: jne    27ce4e0
    0x27ce48c: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x27ce491: mov    rbx,rax
    0x27ce494: mov    rdi,r13
    0x27ce497: call   1e11190 <GameCore::Game::GlobalParameters::ALLIANCE_LEVEL_TWO_XP() const@plt>
    0x27ce49c: jmp    27ce4cf
    0x27ce49e: xchg   ax,ax
    0x27ce4a0: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x27ce4a5: mov    rbx,rax
    0x27ce4a8: mov    rdi,r13
    0x27ce4ab: call   1e11190 <GameCore::Game::GlobalParameters::ALLIANCE_LEVEL_TWO_XP() const@plt>
    0x27ce4b0: mov    rdi,rbx
    0x27ce4b3: mov    esi,eax
    0x27ce4b5: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x27ce4ba: mov    QWORD PTR [rsp+0x18],rax
    0x27ce4bf: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x27ce4c4: mov    rbx,rax
    0x27ce4c7: mov    rdi,r13
    0x27ce4ca: call   1e74320 <GameCore::Game::GlobalParameters::ALLIANCE_LEVEL_THREE_XP() const@plt>
    0x27ce4cf: mov    rdi,rbx
    0x27ce4d2: mov    esi,eax
    0x27ce4d4: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x27ce4d9: mov    r13d,eax
    0x27ce4dc: jmp    27ce4e3
    0x27ce4de: xchg   ax,ax
    0x27ce4e0: xor    r13d,r13d
    0x27ce4e3: mov    rdi,r15
    0x27ce4e6: mov    esi,r14d
    0x27ce4e9: call   1e06c10 <GameCore::Player::Diplomacy::GetAlliancePointsWithPlayer(GameCore::PlayerTypes) const@plt>
    0x27ce4ee: mov    ebx,eax
    0x27ce4f0: mov    rbp,QWORD PTR [rsp+0x18]
    0x27ce4f5: sub    ebx,ebp
    0x27ce4f7: mov    rdi,QWORD PTR [rsp+0x50]
    0x27ce4fc: mov    rsi,r12
    0x27ce4ff: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x27ce504: mov    DWORD PTR [rax],ebx
    0x27ce506: sub    r13d,ebp
    0x27ce509: mov    rdi,QWORD PTR [rsp+0x48]
    0x27ce50e: mov    rsi,r12
    0x27ce511: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x27ce516: mov    DWORD PTR [rax],r13d
    0x27ce519: mov    rbx,QWORD PTR [rsp+0x40]
    0x27ce51e: mov    rdi,rbx
    0x27ce521: mov    rsi,r12
    0x27ce524: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x27ce529: mov    rdi,rax
    0x27ce52c: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x27ce531: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x27ce536: mov    r13,rax
    0x27ce539: mov    rdi,r15
    0x27ce53c: call   1e68520 <GameCore::Player::Diplomacy::GetPlayer() const@plt>
    0x27ce541: mov    rdi,rax
    0x27ce544: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27ce549: mov    ebp,eax
    0x27ce54b: mov    rdi,rbx
    0x27ce54e: mov    rsi,r12
    0x27ce551: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x27ce556: mov    rdi,r13
    0x27ce559: mov    esi,ebp
    0x27ce55b: mov    edx,r14d
    0x27ce55e: mov    rcx,rax
    0x27ce561: call   1ed9650 <GameCore::Game::DiplomaticRelations::GetAlliancePointsPerTurn(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>*) const@plt>
    0x27ce566: mov    ebx,eax
    0x27ce568: mov    rdi,QWORD PTR [rsp+0x38]
    0x27ce56d: mov    rsi,r12
    0x27ce570: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x27ce575: mov    DWORD PTR [rax],ebx
    0x27ce577: mov    rdi,r15
    0x27ce57a: mov    esi,r14d
    0x27ce57d: call   1f5a4f0 <GameCore::Player::Diplomacy::GetGrievancesFromPlayer(GameCore::PlayerTypes) const@plt>
    0x27ce582: mov    ebx,eax
    0x27ce584: mov    rdi,QWORD PTR [rsp+0x30]
    0x27ce589: mov    rsi,r12
    0x27ce58c: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x27ce591: mov    DWORD PTR [rax],ebx
    0x27ce593: mov    rdi,r15
    0x27ce596: mov    esi,r14d
    0x27ce599: call   1ed9420 <GameCore::Player::Diplomacy::GetAllianceTurnsUntilEnd(GameCore::PlayerTypes) const@plt>
    0x27ce59e: mov    ebx,eax
    0x27ce5a0: mov    rdi,QWORD PTR [rsp+0x28]
    0x27ce5a5: mov    rsi,r12
    0x27ce5a8: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x27ce5ad: mov    DWORD PTR [rax],ebx
    0x27ce5af: mov    rdi,r15
    0x27ce5b2: mov    esi,r14d
    0x27ce5b5: call   1f43d60 <GameCore::Player::Diplomacy::GetAllianceType(GameCore::PlayerTypes) const@plt>
    0x27ce5ba: mov    ebx,eax
    0x27ce5bc: mov    rdi,QWORD PTR [rsp+0x20]
    0x27ce5c1: mov    rsi,r12
    0x27ce5c4: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x27ce5c9: mov    DWORD PTR [rax],ebx
    0x27ce5cb: mov    rbx,QWORD PTR [rsp+0xa0]
    0x27ce5d3: add    rbx,0x4
    0x27ce5d7: cmp    QWORD PTR [rsp+0x98],rbx
    0x27ce5df: jne    27ce320
    0x27ce5e5: mov    rdi,r15
    0x27ce5e8: call   1e68520 <GameCore::Player::Diplomacy::GetPlayer() const@plt>
    0x27ce5ed: mov    rdi,rax
    0x27ce5f0: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x27ce5f5: mov    rdi,rax
    0x27ce5f8: call   1f92890 <GameCore::Player::Espionage::GetSpyCapacity() const@plt>
    0x27ce5fd: mov    rcx,QWORD PTR [rsp+0x10]
    0x27ce602: mov    DWORD PTR [rcx+0xd40],eax
    0x27ce608: add    rsp,0xa8
    0x27ce60f: pop    rbx
    0x27ce610: pop    r12
    0x27ce612: pop    r13
    0x27ce614: pop    r14
    0x27ce616: pop    r15
    0x27ce618: pop    rbp
    0x27ce619: ret
    */
    throw "TODO: reconstruct 0x27ce210";
}
// XP2 pending 0x27ce630
void GameCore::Cache::Player::Diplomacy::Fill(const GameCore::Player::Diplomacy * pkDiplomacy, GameCore::Cache::Player::Diplomacy::Values & kValues) {
    /* XP2 assembly
    0x27ce630: jmp    1ecb010 <GameCore::Cache::Player::Diplomacy::Fill(GameCore::Player::Diplomacy const*, GameCore::PlayerDiplomacy::Reflection::Variants1*)@plt>
    */
    throw "TODO: reconstruct 0x27ce630";
}
#endif // XP2 scaffold
