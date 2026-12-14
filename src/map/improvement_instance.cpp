
#if 0 // XP2 scaffold
// GameCore::Map::Improvement::Manager
// XP2 pending 0x2a3e8e0
void GameCore::Map::Improvement::Manager::Initialize() {
    /* XP2 assembly
    0x2a3e8e0: push   rax
    0x2a3e8e1: call   1e0d400 <GameCore::Map::Improvement::Manager::GetPropertyValueManager()@plt>
    0x2a3e8e6: lea    rsi,[rip+0x3ebbbd]        # 2e2a4aa <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x28a>
    0x2a3e8ed: mov    rdi,rax
    0x2a3e8f0: pop    rax
    0x2a3e8f1: jmp    1f2c5c0 <Data::VariantManager::RegisterKey(char const*)@plt>
    */
    throw "TODO: reconstruct 0x2a3e8e0";
}
// XP2 pending 0x2a3e900
Data::TypedVariantManager * GameCore::Map::Improvement::Manager::GetPropertyValueManager() {
    /* XP2 assembly
    0x2a3e900: push   rax
    0x2a3e901: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2a3e906: mov    rdi,rax
    0x2a3e909: pop    rax
    0x2a3e90a: jmp    1e72a30 <GameCore::Map::IInstance::GetPropertyValueManager() const@plt>
    */
    throw "TODO: reconstruct 0x2a3e900";
}
#endif // XP2 scaffold
