
#if 0 // XP2 scaffold
// GameCore::City::InitializationParameters
// XP2 pending 0x263da80
GameCore::City::InitializationParameters::~InitializationParameters() {
    /* XP2 assembly
    0x263da80: add    rdi,0x10
    0x263da84: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x263da80";
}
// XP2 pending 0x263d980
GameCore::City::InitializationParameters::InitializationParameters() {
    /* XP2 assembly
    0x263d980: push   rbx
    0x263d981: mov    rbx,rdi
    0x263d984: call   1fa3570 <GameCore::City::IInitializationParameters::IInitializationParameters()@plt>
    0x263d989: lea    rdi,[rbx+0x10]
    0x263d98d: lea    rsi,[rip+0x7bf3be]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x263d994: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x263d999: mov    WORD PTR [rbx+0x18],0x0
    0x263d99f: mov    DWORD PTR [rbx+0x1c],0xffffffff
    0x263d9a6: pop    rbx
    0x263d9a7: ret
    */
    throw "TODO: reconstruct 0x263d980";
}
#endif // XP2 scaffold
