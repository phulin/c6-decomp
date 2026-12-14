#include "xp2/GameCore/AI/Control/Contract.hpp"
#include "xp2/GameCore/AI/Control/Handle.hpp"

namespace xp2::GameCore::AI::Control {

// XP2 pending 0x1fe48c0
xp2::Type<"GameCore::AI::Control::Contract::ContractProgress"> Contract::GetProgress() const {
    /* XP2 assembly
    0x1fe48c0: mov    eax,DWORD PTR [rdi+0xb8]
    0x1fe48c6: ret
    */
    xp2::unimplemented(0x1fe48c0);
}

// XP2 pending 0x1fe48e0
GameCore::FixedPoint Contract::GetPresentValue() const {
    /* XP2 assembly
    0x1fe48e0: push   rbx
    0x1fe48e1: mov    rbx,rdi
    0x1fe48e4: add    rsi,0x160
    0x1fe48eb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe48f0: mov    rax,rbx
    0x1fe48f3: pop    rbx
    0x1fe48f4: ret
    */
    xp2::unimplemented(0x1fe48e0);
}

// XP2 pending 0x1fe5790
int Contract::GetPriority() const {
    /* XP2 assembly
    0x1fe5790: mov    eax,DWORD PTR [rdi+0xd0]
    0x1fe5796: ret
    */
    xp2::unimplemented(0x1fe5790);
}

// XP2 pending 0x200d8d0
GameCore::PlayerTypes Contract::GetPlayer() const {
    /* XP2 assembly
    0x200d8d0: mov    eax,DWORD PTR [rdi+0x148]
    0x200d8d6: ret
    */
    xp2::unimplemented(0x200d8d0);
}

// XP2 pending 0x200dbd0
void Contract::InitializePostLoad() {
    /* XP2 assembly
    0x200dbd0: ret
    */
    xp2::unimplemented(0x200dbd0);
}

// XP2 pending 0x200dc00
void Contract::SetPresentValue(GameCore::FixedPoint value) {
    /* XP2 assembly
    0x200dc00: add    rdi,0x150
    0x200dc07: jmp    1ecb2d0 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract> >(FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>&, FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x200dc00);
}

// XP2 pending 0x200dc40
void Contract::SetStatus(xp2::Type<"GameCore::AI::Control::Contract::ContractProgress"> status) {
    /* XP2 assembly
    0x200dc40: push   rax
    0x200dc41: mov    DWORD PTR [rsp+0x4],esi
    0x200dc45: add    rdi,0xa8
    0x200dc4c: lea    rsi,[rsp+0x4]
    0x200dc51: call   1e3f8c0 <void CopyAssignment<GameCore::AI::Control::Contract::ContractProgress, FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract> >(FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>&, GameCore::AI::Control::Contract::ContractProgress const&)@plt>
    0x200dc56: pop    rax
    0x200dc57: ret
    */
    xp2::unimplemented(0x200dc40);
}

// XP2 pending 0x200dc60
GameCore::IDType Contract::GetOwner() const {
    /* XP2 assembly
    0x200dc60: mov    eax,DWORD PTR [rdi+0x130]
    0x200dc66: ret
    */
    xp2::unimplemented(0x200dc60);
}

// XP2 pending 0x200dca0
GameCore::IDType Contract::GetId() const {
    /* XP2 assembly
    0x200dca0: mov    eax,DWORD PTR [rdi+0x118]
    0x200dca6: ret
    */
    xp2::unimplemented(0x200dca0);
}

// XP2 pending 0x200dcc0
void Contract::SetEstimate(int estimate) {
    /* XP2 assembly
    0x200dcc0: push   rax
    0x200dcc1: mov    DWORD PTR [rsp+0x4],esi
    0x200dcc5: add    rdi,0xf0
    0x200dccc: lea    rsi,[rsp+0x4]
    0x200dcd1: call   1f1e720 <void CopyAssignment<int, FAutoVariable<int, GameCore::AI::Control::Contract> >(FAutoVariable<int, GameCore::AI::Control::Contract>&, int const&)@plt>
    0x200dcd6: pop    rax
    0x200dcd7: ret
    */
    xp2::unimplemented(0x200dcc0);
}

// XP2 pending 0x200dcf0
int Contract::GetTimeLimit() const {
    /* XP2 assembly
    0x200dcf0: mov    eax,DWORD PTR [rdi+0xe8]
    0x200dcf6: ret
    */
    xp2::unimplemented(0x200dcf0);
}

// XP2 pending 0x200df40
void Contract::CompleteContract() {
    /* XP2 assembly
    0x200df40: push   rax
    0x200df41: mov    DWORD PTR [rsp+0x4],0x7
    0x200df49: add    rdi,0xa8
    0x200df50: lea    rsi,[rsp+0x4]
    0x200df55: call   1e0ac20 <FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>::operator=(GameCore::AI::Control::Contract::ContractProgress&&)@plt>
    0x200df5a: pop    rax
    0x200df5b: ret
    */
    xp2::unimplemented(0x200df40);
}

// XP2 pending 0x200e5c0
bool Contract::Execute(GameCore::AI::CultureAi & controller) {
    /* XP2 assembly
    0x200e5c0: jmp    1e244f0 <bool GameCore::AI::Control::Contract::Execute<GameCore::AI::CultureAi>(GameCore::AI::CultureAi&)@plt>
    */
    xp2::unimplemented(0x200e5c0);
}

// XP2 pending 0x200e5d0
bool Contract::Execute(GameCore::AI::Diplomatic & controller) {
    /* XP2 assembly
    0x200e5d0: jmp    1f6b050 <bool GameCore::AI::Control::Contract::Execute<GameCore::AI::Diplomatic>(GameCore::AI::Diplomatic&)@plt>
    */
    xp2::unimplemented(0x200e5d0);
}

// XP2 pending 0x200e5e0
bool Contract::Execute(GameCore::AI::Research & controller) {
    /* XP2 assembly
    0x200e5e0: jmp    1fb71c0 <bool GameCore::AI::Control::Contract::Execute<GameCore::AI::Research>(GameCore::AI::Research&)@plt>
    */
    xp2::unimplemented(0x200e5e0);
}

// XP2 pending 0x200e5f0
bool Contract::Update(const GameCore::AI::CultureAi & controller) {
    /* XP2 assembly
    0x200e5f0: jmp    1f4b660 <bool GameCore::AI::Control::Contract::Update<GameCore::AI::CultureAi>(GameCore::AI::CultureAi const&)@plt>
    */
    xp2::unimplemented(0x200e5f0);
}

// XP2 pending 0x200e600
bool Contract::Update(const GameCore::AI::Diplomatic & controller) {
    /* XP2 assembly
    0x200e600: jmp    1f68140 <bool GameCore::AI::Control::Contract::Update<GameCore::AI::Diplomatic>(GameCore::AI::Diplomatic const&)@plt>
    */
    xp2::unimplemented(0x200e600);
}

// XP2 pending 0x200e610
bool Contract::Update(const GameCore::AI::Research & controller) {
    /* XP2 assembly
    0x200e610: jmp    1f38850 <bool GameCore::AI::Control::Contract::Update<GameCore::AI::Research>(GameCore::AI::Research const&)@plt>
    */
    xp2::unimplemented(0x200e610);
}

// XP2 pending 0x200e620
bool Contract::Validate(const GameCore::AI::CultureAi & controller) const {
    /* XP2 assembly
    0x200e620: jmp    1f11490 <bool GameCore::AI::Control::Contract::Validate<GameCore::AI::CultureAi>(GameCore::AI::CultureAi const&) const@plt>
    */
    xp2::unimplemented(0x200e620);
}

// XP2 pending 0x200e630
bool Contract::Validate(const GameCore::AI::Diplomatic & controller) const {
    /* XP2 assembly
    0x200e630: jmp    1e2f1a0 <bool GameCore::AI::Control::Contract::Validate<GameCore::AI::Diplomatic>(GameCore::AI::Diplomatic const&) const@plt>
    */
    xp2::unimplemented(0x200e630);
}

// XP2 pending 0x200e640
bool Contract::Validate(const GameCore::AI::Research & controller) const {
    /* XP2 assembly
    0x200e640: jmp    1ea87f0 <bool GameCore::AI::Control::Contract::Validate<GameCore::AI::Research>(GameCore::AI::Research const&) const@plt>
    */
    xp2::unimplemented(0x200e640);
}

// XP2 pending 0x200e650
void Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const {
    /* XP2 assembly
    0x200e650: jmp    1e69da0 <void GameCore::AI::Control::Contract::LogContract<GameCore::AI::Research>(GameCore::Interfaces::ILogFile1*, GameCore::AI::Research const&) const@plt>
    */
    xp2::unimplemented(0x200e650);
}

// XP2 pending 0x200e6c0
bool Contract::Execute(GameCore::AI::CityBuild & controller) {
    /* XP2 assembly
    0x200e6c0: jmp    1f9ec50 <bool GameCore::AI::Control::Contract::Execute<GameCore::AI::CityBuild>(GameCore::AI::CityBuild&)@plt>
    */
    xp2::unimplemented(0x200e6c0);
}

// XP2 pending 0x200e6d0
bool Contract::Execute(GameCore::AI::Economic & controller) {
    /* XP2 assembly
    0x200e6d0: jmp    1ee7300 <bool GameCore::AI::Control::Contract::Execute<GameCore::AI::Economic>(GameCore::AI::Economic&)@plt>
    */
    xp2::unimplemented(0x200e6d0);
}

// XP2 pending 0x200e6e0
bool Contract::Execute(GameCore::AI::Religious & controller) {
    /* XP2 assembly
    0x200e6e0: jmp    1f90480 <bool GameCore::AI::Control::Contract::Execute<GameCore::AI::Religious>(GameCore::AI::Religious&)@plt>
    */
    xp2::unimplemented(0x200e6e0);
}

// XP2 pending 0x200e6f0
bool Contract::Update(const GameCore::AI::CityBuild & controller) {
    /* XP2 assembly
    0x200e6f0: jmp    1e5bd10 <bool GameCore::AI::Control::Contract::Update<GameCore::AI::CityBuild>(GameCore::AI::CityBuild const&)@plt>
    */
    xp2::unimplemented(0x200e6f0);
}

// XP2 pending 0x200e700
bool Contract::Update(const GameCore::AI::Economic & controller) {
    /* XP2 assembly
    0x200e700: jmp    1f79960 <bool GameCore::AI::Control::Contract::Update<GameCore::AI::Economic>(GameCore::AI::Economic const&)@plt>
    */
    xp2::unimplemented(0x200e700);
}

// XP2 pending 0x200e710
bool Contract::Update(const GameCore::AI::Religious & controller) {
    /* XP2 assembly
    0x200e710: jmp    1dfef60 <bool GameCore::AI::Control::Contract::Update<GameCore::AI::Religious>(GameCore::AI::Religious const&)@plt>
    */
    xp2::unimplemented(0x200e710);
}

// XP2 pending 0x200e720
bool Contract::Validate(const GameCore::AI::CityBuild & controller) const {
    /* XP2 assembly
    0x200e720: jmp    1f89b00 <bool GameCore::AI::Control::Contract::Validate<GameCore::AI::CityBuild>(GameCore::AI::CityBuild const&) const@plt>
    */
    xp2::unimplemented(0x200e720);
}

// XP2 pending 0x200e730
bool Contract::Validate(const GameCore::AI::Economic & controller) const {
    /* XP2 assembly
    0x200e730: jmp    1f428c0 <bool GameCore::AI::Control::Contract::Validate<GameCore::AI::Economic>(GameCore::AI::Economic const&) const@plt>
    */
    xp2::unimplemented(0x200e730);
}

// XP2 pending 0x200e740
bool Contract::Validate(const GameCore::AI::Religious & controller) const {
    /* XP2 assembly
    0x200e740: jmp    1e2d570 <bool GameCore::AI::Control::Contract::Validate<GameCore::AI::Religious>(GameCore::AI::Religious const&) const@plt>
    */
    xp2::unimplemented(0x200e740);
}

// XP2 pending 0x200e750
void Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const {
    /* XP2 assembly
    0x200e750: jmp    1e4a740 <void GameCore::AI::Control::Contract::LogContract<GameCore::AI::CityBuild>(GameCore::Interfaces::ILogFile1*, GameCore::AI::CityBuild const&) const@plt>
    */
    xp2::unimplemented(0x200e750);
}

// XP2 pending 0x200e970
bool Contract::Execute(GameCore::AI::CultureAi & controller, xp2::Specialization<"GameCore::AI::CultureAi">) {
    /* XP2 assembly
    0x200e970: xor    eax,eax
    0x200e972: ret
    */
    xp2::unimplemented(0x200e970);
}

// XP2 pending 0x200e980
bool Contract::Execute(GameCore::AI::Diplomatic & controller, xp2::Specialization<"GameCore::AI::Diplomatic">) {
    /* XP2 assembly
    0x200e980: xor    eax,eax
    0x200e982: ret
    */
    xp2::unimplemented(0x200e980);
}

// XP2 pending 0x200e990
bool Contract::Execute(GameCore::AI::Research & controller, xp2::Specialization<"GameCore::AI::Research">) {
    /* XP2 assembly
    0x200e990: xor    eax,eax
    0x200e992: ret
    */
    xp2::unimplemented(0x200e990);
}

// XP2 pending 0x200e9a0
bool Contract::Update(const GameCore::AI::CultureAi & controller, xp2::Specialization<"GameCore::AI::CultureAi">) {
    /* XP2 assembly
    0x200e9a0: xor    eax,eax
    0x200e9a2: ret
    */
    xp2::unimplemented(0x200e9a0);
}

// XP2 pending 0x200e9b0
bool Contract::Update(const GameCore::AI::Diplomatic & controller, xp2::Specialization<"GameCore::AI::Diplomatic">) {
    /* XP2 assembly
    0x200e9b0: xor    eax,eax
    0x200e9b2: ret
    */
    xp2::unimplemented(0x200e9b0);
}

// XP2 pending 0x200e9c0
bool Contract::Update(const GameCore::AI::Research & controller, xp2::Specialization<"GameCore::AI::Research">) {
    /* XP2 assembly
    0x200e9c0: xor    eax,eax
    0x200e9c2: ret
    */
    xp2::unimplemented(0x200e9c0);
}

// XP2 pending 0x200e9d0
bool Contract::Validate(const GameCore::AI::CultureAi & controller, xp2::Specialization<"GameCore::AI::CultureAi">) const {
    /* XP2 assembly
    0x200e9d0: xor    eax,eax
    0x200e9d2: ret
    */
    xp2::unimplemented(0x200e9d0);
}

// XP2 pending 0x200e9e0
bool Contract::Validate(const GameCore::AI::Diplomatic & controller, xp2::Specialization<"GameCore::AI::Diplomatic">) const {
    /* XP2 assembly
    0x200e9e0: xor    eax,eax
    0x200e9e2: ret
    */
    xp2::unimplemented(0x200e9e0);
}

// XP2 pending 0x200e9f0
bool Contract::Validate(const GameCore::AI::Research & controller, xp2::Specialization<"GameCore::AI::Research">) const {
    /* XP2 assembly
    0x200e9f0: xor    eax,eax
    0x200e9f2: ret
    */
    xp2::unimplemented(0x200e9f0);
}

// XP2 pending 0x200ea00
void Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller, xp2::Specialization<"GameCore::AI::Research">) const {
    /* XP2 assembly
    0x200ea00: ret
    */
    xp2::unimplemented(0x200ea00);
}

// XP2 pending 0x200f460
bool Contract::Execute(GameCore::AI::CityBuild & controller, xp2::Specialization<"GameCore::AI::CityBuild">) {
    /* XP2 assembly
    0x200f460: xor    eax,eax
    0x200f462: ret
    */
    xp2::unimplemented(0x200f460);
}

// XP2 pending 0x200f470
bool Contract::Execute(GameCore::AI::Economic & controller, xp2::Specialization<"GameCore::AI::Economic">) {
    /* XP2 assembly
    0x200f470: xor    eax,eax
    0x200f472: ret
    */
    xp2::unimplemented(0x200f470);
}

// XP2 pending 0x200f480
bool Contract::Execute(GameCore::AI::Religious & controller, xp2::Specialization<"GameCore::AI::Religious">) {
    /* XP2 assembly
    0x200f480: xor    eax,eax
    0x200f482: ret
    */
    xp2::unimplemented(0x200f480);
}

// XP2 pending 0x200f490
bool Contract::Update(const GameCore::AI::CityBuild & controller, xp2::Specialization<"GameCore::AI::CityBuild">) {
    /* XP2 assembly
    0x200f490: xor    eax,eax
    0x200f492: ret
    */
    xp2::unimplemented(0x200f490);
}

// XP2 pending 0x200f4a0
bool Contract::Update(const GameCore::AI::Economic & controller, xp2::Specialization<"GameCore::AI::Economic">) {
    /* XP2 assembly
    0x200f4a0: xor    eax,eax
    0x200f4a2: ret
    */
    xp2::unimplemented(0x200f4a0);
}

// XP2 pending 0x200f4b0
bool Contract::Update(const GameCore::AI::Religious & controller, xp2::Specialization<"GameCore::AI::Religious">) {
    /* XP2 assembly
    0x200f4b0: xor    eax,eax
    0x200f4b2: ret
    */
    xp2::unimplemented(0x200f4b0);
}

// XP2 pending 0x200f4c0
bool Contract::Validate(const GameCore::AI::CityBuild & controller, xp2::Specialization<"GameCore::AI::CityBuild">) const {
    /* XP2 assembly
    0x200f4c0: xor    eax,eax
    0x200f4c2: ret
    */
    xp2::unimplemented(0x200f4c0);
}

// XP2 pending 0x200f4d0
bool Contract::Validate(const GameCore::AI::Economic & controller, xp2::Specialization<"GameCore::AI::Economic">) const {
    /* XP2 assembly
    0x200f4d0: xor    eax,eax
    0x200f4d2: ret
    */
    xp2::unimplemented(0x200f4d0);
}

// XP2 pending 0x200f4e0
bool Contract::Validate(const GameCore::AI::Religious & controller, xp2::Specialization<"GameCore::AI::Religious">) const {
    /* XP2 assembly
    0x200f4e0: xor    eax,eax
    0x200f4e2: ret
    */
    xp2::unimplemented(0x200f4e0);
}

// XP2 pending 0x200f4f0
void Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller, xp2::Specialization<"GameCore::AI::CityBuild">) const {
    /* XP2 assembly
    0x200f4f0: ret
    */
    xp2::unimplemented(0x200f4f0);
}

// XP2 pending 0x20185c0
Contract::Contract() {
    /* XP2 assembly
    0x20185c0: push   rbp
    0x20185c1: push   r15
    0x20185c3: push   r14
    0x20185c5: push   r13
    0x20185c7: push   r12
    0x20185c9: push   rbx
    0x20185ca: sub    rsp,0x48
    0x20185ce: mov    rbx,rdi
    0x20185d1: mov    rax,QWORD PTR [rip+0x1b01ed8]        # 3b1a4b0 <vtable for GameCore::AI::Control::Contract+0x1145d0>
    0x20185d8: add    rax,0x10
    0x20185dc: mov    QWORD PTR [rbx],rax
    0x20185df: lea    rsi,[rip+0xde66c5]        # 2dfecab <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0x6b>
    0x20185e6: lea    rdi,[rsp+0x10]
    0x20185eb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20185f0: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x20185f5: lea    r12,[rbx+0x8]
    0x20185f9: lea    rdx,[rsp+0x10]
    0x20185fe: mov    rdi,r12
    0x2018601: mov    rsi,rbx
    0x2018604: mov    rcx,rax
    0x2018607: call   1e15ef0 <FAutoArchiveClassContainer<GameCore::AI::Control::Contract>::FAutoArchiveClassContainer(GameCore::AI::Control::Contract&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x201860c: lea    rdi,[rsp+0x10]
    0x2018611: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2018616: lea    rsi,[rip+0xde66a0]        # 2dfecbd <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0x7d>
    0x201861d: lea    rdi,[rsp+0x10]
    0x2018622: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2018627: lea    r14,[rbx+0xa8]
    0x201862e: mov    DWORD PTR [rsp+0x8],0x0
    0x2018636: lea    rsi,[rsp+0x10]
    0x201863b: lea    rcx,[rsp+0x8]
    0x2018640: xor    r8d,r8d
    0x2018643: mov    rdi,r14
    0x2018646: mov    rdx,r12
    0x2018649: call   1efa4d0 <FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::Contract::ContractProgress&&, bool)@plt>
    0x201864e: lea    rdi,[rsp+0x10]
    0x2018653: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2018658: lea    rsi,[rip+0xde425d]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x201865f: lea    rdi,[rsp+0x10]
    0x2018664: mov    QWORD PTR [rsp+0x40],r14
    0x2018669: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201866e: lea    r13,[rbx+0xc0]
    0x2018675: mov    DWORD PTR [rsp+0x8],0x0
    0x201867d: lea    rsi,[rsp+0x10]
    0x2018682: lea    rcx,[rsp+0x8]
    0x2018687: xor    r8d,r8d
    0x201868a: mov    rdi,r13
    0x201868d: mov    rdx,r12
    0x2018690: call   1e83d70 <FAutoVariable<int, GameCore::AI::Control::Contract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2018695: lea    rdi,[rsp+0x10]
    0x201869a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201869f: lea    rsi,[rip+0xde6620]        # 2dfecc6 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0x86>
    0x20186a6: lea    rdi,[rsp+0x10]
    0x20186ab: mov    QWORD PTR [rsp+0x38],r13
    0x20186b0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20186b5: lea    r15,[rbx+0xd8]
    0x20186bc: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x20186c4: lea    rsi,[rsp+0x10]
    0x20186c9: lea    rcx,[rsp+0x8]
    0x20186ce: xor    r8d,r8d
    0x20186d1: mov    rdi,r15
    0x20186d4: mov    rdx,r12
    0x20186d7: call   1e83d70 <FAutoVariable<int, GameCore::AI::Control::Contract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x20186dc: lea    rdi,[rsp+0x10]
    0x20186e1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20186e6: lea    rsi,[rip+0xde65e5]        # 2dfecd2 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0x92>
    0x20186ed: lea    rdi,[rsp+0x10]
    0x20186f2: mov    QWORD PTR [rsp+0x30],r15
    0x20186f7: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20186fc: lea    rbp,[rbx+0xf0]
    0x2018703: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x201870b: lea    rsi,[rsp+0x10]
    0x2018710: lea    rcx,[rsp+0x8]
    0x2018715: xor    r8d,r8d
    0x2018718: mov    rdi,rbp
    0x201871b: mov    rdx,r12
    0x201871e: call   1e83d70 <FAutoVariable<int, GameCore::AI::Control::Contract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2018723: lea    rdi,[rsp+0x10]
    0x2018728: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201872d: lea    rsi,[rip+0xde65ad]        # 2dfece1 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0xa1>
    0x2018734: lea    rdi,[rsp+0x10]
    0x2018739: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201873e: lea    r14,[rbx+0x108]
    0x2018745: lea    rcx,[rip+0xde6604]        # 2dfed50 <GameCore::INVALID_ID>
    0x201874c: lea    rsi,[rsp+0x10]
    0x2018751: xor    r8d,r8d
    0x2018754: mov    rdi,r14
    0x2018757: mov    rdx,r12
    0x201875a: call   1f82360 <FAutoVariable<unsigned int, GameCore::AI::Control::Contract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x201875f: lea    rdi,[rsp+0x10]
    0x2018764: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2018769: lea    rsi,[rip+0xde6576]        # 2dfece6 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0xa6>
    0x2018770: lea    rdi,[rsp+0x10]
    0x2018775: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201877a: lea    r15,[rbx+0x120]
    0x2018781: lea    rcx,[rip+0xde65c8]        # 2dfed50 <GameCore::INVALID_ID>
    0x2018788: lea    rsi,[rsp+0x10]
    0x201878d: xor    r8d,r8d
    0x2018790: mov    rdi,r15
    0x2018793: mov    rdx,r12
    0x2018796: call   1f82360 <FAutoVariable<unsigned int, GameCore::AI::Control::Contract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x201879b: lea    rdi,[rsp+0x10]
    0x20187a0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20187a5: lea    rsi,[rip+0xde6542]        # 2dfecee <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0xae>
    0x20187ac: lea    rdi,[rsp+0x10]
    0x20187b1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20187b6: lea    r13,[rbx+0x138]
    0x20187bd: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x20187c5: lea    rsi,[rsp+0x10]
    0x20187ca: lea    rcx,[rsp+0x8]
    0x20187cf: xor    r8d,r8d
    0x20187d2: mov    rdi,r13
    0x20187d5: mov    rdx,r12
    0x20187d8: call   1e33a80 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::PlayerTypes&&, bool)@plt>
    0x20187dd: lea    rdi,[rsp+0x10]
    0x20187e2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20187e7: lea    rsi,[rip+0xde6509]        # 2dfecf7 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0xb7>
    0x20187ee: lea    rdi,[rsp+0x10]
    0x20187f3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20187f8: lea    rdi,[rsp+0x8]
    0x20187fd: xor    esi,esi
    0x20187ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2018804: lea    rdi,[rbx+0x150]
    0x201880b: lea    rsi,[rsp+0x10]
    0x2018810: lea    rcx,[rsp+0x8]
    0x2018815: xor    r8d,r8d
    0x2018818: mov    rdx,r12
    0x201881b: call   1e39f80 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x2018820: lea    rdi,[rsp+0x10]
    0x2018825: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201882a: mov    DWORD PTR [rbx+0x168],0x0
    0x2018834: add    rsp,0x48
    0x2018838: pop    rbx
    0x2018839: pop    r12
    0x201883b: pop    r13
    0x201883d: pop    r14
    0x201883f: pop    r15
    0x2018841: pop    rbp
    0x2018842: ret
    0x2018843: mov    rbx,rax
    0x2018846: jmp    20188f0
    0x201884b: mov    rbx,rax
    0x201884e: lea    rdi,[rsp+0x10]
    0x2018853: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2018858: jmp    20188f8
    0x201885d: mov    rbx,rax
    0x2018860: jmp    20188f8
    0x2018865: mov    rbx,rax
    0x2018868: lea    rdi,[rsp+0x10]
    0x201886d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2018872: jmp    2018900
    0x2018877: mov    rbx,rax
    0x201887a: jmp    2018900
    0x201887f: mov    rbx,rax
    0x2018882: lea    rdi,[rsp+0x10]
    0x2018887: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201888c: jmp    2018908
    0x201888e: mov    rbx,rax
    0x2018891: jmp    2018908
    0x2018893: mov    rbx,rax
    0x2018896: lea    rdi,[rsp+0x10]
    0x201889b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20188a0: jmp    2018910
    0x20188a2: mov    rbx,rax
    0x20188a5: jmp    2018910
    0x20188a7: mov    rbx,rax
    0x20188aa: lea    rdi,[rsp+0x10]
    0x20188af: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20188b4: jmp    201891a
    0x20188b6: mov    rbx,rax
    0x20188b9: jmp    201891a
    0x20188bb: mov    rbx,rax
    0x20188be: lea    rdi,[rsp+0x10]
    0x20188c3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20188c8: jmp    2018924
    0x20188ca: mov    rbx,rax
    0x20188cd: jmp    2018924
    0x20188cf: mov    rbx,rax
    0x20188d2: lea    rdi,[rsp+0x10]
    0x20188d7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20188dc: jmp    201892e
    0x20188de: mov    rbx,rax
    0x20188e1: jmp    201892e
    0x20188e3: mov    rbx,rax
    0x20188e6: lea    rdi,[rsp+0x10]
    0x20188eb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20188f0: mov    rdi,r13
    0x20188f3: call   1f6af00 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x20188f8: mov    rdi,r15
    0x20188fb: call   1f7e840 <FAutoVariable<unsigned int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018900: mov    rdi,r14
    0x2018903: call   1f7e840 <FAutoVariable<unsigned int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018908: mov    rdi,rbp
    0x201890b: call   1e08030 <FAutoVariable<int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018910: mov    rdi,QWORD PTR [rsp+0x30]
    0x2018915: call   1e08030 <FAutoVariable<int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x201891a: mov    rdi,QWORD PTR [rsp+0x38]
    0x201891f: call   1e08030 <FAutoVariable<int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018924: mov    rdi,QWORD PTR [rsp+0x40]
    0x2018929: call   1e5b420 <FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x201892e: mov    rdi,r12
    0x2018931: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2018936: mov    rdi,rbx
    0x2018939: call   1f76d40 <_Unwind_Resume@plt>
    0x201893e: mov    rbx,rax
    0x2018941: lea    rdi,[rsp+0x10]
    0x2018946: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201894b: mov    rdi,rbx
    0x201894e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20185c0);
}

// XP2 pending 0x2018960
// XP2 pending 0x2018ac0
Contract::~Contract() {
    /* XP2 assembly
    0x2018960: push   r15
    0x2018962: push   r14
    0x2018964: push   rbx
    0x2018965: sub    rsp,0x10
    0x2018969: mov    rbx,rdi
    0x201896c: mov    rax,QWORD PTR [rip+0x1b01b3d]        # 3b1a4b0 <vtable for GameCore::AI::Control::Contract+0x1145d0>
    0x2018973: add    rax,0x10
    0x2018977: mov    QWORD PTR [rbx],rax
    0x201897a: lea    r14,[rbx+0x138]
    0x2018981: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2018989: lea    rsi,[rsp+0xc]
    0x201898e: mov    rdi,r14
    0x2018991: call   1faf120 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract>::operator!=(GameCore::PlayerTypes const&) const@plt>
    0x2018996: test   al,al
    0x2018998: je     20189d2
    0x201899a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x201899f: mov    esi,DWORD PTR [rbx+0x148]
    0x20189a5: mov    rdi,rax
    0x20189a8: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x20189ad: test   al,al
    0x20189af: je     20189d2
    0x20189b1: mov    edi,DWORD PTR [rbx+0x148]
    0x20189b7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20189bc: mov    rdi,rax
    0x20189bf: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x20189c4: mov    esi,DWORD PTR [rbx+0x118]
    0x20189ca: mov    rdi,rax
    0x20189cd: call   1f48790 <GameCore::AI::Control::Manager::RemoveContract(unsigned int)@plt>
    0x20189d2: lea    rdi,[rbx+0x150]
    0x20189d9: call   1edd590 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x20189de: mov    rdi,r14
    0x20189e1: call   1f6af00 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x20189e6: lea    rdi,[rbx+0x120]
    0x20189ed: call   1f7e840 <FAutoVariable<unsigned int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x20189f2: lea    rdi,[rbx+0x108]
    0x20189f9: call   1f7e840 <FAutoVariable<unsigned int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x20189fe: lea    rdi,[rbx+0xf0]
    0x2018a05: call   1e08030 <FAutoVariable<int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018a0a: lea    rdi,[rbx+0xd8]
    0x2018a11: call   1e08030 <FAutoVariable<int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018a16: lea    rdi,[rbx+0xc0]
    0x2018a1d: call   1e08030 <FAutoVariable<int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018a22: lea    rdi,[rbx+0xa8]
    0x2018a29: call   1e5b420 <FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018a2e: add    rbx,0x8
    0x2018a32: mov    rdi,rbx
    0x2018a35: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2018a3a: add    rsp,0x10
    0x2018a3e: pop    rbx
    0x2018a3f: pop    r14
    0x2018a41: pop    r15
    0x2018a43: ret
    0x2018a44: jmp    2018a46
    0x2018a46: mov    r15,rax
    0x2018a49: lea    rdi,[rbx+0x150]
    0x2018a50: call   1edd590 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018a55: mov    rdi,r14
    0x2018a58: call   1f6af00 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018a5d: lea    rdi,[rbx+0x120]
    0x2018a64: call   1f7e840 <FAutoVariable<unsigned int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018a69: lea    rdi,[rbx+0x108]
    0x2018a70: call   1f7e840 <FAutoVariable<unsigned int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018a75: lea    rdi,[rbx+0xf0]
    0x2018a7c: call   1e08030 <FAutoVariable<int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018a81: lea    rdi,[rbx+0xd8]
    0x2018a88: call   1e08030 <FAutoVariable<int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018a8d: lea    rdi,[rbx+0xc0]
    0x2018a94: call   1e08030 <FAutoVariable<int, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018a99: lea    rdi,[rbx+0xa8]
    0x2018aa0: call   1e5b420 <FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>::~FAutoVariable()@plt>
    0x2018aa5: add    rbx,0x8
    0x2018aa9: mov    rdi,rbx
    0x2018aac: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2018ab1: mov    rdi,r15
    0x2018ab4: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2018ac0: push   rbx
    0x2018ac1: mov    rbx,rdi
    0x2018ac4: call   1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    0x2018ac9: mov    rdi,rbx
    0x2018acc: pop    rbx
    0x2018acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2018960);
}

// XP2 pending 0x2018ae0
GameCore::AI::Control::Handle Contract::InitializeBase(GameCore::PlayerTypes player, GameCore::IDType systemOwner, int priority) {
    /* XP2 assembly
    0x2018ae0: push   rbp
    0x2018ae1: push   r14
    0x2018ae3: push   rbx
    0x2018ae4: sub    rsp,0x10
    0x2018ae8: mov    DWORD PTR [rsp+0xc],edx
    0x2018aec: mov    ebp,ecx
    0x2018aee: mov    rbx,rsi
    0x2018af1: mov    r14,rdi
    0x2018af4: mov    DWORD PTR [rsp+0x8],r8d
    0x2018af9: lea    rdi,[rbx+0x138]
    0x2018b00: lea    rsi,[rsp+0xc]
    0x2018b05: call   1e336c0 <void CopyAssignment<GameCore::PlayerTypes, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract> >(FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract>&, GameCore::PlayerTypes const&)@plt>
    0x2018b0a: mov    rdi,rbx
    0x2018b0d: mov    esi,ebp
    0x2018b0f: call   1e6f080 <GameCore::AI::Control::Contract::Claim(unsigned int)@plt>
    0x2018b14: lea    rdi,[rbx+0xc0]
    0x2018b1b: lea    rsi,[rsp+0x8]
    0x2018b20: call   1f1e720 <void CopyAssignment<int, FAutoVariable<int, GameCore::AI::Control::Contract> >(FAutoVariable<int, GameCore::AI::Control::Contract>&, int const&)@plt>
    0x2018b25: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2018b2d: lea    rdi,[rbx+0xd8]
    0x2018b34: lea    rsi,[rsp+0x4]
    0x2018b39: call   1e41060 <FAutoVariable<int, GameCore::AI::Control::Contract>::operator=(int&&)@plt>
    0x2018b3e: mov    rdi,rbx
    0x2018b41: call   1ea5db0 <GameCore::AI::Control::Contract::InitArchive()@plt>
    0x2018b46: mov    rdi,r14
    0x2018b49: call   1e2a580 <GameCore::AI::Control::Handle::Handle()@plt>
    0x2018b4e: mov    rdi,r14
    0x2018b51: mov    rsi,rbx
    0x2018b54: call   1e06cc0 <GameCore::AI::Control::Handle::Subscribe(GameCore::AI::Control::Contract*)@plt>
    0x2018b59: mov    rax,r14
    0x2018b5c: add    rsp,0x10
    0x2018b60: pop    rbx
    0x2018b61: pop    r14
    0x2018b63: pop    rbp
    0x2018b64: ret
    0x2018b65: mov    rbx,rax
    0x2018b68: mov    rdi,r14
    0x2018b6b: call   1e318f0 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x2018b70: mov    rdi,rbx
    0x2018b73: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2018ae0);
}

// XP2 pending 0x2018b80
void Contract::InitArchive() {
    /* XP2 assembly
    0x2018b80: push   r14
    0x2018b82: push   rbx
    0x2018b83: push   rax
    0x2018b84: mov    rbx,rdi
    0x2018b87: mov    eax,DWORD PTR [rbx+0xa0]
    0x2018b8d: shl    eax,0x10
    0x2018b90: movzx  edx,WORD PTR [rbx+0x118]
    0x2018b97: or     edx,eax
    0x2018b99: mov    esi,DWORD PTR [rbx+0x148]
    0x2018b9f: add    rbx,0x8
    0x2018ba3: mov    r14,rsp
    0x2018ba6: mov    ecx,0x42
    0x2018bab: mov    rdi,r14
    0x2018bae: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2018bb3: mov    rdi,r14
    0x2018bb6: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2018bbb: mov    rdi,rbx
    0x2018bbe: mov    rsi,rax
    0x2018bc1: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2018bc6: add    rsp,0x8
    0x2018bca: pop    rbx
    0x2018bcb: pop    r14
    0x2018bcd: ret
    */
    xp2::unimplemented(0x2018b80);
}

// XP2 pending 0x2018bd0
const char * Contract::GetStatusString(xp2::Type<"GameCore::AI::Control::Contract::ContractProgress"> progress) const {
    /* XP2 assembly
    0x2018bd0: movsxd rax,esi
    0x2018bd3: lea    rcx,[rip+0x19ed3e6]        # 3a05fc0 <GameCore::AI::Control::progressNames>
    0x2018bda: mov    rax,QWORD PTR [rcx+rax*8]
    0x2018bde: ret
    */
    xp2::unimplemented(0x2018bd0);
}

// XP2 pending 0x2018be0
void Contract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2018be0: push   r14
    0x2018be2: push   rbx
    0x2018be3: sub    rsp,0x18
    0x2018be7: mov    rbx,rsi
    0x2018bea: mov    r14,rdi
    0x2018bed: lea    rsi,[rsp+0x14]
    0x2018bf2: mov    rdi,rbx
    0x2018bf5: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2018bfa: lea    rsi,[r14+0xa8]
    0x2018c01: mov    rdi,rbx
    0x2018c04: call   1f4a6e0 <Serialization::IStream& operator>><GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>&)@plt>
    0x2018c09: lea    rsi,[r14+0x138]
    0x2018c10: mov    rdi,rbx
    0x2018c13: call   1e66520 <Serialization::IStream& operator>><GameCore::PlayerTypes, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract>&)@plt>
    0x2018c18: lea    rsi,[r14+0xc0]
    0x2018c1f: mov    rdi,rbx
    0x2018c22: call   1eb1120 <Serialization::IStream& operator>><int, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<int, GameCore::AI::Control::Contract>&)@plt>
    0x2018c27: lea    rsi,[r14+0xd8]
    0x2018c2e: mov    edx,DWORD PTR [rsp+0x14]
    0x2018c32: mov    DWORD PTR [rsp+0x10],0x3
    0x2018c3a: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2018c42: lea    rcx,[rsp+0x10]
    0x2018c47: lea    r8,[rsp+0xc]
    0x2018c4c: mov    rdi,rbx
    0x2018c4f: call   1f7cfa0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<int, GameCore::AI::Control::Contract>, int>(Serialization::IStream&, FAutoVariable<int, GameCore::AI::Control::Contract>&, int, int&&, int&&)@plt>
    0x2018c54: lea    rsi,[r14+0xf0]
    0x2018c5b: mov    edx,DWORD PTR [rsp+0x14]
    0x2018c5f: mov    DWORD PTR [rsp+0x10],0x2
    0x2018c67: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2018c6f: lea    rcx,[rsp+0x10]
    0x2018c74: lea    r8,[rsp+0xc]
    0x2018c79: mov    rdi,rbx
    0x2018c7c: call   1f7cfa0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<int, GameCore::AI::Control::Contract>, int>(Serialization::IStream&, FAutoVariable<int, GameCore::AI::Control::Contract>&, int, int&&, int&&)@plt>
    0x2018c81: lea    rsi,[r14+0x108]
    0x2018c88: mov    rdi,rbx
    0x2018c8b: call   1e178e0 <Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::Contract>&)@plt>
    0x2018c90: lea    rsi,[r14+0x120]
    0x2018c97: mov    rdi,rbx
    0x2018c9a: call   1e178e0 <Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::Contract>&)@plt>
    0x2018c9f: lea    rsi,[r14+0x150]
    0x2018ca6: mov    rdi,rbx
    0x2018ca9: call   1f4aa10 <Serialization::IStream& operator>><FixedPointT<8u>, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>&)@plt>
    0x2018cae: mov    rdi,r14
    0x2018cb1: call   1ea5db0 <GameCore::AI::Control::Contract::InitArchive()@plt>
    0x2018cb6: add    rsp,0x18
    0x2018cba: pop    rbx
    0x2018cbb: pop    r14
    0x2018cbd: ret
    */
    xp2::unimplemented(0x2018be0);
}

// XP2 pending 0x2018cc0
void Contract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x2018cc0: push   r14
    0x2018cc2: push   rbx
    0x2018cc3: push   rax
    0x2018cc4: mov    rbx,rsi
    0x2018cc7: mov    r14,rdi
    0x2018cca: mov    DWORD PTR [rsp+0x4],0x3
    0x2018cd2: lea    rsi,[rsp+0x4]
    0x2018cd7: mov    rdi,rbx
    0x2018cda: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2018cdf: lea    rsi,[r14+0xa8]
    0x2018ce6: mov    rdi,rbx
    0x2018ce9: call   1e080a0 <Serialization::OStream& operator<< <GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract> const&)@plt>
    0x2018cee: lea    rsi,[r14+0x138]
    0x2018cf5: mov    rdi,rbx
    0x2018cf8: call   1e71070 <Serialization::OStream& operator<< <GameCore::PlayerTypes, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract> const&)@plt>
    0x2018cfd: lea    rsi,[r14+0xc0]
    0x2018d04: mov    rdi,rbx
    0x2018d07: call   1e183f0 <Serialization::OStream& operator<< <int, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<int, GameCore::AI::Control::Contract> const&)@plt>
    0x2018d0c: lea    rsi,[r14+0xd8]
    0x2018d13: mov    rdi,rbx
    0x2018d16: call   1e183f0 <Serialization::OStream& operator<< <int, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<int, GameCore::AI::Control::Contract> const&)@plt>
    0x2018d1b: lea    rsi,[r14+0xf0]
    0x2018d22: mov    rdi,rbx
    0x2018d25: call   1e183f0 <Serialization::OStream& operator<< <int, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<int, GameCore::AI::Control::Contract> const&)@plt>
    0x2018d2a: lea    rsi,[r14+0x108]
    0x2018d31: mov    rdi,rbx
    0x2018d34: call   1ef4fb0 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::Contract> const&)@plt>
    0x2018d39: lea    rsi,[r14+0x120]
    0x2018d40: mov    rdi,rbx
    0x2018d43: call   1ef4fb0 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::Contract> const&)@plt>
    0x2018d48: lea    rsi,[r14+0x150]
    0x2018d4f: mov    rdi,rbx
    0x2018d52: call   1f0ee60 <Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract> const&)@plt>
    0x2018d57: add    rsp,0x8
    0x2018d5b: pop    rbx
    0x2018d5c: pop    r14
    0x2018d5e: ret
    */
    xp2::unimplemented(0x2018cc0);
}

// XP2 pending 0x2018e00
void Contract::AddHandle() {
    /* XP2 assembly
    0x2018e00: add    DWORD PTR [rdi+0x168],0x1
    0x2018e07: ret
    */
    xp2::unimplemented(0x2018e00);
}

// XP2 pending 0x2018e20
bool Contract::RemoveHandle() {
    /* XP2 assembly
    0x2018e20: add    DWORD PTR [rdi+0x168],0xffffffff
    0x2018e27: sete   al
    0x2018e2a: ret
    */
    xp2::unimplemented(0x2018e20);
}

// XP2 pending 0x2019140
void Contract::Claim(GameCore::IDType owner) {
    /* XP2 assembly
    0x2019140: push   rbx
    0x2019141: sub    rsp,0x10
    0x2019145: mov    rbx,rdi
    0x2019148: mov    DWORD PTR [rsp+0xc],esi
    0x201914c: mov    DWORD PTR [rsp+0x8],0x1
    0x2019154: lea    rdi,[rbx+0xa8]
    0x201915b: lea    rsi,[rsp+0x8]
    0x2019160: call   1e0ac20 <FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>::operator=(GameCore::AI::Control::Contract::ContractProgress&&)@plt>
    0x2019165: add    rbx,0x120
    0x201916c: lea    rsi,[rsp+0xc]
    0x2019171: mov    rdi,rbx
    0x2019174: call   1ea8a40 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Control::Contract> >(FAutoVariable<unsigned int, GameCore::AI::Control::Contract>&, unsigned int const&)@plt>
    0x2019179: add    rsp,0x10
    0x201917d: pop    rbx
    0x201917e: ret
    */
    xp2::unimplemented(0x2019140);
}

// XP2 pending 0x201cd30
xp2::Type<"FAutoArchive"> & Contract::GetAutoArchive() {
    /* XP2 assembly
    0x201cd30: lea    rax,[rdi+0x8]
    0x201cd34: ret
    */
    xp2::unimplemented(0x201cd30);
}

// XP2 pending 0x2021200
void Contract::SubmitContract() {
    /* XP2 assembly
    0x2021200: push   rax
    0x2021201: mov    DWORD PTR [rsp+0x4],0x2
    0x2021209: add    rdi,0xa8
    0x2021210: lea    rsi,[rsp+0x4]
    0x2021215: call   1e0ac20 <FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>::operator=(GameCore::AI::Control::Contract::ContractProgress&&)@plt>
    0x202121a: pop    rax
    0x202121b: ret
    */
    xp2::unimplemented(0x2021200);
}

// XP2 pending 0x2021310
void Contract::MarkContractAccepted() {
    /* XP2 assembly
    0x2021310: push   rax
    0x2021311: mov    DWORD PTR [rsp+0x4],0x3
    0x2021319: add    rdi,0xa8
    0x2021320: lea    rsi,[rsp+0x4]
    0x2021325: call   1e0ac20 <FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>::operator=(GameCore::AI::Control::Contract::ContractProgress&&)@plt>
    0x202132a: pop    rax
    0x202132b: ret
    */
    xp2::unimplemented(0x2021310);
}

// XP2 pending 0x20a8da0
void Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Economic & controller, xp2::Specialization<"GameCore::AI::Economic">) const {
    /* XP2 assembly
    0x20a8da0: ret
    */
    xp2::unimplemented(0x20a8da0);
}

// XP2 pending 0x217a5c0
void Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Religious & controller, xp2::Specialization<"GameCore::AI::Religious">) const {
    /* XP2 assembly
    0x217a5c0: ret
    */
    xp2::unimplemented(0x217a5c0);
}

// XP2 pending 0x26db260
int Contract::TimeEstimate() const {
    /* XP2 assembly
    0x26db260: mov    eax,DWORD PTR [rdi+0x100]
    0x26db266: ret
    */
    xp2::unimplemented(0x26db260);
}

// XP2 pending 0x2702bf0
void Contract::SetTimeLimit(int limit) {
    /* XP2 assembly
    0x2702bf0: push   rax
    0x2702bf1: mov    DWORD PTR [rsp+0x4],esi
    0x2702bf5: add    rdi,0xd8
    0x2702bfc: lea    rsi,[rsp+0x4]
    0x2702c01: call   1f1e720 <void CopyAssignment<int, FAutoVariable<int, GameCore::AI::Control::Contract> >(FAutoVariable<int, GameCore::AI::Control::Contract>&, int const&)@plt>
    0x2702c06: pop    rax
    0x2702c07: ret
    */
    xp2::unimplemented(0x2702bf0);
}

} // namespace xp2::GameCore::AI::Control
