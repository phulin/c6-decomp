
#if 0 // XP2 scaffold
// GameCore::Definition::GovernorCollectionBuilder
// XP2 pending 0x21fb540
GameCore::Definition::Governor * GameCore::Definition::GovernorCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fb540: push   r14
    0x21fb542: push   rbx
    0x21fb543: push   rax
    0x21fb544: mov    rbx,rdi
    0x21fb547: mov    edi,0xa0
    0x21fb54c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fb551: mov    r14,rax
    0x21fb554: xorps  xmm0,xmm0
    0x21fb557: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21fb55f: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21fb567: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21fb56c: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21fb571: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21fb576: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fb57b: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fb580: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fb585: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fb58a: movaps XMMWORD PTR [r14],xmm0
    0x21fb58e: mov    rdi,r14
    0x21fb591: call   1ef1db0 <GameCore::Definition::Governor::Governor()@plt>
    0x21fb596: mov    rax,QWORD PTR [rbx]
    0x21fb599: xor    esi,esi
    0x21fb59b: mov    rdi,rbx
    0x21fb59e: call   QWORD PTR [rax+0xf8]
    0x21fb5a4: mov    rdi,r14
    0x21fb5a7: mov    esi,eax
    0x21fb5a9: call   1f26ea0 <GameCore::Definition::Governor::SetDatabaseRowId(int)@plt>
    0x21fb5ae: mov    rax,QWORD PTR [rbx]
    0x21fb5b1: mov    esi,0x1
    0x21fb5b6: mov    rdi,rbx
    0x21fb5b9: call   QWORD PTR [rax+0xf0]
    0x21fb5bf: movzx  esi,al
    0x21fb5c2: mov    rdi,r14
    0x21fb5c5: call   1ebf620 <GameCore::Definition::Governor::SetIsAssignCityState(bool)@plt>
    0x21fb5ca: mov    rax,QWORD PTR [rbx]
    0x21fb5cd: mov    esi,0x2
    0x21fb5d2: mov    rdi,rbx
    0x21fb5d5: call   QWORD PTR [rax+0xe8]
    0x21fb5db: mov    rdi,r14
    0x21fb5de: mov    rsi,rax
    0x21fb5e1: call   1f13710 <GameCore::Definition::Governor::SetDescription(char const*)@plt>
    0x21fb5e6: mov    rax,QWORD PTR [rbx]
    0x21fb5e9: mov    esi,0x3
    0x21fb5ee: mov    rdi,rbx
    0x21fb5f1: call   QWORD PTR [rax+0xe8]
    0x21fb5f7: mov    rdi,r14
    0x21fb5fa: mov    rsi,rax
    0x21fb5fd: call   1f40810 <GameCore::Definition::Governor::SetGovernorType(char const*)@plt>
    0x21fb602: mov    rax,QWORD PTR [rbx]
    0x21fb605: mov    esi,0x4
    0x21fb60a: mov    rdi,rbx
    0x21fb60d: call   QWORD PTR [rax+0xf8]
    0x21fb613: mov    rdi,r14
    0x21fb616: mov    esi,eax
    0x21fb618: call   1e69ff0 <GameCore::Definition::Governor::SetIdentityPressure(int)@plt>
    0x21fb61d: mov    rax,QWORD PTR [rbx]
    0x21fb620: mov    esi,0x5
    0x21fb625: mov    rdi,rbx
    0x21fb628: call   QWORD PTR [rax+0xe8]
    0x21fb62e: mov    rdi,r14
    0x21fb631: mov    rsi,rax
    0x21fb634: call   1fa5b20 <GameCore::Definition::Governor::SetImage(char const*)@plt>
    0x21fb639: mov    rax,QWORD PTR [rbx]
    0x21fb63c: mov    esi,0x6
    0x21fb641: mov    rdi,rbx
    0x21fb644: call   QWORD PTR [rax+0xe8]
    0x21fb64a: mov    rdi,r14
    0x21fb64d: mov    rsi,rax
    0x21fb650: call   1f82a90 <GameCore::Definition::Governor::SetName(char const*)@plt>
    0x21fb655: mov    rax,QWORD PTR [rbx]
    0x21fb658: mov    esi,0x7
    0x21fb65d: mov    rdi,rbx
    0x21fb660: call   QWORD PTR [rax+0xe8]
    0x21fb666: mov    rdi,r14
    0x21fb669: mov    rsi,rax
    0x21fb66c: call   1f5de40 <GameCore::Definition::Governor::SetShortTitle(char const*)@plt>
    0x21fb671: mov    rax,QWORD PTR [rbx]
    0x21fb674: mov    esi,0x8
    0x21fb679: mov    rdi,rbx
    0x21fb67c: call   QWORD PTR [rax+0xe8]
    0x21fb682: mov    rdi,r14
    0x21fb685: mov    rsi,rax
    0x21fb688: call   1f9ba80 <GameCore::Definition::Governor::SetTitle(char const*)@plt>
    0x21fb68d: mov    rax,QWORD PTR [rbx]
    0x21fb690: mov    esi,0x9
    0x21fb695: mov    rdi,rbx
    0x21fb698: call   QWORD PTR [rax+0xd0]
    0x21fb69e: cmp    eax,0x5
    0x21fb6a1: jne    21fb6aa
    0x21fb6a3: xor    esi,esi
    0x21fb6a5: mov    rdi,r14
    0x21fb6a8: jmp    21fb6c1
    0x21fb6aa: mov    rax,QWORD PTR [rbx]
    0x21fb6ad: mov    esi,0x9
    0x21fb6b2: mov    rdi,rbx
    0x21fb6b5: call   QWORD PTR [rax+0xe8]
    0x21fb6bb: mov    rdi,r14
    0x21fb6be: mov    rsi,rax
    0x21fb6c1: call   1fa1ee0 <GameCore::Definition::Governor::SetTraitType(char const*)@plt>
    0x21fb6c6: mov    rax,QWORD PTR [rbx]
    0x21fb6c9: mov    esi,0xa
    0x21fb6ce: mov    rdi,rbx
    0x21fb6d1: call   QWORD PTR [rax+0xf8]
    0x21fb6d7: mov    rdi,r14
    0x21fb6da: mov    esi,eax
    0x21fb6dc: call   1f1a720 <GameCore::Definition::Governor::SetTransitionStrength(int)@plt>
    0x21fb6e1: mov    rax,r14
    0x21fb6e4: add    rsp,0x8
    0x21fb6e8: pop    rbx
    0x21fb6e9: pop    r14
    0x21fb6eb: ret
    0x21fb6ec: mov    rbx,rax
    0x21fb6ef: mov    rdi,r14
    0x21fb6f2: call   1e79f60 <operator delete(void*)@plt>
    0x21fb6f7: mov    rdi,rbx
    0x21fb6fa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fb540";
}
// XP2 pending 0x21fb700
const char * GameCore::Definition::GovernorCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fb700: lea    rax,[rip+0xc40320]        # 2e3ba27 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5e07>
    0x21fb707: ret
    */
    throw "TODO: reconstruct 0x21fb700";
}
// XP2 pending 0x21fb710
const char * GameCore::Definition::GovernorCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fb710: lea    rax,[rip+0xc4032f]        # 2e3ba46 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5e26>
    0x21fb717: ret
    */
    throw "TODO: reconstruct 0x21fb710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionCollectionPropertyBuilder
// XP2 pending 0x2294f00
const char * GameCore::Definition::GovernorPromotionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294f00: lea    rax,[rip+0xbb853d]        # 2e4d444 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17824>
    0x2294f07: ret
    */
    throw "TODO: reconstruct 0x2294f00";
}
// XP2 pending 0x2294fc0
void GameCore::Definition::GovernorPromotionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection) {
    /* XP2 assembly
    0x2294fc0: jmp    1e8b110 <GameCore::Definition::Governor::SetPromotionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>&&)@plt>
    */
    throw "TODO: reconstruct 0x2294fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder
// XP2 pending 0x22952b0
const char * GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22952b0: lea    rax,[rip+0xbb827e]        # 2e4d535 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17915>
    0x22952b7: ret
    */
    throw "TODO: reconstruct 0x22952b0";
}
// XP2 pending 0x2295340
void GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection) {
    /* XP2 assembly
    0x2295340: jmp    1fb2010 <GameCore::Definition::Governor::SetSecretSocietyCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>&&)@plt>
    */
    throw "TODO: reconstruct 0x2295340";
}
#endif // XP2 scaffold
