
#if 0 // XP2 scaffold
// GameCore::Serializer::DatabaseHashFunction
// XP2 pending 0x2d322d0
GameCore::Serializer::DatabaseHashFunction::~DatabaseHashFunction() {
    /* XP2 assembly
    0x2d322d0: push   rbx
    0x2d322d1: mov    rbx,rdi
    0x2d322d4: call   1e1d4a0 <Database::IDatabaseScalerFunction::~IDatabaseScalerFunction()@plt>
    0x2d322d9: mov    rdi,rbx
    0x2d322dc: pop    rbx
    0x2d322dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d322d0";
}
// XP2 pending 0x2d32220
GameCore::Serializer::DatabaseHashFunction::DatabaseHashFunction() {
    /* XP2 assembly
    0x2d32220: push   rbx
    0x2d32221: mov    rbx,rdi
    0x2d32224: call   1e0a130 <Database::IDatabaseScalerFunction::IDatabaseScalerFunction()@plt>
    0x2d32229: mov    rax,QWORD PTR [rip+0xde9b88]        # 3b1bdb8 <vtable for GameCore::Serializer::DatabaseHashFunction+0x25558>
    0x2d32230: add    rax,0x10
    0x2d32234: mov    QWORD PTR [rbx],rax
    0x2d32237: pop    rbx
    0x2d32238: ret
    */
    throw "TODO: reconstruct 0x2d32220";
}
// XP2 pending 0x2d32240
void GameCore::Serializer::DatabaseHashFunction::Execute(Database::IDatabaseFunctionContext1 * context) {
    /* XP2 assembly
    0x2d32240: push   rbx
    0x2d32241: mov    rbx,rsi
    0x2d32244: mov    rax,QWORD PTR [rbx]
    0x2d32247: mov    rdi,rbx
    0x2d3224a: call   QWORD PTR [rax+0x10]
    0x2d3224d: cmp    eax,0x1
    0x2d32250: jne    2d32289
    0x2d32252: mov    rax,QWORD PTR [rbx]
    0x2d32255: xor    esi,esi
    0x2d32257: mov    rdi,rbx
    0x2d3225a: call   QWORD PTR [rax+0x18]
    0x2d3225d: cmp    eax,0x5
    0x2d32260: je     2d3229d
    0x2d32262: cmp    eax,0x3
    0x2d32265: jne    2d32289
    0x2d32267: mov    rax,QWORD PTR [rbx]
    0x2d3226a: xor    esi,esi
    0x2d3226c: mov    rdi,rbx
    0x2d3226f: call   QWORD PTR [rax+0x20]
    0x2d32272: mov    rdi,rax
    0x2d32275: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d3227a: mov    rcx,QWORD PTR [rbx]
    0x2d3227d: mov    rcx,QWORD PTR [rcx+0x58]
    0x2d32281: mov    rdi,rbx
    0x2d32284: mov    esi,eax
    0x2d32286: pop    rbx
    0x2d32287: jmp    rcx
    0x2d32289: mov    rax,QWORD PTR [rbx]
    0x2d3228c: mov    rax,QWORD PTR [rax+0x48]
    0x2d32290: lea    rsi,[rip+0x255043]        # 2f872da <typeinfo name for GameCore::Reporting::Notification::TechDiscovered+0x9a>
    0x2d32297: mov    rdi,rbx
    0x2d3229a: pop    rbx
    0x2d3229b: jmp    rax
    0x2d3229d: mov    rax,QWORD PTR [rbx]
    0x2d322a0: mov    rdi,rbx
    0x2d322a3: pop    rbx
    0x2d322a4: jmp    QWORD PTR [rax+0x50]
    */
    throw "TODO: reconstruct 0x2d32240";
}
#endif // XP2 scaffold
