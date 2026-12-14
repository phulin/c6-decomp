
#if 0 // XP2 scaffold
// GameEffects::Effects::TradeRouteCancel
// XP2 pending 0x2436ef0
GameEffects::Effects::TradeRouteCancel::~TradeRouteCancel() {
    /* XP2 assembly
    0x2436ef0: push   rbx
    0x2436ef1: mov    rbx,rdi
    0x2436ef4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436ef9: mov    rdi,rbx
    0x2436efc: pop    rbx
    0x2436efd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436ef0";
}
// XP2 pending 0x25a3b00
GameEffects::Effects::TradeRouteCancel::TradeRouteCancel() {
    /* XP2 assembly
    0x25a3b00: push   rbx
    0x25a3b01: mov    rbx,rdi
    0x25a3b04: call   1fb6310 <GameEffects::Effects::TradeRouteEffect::TradeRouteEffect()@plt>
    0x25a3b09: mov    rax,QWORD PTR [rip+0x156eec8]        # 3b129d8 <vtable for GameEffects::Effects::TradeRouteCancel+0xbd180>
    0x25a3b10: add    rax,0x10
    0x25a3b14: mov    QWORD PTR [rbx],rax
    0x25a3b17: pop    rbx
    0x25a3b18: ret
    */
    throw "TODO: reconstruct 0x25a3b00";
}
// XP2 pending 0x23af610
const char * GameEffects::Effects::TradeRouteCancel::GetTypeName() {
    /* XP2 assembly
    0x23af610: lea    rax,[rip+0xaefff7]        # 2e9f60e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ede>
    0x23af617: ret
    */
    throw "TODO: reconstruct 0x23af610";
}
// XP2 pending 0x23af620
void GameEffects::Effects::TradeRouteCancel::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23af620: ret
    */
    throw "TODO: reconstruct 0x23af620";
}
// XP2 pending 0x23af630
bool GameEffects::Effects::TradeRouteCancel::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23af630: mov    al,0x1
    0x23af632: ret
    */
    throw "TODO: reconstruct 0x23af630";
}
// XP2 pending 0x23af640
bool GameEffects::Effects::TradeRouteCancel::Apply(GameCore::Trade::Route & route) {
    /* XP2 assembly
    0x23af640: push   r15
    0x23af642: push   r14
    0x23af644: push   r12
    0x23af646: push   rbx
    0x23af647: sub    rsp,0x18
    0x23af64b: mov    rbx,rsi
    0x23af64e: call   1fa2840 <GameCore::Trade::Manager::Edit()@plt>
    0x23af653: mov    r14,rax
    0x23af656: lea    r15,[rsp+0x10]
    0x23af65b: mov    rdi,r15
    0x23af65e: mov    rsi,rbx
    0x23af661: call   1e41190 <GameCore::Trade::Route::GetOriginCity() const@plt>
    0x23af666: lea    r12,[rsp+0x8]
    0x23af66b: mov    rdi,r12
    0x23af66e: mov    rsi,rbx
    0x23af671: call   1ec1800 <GameCore::Trade::Route::GetDestinationCity() const@plt>
    0x23af676: mov    rdi,r14
    0x23af679: mov    rsi,r15
    0x23af67c: mov    rdx,r12
    0x23af67f: call   1e241c0 <GameCore::Trade::Manager::CancelRoute(GameCore::Player::CityID, GameCore::Player::CityID)@plt>
    0x23af684: mov    al,0x1
    0x23af686: add    rsp,0x18
    0x23af68a: pop    rbx
    0x23af68b: pop    r12
    0x23af68d: pop    r14
    0x23af68f: pop    r15
    0x23af691: ret
    */
    throw "TODO: reconstruct 0x23af640";
}
// XP2 pending 0x23af6a0
bool GameEffects::Effects::TradeRouteCancel::Remove(GameCore::Trade::Route & route) {
    /* XP2 assembly
    0x23af6a0: mov    al,0x1
    0x23af6a2: ret
    */
    throw "TODO: reconstruct 0x23af6a0";
}
#endif // XP2 scaffold
