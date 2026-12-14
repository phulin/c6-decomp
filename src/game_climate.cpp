#include "c6/game_climate.hpp"

#if 0 // XP2 scaffold
// GameCore::Game::Climate::CarbonSequestered
// XP2 pending 0x2975050
AutoVariableString GameCore::Game::Climate::CarbonSequestered::toString() const {
    /* XP2 assembly
    0x2975050: push   r14
    0x2975052: push   rbx
    0x2975053: push   rax
    0x2975054: mov    r14,rsi
    0x2975057: mov    rbx,rdi
    0x297505a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x297505f: mov    esi,0x100
    0x2975064: mov    rdi,rbx
    0x2975067: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x297506c: mov    edx,DWORD PTR [r14]
    0x297506f: mov    ecx,DWORD PTR [r14+0x4]
    0x2975073: lea    rsi,[rip+0x5c1fe2]        # 2f3705c <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x81c>
    0x297507a: xor    eax,eax
    0x297507c: mov    rdi,rbx
    0x297507f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2975084: mov    rax,rbx
    0x2975087: add    rsp,0x8
    0x297508b: pop    rbx
    0x297508c: pop    r14
    0x297508e: ret
    0x297508f: mov    r14,rax
    0x2975092: mov    rdi,rbx
    0x2975095: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x297509a: mov    rdi,r14
    0x297509d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2975050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::NotificationData
// XP2 pending 0x2974d30
GameCore::Game::Climate::NotificationData::NotificationData() {
    /* XP2 assembly
    0x2974d30: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2974d37: xorps  xmm0,xmm0
    0x2974d3a: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2974d3e: ret
    */
    throw "TODO: reconstruct 0x2974d30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::OneOffModel
// XP2 pending 0x2730d90
GameCore::Game::Climate::OneOffModel::~OneOffModel() {
    /* XP2 assembly
    0x2730d90: ret
    */
    throw "TODO: reconstruct 0x2730d90";
}
// XP2 pending 0x2cb74f0
const GameCore::Game::Climate::OneOff * GameCore::Game::Climate::OneOffModel::GetOneOffByID(const GameCore::OneOffID kID) const {
    /* XP2 assembly
    0x2cb74f0: push   r14
    0x2cb74f2: push   rbx
    0x2cb74f3: push   rax
    0x2cb74f4: mov    rbx,rdi
    0x2cb74f7: mov    rax,QWORD PTR [rbx]
    0x2cb74fa: add    rbx,QWORD PTR [rax-0x18]
    0x2cb74fe: mov    r14,rsp
    0x2cb7501: mov    rdi,r14
    0x2cb7504: call   1ece510 <GameCore::OneOffID::OneOffID(GameCore::OneOffID const&)@plt>
    0x2cb7509: mov    rdi,rbx
    0x2cb750c: mov    rsi,r14
    0x2cb750f: call   1faa110 <GameCore::Game::Climate::ClimateData::GetOneOffByID(GameCore::OneOffID) const@plt>
    0x2cb7514: add    rsp,0x8
    0x2cb7518: pop    rbx
    0x2cb7519: pop    r14
    0x2cb751b: ret
    */
    throw "TODO: reconstruct 0x2cb74f0";
}
// XP2 pending 0x2cb7520
uint GameCore::Game::Climate::OneOffModel::GetOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    /* XP2 assembly
    0x2cb7520: mov    rax,QWORD PTR [rdi]
    0x2cb7523: add    rdi,QWORD PTR [rax-0x18]
    0x2cb7527: jmp    1f0ef30 <GameCore::Game::Climate::ClimateData::GetOneOffPlots(GameCore::Game::Climate::OneOff const&, eastl::vector<int, eastl::allocator>&) const@plt>
    */
    throw "TODO: reconstruct 0x2cb7520";
}
// XP2 pending 0x2730d20
GameCore::Game::Climate::OneOffModel::OneOffModel() {
    /* XP2 assembly
    0x2730d20: mov    rax,QWORD PTR [rsi]
    0x2730d23: mov    QWORD PTR [rdi],rax
    0x2730d26: ret
    */
    throw "TODO: reconstruct 0x2730d20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ResourceConsumed
// XP2 pending 0x2730940
GameCore::Game::Climate::ResourceConsumed & GameCore::Game::Climate::ResourceConsumed::operator=(const GameCore::Game::Climate::ResourceConsumed &) {
    /* XP2 assembly
    0x2730940: push   r14
    0x2730942: push   rbx
    0x2730943: push   rax
    0x2730944: mov    rbx,rsi
    0x2730947: mov    r14,rdi
    0x273094a: mov    rax,QWORD PTR [rbx]
    0x273094d: mov    QWORD PTR [r14],rax
    0x2730950: lea    rdi,[r14+0x8]
    0x2730954: lea    rsi,[rbx+0x8]
    0x2730958: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x273095d: lea    rdi,[r14+0xc]
    0x2730961: lea    rsi,[rbx+0xc]
    0x2730965: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x273096a: lea    rdi,[r14+0x10]
    0x273096e: lea    rsi,[rbx+0x10]
    0x2730972: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2730977: lea    rdi,[r14+0x14]
    0x273097b: add    rbx,0x14
    0x273097f: mov    rsi,rbx
    0x2730982: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2730987: mov    rax,r14
    0x273098a: add    rsp,0x8
    0x273098e: pop    rbx
    0x273098f: pop    r14
    0x2730991: ret
    */
    throw "TODO: reconstruct 0x2730940";
}
// XP2 pending 0x273a1a0
GameCore::Game::Climate::ResourceConsumed::ResourceConsumed() {
    /* XP2 assembly
    0x273a1a0: push   rbx
    0x273a1a1: mov    rbx,rdi
    0x273a1a4: lea    rdi,[rbx+0x8]
    0x273a1a8: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x273a1ad: lea    rdi,[rbx+0xc]
    0x273a1b1: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x273a1b6: lea    rdi,[rbx+0x10]
    0x273a1ba: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x273a1bf: add    rbx,0x14
    0x273a1c3: mov    rdi,rbx
    0x273a1c6: pop    rbx
    0x273a1c7: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x273a1a0";
}
// XP2 pending 0x273a300
GameCore::Game::Climate::ResourceConsumed & GameCore::Game::Climate::ResourceConsumed::operator=(GameCore::Game::Climate::ResourceConsumed &&) {
    /* XP2 assembly
    0x273a300: push   r14
    0x273a302: push   rbx
    0x273a303: push   rax
    0x273a304: mov    rbx,rsi
    0x273a307: mov    r14,rdi
    0x273a30a: mov    rax,QWORD PTR [rbx]
    0x273a30d: mov    QWORD PTR [r14],rax
    0x273a310: lea    rdi,[r14+0x8]
    0x273a314: lea    rsi,[rbx+0x8]
    0x273a318: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x273a31d: lea    rdi,[r14+0xc]
    0x273a321: lea    rsi,[rbx+0xc]
    0x273a325: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x273a32a: lea    rdi,[r14+0x10]
    0x273a32e: lea    rsi,[rbx+0x10]
    0x273a332: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x273a337: lea    rdi,[r14+0x14]
    0x273a33b: add    rbx,0x14
    0x273a33f: mov    rsi,rbx
    0x273a342: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x273a347: mov    rax,r14
    0x273a34a: add    rsp,0x8
    0x273a34e: pop    rbx
    0x273a34f: pop    r14
    0x273a351: ret
    */
    throw "TODO: reconstruct 0x273a300";
}
// XP2 pending 0x2974fe0
AutoVariableString GameCore::Game::Climate::ResourceConsumed::toString() const {
    /* XP2 assembly
    0x2974fe0: push   rbp
    0x2974fe1: push   r15
    0x2974fe3: push   r14
    0x2974fe5: push   rbx
    0x2974fe6: push   rax
    0x2974fe7: mov    rbx,rsi
    0x2974fea: mov    r14,rdi
    0x2974fed: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2974ff2: mov    esi,0x100
    0x2974ff7: mov    rdi,r14
    0x2974ffa: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2974fff: mov    r15d,DWORD PTR [rbx]
    0x2975002: mov    ebp,DWORD PTR [rbx+0x4]
    0x2975005: add    rbx,0x8
    0x2975009: mov    rdi,rbx
    0x297500c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2975011: mov    ebx,eax
    0x2975013: lea    rsi,[rip+0x5c2017]        # 2f37031 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x7f1>
    0x297501a: xor    eax,eax
    0x297501c: mov    rdi,r14
    0x297501f: mov    edx,r15d
    0x2975022: mov    ecx,ebp
    0x2975024: mov    r8d,ebx
    0x2975027: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x297502c: mov    rax,r14
    0x297502f: add    rsp,0x8
    0x2975033: pop    rbx
    0x2975034: pop    r14
    0x2975036: pop    r15
    0x2975038: pop    rbp
    0x2975039: ret
    0x297503a: mov    rbx,rax
    0x297503d: mov    rdi,r14
    0x2975040: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2975045: mov    rdi,rbx
    0x2975048: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2974fe0";
}
#endif // XP2 scaffold
