
#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ValidFeatureCollectionBuilder
// XP2 pending 0x2216660
GameCore::Definition::Resource_ValidFeature * GameCore::Definition::Resource_ValidFeatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216660: push   r14
    0x2216662: push   rbx
    0x2216663: push   rax
    0x2216664: mov    r14,rdi
    0x2216667: mov    edi,0x28
    0x221666c: call   1e72570 <operator new(unsigned long)@plt>
    0x2216671: mov    rbx,rax
    0x2216674: xorps  xmm0,xmm0
    0x2216677: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221667b: movaps XMMWORD PTR [rbx],xmm0
    0x221667e: mov    QWORD PTR [rbx+0x20],0x0
    0x2216686: mov    rdi,rbx
    0x2216689: call   1e31700 <GameCore::Definition::Resource_ValidFeature::Resource_ValidFeature()@plt>
    0x221668e: mov    rax,QWORD PTR [r14]
    0x2216691: xor    esi,esi
    0x2216693: mov    rdi,r14
    0x2216696: call   QWORD PTR [rax+0xf8]
    0x221669c: mov    rdi,rbx
    0x221669f: mov    esi,eax
    0x22166a1: call   1f05ee0 <GameCore::Definition::Resource_ValidFeature::SetDatabaseRowId(int)@plt>
    0x22166a6: mov    rax,QWORD PTR [r14]
    0x22166a9: mov    esi,0x1
    0x22166ae: mov    rdi,r14
    0x22166b1: call   QWORD PTR [rax+0xe8]
    0x22166b7: mov    rdi,rbx
    0x22166ba: mov    rsi,rax
    0x22166bd: call   1e7e300 <GameCore::Definition::Resource_ValidFeature::SetFeatureType(char const*)@plt>
    0x22166c2: mov    rax,QWORD PTR [r14]
    0x22166c5: mov    esi,0x2
    0x22166ca: mov    rdi,r14
    0x22166cd: call   QWORD PTR [rax+0xe8]
    0x22166d3: mov    rdi,rbx
    0x22166d6: mov    rsi,rax
    0x22166d9: call   1f234a0 <GameCore::Definition::Resource_ValidFeature::SetResourceType(char const*)@plt>
    0x22166de: mov    rax,rbx
    0x22166e1: add    rsp,0x8
    0x22166e5: pop    rbx
    0x22166e6: pop    r14
    0x22166e8: ret
    0x22166e9: mov    r14,rax
    0x22166ec: mov    rdi,rbx
    0x22166ef: call   1e79f60 <operator delete(void*)@plt>
    0x22166f4: mov    rdi,r14
    0x22166f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2216660";
}
// XP2 pending 0x2216700
const char * GameCore::Definition::Resource_ValidFeatureCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216700: lea    rax,[rip+0xc2a74a]        # 2e40e51 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb231>
    0x2216707: ret
    */
    throw "TODO: reconstruct 0x2216700";
}
// XP2 pending 0x2216710
const char * GameCore::Definition::Resource_ValidFeatureCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216710: lea    rax,[rip+0xc2a766]        # 2e40e7d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb25d>
    0x2216717: ret
    */
    throw "TODO: reconstruct 0x2216710";
}
#endif // XP2 scaffold
