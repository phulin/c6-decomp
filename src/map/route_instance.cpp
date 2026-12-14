
#if 0 // XP2 scaffold
// GameCore::Map::Route::Instance
// XP2 pending 0x2bcae80
GameCore::Map::Route::Instance::Instance(GameCore::Map::Plot::Instance * pkOwner) {
    /* XP2 assembly
    0x2bcae80: mov    QWORD PTR [rdi],rsi
    0x2bcae83: ret
    */
    throw "TODO: reconstruct 0x2bcae80";
}
// XP2 pending 0x2bcf310
GameCore::Map::Route::Connections GameCore::Map::Route::Instance::GetExplicitConnections() const {
    /* XP2 assembly
    0x2bcf310: push   rbx
    0x2bcf311: mov    rbx,rdi
    0x2bcf314: mov    rdi,rsi
    0x2bcf317: call   1f34d40 <GameCore::Map::Route::Instance::GetProperties() const@plt>
    0x2bcf31c: mov    rcx,QWORD PTR [rax]
    0x2bcf31f: mov    esi,0x4aacad17
    0x2bcf324: mov    rdi,rax
    0x2bcf327: call   QWORD PTR [rcx+0x60]
    0x2bcf32a: test   rax,rax
    0x2bcf32d: je     2bcf344
    0x2bcf32f: mov    rdi,rax
    0x2bcf332: call   1f25c20 <Data::TypedVariant::operator unsigned long() const@plt>
    0x2bcf337: mov    rdi,rbx
    0x2bcf33a: mov    rsi,rax
    0x2bcf33d: call   1ed5ba0 <GameCore::Map::Route::Connections::Connections(unsigned long)@plt>
    0x2bcf342: jmp    2bcf34c
    0x2bcf344: mov    rdi,rbx
    0x2bcf347: call   1ec81f0 <GameCore::Map::Route::Connections::Connections()@plt>
    0x2bcf34c: mov    rax,rbx
    0x2bcf34f: pop    rbx
    0x2bcf350: ret
    */
    throw "TODO: reconstruct 0x2bcf310";
}
// XP2 pending 0x2bcf360
const GameCore::Map::Route::Instance::PropertyMap & GameCore::Map::Route::Instance::GetProperties() const {
    /* XP2 assembly
    0x2bcf360: push   rax
    0x2bcf361: mov    rdi,QWORD PTR [rdi]
    0x2bcf364: mov    rax,QWORD PTR [rdi]
    0x2bcf367: mov    esi,0x3cfaf082
    0x2bcf36c: call   QWORD PTR [rax+0x58]
    0x2bcf36f: pop    rcx
    0x2bcf370: ret
    */
    throw "TODO: reconstruct 0x2bcf360";
}
// XP2 pending 0x2bcf380
GameCore::Map::Route::Instance::PropertyMap & GameCore::Map::Route::Instance::EditProperties() {
    /* XP2 assembly
    0x2bcf380: push   rax
    0x2bcf381: mov    rdi,QWORD PTR [rdi]
    0x2bcf384: mov    rax,QWORD PTR [rdi]
    0x2bcf387: mov    esi,0x3cfaf082
    0x2bcf38c: call   QWORD PTR [rax+0x68]
    0x2bcf38f: pop    rcx
    0x2bcf390: ret
    */
    throw "TODO: reconstruct 0x2bcf380";
}
#endif // XP2 scaffold
