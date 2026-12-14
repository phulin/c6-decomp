
#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaFirstExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> >
// XP2 pending 0x2220860
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaFirstExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & referencedDefinitions) {
    /* XP2 assembly
    0x2220860: push   rbp
    0x2220861: push   r15
    0x2220863: push   r14
    0x2220865: push   r13
    0x2220867: push   r12
    0x2220869: push   rbx
    0x222086a: sub    rsp,0x18
    0x222086e: mov    r14,rdx
    0x2220871: mov    r12,rsi
    0x2220874: mov    rbx,rdi
    0x2220877: mov    rax,QWORD PTR [rbx]
    0x222087a: mov    r15,QWORD PTR [rax+0x18]
    0x222087e: call   1e615b0 <GameCore::Definition::AgendaFirstExclusionsPropertyBuilder::GetPropertySql()@plt>
    0x2220883: mov    edx,0xffffffff
    0x2220888: mov    rdi,rbx
    0x222088b: mov    rsi,rax
    0x222088e: call   r15
    0x2220891: mov    rbx,rax
    0x2220894: test   rbx,rbx
    0x2220897: je     2220958
    0x222089d: mov    rdi,r12
    0x22208a0: call   1ee2040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::begin()@plt>
    0x22208a5: mov    r15,rax
    0x22208a8: mov    rdi,r12
    0x22208ab: call   1ed80f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::end()@plt>
    0x22208b0: mov    r12,rax
    0x22208b3: cmp    r15,r12
    0x22208b6: je     2220950
    0x22208bc: mov    r13,rsp
    0x22208bf: mov    rdi,r13
    0x22208c2: call   1f2ca00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::DefinitionReferenceCollection()@plt>
    0x22208c7: mov    rax,QWORD PTR [rbx]
    0x22208ca: mov    rbp,QWORD PTR [rax+0x68]
    0x22208ce: mov    rdi,QWORD PTR [r15]
    0x22208d1: call   1e5c1c0 <GameCore::Definition::Agenda::GetDatabaseRowId() const@plt>
    0x22208d6: mov    esi,0x1
    0x22208db: mov    rdi,rbx
    0x22208de: mov    edx,eax
    0x22208e0: call   rbp
    0x22208e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22208f0: mov    rax,QWORD PTR [rbx]
    0x22208f3: mov    rdi,rbx
    0x22208f6: call   QWORD PTR [rax+0x20]
    0x22208f9: test   al,al
    0x22208fb: je     2220927
    0x22208fd: mov    rax,QWORD PTR [rbx]
    0x2220900: xor    esi,esi
    0x2220902: mov    rdi,rbx
    0x2220905: call   QWORD PTR [rax+0xf8]
    0x222090b: mov    rdi,r14
    0x222090e: mov    esi,eax
    0x2220910: call   1ecbf80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::AtRow(int) const@plt>
    0x2220915: test   rax,rax
    0x2220918: je     22208f0
    0x222091a: mov    rdi,r13
    0x222091d: mov    rsi,rax
    0x2220920: call   1f92150 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::push_back(GameCore::Definition::Agenda const*)@plt>
    0x2220925: jmp    22208f0
    0x2220927: mov    rdi,QWORD PTR [r15]
    0x222092a: mov    rsi,r13
    0x222092d: call   1e87c40 <GameCore::Definition::AgendaFirstExclusionsPropertyBuilder::AssignProperty(GameCore::Definition::Agenda*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    0x2220932: mov    rax,QWORD PTR [rbx]
    0x2220935: mov    rdi,rbx
    0x2220938: call   QWORD PTR [rax+0x38]
    0x222093b: mov    rdi,r13
    0x222093e: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x2220943: add    r15,0x8
    0x2220947: cmp    r15,r12
    0x222094a: jne    22208bf
    0x2220950: mov    rdi,rbx
    0x2220953: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220958: add    rsp,0x18
    0x222095c: pop    rbx
    0x222095d: pop    r12
    0x222095f: pop    r13
    0x2220961: pop    r14
    0x2220963: pop    r15
    0x2220965: pop    rbp
    0x2220966: ret
    0x2220967: jmp    222096d
    0x2220969: jmp    222096d
    0x222096b: jmp    222096d
    0x222096d: mov    r14,rax
    0x2220970: mov    rdi,rsp
    0x2220973: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x2220978: mov    rdi,rbx
    0x222097b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220980: mov    rdi,r14
    0x2220983: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2220860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaSecondExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> >
// XP2 pending 0x2220ac0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaSecondExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & referencedDefinitions) {
    /* XP2 assembly
    0x2220ac0: push   rbp
    0x2220ac1: push   r15
    0x2220ac3: push   r14
    0x2220ac5: push   r13
    0x2220ac7: push   r12
    0x2220ac9: push   rbx
    0x2220aca: sub    rsp,0x18
    0x2220ace: mov    r14,rdx
    0x2220ad1: mov    r12,rsi
    0x2220ad4: mov    rbx,rdi
    0x2220ad7: mov    rax,QWORD PTR [rbx]
    0x2220ada: mov    r15,QWORD PTR [rax+0x18]
    0x2220ade: call   1f2f540 <GameCore::Definition::AgendaSecondExclusionsPropertyBuilder::GetPropertySql()@plt>
    0x2220ae3: mov    edx,0xffffffff
    0x2220ae8: mov    rdi,rbx
    0x2220aeb: mov    rsi,rax
    0x2220aee: call   r15
    0x2220af1: mov    rbx,rax
    0x2220af4: test   rbx,rbx
    0x2220af7: je     2220bb8
    0x2220afd: mov    rdi,r12
    0x2220b00: call   1ee2040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::begin()@plt>
    0x2220b05: mov    r15,rax
    0x2220b08: mov    rdi,r12
    0x2220b0b: call   1ed80f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::end()@plt>
    0x2220b10: mov    r12,rax
    0x2220b13: cmp    r15,r12
    0x2220b16: je     2220bb0
    0x2220b1c: mov    r13,rsp
    0x2220b1f: mov    rdi,r13
    0x2220b22: call   1f2ca00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::DefinitionReferenceCollection()@plt>
    0x2220b27: mov    rax,QWORD PTR [rbx]
    0x2220b2a: mov    rbp,QWORD PTR [rax+0x68]
    0x2220b2e: mov    rdi,QWORD PTR [r15]
    0x2220b31: call   1e5c1c0 <GameCore::Definition::Agenda::GetDatabaseRowId() const@plt>
    0x2220b36: mov    esi,0x1
    0x2220b3b: mov    rdi,rbx
    0x2220b3e: mov    edx,eax
    0x2220b40: call   rbp
    0x2220b42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2220b50: mov    rax,QWORD PTR [rbx]
    0x2220b53: mov    rdi,rbx
    0x2220b56: call   QWORD PTR [rax+0x20]
    0x2220b59: test   al,al
    0x2220b5b: je     2220b87
    0x2220b5d: mov    rax,QWORD PTR [rbx]
    0x2220b60: xor    esi,esi
    0x2220b62: mov    rdi,rbx
    0x2220b65: call   QWORD PTR [rax+0xf8]
    0x2220b6b: mov    rdi,r14
    0x2220b6e: mov    esi,eax
    0x2220b70: call   1ecbf80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::AtRow(int) const@plt>
    0x2220b75: test   rax,rax
    0x2220b78: je     2220b50
    0x2220b7a: mov    rdi,r13
    0x2220b7d: mov    rsi,rax
    0x2220b80: call   1f92150 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::push_back(GameCore::Definition::Agenda const*)@plt>
    0x2220b85: jmp    2220b50
    0x2220b87: mov    rdi,QWORD PTR [r15]
    0x2220b8a: mov    rsi,r13
    0x2220b8d: call   1f39a80 <GameCore::Definition::AgendaSecondExclusionsPropertyBuilder::AssignProperty(GameCore::Definition::Agenda*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    0x2220b92: mov    rax,QWORD PTR [rbx]
    0x2220b95: mov    rdi,rbx
    0x2220b98: call   QWORD PTR [rax+0x38]
    0x2220b9b: mov    rdi,r13
    0x2220b9e: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x2220ba3: add    r15,0x8
    0x2220ba7: cmp    r15,r12
    0x2220baa: jne    2220b1f
    0x2220bb0: mov    rdi,rbx
    0x2220bb3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220bb8: add    rsp,0x18
    0x2220bbc: pop    rbx
    0x2220bbd: pop    r12
    0x2220bbf: pop    r13
    0x2220bc1: pop    r14
    0x2220bc3: pop    r15
    0x2220bc5: pop    rbp
    0x2220bc6: ret
    0x2220bc7: jmp    2220bcd
    0x2220bc9: jmp    2220bcd
    0x2220bcb: jmp    2220bcd
    0x2220bcd: mov    r14,rax
    0x2220bd0: mov    rdi,rsp
    0x2220bd3: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x2220bd8: mov    rdi,rbx
    0x2220bdb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220be0: mov    rdi,r14
    0x2220be3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2220ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaTagRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> >
// XP2 pending 0x2221000
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaTagRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & referencedDefinitions) {
    /* XP2 assembly
    0x2221000: push   rbp
    0x2221001: push   r15
    0x2221003: push   r14
    0x2221005: push   r13
    0x2221007: push   r12
    0x2221009: push   rbx
    0x222100a: sub    rsp,0x18
    0x222100e: mov    r14,rdx
    0x2221011: mov    r12,rsi
    0x2221014: mov    rbx,rdi
    0x2221017: mov    rax,QWORD PTR [rbx]
    0x222101a: mov    r15,QWORD PTR [rax+0x18]
    0x222101e: call   1ec88b0 <GameCore::Definition::AgendaTagRandomAgendaCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2221023: mov    edx,0xffffffff
    0x2221028: mov    rdi,rbx
    0x222102b: mov    rsi,rax
    0x222102e: call   r15
    0x2221031: mov    rbx,rax
    0x2221034: test   rbx,rbx
    0x2221037: je     22210f8
    0x222103d: mov    rdi,r12
    0x2221040: call   1f8f2d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::begin()@plt>
    0x2221045: mov    r15,rax
    0x2221048: mov    rdi,r12
    0x222104b: call   1f73610 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::end()@plt>
    0x2221050: mov    r12,rax
    0x2221053: cmp    r15,r12
    0x2221056: je     22210f0
    0x222105c: mov    r13,rsp
    0x222105f: mov    rdi,r13
    0x2221062: call   1f2ca00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::DefinitionReferenceCollection()@plt>
    0x2221067: mov    rax,QWORD PTR [rbx]
    0x222106a: mov    rbp,QWORD PTR [rax+0x68]
    0x222106e: mov    rdi,QWORD PTR [r15]
    0x2221071: call   1eb58e0 <GameCore::Definition::AgendaTag::GetDatabaseRowId() const@plt>
    0x2221076: mov    esi,0x1
    0x222107b: mov    rdi,rbx
    0x222107e: mov    edx,eax
    0x2221080: call   rbp
    0x2221082: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2221090: mov    rax,QWORD PTR [rbx]
    0x2221093: mov    rdi,rbx
    0x2221096: call   QWORD PTR [rax+0x20]
    0x2221099: test   al,al
    0x222109b: je     22210c7
    0x222109d: mov    rax,QWORD PTR [rbx]
    0x22210a0: xor    esi,esi
    0x22210a2: mov    rdi,rbx
    0x22210a5: call   QWORD PTR [rax+0xf8]
    0x22210ab: mov    rdi,r14
    0x22210ae: mov    esi,eax
    0x22210b0: call   1ecbf80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::AtRow(int) const@plt>
    0x22210b5: test   rax,rax
    0x22210b8: je     2221090
    0x22210ba: mov    rdi,r13
    0x22210bd: mov    rsi,rax
    0x22210c0: call   1f92150 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::push_back(GameCore::Definition::Agenda const*)@plt>
    0x22210c5: jmp    2221090
    0x22210c7: mov    rdi,QWORD PTR [r15]
    0x22210ca: mov    rsi,r13
    0x22210cd: call   1e9c390 <GameCore::Definition::AgendaTagRandomAgendaCollectionPropertyBuilder::AssignProperty(GameCore::Definition::AgendaTag*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    0x22210d2: mov    rax,QWORD PTR [rbx]
    0x22210d5: mov    rdi,rbx
    0x22210d8: call   QWORD PTR [rax+0x38]
    0x22210db: mov    rdi,r13
    0x22210de: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x22210e3: add    r15,0x8
    0x22210e7: cmp    r15,r12
    0x22210ea: jne    222105f
    0x22210f0: mov    rdi,rbx
    0x22210f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22210f8: add    rsp,0x18
    0x22210fc: pop    rbx
    0x22210fd: pop    r12
    0x22210ff: pop    r13
    0x2221101: pop    r14
    0x2221103: pop    r15
    0x2221105: pop    rbp
    0x2221106: ret
    0x2221107: jmp    222110d
    0x2221109: jmp    222110d
    0x222110b: jmp    222110d
    0x222110d: mov    r14,rax
    0x2221110: mov    rdi,rsp
    0x2221113: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x2221118: mov    rdi,rbx
    0x222111b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2221120: mov    rdi,r14
    0x2221123: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2221000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AllianceActionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction> >
// XP2 pending 0x2221900
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AllianceActionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & referencedDefinitions) {
    /* XP2 assembly
    0x2221900: push   rbp
    0x2221901: push   r15
    0x2221903: push   r14
    0x2221905: push   r13
    0x2221907: push   r12
    0x2221909: push   rbx
    0x222190a: sub    rsp,0x18
    0x222190e: mov    r14,rdx
    0x2221911: mov    r12,rsi
    0x2221914: mov    rbx,rdi
    0x2221917: mov    rax,QWORD PTR [rbx]
    0x222191a: mov    r15,QWORD PTR [rax+0x18]
    0x222191e: call   1fa1c60 <GameCore::Definition::AllianceActionCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2221923: mov    edx,0xffffffff
    0x2221928: mov    rdi,rbx
    0x222192b: mov    rsi,rax
    0x222192e: call   r15
    0x2221931: mov    rbx,rax
    0x2221934: test   rbx,rbx
    0x2221937: je     22219f8
    0x222193d: mov    rdi,r12
    0x2221940: call   1e82d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::begin()@plt>
    0x2221945: mov    r15,rax
    0x2221948: mov    rdi,r12
    0x222194b: call   1f8bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::end()@plt>
    0x2221950: mov    r12,rax
    0x2221953: cmp    r15,r12
    0x2221956: je     22219f0
    0x222195c: mov    r13,rsp
    0x222195f: mov    rdi,r13
    0x2221962: call   1efd3d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::DefinitionReferenceCollection()@plt>
    0x2221967: mov    rax,QWORD PTR [rbx]
    0x222196a: mov    rbp,QWORD PTR [rax+0x68]
    0x222196e: mov    rdi,QWORD PTR [r15]
    0x2221971: call   1f4ace0 <GameCore::Definition::Alliance::GetDatabaseRowId() const@plt>
    0x2221976: mov    esi,0x1
    0x222197b: mov    rdi,rbx
    0x222197e: mov    edx,eax
    0x2221980: call   rbp
    0x2221982: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2221990: mov    rax,QWORD PTR [rbx]
    0x2221993: mov    rdi,rbx
    0x2221996: call   QWORD PTR [rax+0x20]
    0x2221999: test   al,al
    0x222199b: je     22219c7
    0x222199d: mov    rax,QWORD PTR [rbx]
    0x22219a0: xor    esi,esi
    0x22219a2: mov    rdi,rbx
    0x22219a5: call   QWORD PTR [rax+0xf8]
    0x22219ab: mov    rdi,r14
    0x22219ae: mov    esi,eax
    0x22219b0: call   1f07c80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::AtRow(int) const@plt>
    0x22219b5: test   rax,rax
    0x22219b8: je     2221990
    0x22219ba: mov    rdi,r13
    0x22219bd: mov    rsi,rax
    0x22219c0: call   1e91b00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::push_back(GameCore::Definition::DiplomaticAction const*)@plt>
    0x22219c5: jmp    2221990
    0x22219c7: mov    rdi,QWORD PTR [r15]
    0x22219ca: mov    rsi,r13
    0x22219cd: call   1e20370 <GameCore::Definition::AllianceActionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Alliance*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>&&)@plt>
    0x22219d2: mov    rax,QWORD PTR [rbx]
    0x22219d5: mov    rdi,rbx
    0x22219d8: call   QWORD PTR [rax+0x38]
    0x22219db: mov    rdi,r13
    0x22219de: call   1eb82e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::~DefinitionReferenceCollection()@plt>
    0x22219e3: add    r15,0x8
    0x22219e7: cmp    r15,r12
    0x22219ea: jne    222195f
    0x22219f0: mov    rdi,rbx
    0x22219f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22219f8: add    rsp,0x18
    0x22219fc: pop    rbx
    0x22219fd: pop    r12
    0x22219ff: pop    r13
    0x2221a01: pop    r14
    0x2221a03: pop    r15
    0x2221a05: pop    rbp
    0x2221a06: ret
    0x2221a07: jmp    2221a0d
    0x2221a09: jmp    2221a0d
    0x2221a0b: jmp    2221a0d
    0x2221a0d: mov    r14,rax
    0x2221a10: mov    rdi,rsp
    0x2221a13: call   1eb82e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::~DefinitionReferenceCollection()@plt>
    0x2221a18: mov    rdi,rbx
    0x2221a1b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2221a20: mov    rdi,r14
    0x2221a23: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2221900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeAttackCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce> >
// XP2 pending 0x2222180
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeAttackCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> & referencedDefinitions) {
    /* XP2 assembly
    0x2222180: push   rbp
    0x2222181: push   r15
    0x2222183: push   r14
    0x2222185: push   r13
    0x2222187: push   r12
    0x2222189: push   rbx
    0x222218a: sub    rsp,0x18
    0x222218e: mov    r14,rdx
    0x2222191: mov    r12,rsi
    0x2222194: mov    rbx,rdi
    0x2222197: mov    rax,QWORD PTR [rbx]
    0x222219a: mov    r15,QWORD PTR [rax+0x18]
    0x222219e: call   1ebfd30 <GameCore::Definition::BarbarianTribeAttackCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22221a3: mov    edx,0xffffffff
    0x22221a8: mov    rdi,rbx
    0x22221ab: mov    rsi,rax
    0x22221ae: call   r15
    0x22221b1: mov    rbx,rax
    0x22221b4: test   rbx,rbx
    0x22221b7: je     2222278
    0x22221bd: mov    rdi,r12
    0x22221c0: call   1eed650 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::begin()@plt>
    0x22221c5: mov    r15,rax
    0x22221c8: mov    rdi,r12
    0x22221cb: call   1e92c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::end()@plt>
    0x22221d0: mov    r12,rax
    0x22221d3: cmp    r15,r12
    0x22221d6: je     2222270
    0x22221dc: mov    r13,rsp
    0x22221df: mov    rdi,r13
    0x22221e2: call   1eb5fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::DefinitionReferenceCollection()@plt>
    0x22221e7: mov    rax,QWORD PTR [rbx]
    0x22221ea: mov    rbp,QWORD PTR [rax+0x68]
    0x22221ee: mov    rdi,QWORD PTR [r15]
    0x22221f1: call   1f771c0 <GameCore::Definition::BarbarianTribe::GetDatabaseRowId() const@plt>
    0x22221f6: mov    esi,0x1
    0x22221fb: mov    rdi,rbx
    0x22221fe: mov    edx,eax
    0x2222200: call   rbp
    0x2222202: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2222210: mov    rax,QWORD PTR [rbx]
    0x2222213: mov    rdi,rbx
    0x2222216: call   QWORD PTR [rax+0x20]
    0x2222219: test   al,al
    0x222221b: je     2222247
    0x222221d: mov    rax,QWORD PTR [rbx]
    0x2222220: xor    esi,esi
    0x2222222: mov    rdi,rbx
    0x2222225: call   QWORD PTR [rax+0xf8]
    0x222222b: mov    rdi,r14
    0x222222e: mov    esi,eax
    0x2222230: call   1fb7ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::AtRow(int) const@plt>
    0x2222235: test   rax,rax
    0x2222238: je     2222210
    0x222223a: mov    rdi,r13
    0x222223d: mov    rsi,rax
    0x2222240: call   1fb86f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::push_back(GameCore::Definition::BarbarianAttackForce const*)@plt>
    0x2222245: jmp    2222210
    0x2222247: mov    rdi,QWORD PTR [r15]
    0x222224a: mov    rsi,r13
    0x222224d: call   1e76830 <GameCore::Definition::BarbarianTribeAttackCollectionPropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>&&)@plt>
    0x2222252: mov    rax,QWORD PTR [rbx]
    0x2222255: mov    rdi,rbx
    0x2222258: call   QWORD PTR [rax+0x38]
    0x222225b: mov    rdi,r13
    0x222225e: call   1f4f480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::~DefinitionReferenceCollection()@plt>
    0x2222263: add    r15,0x8
    0x2222267: cmp    r15,r12
    0x222226a: jne    22221df
    0x2222270: mov    rdi,rbx
    0x2222273: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2222278: add    rsp,0x18
    0x222227c: pop    rbx
    0x222227d: pop    r12
    0x222227f: pop    r13
    0x2222281: pop    r14
    0x2222283: pop    r15
    0x2222285: pop    rbp
    0x2222286: ret
    0x2222287: jmp    222228d
    0x2222289: jmp    222228d
    0x222228b: jmp    222228d
    0x222228d: mov    r14,rax
    0x2222290: mov    rdi,rsp
    0x2222293: call   1f4f480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::~DefinitionReferenceCollection()@plt>
    0x2222298: mov    rdi,rbx
    0x222229b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22222a0: mov    rdi,r14
    0x22222a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2222180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeNameAttackCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce> >
// XP2 pending 0x22226e0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeNameAttackCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> & referencedDefinitions) {
    /* XP2 assembly
    0x22226e0: push   rbp
    0x22226e1: push   r15
    0x22226e3: push   r14
    0x22226e5: push   r13
    0x22226e7: push   r12
    0x22226e9: push   rbx
    0x22226ea: sub    rsp,0x18
    0x22226ee: mov    r14,rdx
    0x22226f1: mov    r12,rsi
    0x22226f4: mov    rbx,rdi
    0x22226f7: mov    rax,QWORD PTR [rbx]
    0x22226fa: mov    r15,QWORD PTR [rax+0x18]
    0x22226fe: call   1e65f20 <GameCore::Definition::BarbarianTribeNameAttackCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2222703: mov    edx,0xffffffff
    0x2222708: mov    rdi,rbx
    0x222270b: mov    rsi,rax
    0x222270e: call   r15
    0x2222711: mov    rbx,rax
    0x2222714: test   rbx,rbx
    0x2222717: je     22227d8
    0x222271d: mov    rdi,r12
    0x2222720: call   1e4f0e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::begin()@plt>
    0x2222725: mov    r15,rax
    0x2222728: mov    rdi,r12
    0x222272b: call   1fb5370 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::end()@plt>
    0x2222730: mov    r12,rax
    0x2222733: cmp    r15,r12
    0x2222736: je     22227d0
    0x222273c: mov    r13,rsp
    0x222273f: mov    rdi,r13
    0x2222742: call   1eb5fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::DefinitionReferenceCollection()@plt>
    0x2222747: mov    rax,QWORD PTR [rbx]
    0x222274a: mov    rbp,QWORD PTR [rax+0x68]
    0x222274e: mov    rdi,QWORD PTR [r15]
    0x2222751: call   1f04fd0 <GameCore::Definition::BarbarianTribeName::GetDatabaseRowId() const@plt>
    0x2222756: mov    esi,0x1
    0x222275b: mov    rdi,rbx
    0x222275e: mov    edx,eax
    0x2222760: call   rbp
    0x2222762: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2222770: mov    rax,QWORD PTR [rbx]
    0x2222773: mov    rdi,rbx
    0x2222776: call   QWORD PTR [rax+0x20]
    0x2222779: test   al,al
    0x222277b: je     22227a7
    0x222277d: mov    rax,QWORD PTR [rbx]
    0x2222780: xor    esi,esi
    0x2222782: mov    rdi,rbx
    0x2222785: call   QWORD PTR [rax+0xf8]
    0x222278b: mov    rdi,r14
    0x222278e: mov    esi,eax
    0x2222790: call   1fb7ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::AtRow(int) const@plt>
    0x2222795: test   rax,rax
    0x2222798: je     2222770
    0x222279a: mov    rdi,r13
    0x222279d: mov    rsi,rax
    0x22227a0: call   1fb86f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::push_back(GameCore::Definition::BarbarianAttackForce const*)@plt>
    0x22227a5: jmp    2222770
    0x22227a7: mov    rdi,QWORD PTR [r15]
    0x22227aa: mov    rsi,r13
    0x22227ad: call   1fa1a60 <GameCore::Definition::BarbarianTribeNameAttackCollectionPropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribeName*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>&&)@plt>
    0x22227b2: mov    rax,QWORD PTR [rbx]
    0x22227b5: mov    rdi,rbx
    0x22227b8: call   QWORD PTR [rax+0x38]
    0x22227bb: mov    rdi,r13
    0x22227be: call   1f4f480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::~DefinitionReferenceCollection()@plt>
    0x22227c3: add    r15,0x8
    0x22227c7: cmp    r15,r12
    0x22227ca: jne    222273f
    0x22227d0: mov    rdi,rbx
    0x22227d3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22227d8: add    rsp,0x18
    0x22227dc: pop    rbx
    0x22227dd: pop    r12
    0x22227df: pop    r13
    0x22227e1: pop    r14
    0x22227e3: pop    r15
    0x22227e5: pop    rbp
    0x22227e6: ret
    0x22227e7: jmp    22227ed
    0x22227e9: jmp    22227ed
    0x22227eb: jmp    22227ed
    0x22227ed: mov    r14,rax
    0x22227f0: mov    rdi,rsp
    0x22227f3: call   1f4f480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::~DefinitionReferenceCollection()@plt>
    0x22227f8: mov    rdi,rbx
    0x22227fb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2222800: mov    rdi,r14
    0x2222803: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22226e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName> >
// XP2 pending 0x22223b0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> & referencedDefinitions) {
    /* XP2 assembly
    0x22223b0: push   rbp
    0x22223b1: push   r15
    0x22223b3: push   r14
    0x22223b5: push   r13
    0x22223b7: push   r12
    0x22223b9: push   rbx
    0x22223ba: sub    rsp,0x18
    0x22223be: mov    r14,rdx
    0x22223c1: mov    r12,rsi
    0x22223c4: mov    rbx,rdi
    0x22223c7: mov    rax,QWORD PTR [rbx]
    0x22223ca: mov    r15,QWORD PTR [rax+0x18]
    0x22223ce: call   1fb0530 <GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder::GetPropertySql()@plt>
    0x22223d3: mov    edx,0xffffffff
    0x22223d8: mov    rdi,rbx
    0x22223db: mov    rsi,rax
    0x22223de: call   r15
    0x22223e1: mov    rbx,rax
    0x22223e4: test   rbx,rbx
    0x22223e7: je     22224a8
    0x22223ed: mov    rdi,r12
    0x22223f0: call   1eed650 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::begin()@plt>
    0x22223f5: mov    r15,rax
    0x22223f8: mov    rdi,r12
    0x22223fb: call   1e92c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::end()@plt>
    0x2222400: mov    r12,rax
    0x2222403: cmp    r15,r12
    0x2222406: je     22224a0
    0x222240c: mov    r13,rsp
    0x222240f: mov    rdi,r13
    0x2222412: call   1e6c470 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::DefinitionReferenceCollection()@plt>
    0x2222417: mov    rax,QWORD PTR [rbx]
    0x222241a: mov    rbp,QWORD PTR [rax+0x68]
    0x222241e: mov    rdi,QWORD PTR [r15]
    0x2222421: call   1f771c0 <GameCore::Definition::BarbarianTribe::GetDatabaseRowId() const@plt>
    0x2222426: mov    esi,0x1
    0x222242b: mov    rdi,rbx
    0x222242e: mov    edx,eax
    0x2222430: call   rbp
    0x2222432: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2222440: mov    rax,QWORD PTR [rbx]
    0x2222443: mov    rdi,rbx
    0x2222446: call   QWORD PTR [rax+0x20]
    0x2222449: test   al,al
    0x222244b: je     2222477
    0x222244d: mov    rax,QWORD PTR [rbx]
    0x2222450: xor    esi,esi
    0x2222452: mov    rdi,rbx
    0x2222455: call   QWORD PTR [rax+0xf8]
    0x222245b: mov    rdi,r14
    0x222245e: mov    esi,eax
    0x2222460: call   1f85bc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::AtRow(int) const@plt>
    0x2222465: test   rax,rax
    0x2222468: je     2222440
    0x222246a: mov    rdi,r13
    0x222246d: mov    rsi,rax
    0x2222470: call   1e23a30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::push_back(GameCore::Definition::BarbarianTribeName const*)@plt>
    0x2222475: jmp    2222440
    0x2222477: mov    rdi,QWORD PTR [r15]
    0x222247a: mov    rsi,r13
    0x222247d: call   1e9a520 <GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>&&)@plt>
    0x2222482: mov    rax,QWORD PTR [rbx]
    0x2222485: mov    rdi,rbx
    0x2222488: call   QWORD PTR [rax+0x38]
    0x222248b: mov    rdi,r13
    0x222248e: call   1fa1cc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::~DefinitionReferenceCollection()@plt>
    0x2222493: add    r15,0x8
    0x2222497: cmp    r15,r12
    0x222249a: jne    222240f
    0x22224a0: mov    rdi,rbx
    0x22224a3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22224a8: add    rsp,0x18
    0x22224ac: pop    rbx
    0x22224ad: pop    r12
    0x22224af: pop    r13
    0x22224b1: pop    r14
    0x22224b3: pop    r15
    0x22224b5: pop    rbp
    0x22224b6: ret
    0x22224b7: jmp    22224bd
    0x22224b9: jmp    22224bd
    0x22224bb: jmp    22224bd
    0x22224bd: mov    r14,rax
    0x22224c0: mov    rdi,rsp
    0x22224c3: call   1fa1cc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::~DefinitionReferenceCollection()@plt>
    0x22224c8: mov    rdi,rbx
    0x22224cb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22224d0: mov    rdi,r14
    0x22224d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22223b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingCitizenYieldChangesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange> >
// XP2 pending 0x2224f70
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingCitizenYieldChangesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x2224f70: push   rbp
    0x2224f71: push   r15
    0x2224f73: push   r14
    0x2224f75: push   r13
    0x2224f77: push   r12
    0x2224f79: push   rbx
    0x2224f7a: sub    rsp,0x18
    0x2224f7e: mov    r14,rdx
    0x2224f81: mov    r12,rsi
    0x2224f84: mov    rbx,rdi
    0x2224f87: mov    rax,QWORD PTR [rbx]
    0x2224f8a: mov    r15,QWORD PTR [rax+0x18]
    0x2224f8e: call   1f9a100 <GameCore::Definition::BuildingCitizenYieldChangesReferencePropertyBuilder::GetPropertySql()@plt>
    0x2224f93: mov    edx,0xffffffff
    0x2224f98: mov    rdi,rbx
    0x2224f9b: mov    rsi,rax
    0x2224f9e: call   r15
    0x2224fa1: mov    rbx,rax
    0x2224fa4: test   rbx,rbx
    0x2224fa7: je     2225068
    0x2224fad: mov    rdi,r12
    0x2224fb0: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2224fb5: mov    r15,rax
    0x2224fb8: mov    rdi,r12
    0x2224fbb: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2224fc0: mov    r12,rax
    0x2224fc3: cmp    r15,r12
    0x2224fc6: je     2225060
    0x2224fcc: mov    r13,rsp
    0x2224fcf: mov    rdi,r13
    0x2224fd2: call   1fb72e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::DefinitionReferenceCollection()@plt>
    0x2224fd7: mov    rax,QWORD PTR [rbx]
    0x2224fda: mov    rbp,QWORD PTR [rax+0x68]
    0x2224fde: mov    rdi,QWORD PTR [r15]
    0x2224fe1: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2224fe6: mov    esi,0x1
    0x2224feb: mov    rdi,rbx
    0x2224fee: mov    edx,eax
    0x2224ff0: call   rbp
    0x2224ff2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2225000: mov    rax,QWORD PTR [rbx]
    0x2225003: mov    rdi,rbx
    0x2225006: call   QWORD PTR [rax+0x20]
    0x2225009: test   al,al
    0x222500b: je     2225037
    0x222500d: mov    rax,QWORD PTR [rbx]
    0x2225010: xor    esi,esi
    0x2225012: mov    rdi,rbx
    0x2225015: call   QWORD PTR [rax+0xf8]
    0x222501b: mov    rdi,r14
    0x222501e: mov    esi,eax
    0x2225020: call   1ecf470 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>::AtRow(int) const@plt>
    0x2225025: test   rax,rax
    0x2225028: je     2225000
    0x222502a: mov    rdi,r13
    0x222502d: mov    rsi,rax
    0x2225030: call   1e795c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::push_back(GameCore::Definition::Building_CitizenYieldChange const*)@plt>
    0x2225035: jmp    2225000
    0x2225037: mov    rdi,QWORD PTR [r15]
    0x222503a: mov    rsi,r13
    0x222503d: call   1e16b30 <GameCore::Definition::BuildingCitizenYieldChangesReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>&&)@plt>
    0x2225042: mov    rax,QWORD PTR [rbx]
    0x2225045: mov    rdi,rbx
    0x2225048: call   QWORD PTR [rax+0x38]
    0x222504b: mov    rdi,r13
    0x222504e: call   1f00f30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::~DefinitionReferenceCollection()@plt>
    0x2225053: add    r15,0x8
    0x2225057: cmp    r15,r12
    0x222505a: jne    2224fcf
    0x2225060: mov    rdi,rbx
    0x2225063: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225068: add    rsp,0x18
    0x222506c: pop    rbx
    0x222506d: pop    r12
    0x222506f: pop    r13
    0x2225071: pop    r14
    0x2225073: pop    r15
    0x2225075: pop    rbp
    0x2225076: ret
    0x2225077: jmp    222507d
    0x2225079: jmp    222507d
    0x222507b: jmp    222507d
    0x222507d: mov    r14,rax
    0x2225080: mov    rdi,rsp
    0x2225083: call   1f00f30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::~DefinitionReferenceCollection()@plt>
    0x2225088: mov    rdi,rbx
    0x222508b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225090: mov    rdi,r14
    0x2225093: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2224f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingDependentBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >
// XP2 pending 0x22251a0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingDependentBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x22251a0: push   rbp
    0x22251a1: push   r15
    0x22251a3: push   r14
    0x22251a5: push   r13
    0x22251a7: push   r12
    0x22251a9: push   rbx
    0x22251aa: sub    rsp,0x18
    0x22251ae: mov    r14,rdx
    0x22251b1: mov    r12,rsi
    0x22251b4: mov    rbx,rdi
    0x22251b7: mov    rax,QWORD PTR [rbx]
    0x22251ba: mov    r15,QWORD PTR [rax+0x18]
    0x22251be: call   1eff640 <GameCore::Definition::BuildingDependentBuildingCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22251c3: mov    edx,0xffffffff
    0x22251c8: mov    rdi,rbx
    0x22251cb: mov    rsi,rax
    0x22251ce: call   r15
    0x22251d1: mov    rbx,rax
    0x22251d4: test   rbx,rbx
    0x22251d7: je     2225298
    0x22251dd: mov    rdi,r12
    0x22251e0: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x22251e5: mov    r15,rax
    0x22251e8: mov    rdi,r12
    0x22251eb: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x22251f0: mov    r12,rax
    0x22251f3: cmp    r15,r12
    0x22251f6: je     2225290
    0x22251fc: mov    r13,rsp
    0x22251ff: mov    rdi,r13
    0x2225202: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x2225207: mov    rax,QWORD PTR [rbx]
    0x222520a: mov    rbp,QWORD PTR [rax+0x68]
    0x222520e: mov    rdi,QWORD PTR [r15]
    0x2225211: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2225216: mov    esi,0x1
    0x222521b: mov    rdi,rbx
    0x222521e: mov    edx,eax
    0x2225220: call   rbp
    0x2225222: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2225230: mov    rax,QWORD PTR [rbx]
    0x2225233: mov    rdi,rbx
    0x2225236: call   QWORD PTR [rax+0x20]
    0x2225239: test   al,al
    0x222523b: je     2225267
    0x222523d: mov    rax,QWORD PTR [rbx]
    0x2225240: xor    esi,esi
    0x2225242: mov    rdi,rbx
    0x2225245: call   QWORD PTR [rax+0xf8]
    0x222524b: mov    rdi,r14
    0x222524e: mov    esi,eax
    0x2225250: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2225255: test   rax,rax
    0x2225258: je     2225230
    0x222525a: mov    rdi,r13
    0x222525d: mov    rsi,rax
    0x2225260: call   1f5bd80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::push_back(GameCore::Definition::Building const*)@plt>
    0x2225265: jmp    2225230
    0x2225267: mov    rdi,QWORD PTR [r15]
    0x222526a: mov    rsi,r13
    0x222526d: call   1f59a30 <GameCore::Definition::BuildingDependentBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    0x2225272: mov    rax,QWORD PTR [rbx]
    0x2225275: mov    rdi,rbx
    0x2225278: call   QWORD PTR [rax+0x38]
    0x222527b: mov    rdi,r13
    0x222527e: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2225283: add    r15,0x8
    0x2225287: cmp    r15,r12
    0x222528a: jne    22251ff
    0x2225290: mov    rdi,rbx
    0x2225293: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225298: add    rsp,0x18
    0x222529c: pop    rbx
    0x222529d: pop    r12
    0x222529f: pop    r13
    0x22252a1: pop    r14
    0x22252a3: pop    r15
    0x22252a5: pop    rbp
    0x22252a6: ret
    0x22252a7: jmp    22252ad
    0x22252a9: jmp    22252ad
    0x22252ab: jmp    22252ad
    0x22252ad: mov    r14,rax
    0x22252b0: mov    rdi,rsp
    0x22252b3: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x22252b8: mov    rdi,rbx
    0x22252bb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22252c0: mov    rdi,r14
    0x22252c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22251a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint> >
// XP2 pending 0x22252d0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> & referencedDefinitions) {
    /* XP2 assembly
    0x22252d0: push   rbp
    0x22252d1: push   r15
    0x22252d3: push   r14
    0x22252d5: push   r13
    0x22252d7: push   r12
    0x22252d9: push   rbx
    0x22252da: sub    rsp,0x18
    0x22252de: mov    r14,rdx
    0x22252e1: mov    r12,rsi
    0x22252e4: mov    rbx,rdi
    0x22252e7: mov    rax,QWORD PTR [rbx]
    0x22252ea: mov    r15,QWORD PTR [rax+0x18]
    0x22252ee: call   1f9b040 <GameCore::Definition::BuildingGreatPersonPointsReferencePropertyBuilder::GetPropertySql()@plt>
    0x22252f3: mov    edx,0xffffffff
    0x22252f8: mov    rdi,rbx
    0x22252fb: mov    rsi,rax
    0x22252fe: call   r15
    0x2225301: mov    rbx,rax
    0x2225304: test   rbx,rbx
    0x2225307: je     22253c8
    0x222530d: mov    rdi,r12
    0x2225310: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2225315: mov    r15,rax
    0x2225318: mov    rdi,r12
    0x222531b: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2225320: mov    r12,rax
    0x2225323: cmp    r15,r12
    0x2225326: je     22253c0
    0x222532c: mov    r13,rsp
    0x222532f: mov    rdi,r13
    0x2225332: call   1f81330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x2225337: mov    rax,QWORD PTR [rbx]
    0x222533a: mov    rbp,QWORD PTR [rax+0x68]
    0x222533e: mov    rdi,QWORD PTR [r15]
    0x2225341: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2225346: mov    esi,0x1
    0x222534b: mov    rdi,rbx
    0x222534e: mov    edx,eax
    0x2225350: call   rbp
    0x2225352: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2225360: mov    rax,QWORD PTR [rbx]
    0x2225363: mov    rdi,rbx
    0x2225366: call   QWORD PTR [rax+0x20]
    0x2225369: test   al,al
    0x222536b: je     2225397
    0x222536d: mov    rax,QWORD PTR [rbx]
    0x2225370: xor    esi,esi
    0x2225372: mov    rdi,rbx
    0x2225375: call   QWORD PTR [rax+0xf8]
    0x222537b: mov    rdi,r14
    0x222537e: mov    esi,eax
    0x2225380: call   1ee03e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::AtRow(int) const@plt>
    0x2225385: test   rax,rax
    0x2225388: je     2225360
    0x222538a: mov    rdi,r13
    0x222538d: mov    rsi,rax
    0x2225390: call   1e0ccb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::push_back(GameCore::Definition::Building_GreatPersonPoint const*)@plt>
    0x2225395: jmp    2225360
    0x2225397: mov    rdi,QWORD PTR [r15]
    0x222539a: mov    rsi,r13
    0x222539d: call   1f37170 <GameCore::Definition::BuildingGreatPersonPointsReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>&&)@plt>
    0x22253a2: mov    rax,QWORD PTR [rbx]
    0x22253a5: mov    rdi,rbx
    0x22253a8: call   QWORD PTR [rax+0x38]
    0x22253ab: mov    rdi,r13
    0x22253ae: call   1f5fca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x22253b3: add    r15,0x8
    0x22253b7: cmp    r15,r12
    0x22253ba: jne    222532f
    0x22253c0: mov    rdi,rbx
    0x22253c3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22253c8: add    rsp,0x18
    0x22253cc: pop    rbx
    0x22253cd: pop    r12
    0x22253cf: pop    r13
    0x22253d1: pop    r14
    0x22253d3: pop    r15
    0x22253d5: pop    rbp
    0x22253d6: ret
    0x22253d7: jmp    22253dd
    0x22253d9: jmp    22253dd
    0x22253db: jmp    22253dd
    0x22253dd: mov    r14,rax
    0x22253e0: mov    rdi,rsp
    0x22253e3: call   1f5fca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x22253e8: mov    rdi,rbx
    0x22253eb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22253f0: mov    rdi,r14
    0x22253f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22252d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingGreatWorkCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork> >
// XP2 pending 0x2225400
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingGreatWorkCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> & referencedDefinitions) {
    /* XP2 assembly
    0x2225400: push   rbp
    0x2225401: push   r15
    0x2225403: push   r14
    0x2225405: push   r13
    0x2225407: push   r12
    0x2225409: push   rbx
    0x222540a: sub    rsp,0x18
    0x222540e: mov    r14,rdx
    0x2225411: mov    r12,rsi
    0x2225414: mov    rbx,rdi
    0x2225417: mov    rax,QWORD PTR [rbx]
    0x222541a: mov    r15,QWORD PTR [rax+0x18]
    0x222541e: call   1e7e360 <GameCore::Definition::BuildingGreatWorkCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2225423: mov    edx,0xffffffff
    0x2225428: mov    rdi,rbx
    0x222542b: mov    rsi,rax
    0x222542e: call   r15
    0x2225431: mov    rbx,rax
    0x2225434: test   rbx,rbx
    0x2225437: je     22254f8
    0x222543d: mov    rdi,r12
    0x2225440: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2225445: mov    r15,rax
    0x2225448: mov    rdi,r12
    0x222544b: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2225450: mov    r12,rax
    0x2225453: cmp    r15,r12
    0x2225456: je     22254f0
    0x222545c: mov    r13,rsp
    0x222545f: mov    rdi,r13
    0x2225462: call   1e31610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::DefinitionReferenceCollection()@plt>
    0x2225467: mov    rax,QWORD PTR [rbx]
    0x222546a: mov    rbp,QWORD PTR [rax+0x68]
    0x222546e: mov    rdi,QWORD PTR [r15]
    0x2225471: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2225476: mov    esi,0x1
    0x222547b: mov    rdi,rbx
    0x222547e: mov    edx,eax
    0x2225480: call   rbp
    0x2225482: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2225490: mov    rax,QWORD PTR [rbx]
    0x2225493: mov    rdi,rbx
    0x2225496: call   QWORD PTR [rax+0x20]
    0x2225499: test   al,al
    0x222549b: je     22254c7
    0x222549d: mov    rax,QWORD PTR [rbx]
    0x22254a0: xor    esi,esi
    0x22254a2: mov    rdi,rbx
    0x22254a5: call   QWORD PTR [rax+0xf8]
    0x22254ab: mov    rdi,r14
    0x22254ae: mov    esi,eax
    0x22254b0: call   1ed8750 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>::AtRow(int) const@plt>
    0x22254b5: test   rax,rax
    0x22254b8: je     2225490
    0x22254ba: mov    rdi,r13
    0x22254bd: mov    rsi,rax
    0x22254c0: call   1e2d270 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::push_back(GameCore::Definition::Building_GreatWork const*)@plt>
    0x22254c5: jmp    2225490
    0x22254c7: mov    rdi,QWORD PTR [r15]
    0x22254ca: mov    rsi,r13
    0x22254cd: call   1f838a0 <GameCore::Definition::BuildingGreatWorkCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>&&)@plt>
    0x22254d2: mov    rax,QWORD PTR [rbx]
    0x22254d5: mov    rdi,rbx
    0x22254d8: call   QWORD PTR [rax+0x38]
    0x22254db: mov    rdi,r13
    0x22254de: call   1e47240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::~DefinitionReferenceCollection()@plt>
    0x22254e3: add    r15,0x8
    0x22254e7: cmp    r15,r12
    0x22254ea: jne    222545f
    0x22254f0: mov    rdi,rbx
    0x22254f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22254f8: add    rsp,0x18
    0x22254fc: pop    rbx
    0x22254fd: pop    r12
    0x22254ff: pop    r13
    0x2225501: pop    r14
    0x2225503: pop    r15
    0x2225505: pop    rbp
    0x2225506: ret
    0x2225507: jmp    222550d
    0x2225509: jmp    222550d
    0x222550b: jmp    222550d
    0x222550d: mov    r14,rax
    0x2225510: mov    rdi,rsp
    0x2225513: call   1e47240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::~DefinitionReferenceCollection()@plt>
    0x2225518: mov    rdi,rbx
    0x222551b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225520: mov    rdi,r14
    0x2225523: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2225400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingPrereqBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >
// XP2 pending 0x2225660
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingPrereqBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2225660: push   rbp
    0x2225661: push   r15
    0x2225663: push   r14
    0x2225665: push   r13
    0x2225667: push   r12
    0x2225669: push   rbx
    0x222566a: sub    rsp,0x18
    0x222566e: mov    r14,rdx
    0x2225671: mov    r12,rsi
    0x2225674: mov    rbx,rdi
    0x2225677: mov    rax,QWORD PTR [rbx]
    0x222567a: mov    r15,QWORD PTR [rax+0x18]
    0x222567e: call   1ed70a0 <GameCore::Definition::BuildingPrereqBuildingCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2225683: mov    edx,0xffffffff
    0x2225688: mov    rdi,rbx
    0x222568b: mov    rsi,rax
    0x222568e: call   r15
    0x2225691: mov    rbx,rax
    0x2225694: test   rbx,rbx
    0x2225697: je     2225758
    0x222569d: mov    rdi,r12
    0x22256a0: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x22256a5: mov    r15,rax
    0x22256a8: mov    rdi,r12
    0x22256ab: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x22256b0: mov    r12,rax
    0x22256b3: cmp    r15,r12
    0x22256b6: je     2225750
    0x22256bc: mov    r13,rsp
    0x22256bf: mov    rdi,r13
    0x22256c2: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x22256c7: mov    rax,QWORD PTR [rbx]
    0x22256ca: mov    rbp,QWORD PTR [rax+0x68]
    0x22256ce: mov    rdi,QWORD PTR [r15]
    0x22256d1: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x22256d6: mov    esi,0x1
    0x22256db: mov    rdi,rbx
    0x22256de: mov    edx,eax
    0x22256e0: call   rbp
    0x22256e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22256f0: mov    rax,QWORD PTR [rbx]
    0x22256f3: mov    rdi,rbx
    0x22256f6: call   QWORD PTR [rax+0x20]
    0x22256f9: test   al,al
    0x22256fb: je     2225727
    0x22256fd: mov    rax,QWORD PTR [rbx]
    0x2225700: xor    esi,esi
    0x2225702: mov    rdi,rbx
    0x2225705: call   QWORD PTR [rax+0xf8]
    0x222570b: mov    rdi,r14
    0x222570e: mov    esi,eax
    0x2225710: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2225715: test   rax,rax
    0x2225718: je     22256f0
    0x222571a: mov    rdi,r13
    0x222571d: mov    rsi,rax
    0x2225720: call   1f5bd80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::push_back(GameCore::Definition::Building const*)@plt>
    0x2225725: jmp    22256f0
    0x2225727: mov    rdi,QWORD PTR [r15]
    0x222572a: mov    rsi,r13
    0x222572d: call   1fa1450 <GameCore::Definition::BuildingPrereqBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    0x2225732: mov    rax,QWORD PTR [rbx]
    0x2225735: mov    rdi,rbx
    0x2225738: call   QWORD PTR [rax+0x38]
    0x222573b: mov    rdi,r13
    0x222573e: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2225743: add    r15,0x8
    0x2225747: cmp    r15,r12
    0x222574a: jne    22256bf
    0x2225750: mov    rdi,rbx
    0x2225753: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225758: add    rsp,0x18
    0x222575c: pop    rbx
    0x222575d: pop    r12
    0x222575f: pop    r13
    0x2225761: pop    r14
    0x2225763: pop    r15
    0x2225765: pop    rbp
    0x2225766: ret
    0x2225767: jmp    222576d
    0x2225769: jmp    222576d
    0x222576b: jmp    222576d
    0x222576d: mov    r14,rax
    0x2225770: mov    rdi,rsp
    0x2225773: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2225778: mov    rdi,rbx
    0x222577b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225780: mov    rdi,r14
    0x2225783: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2225660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace> >
// XP2 pending 0x2225b90
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> & referencedDefinitions) {
    /* XP2 assembly
    0x2225b90: push   rbp
    0x2225b91: push   r15
    0x2225b93: push   r14
    0x2225b95: push   r13
    0x2225b97: push   r12
    0x2225b99: push   rbx
    0x2225b9a: sub    rsp,0x18
    0x2225b9e: mov    r14,rdx
    0x2225ba1: mov    r12,rsi
    0x2225ba4: mov    rbx,rdi
    0x2225ba7: mov    rax,QWORD PTR [rbx]
    0x2225baa: mov    r15,QWORD PTR [rax+0x18]
    0x2225bae: call   1f79ba0 <GameCore::Definition::BuildingReplacedByCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2225bb3: mov    edx,0xffffffff
    0x2225bb8: mov    rdi,rbx
    0x2225bbb: mov    rsi,rax
    0x2225bbe: call   r15
    0x2225bc1: mov    rbx,rax
    0x2225bc4: test   rbx,rbx
    0x2225bc7: je     2225c88
    0x2225bcd: mov    rdi,r12
    0x2225bd0: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2225bd5: mov    r15,rax
    0x2225bd8: mov    rdi,r12
    0x2225bdb: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2225be0: mov    r12,rax
    0x2225be3: cmp    r15,r12
    0x2225be6: je     2225c80
    0x2225bec: mov    r13,rsp
    0x2225bef: mov    rdi,r13
    0x2225bf2: call   1f03830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::DefinitionReferenceCollection()@plt>
    0x2225bf7: mov    rax,QWORD PTR [rbx]
    0x2225bfa: mov    rbp,QWORD PTR [rax+0x68]
    0x2225bfe: mov    rdi,QWORD PTR [r15]
    0x2225c01: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2225c06: mov    esi,0x1
    0x2225c0b: mov    rdi,rbx
    0x2225c0e: mov    edx,eax
    0x2225c10: call   rbp
    0x2225c12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2225c20: mov    rax,QWORD PTR [rbx]
    0x2225c23: mov    rdi,rbx
    0x2225c26: call   QWORD PTR [rax+0x20]
    0x2225c29: test   al,al
    0x2225c2b: je     2225c57
    0x2225c2d: mov    rax,QWORD PTR [rbx]
    0x2225c30: xor    esi,esi
    0x2225c32: mov    rdi,rbx
    0x2225c35: call   QWORD PTR [rax+0xf8]
    0x2225c3b: mov    rdi,r14
    0x2225c3e: mov    esi,eax
    0x2225c40: call   1e10c90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::AtRow(int) const@plt>
    0x2225c45: test   rax,rax
    0x2225c48: je     2225c20
    0x2225c4a: mov    rdi,r13
    0x2225c4d: mov    rsi,rax
    0x2225c50: call   1f15370 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::push_back(GameCore::Definition::BuildingReplace const*)@plt>
    0x2225c55: jmp    2225c20
    0x2225c57: mov    rdi,QWORD PTR [r15]
    0x2225c5a: mov    rsi,r13
    0x2225c5d: call   1f9f4c0 <GameCore::Definition::BuildingReplacedByCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>&&)@plt>
    0x2225c62: mov    rax,QWORD PTR [rbx]
    0x2225c65: mov    rdi,rbx
    0x2225c68: call   QWORD PTR [rax+0x38]
    0x2225c6b: mov    rdi,r13
    0x2225c6e: call   1e3c2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::~DefinitionReferenceCollection()@plt>
    0x2225c73: add    r15,0x8
    0x2225c77: cmp    r15,r12
    0x2225c7a: jne    2225bef
    0x2225c80: mov    rdi,rbx
    0x2225c83: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225c88: add    rsp,0x18
    0x2225c8c: pop    rbx
    0x2225c8d: pop    r12
    0x2225c8f: pop    r13
    0x2225c91: pop    r14
    0x2225c93: pop    r15
    0x2225c95: pop    rbp
    0x2225c96: ret
    0x2225c97: jmp    2225c9d
    0x2225c99: jmp    2225c9d
    0x2225c9b: jmp    2225c9d
    0x2225c9d: mov    r14,rax
    0x2225ca0: mov    rdi,rsp
    0x2225ca3: call   1e3c2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::~DefinitionReferenceCollection()@plt>
    0x2225ca8: mov    rdi,rbx
    0x2225cab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225cb0: mov    rdi,r14
    0x2225cb3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2225b90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace> >
// XP2 pending 0x2225cc0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> & referencedDefinitions) {
    /* XP2 assembly
    0x2225cc0: push   rbp
    0x2225cc1: push   r15
    0x2225cc3: push   r14
    0x2225cc5: push   r13
    0x2225cc7: push   r12
    0x2225cc9: push   rbx
    0x2225cca: sub    rsp,0x18
    0x2225cce: mov    r14,rdx
    0x2225cd1: mov    r12,rsi
    0x2225cd4: mov    rbx,rdi
    0x2225cd7: mov    rax,QWORD PTR [rbx]
    0x2225cda: mov    r15,QWORD PTR [rax+0x18]
    0x2225cde: call   1e06ff0 <GameCore::Definition::BuildingReplacesCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2225ce3: mov    edx,0xffffffff
    0x2225ce8: mov    rdi,rbx
    0x2225ceb: mov    rsi,rax
    0x2225cee: call   r15
    0x2225cf1: mov    rbx,rax
    0x2225cf4: test   rbx,rbx
    0x2225cf7: je     2225db8
    0x2225cfd: mov    rdi,r12
    0x2225d00: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2225d05: mov    r15,rax
    0x2225d08: mov    rdi,r12
    0x2225d0b: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2225d10: mov    r12,rax
    0x2225d13: cmp    r15,r12
    0x2225d16: je     2225db0
    0x2225d1c: mov    r13,rsp
    0x2225d1f: mov    rdi,r13
    0x2225d22: call   1f03830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::DefinitionReferenceCollection()@plt>
    0x2225d27: mov    rax,QWORD PTR [rbx]
    0x2225d2a: mov    rbp,QWORD PTR [rax+0x68]
    0x2225d2e: mov    rdi,QWORD PTR [r15]
    0x2225d31: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2225d36: mov    esi,0x1
    0x2225d3b: mov    rdi,rbx
    0x2225d3e: mov    edx,eax
    0x2225d40: call   rbp
    0x2225d42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2225d50: mov    rax,QWORD PTR [rbx]
    0x2225d53: mov    rdi,rbx
    0x2225d56: call   QWORD PTR [rax+0x20]
    0x2225d59: test   al,al
    0x2225d5b: je     2225d87
    0x2225d5d: mov    rax,QWORD PTR [rbx]
    0x2225d60: xor    esi,esi
    0x2225d62: mov    rdi,rbx
    0x2225d65: call   QWORD PTR [rax+0xf8]
    0x2225d6b: mov    rdi,r14
    0x2225d6e: mov    esi,eax
    0x2225d70: call   1e10c90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::AtRow(int) const@plt>
    0x2225d75: test   rax,rax
    0x2225d78: je     2225d50
    0x2225d7a: mov    rdi,r13
    0x2225d7d: mov    rsi,rax
    0x2225d80: call   1f15370 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::push_back(GameCore::Definition::BuildingReplace const*)@plt>
    0x2225d85: jmp    2225d50
    0x2225d87: mov    rdi,QWORD PTR [r15]
    0x2225d8a: mov    rsi,r13
    0x2225d8d: call   1e6e2b0 <GameCore::Definition::BuildingReplacesCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>&&)@plt>
    0x2225d92: mov    rax,QWORD PTR [rbx]
    0x2225d95: mov    rdi,rbx
    0x2225d98: call   QWORD PTR [rax+0x38]
    0x2225d9b: mov    rdi,r13
    0x2225d9e: call   1e3c2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::~DefinitionReferenceCollection()@plt>
    0x2225da3: add    r15,0x8
    0x2225da7: cmp    r15,r12
    0x2225daa: jne    2225d1f
    0x2225db0: mov    rdi,rbx
    0x2225db3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225db8: add    rsp,0x18
    0x2225dbc: pop    rbx
    0x2225dbd: pop    r12
    0x2225dbf: pop    r13
    0x2225dc1: pop    r14
    0x2225dc3: pop    r15
    0x2225dc5: pop    rbp
    0x2225dc6: ret
    0x2225dc7: jmp    2225dcd
    0x2225dc9: jmp    2225dcd
    0x2225dcb: jmp    2225dcd
    0x2225dcd: mov    r14,rax
    0x2225dd0: mov    rdi,rsp
    0x2225dd3: call   1e3c2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::~DefinitionReferenceCollection()@plt>
    0x2225dd8: mov    rdi,rbx
    0x2225ddb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225de0: mov    rdi,r14
    0x2225de3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2225cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingRequiredFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> >
// XP2 pending 0x2225df0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingRequiredFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x2225df0: push   rbp
    0x2225df1: push   r15
    0x2225df3: push   r14
    0x2225df5: push   r13
    0x2225df7: push   r12
    0x2225df9: push   rbx
    0x2225dfa: sub    rsp,0x18
    0x2225dfe: mov    r14,rdx
    0x2225e01: mov    r12,rsi
    0x2225e04: mov    rbx,rdi
    0x2225e07: mov    rax,QWORD PTR [rbx]
    0x2225e0a: mov    r15,QWORD PTR [rax+0x18]
    0x2225e0e: call   1f29bb0 <GameCore::Definition::BuildingRequiredFeaturesPropertyBuilder::GetPropertySql()@plt>
    0x2225e13: mov    edx,0xffffffff
    0x2225e18: mov    rdi,rbx
    0x2225e1b: mov    rsi,rax
    0x2225e1e: call   r15
    0x2225e21: mov    rbx,rax
    0x2225e24: test   rbx,rbx
    0x2225e27: je     2225ee8
    0x2225e2d: mov    rdi,r12
    0x2225e30: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2225e35: mov    r15,rax
    0x2225e38: mov    rdi,r12
    0x2225e3b: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2225e40: mov    r12,rax
    0x2225e43: cmp    r15,r12
    0x2225e46: je     2225ee0
    0x2225e4c: mov    r13,rsp
    0x2225e4f: mov    rdi,r13
    0x2225e52: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x2225e57: mov    rax,QWORD PTR [rbx]
    0x2225e5a: mov    rbp,QWORD PTR [rax+0x68]
    0x2225e5e: mov    rdi,QWORD PTR [r15]
    0x2225e61: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2225e66: mov    esi,0x1
    0x2225e6b: mov    rdi,rbx
    0x2225e6e: mov    edx,eax
    0x2225e70: call   rbp
    0x2225e72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2225e80: mov    rax,QWORD PTR [rbx]
    0x2225e83: mov    rdi,rbx
    0x2225e86: call   QWORD PTR [rax+0x20]
    0x2225e89: test   al,al
    0x2225e8b: je     2225eb7
    0x2225e8d: mov    rax,QWORD PTR [rbx]
    0x2225e90: xor    esi,esi
    0x2225e92: mov    rdi,rbx
    0x2225e95: call   QWORD PTR [rax+0xf8]
    0x2225e9b: mov    rdi,r14
    0x2225e9e: mov    esi,eax
    0x2225ea0: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x2225ea5: test   rax,rax
    0x2225ea8: je     2225e80
    0x2225eaa: mov    rdi,r13
    0x2225ead: mov    rsi,rax
    0x2225eb0: call   1f43f90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::push_back(GameCore::Definition::Feature const*)@plt>
    0x2225eb5: jmp    2225e80
    0x2225eb7: mov    rdi,QWORD PTR [r15]
    0x2225eba: mov    rsi,r13
    0x2225ebd: call   1e88560 <GameCore::Definition::BuildingRequiredFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    0x2225ec2: mov    rax,QWORD PTR [rbx]
    0x2225ec5: mov    rdi,rbx
    0x2225ec8: call   QWORD PTR [rax+0x38]
    0x2225ecb: mov    rdi,r13
    0x2225ece: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2225ed3: add    r15,0x8
    0x2225ed7: cmp    r15,r12
    0x2225eda: jne    2225e4f
    0x2225ee0: mov    rdi,rbx
    0x2225ee3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225ee8: add    rsp,0x18
    0x2225eec: pop    rbx
    0x2225eed: pop    r12
    0x2225eef: pop    r13
    0x2225ef1: pop    r14
    0x2225ef3: pop    r15
    0x2225ef5: pop    rbp
    0x2225ef6: ret
    0x2225ef7: jmp    2225efd
    0x2225ef9: jmp    2225efd
    0x2225efb: jmp    2225efd
    0x2225efd: mov    r14,rax
    0x2225f00: mov    rdi,rsp
    0x2225f03: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2225f08: mov    rdi,rbx
    0x2225f0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225f10: mov    rdi,r14
    0x2225f13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2225df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingUnitsPermittedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
// XP2 pending 0x2226150
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingUnitsPermittedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2226150: push   rbp
    0x2226151: push   r15
    0x2226153: push   r14
    0x2226155: push   r13
    0x2226157: push   r12
    0x2226159: push   rbx
    0x222615a: sub    rsp,0x18
    0x222615e: mov    r14,rdx
    0x2226161: mov    r12,rsi
    0x2226164: mov    rbx,rdi
    0x2226167: mov    rax,QWORD PTR [rbx]
    0x222616a: mov    r15,QWORD PTR [rax+0x18]
    0x222616e: call   1ef25e0 <GameCore::Definition::BuildingUnitsPermittedCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2226173: mov    edx,0xffffffff
    0x2226178: mov    rdi,rbx
    0x222617b: mov    rsi,rax
    0x222617e: call   r15
    0x2226181: mov    rbx,rax
    0x2226184: test   rbx,rbx
    0x2226187: je     2226248
    0x222618d: mov    rdi,r12
    0x2226190: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2226195: mov    r15,rax
    0x2226198: mov    rdi,r12
    0x222619b: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x22261a0: mov    r12,rax
    0x22261a3: cmp    r15,r12
    0x22261a6: je     2226240
    0x22261ac: mov    r13,rsp
    0x22261af: mov    rdi,r13
    0x22261b2: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x22261b7: mov    rax,QWORD PTR [rbx]
    0x22261ba: mov    rbp,QWORD PTR [rax+0x68]
    0x22261be: mov    rdi,QWORD PTR [r15]
    0x22261c1: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x22261c6: mov    esi,0x1
    0x22261cb: mov    rdi,rbx
    0x22261ce: mov    edx,eax
    0x22261d0: call   rbp
    0x22261d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22261e0: mov    rax,QWORD PTR [rbx]
    0x22261e3: mov    rdi,rbx
    0x22261e6: call   QWORD PTR [rax+0x20]
    0x22261e9: test   al,al
    0x22261eb: je     2226217
    0x22261ed: mov    rax,QWORD PTR [rbx]
    0x22261f0: xor    esi,esi
    0x22261f2: mov    rdi,rbx
    0x22261f5: call   QWORD PTR [rax+0xf8]
    0x22261fb: mov    rdi,r14
    0x22261fe: mov    esi,eax
    0x2226200: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2226205: test   rax,rax
    0x2226208: je     22261e0
    0x222620a: mov    rdi,r13
    0x222620d: mov    rsi,rax
    0x2226210: call   1f08ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::push_back(GameCore::Definition::Unit const*)@plt>
    0x2226215: jmp    22261e0
    0x2226217: mov    rdi,QWORD PTR [r15]
    0x222621a: mov    rsi,r13
    0x222621d: call   1f52090 <GameCore::Definition::BuildingUnitsPermittedCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    0x2226222: mov    rax,QWORD PTR [rbx]
    0x2226225: mov    rdi,rbx
    0x2226228: call   QWORD PTR [rax+0x38]
    0x222622b: mov    rdi,r13
    0x222622e: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2226233: add    r15,0x8
    0x2226237: cmp    r15,r12
    0x222623a: jne    22261af
    0x2226240: mov    rdi,rbx
    0x2226243: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226248: add    rsp,0x18
    0x222624c: pop    rbx
    0x222624d: pop    r12
    0x222624f: pop    r13
    0x2226251: pop    r14
    0x2226253: pop    r15
    0x2226255: pop    rbp
    0x2226256: ret
    0x2226257: jmp    222625d
    0x2226259: jmp    222625d
    0x222625b: jmp    222625d
    0x222625d: mov    r14,rax
    0x2226260: mov    rdi,rsp
    0x2226263: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2226268: mov    rdi,rbx
    0x222626b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226270: mov    rdi,r14
    0x2226273: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingValidFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> >
// XP2 pending 0x2226280
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingValidFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x2226280: push   rbp
    0x2226281: push   r15
    0x2226283: push   r14
    0x2226285: push   r13
    0x2226287: push   r12
    0x2226289: push   rbx
    0x222628a: sub    rsp,0x18
    0x222628e: mov    r14,rdx
    0x2226291: mov    r12,rsi
    0x2226294: mov    rbx,rdi
    0x2226297: mov    rax,QWORD PTR [rbx]
    0x222629a: mov    r15,QWORD PTR [rax+0x18]
    0x222629e: call   1e7c100 <GameCore::Definition::BuildingValidFeaturesPropertyBuilder::GetPropertySql()@plt>
    0x22262a3: mov    edx,0xffffffff
    0x22262a8: mov    rdi,rbx
    0x22262ab: mov    rsi,rax
    0x22262ae: call   r15
    0x22262b1: mov    rbx,rax
    0x22262b4: test   rbx,rbx
    0x22262b7: je     2226378
    0x22262bd: mov    rdi,r12
    0x22262c0: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x22262c5: mov    r15,rax
    0x22262c8: mov    rdi,r12
    0x22262cb: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x22262d0: mov    r12,rax
    0x22262d3: cmp    r15,r12
    0x22262d6: je     2226370
    0x22262dc: mov    r13,rsp
    0x22262df: mov    rdi,r13
    0x22262e2: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x22262e7: mov    rax,QWORD PTR [rbx]
    0x22262ea: mov    rbp,QWORD PTR [rax+0x68]
    0x22262ee: mov    rdi,QWORD PTR [r15]
    0x22262f1: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x22262f6: mov    esi,0x1
    0x22262fb: mov    rdi,rbx
    0x22262fe: mov    edx,eax
    0x2226300: call   rbp
    0x2226302: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2226310: mov    rax,QWORD PTR [rbx]
    0x2226313: mov    rdi,rbx
    0x2226316: call   QWORD PTR [rax+0x20]
    0x2226319: test   al,al
    0x222631b: je     2226347
    0x222631d: mov    rax,QWORD PTR [rbx]
    0x2226320: xor    esi,esi
    0x2226322: mov    rdi,rbx
    0x2226325: call   QWORD PTR [rax+0xf8]
    0x222632b: mov    rdi,r14
    0x222632e: mov    esi,eax
    0x2226330: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x2226335: test   rax,rax
    0x2226338: je     2226310
    0x222633a: mov    rdi,r13
    0x222633d: mov    rsi,rax
    0x2226340: call   1f43f90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::push_back(GameCore::Definition::Feature const*)@plt>
    0x2226345: jmp    2226310
    0x2226347: mov    rdi,QWORD PTR [r15]
    0x222634a: mov    rsi,r13
    0x222634d: call   1f87770 <GameCore::Definition::BuildingValidFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    0x2226352: mov    rax,QWORD PTR [rbx]
    0x2226355: mov    rdi,rbx
    0x2226358: call   QWORD PTR [rax+0x38]
    0x222635b: mov    rdi,r13
    0x222635e: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2226363: add    r15,0x8
    0x2226367: cmp    r15,r12
    0x222636a: jne    22262df
    0x2226370: mov    rdi,rbx
    0x2226373: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226378: add    rsp,0x18
    0x222637c: pop    rbx
    0x222637d: pop    r12
    0x222637f: pop    r13
    0x2226381: pop    r14
    0x2226383: pop    r15
    0x2226385: pop    rbp
    0x2226386: ret
    0x2226387: jmp    222638d
    0x2226389: jmp    222638d
    0x222638b: jmp    222638d
    0x222638d: mov    r14,rax
    0x2226390: mov    rdi,rsp
    0x2226393: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2226398: mov    rdi,rbx
    0x222639b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22263a0: mov    rdi,r14
    0x22263a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange> >
// XP2 pending 0x22264e0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x22264e0: push   rbp
    0x22264e1: push   r15
    0x22264e3: push   r14
    0x22264e5: push   r13
    0x22264e7: push   r12
    0x22264e9: push   rbx
    0x22264ea: sub    rsp,0x18
    0x22264ee: mov    r14,rdx
    0x22264f1: mov    r12,rsi
    0x22264f4: mov    rbx,rdi
    0x22264f7: mov    rax,QWORD PTR [rbx]
    0x22264fa: mov    r15,QWORD PTR [rax+0x18]
    0x22264fe: call   1f6cc00 <GameCore::Definition::BuildingYieldChangesPropertyBuilder::GetPropertySql()@plt>
    0x2226503: mov    edx,0xffffffff
    0x2226508: mov    rdi,rbx
    0x222650b: mov    rsi,rax
    0x222650e: call   r15
    0x2226511: mov    rbx,rax
    0x2226514: test   rbx,rbx
    0x2226517: je     22265d8
    0x222651d: mov    rdi,r12
    0x2226520: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2226525: mov    r15,rax
    0x2226528: mov    rdi,r12
    0x222652b: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2226530: mov    r12,rax
    0x2226533: cmp    r15,r12
    0x2226536: je     22265d0
    0x222653c: mov    r13,rsp
    0x222653f: mov    rdi,r13
    0x2226542: call   1f8cec0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2226547: mov    rax,QWORD PTR [rbx]
    0x222654a: mov    rbp,QWORD PTR [rax+0x68]
    0x222654e: mov    rdi,QWORD PTR [r15]
    0x2226551: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2226556: mov    esi,0x1
    0x222655b: mov    rdi,rbx
    0x222655e: mov    edx,eax
    0x2226560: call   rbp
    0x2226562: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2226570: mov    rax,QWORD PTR [rbx]
    0x2226573: mov    rdi,rbx
    0x2226576: call   QWORD PTR [rax+0x20]
    0x2226579: test   al,al
    0x222657b: je     22265a7
    0x222657d: mov    rax,QWORD PTR [rbx]
    0x2226580: xor    esi,esi
    0x2226582: mov    rdi,rbx
    0x2226585: call   QWORD PTR [rax+0xf8]
    0x222658b: mov    rdi,r14
    0x222658e: mov    esi,eax
    0x2226590: call   1ec6900 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>::AtRow(int) const@plt>
    0x2226595: test   rax,rax
    0x2226598: je     2226570
    0x222659a: mov    rdi,r13
    0x222659d: mov    rsi,rax
    0x22265a0: call   1e0bc10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::push_back(GameCore::Definition::Building_YieldChange const*)@plt>
    0x22265a5: jmp    2226570
    0x22265a7: mov    rdi,QWORD PTR [r15]
    0x22265aa: mov    rsi,r13
    0x22265ad: call   1eeb5f0 <GameCore::Definition::BuildingYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>&&)@plt>
    0x22265b2: mov    rax,QWORD PTR [rbx]
    0x22265b5: mov    rdi,rbx
    0x22265b8: call   QWORD PTR [rax+0x38]
    0x22265bb: mov    rdi,r13
    0x22265be: call   1ecfaf0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x22265c3: add    r15,0x8
    0x22265c7: cmp    r15,r12
    0x22265ca: jne    222653f
    0x22265d0: mov    rdi,rbx
    0x22265d3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22265d8: add    rsp,0x18
    0x22265dc: pop    rbx
    0x22265dd: pop    r12
    0x22265df: pop    r13
    0x22265e1: pop    r14
    0x22265e3: pop    r15
    0x22265e5: pop    rbp
    0x22265e6: ret
    0x22265e7: jmp    22265ed
    0x22265e9: jmp    22265ed
    0x22265eb: jmp    22265ed
    0x22265ed: mov    r14,rax
    0x22265f0: mov    rdi,rsp
    0x22265f3: call   1ecfaf0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x22265f8: mov    rdi,rbx
    0x22265fb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226600: mov    rdi,r14
    0x2226603: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22264e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldDistrictCopyReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy> >
// XP2 pending 0x2226610
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldDistrictCopyReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> & referencedDefinitions) {
    /* XP2 assembly
    0x2226610: push   rbp
    0x2226611: push   r15
    0x2226613: push   r14
    0x2226615: push   r13
    0x2226617: push   r12
    0x2226619: push   rbx
    0x222661a: sub    rsp,0x18
    0x222661e: mov    r14,rdx
    0x2226621: mov    r12,rsi
    0x2226624: mov    rbx,rdi
    0x2226627: mov    rax,QWORD PTR [rbx]
    0x222662a: mov    r15,QWORD PTR [rax+0x18]
    0x222662e: call   1f8c940 <GameCore::Definition::BuildingYieldDistrictCopyReferencePropertyBuilder::GetPropertySql()@plt>
    0x2226633: mov    edx,0xffffffff
    0x2226638: mov    rdi,rbx
    0x222663b: mov    rsi,rax
    0x222663e: call   r15
    0x2226641: mov    rbx,rax
    0x2226644: test   rbx,rbx
    0x2226647: je     2226708
    0x222664d: mov    rdi,r12
    0x2226650: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2226655: mov    r15,rax
    0x2226658: mov    rdi,r12
    0x222665b: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2226660: mov    r12,rax
    0x2226663: cmp    r15,r12
    0x2226666: je     2226700
    0x222666c: mov    r13,rsp
    0x222666f: mov    rdi,r13
    0x2226672: call   1ed7580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::DefinitionReferenceCollection()@plt>
    0x2226677: mov    rax,QWORD PTR [rbx]
    0x222667a: mov    rbp,QWORD PTR [rax+0x68]
    0x222667e: mov    rdi,QWORD PTR [r15]
    0x2226681: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2226686: mov    esi,0x1
    0x222668b: mov    rdi,rbx
    0x222668e: mov    edx,eax
    0x2226690: call   rbp
    0x2226692: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22266a0: mov    rax,QWORD PTR [rbx]
    0x22266a3: mov    rdi,rbx
    0x22266a6: call   QWORD PTR [rax+0x20]
    0x22266a9: test   al,al
    0x22266ab: je     22266d7
    0x22266ad: mov    rax,QWORD PTR [rbx]
    0x22266b0: xor    esi,esi
    0x22266b2: mov    rdi,rbx
    0x22266b5: call   QWORD PTR [rax+0xf8]
    0x22266bb: mov    rdi,r14
    0x22266be: mov    esi,eax
    0x22266c0: call   1e5d550 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::AtRow(int) const@plt>
    0x22266c5: test   rax,rax
    0x22266c8: je     22266a0
    0x22266ca: mov    rdi,r13
    0x22266cd: mov    rsi,rax
    0x22266d0: call   1f65f50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::push_back(GameCore::Definition::Building_YieldDistrictCopy const*)@plt>
    0x22266d5: jmp    22266a0
    0x22266d7: mov    rdi,QWORD PTR [r15]
    0x22266da: mov    rsi,r13
    0x22266dd: call   1f2d240 <GameCore::Definition::BuildingYieldDistrictCopyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>&&)@plt>
    0x22266e2: mov    rax,QWORD PTR [rbx]
    0x22266e5: mov    rdi,rbx
    0x22266e8: call   QWORD PTR [rax+0x38]
    0x22266eb: mov    rdi,r13
    0x22266ee: call   1e405a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::~DefinitionReferenceCollection()@plt>
    0x22266f3: add    r15,0x8
    0x22266f7: cmp    r15,r12
    0x22266fa: jne    222666f
    0x2226700: mov    rdi,rbx
    0x2226703: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226708: add    rsp,0x18
    0x222670c: pop    rbx
    0x222670d: pop    r12
    0x222670f: pop    r13
    0x2226711: pop    r14
    0x2226713: pop    r15
    0x2226715: pop    rbp
    0x2226716: ret
    0x2226717: jmp    222671d
    0x2226719: jmp    222671d
    0x222671b: jmp    222671d
    0x222671d: mov    r14,rax
    0x2226720: mov    rdi,rsp
    0x2226723: call   1e405a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::~DefinitionReferenceCollection()@plt>
    0x2226728: mov    rdi,rbx
    0x222672b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226730: mov    rdi,r14
    0x2226733: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldsPerEraPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra> >
// XP2 pending 0x2226740
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldsPerEraPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra> & referencedDefinitions) {
    /* XP2 assembly
    0x2226740: push   rbp
    0x2226741: push   r15
    0x2226743: push   r14
    0x2226745: push   r13
    0x2226747: push   r12
    0x2226749: push   rbx
    0x222674a: sub    rsp,0x18
    0x222674e: mov    r14,rdx
    0x2226751: mov    r12,rsi
    0x2226754: mov    rbx,rdi
    0x2226757: mov    rax,QWORD PTR [rbx]
    0x222675a: mov    r15,QWORD PTR [rax+0x18]
    0x222675e: call   1f1a620 <GameCore::Definition::BuildingYieldsPerEraPropertyBuilder::GetPropertySql()@plt>
    0x2226763: mov    edx,0xffffffff
    0x2226768: mov    rdi,rbx
    0x222676b: mov    rsi,rax
    0x222676e: call   r15
    0x2226771: mov    rbx,rax
    0x2226774: test   rbx,rbx
    0x2226777: je     2226838
    0x222677d: mov    rdi,r12
    0x2226780: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2226785: mov    r15,rax
    0x2226788: mov    rdi,r12
    0x222678b: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2226790: mov    r12,rax
    0x2226793: cmp    r15,r12
    0x2226796: je     2226830
    0x222679c: mov    r13,rsp
    0x222679f: mov    rdi,r13
    0x22267a2: call   1e4b530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>::DefinitionReferenceCollection()@plt>
    0x22267a7: mov    rax,QWORD PTR [rbx]
    0x22267aa: mov    rbp,QWORD PTR [rax+0x68]
    0x22267ae: mov    rdi,QWORD PTR [r15]
    0x22267b1: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x22267b6: mov    esi,0x1
    0x22267bb: mov    rdi,rbx
    0x22267be: mov    edx,eax
    0x22267c0: call   rbp
    0x22267c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22267d0: mov    rax,QWORD PTR [rbx]
    0x22267d3: mov    rdi,rbx
    0x22267d6: call   QWORD PTR [rax+0x20]
    0x22267d9: test   al,al
    0x22267db: je     2226807
    0x22267dd: mov    rax,QWORD PTR [rbx]
    0x22267e0: xor    esi,esi
    0x22267e2: mov    rdi,rbx
    0x22267e5: call   QWORD PTR [rax+0xf8]
    0x22267eb: mov    rdi,r14
    0x22267ee: mov    esi,eax
    0x22267f0: call   1ea94f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::AtRow(int) const@plt>
    0x22267f5: test   rax,rax
    0x22267f8: je     22267d0
    0x22267fa: mov    rdi,r13
    0x22267fd: mov    rsi,rax
    0x2226800: call   1e62ec0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>::push_back(GameCore::Definition::Building_YieldPerEra const*)@plt>
    0x2226805: jmp    22267d0
    0x2226807: mov    rdi,QWORD PTR [r15]
    0x222680a: mov    rsi,r13
    0x222680d: call   1fb3200 <GameCore::Definition::BuildingYieldsPerEraPropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>&&)@plt>
    0x2226812: mov    rax,QWORD PTR [rbx]
    0x2226815: mov    rdi,rbx
    0x2226818: call   QWORD PTR [rax+0x38]
    0x222681b: mov    rdi,r13
    0x222681e: call   1edcd30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>::~DefinitionReferenceCollection()@plt>
    0x2226823: add    r15,0x8
    0x2226827: cmp    r15,r12
    0x222682a: jne    222679f
    0x2226830: mov    rdi,rbx
    0x2226833: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226838: add    rsp,0x18
    0x222683c: pop    rbx
    0x222683d: pop    r12
    0x222683f: pop    r13
    0x2226841: pop    r14
    0x2226843: pop    r15
    0x2226845: pop    rbp
    0x2226846: ret
    0x2226847: jmp    222684d
    0x2226849: jmp    222684d
    0x222684b: jmp    222684d
    0x222684d: mov    r14,rax
    0x2226850: mov    rdi,rsp
    0x2226853: call   1edcd30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>::~DefinitionReferenceCollection()@plt>
    0x2226858: mov    rdi,rbx
    0x222685b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226860: mov    rdi,r14
    0x2226863: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Building_GreatWorkValidObjectTypesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType> >
// XP2 pending 0x2227460
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Building_GreatWorkValidObjectTypesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType> >::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & referencedDefinitions) {
    /* XP2 assembly
    0x2227460: push   rbp
    0x2227461: push   r15
    0x2227463: push   r14
    0x2227465: push   r13
    0x2227467: push   r12
    0x2227469: push   rbx
    0x222746a: sub    rsp,0x18
    0x222746e: mov    r14,rdx
    0x2227471: mov    r12,rsi
    0x2227474: mov    rbx,rdi
    0x2227477: mov    rax,QWORD PTR [rbx]
    0x222747a: mov    r15,QWORD PTR [rax+0x18]
    0x222747e: call   1f8cb10 <GameCore::Definition::Building_GreatWorkValidObjectTypesPropertyBuilder::GetPropertySql()@plt>
    0x2227483: mov    edx,0xffffffff
    0x2227488: mov    rdi,rbx
    0x222748b: mov    rsi,rax
    0x222748e: call   r15
    0x2227491: mov    rbx,rax
    0x2227494: test   rbx,rbx
    0x2227497: je     2227558
    0x222749d: mov    rdi,r12
    0x22274a0: call   1eae1a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>::begin()@plt>
    0x22274a5: mov    r15,rax
    0x22274a8: mov    rdi,r12
    0x22274ab: call   1e0e0e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>::end()@plt>
    0x22274b0: mov    r12,rax
    0x22274b3: cmp    r15,r12
    0x22274b6: je     2227550
    0x22274bc: mov    r13,rsp
    0x22274bf: mov    rdi,r13
    0x22274c2: call   1f447e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>::DefinitionReferenceCollection()@plt>
    0x22274c7: mov    rax,QWORD PTR [rbx]
    0x22274ca: mov    rbp,QWORD PTR [rax+0x68]
    0x22274ce: mov    rdi,QWORD PTR [r15]
    0x22274d1: call   1e5de10 <GameCore::Definition::Building_GreatWork::GetDatabaseRowId() const@plt>
    0x22274d6: mov    esi,0x1
    0x22274db: mov    rdi,rbx
    0x22274de: mov    edx,eax
    0x22274e0: call   rbp
    0x22274e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22274f0: mov    rax,QWORD PTR [rbx]
    0x22274f3: mov    rdi,rbx
    0x22274f6: call   QWORD PTR [rax+0x20]
    0x22274f9: test   al,al
    0x22274fb: je     2227527
    0x22274fd: mov    rax,QWORD PTR [rbx]
    0x2227500: xor    esi,esi
    0x2227502: mov    rdi,rbx
    0x2227505: call   QWORD PTR [rax+0xf8]
    0x222750b: mov    rdi,r14
    0x222750e: mov    esi,eax
    0x2227510: call   1f15750 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::AtRow(int) const@plt>
    0x2227515: test   rax,rax
    0x2227518: je     22274f0
    0x222751a: mov    rdi,r13
    0x222751d: mov    rsi,rax
    0x2227520: call   1e92d90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>::push_back(GameCore::Definition::GreatWorkObjectType const*)@plt>
    0x2227525: jmp    22274f0
    0x2227527: mov    rdi,QWORD PTR [r15]
    0x222752a: mov    rsi,r13
    0x222752d: call   1f685f0 <GameCore::Definition::Building_GreatWorkValidObjectTypesPropertyBuilder::AssignProperty(GameCore::Definition::Building_GreatWork*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>&&)@plt>
    0x2227532: mov    rax,QWORD PTR [rbx]
    0x2227535: mov    rdi,rbx
    0x2227538: call   QWORD PTR [rax+0x38]
    0x222753b: mov    rdi,r13
    0x222753e: call   1e21f20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>::~DefinitionReferenceCollection()@plt>
    0x2227543: add    r15,0x8
    0x2227547: cmp    r15,r12
    0x222754a: jne    22274bf
    0x2227550: mov    rdi,rbx
    0x2227553: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227558: add    rsp,0x18
    0x222755c: pop    rbx
    0x222755d: pop    r12
    0x222755f: pop    r13
    0x2227561: pop    r14
    0x2227563: pop    r15
    0x2227565: pop    rbp
    0x2227566: ret
    0x2227567: jmp    222756d
    0x2227569: jmp    222756d
    0x222756b: jmp    222756d
    0x222756d: mov    r14,rax
    0x2227570: mov    rdi,rsp
    0x2227573: call   1e21f20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>::~DefinitionReferenceCollection()@plt>
    0x2227578: mov    rdi,rbx
    0x222757b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227580: mov    rdi,r14
    0x2227583: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicBoostCollectionRefPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost> >
// XP2 pending 0x2228700
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicBoostCollectionRefPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & referencedDefinitions) {
    /* XP2 assembly
    0x2228700: push   rbp
    0x2228701: push   r15
    0x2228703: push   r14
    0x2228705: push   r13
    0x2228707: push   r12
    0x2228709: push   rbx
    0x222870a: sub    rsp,0x18
    0x222870e: mov    r14,rdx
    0x2228711: mov    r12,rsi
    0x2228714: mov    rbx,rdi
    0x2228717: mov    rax,QWORD PTR [rbx]
    0x222871a: mov    r15,QWORD PTR [rax+0x18]
    0x222871e: call   1eb6360 <GameCore::Definition::CivicBoostCollectionRefPropertyBuilder::GetPropertySql()@plt>
    0x2228723: mov    edx,0xffffffff
    0x2228728: mov    rdi,rbx
    0x222872b: mov    rsi,rax
    0x222872e: call   r15
    0x2228731: mov    rbx,rax
    0x2228734: test   rbx,rbx
    0x2228737: je     22287f8
    0x222873d: mov    rdi,r12
    0x2228740: call   1e8f1d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin()@plt>
    0x2228745: mov    r15,rax
    0x2228748: mov    rdi,r12
    0x222874b: call   1e2f810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end()@plt>
    0x2228750: mov    r12,rax
    0x2228753: cmp    r15,r12
    0x2228756: je     22287f0
    0x222875c: mov    r13,rsp
    0x222875f: mov    rdi,r13
    0x2228762: call   1ef0d90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::DefinitionReferenceCollection()@plt>
    0x2228767: mov    rax,QWORD PTR [rbx]
    0x222876a: mov    rbp,QWORD PTR [rax+0x68]
    0x222876e: mov    rdi,QWORD PTR [r15]
    0x2228771: call   1e029c0 <GameCore::Definition::Civic::GetDatabaseRowId() const@plt>
    0x2228776: mov    esi,0x1
    0x222877b: mov    rdi,rbx
    0x222877e: mov    edx,eax
    0x2228780: call   rbp
    0x2228782: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2228790: mov    rax,QWORD PTR [rbx]
    0x2228793: mov    rdi,rbx
    0x2228796: call   QWORD PTR [rax+0x20]
    0x2228799: test   al,al
    0x222879b: je     22287c7
    0x222879d: mov    rax,QWORD PTR [rbx]
    0x22287a0: xor    esi,esi
    0x22287a2: mov    rdi,rbx
    0x22287a5: call   QWORD PTR [rax+0xf8]
    0x22287ab: mov    rdi,r14
    0x22287ae: mov    esi,eax
    0x22287b0: call   1e7bf30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::AtRow(int) const@plt>
    0x22287b5: test   rax,rax
    0x22287b8: je     2228790
    0x22287ba: mov    rdi,r13
    0x22287bd: mov    rsi,rax
    0x22287c0: call   1f607c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::push_back(GameCore::Definition::Boost const*)@plt>
    0x22287c5: jmp    2228790
    0x22287c7: mov    rdi,QWORD PTR [r15]
    0x22287ca: mov    rsi,r13
    0x22287cd: call   1f03ab0 <GameCore::Definition::CivicBoostCollectionRefPropertyBuilder::AssignProperty(GameCore::Definition::Civic*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>&&)@plt>
    0x22287d2: mov    rax,QWORD PTR [rbx]
    0x22287d5: mov    rdi,rbx
    0x22287d8: call   QWORD PTR [rax+0x38]
    0x22287db: mov    rdi,r13
    0x22287de: call   1f41690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::~DefinitionReferenceCollection()@plt>
    0x22287e3: add    r15,0x8
    0x22287e7: cmp    r15,r12
    0x22287ea: jne    222875f
    0x22287f0: mov    rdi,rbx
    0x22287f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22287f8: add    rsp,0x18
    0x22287fc: pop    rbx
    0x22287fd: pop    r12
    0x22287ff: pop    r13
    0x2228801: pop    r14
    0x2228803: pop    r15
    0x2228805: pop    rbp
    0x2228806: ret
    0x2228807: jmp    222880d
    0x2228809: jmp    222880d
    0x222880b: jmp    222880d
    0x222880d: mov    r14,rax
    0x2228810: mov    rdi,rsp
    0x2228813: call   1f41690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::~DefinitionReferenceCollection()@plt>
    0x2228818: mov    rdi,rbx
    0x222881b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228820: mov    rdi,r14
    0x2228823: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >
// XP2 pending 0x2228830
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2228830: push   rbp
    0x2228831: push   r15
    0x2228833: push   r14
    0x2228835: push   r13
    0x2228837: push   r12
    0x2228839: push   rbx
    0x222883a: sub    rsp,0x18
    0x222883e: mov    r14,rdx
    0x2228841: mov    r12,rsi
    0x2228844: mov    rbx,rdi
    0x2228847: mov    rax,QWORD PTR [rbx]
    0x222884a: mov    r15,QWORD PTR [rax+0x18]
    0x222884e: call   1f74850 <GameCore::Definition::CivicBuildingCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x2228853: mov    edx,0xffffffff
    0x2228858: mov    rdi,rbx
    0x222885b: mov    rsi,rax
    0x222885e: call   r15
    0x2228861: mov    rbx,rax
    0x2228864: test   rbx,rbx
    0x2228867: je     2228928
    0x222886d: mov    rdi,r12
    0x2228870: call   1e8f1d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin()@plt>
    0x2228875: mov    r15,rax
    0x2228878: mov    rdi,r12
    0x222887b: call   1e2f810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end()@plt>
    0x2228880: mov    r12,rax
    0x2228883: cmp    r15,r12
    0x2228886: je     2228920
    0x222888c: mov    r13,rsp
    0x222888f: mov    rdi,r13
    0x2228892: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x2228897: mov    rax,QWORD PTR [rbx]
    0x222889a: mov    rbp,QWORD PTR [rax+0x68]
    0x222889e: mov    rdi,QWORD PTR [r15]
    0x22288a1: call   1e029c0 <GameCore::Definition::Civic::GetDatabaseRowId() const@plt>
    0x22288a6: mov    esi,0x1
    0x22288ab: mov    rdi,rbx
    0x22288ae: mov    edx,eax
    0x22288b0: call   rbp
    0x22288b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22288c0: mov    rax,QWORD PTR [rbx]
    0x22288c3: mov    rdi,rbx
    0x22288c6: call   QWORD PTR [rax+0x20]
    0x22288c9: test   al,al
    0x22288cb: je     22288f7
    0x22288cd: mov    rax,QWORD PTR [rbx]
    0x22288d0: xor    esi,esi
    0x22288d2: mov    rdi,rbx
    0x22288d5: call   QWORD PTR [rax+0xf8]
    0x22288db: mov    rdi,r14
    0x22288de: mov    esi,eax
    0x22288e0: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x22288e5: test   rax,rax
    0x22288e8: je     22288c0
    0x22288ea: mov    rdi,r13
    0x22288ed: mov    rsi,rax
    0x22288f0: call   1f5bd80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::push_back(GameCore::Definition::Building const*)@plt>
    0x22288f5: jmp    22288c0
    0x22288f7: mov    rdi,QWORD PTR [r15]
    0x22288fa: mov    rsi,r13
    0x22288fd: call   1f0eb70 <GameCore::Definition::CivicBuildingCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Civic*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    0x2228902: mov    rax,QWORD PTR [rbx]
    0x2228905: mov    rdi,rbx
    0x2228908: call   QWORD PTR [rax+0x38]
    0x222890b: mov    rdi,r13
    0x222890e: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2228913: add    r15,0x8
    0x2228917: cmp    r15,r12
    0x222891a: jne    222888f
    0x2228920: mov    rdi,rbx
    0x2228923: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228928: add    rsp,0x18
    0x222892c: pop    rbx
    0x222892d: pop    r12
    0x222892f: pop    r13
    0x2228931: pop    r14
    0x2228933: pop    r15
    0x2228935: pop    rbp
    0x2228936: ret
    0x2228937: jmp    222893d
    0x2228939: jmp    222893d
    0x222893b: jmp    222893d
    0x222893d: mov    r14,rax
    0x2228940: mov    rdi,rsp
    0x2228943: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2228948: mov    rdi,rbx
    0x222894b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228950: mov    rdi,r14
    0x2228953: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicDistrictCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District> >
// XP2 pending 0x2228960
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicDistrictCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2228960: push   rbp
    0x2228961: push   r15
    0x2228963: push   r14
    0x2228965: push   r13
    0x2228967: push   r12
    0x2228969: push   rbx
    0x222896a: sub    rsp,0x18
    0x222896e: mov    r14,rdx
    0x2228971: mov    r12,rsi
    0x2228974: mov    rbx,rdi
    0x2228977: mov    rax,QWORD PTR [rbx]
    0x222897a: mov    r15,QWORD PTR [rax+0x18]
    0x222897e: call   1edcc90 <GameCore::Definition::CivicDistrictCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x2228983: mov    edx,0xffffffff
    0x2228988: mov    rdi,rbx
    0x222898b: mov    rsi,rax
    0x222898e: call   r15
    0x2228991: mov    rbx,rax
    0x2228994: test   rbx,rbx
    0x2228997: je     2228a58
    0x222899d: mov    rdi,r12
    0x22289a0: call   1e8f1d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin()@plt>
    0x22289a5: mov    r15,rax
    0x22289a8: mov    rdi,r12
    0x22289ab: call   1e2f810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end()@plt>
    0x22289b0: mov    r12,rax
    0x22289b3: cmp    r15,r12
    0x22289b6: je     2228a50
    0x22289bc: mov    r13,rsp
    0x22289bf: mov    rdi,r13
    0x22289c2: call   1e50490 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::DefinitionReferenceCollection()@plt>
    0x22289c7: mov    rax,QWORD PTR [rbx]
    0x22289ca: mov    rbp,QWORD PTR [rax+0x68]
    0x22289ce: mov    rdi,QWORD PTR [r15]
    0x22289d1: call   1e029c0 <GameCore::Definition::Civic::GetDatabaseRowId() const@plt>
    0x22289d6: mov    esi,0x1
    0x22289db: mov    rdi,rbx
    0x22289de: mov    edx,eax
    0x22289e0: call   rbp
    0x22289e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22289f0: mov    rax,QWORD PTR [rbx]
    0x22289f3: mov    rdi,rbx
    0x22289f6: call   QWORD PTR [rax+0x20]
    0x22289f9: test   al,al
    0x22289fb: je     2228a27
    0x22289fd: mov    rax,QWORD PTR [rbx]
    0x2228a00: xor    esi,esi
    0x2228a02: mov    rdi,rbx
    0x2228a05: call   QWORD PTR [rax+0xf8]
    0x2228a0b: mov    rdi,r14
    0x2228a0e: mov    esi,eax
    0x2228a10: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x2228a15: test   rax,rax
    0x2228a18: je     22289f0
    0x2228a1a: mov    rdi,r13
    0x2228a1d: mov    rsi,rax
    0x2228a20: call   1e44820 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::push_back(GameCore::Definition::District const*)@plt>
    0x2228a25: jmp    22289f0
    0x2228a27: mov    rdi,QWORD PTR [r15]
    0x2228a2a: mov    rsi,r13
    0x2228a2d: call   1f80be0 <GameCore::Definition::CivicDistrictCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Civic*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>&&)@plt>
    0x2228a32: mov    rax,QWORD PTR [rbx]
    0x2228a35: mov    rdi,rbx
    0x2228a38: call   QWORD PTR [rax+0x38]
    0x2228a3b: mov    rdi,r13
    0x2228a3e: call   1f87b20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::~DefinitionReferenceCollection()@plt>
    0x2228a43: add    r15,0x8
    0x2228a47: cmp    r15,r12
    0x2228a4a: jne    22289bf
    0x2228a50: mov    rdi,rbx
    0x2228a53: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228a58: add    rsp,0x18
    0x2228a5c: pop    rbx
    0x2228a5d: pop    r12
    0x2228a5f: pop    r13
    0x2228a61: pop    r14
    0x2228a63: pop    r15
    0x2228a65: pop    rbp
    0x2228a66: ret
    0x2228a67: jmp    2228a6d
    0x2228a69: jmp    2228a6d
    0x2228a6b: jmp    2228a6d
    0x2228a6d: mov    r14,rax
    0x2228a70: mov    rdi,rsp
    0x2228a73: call   1f87b20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::~DefinitionReferenceCollection()@plt>
    0x2228a78: mov    rdi,rbx
    0x2228a7b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228a80: mov    rdi,r14
    0x2228a83: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government> >
// XP2 pending 0x2228b90
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & referencedDefinitions) {
    /* XP2 assembly
    0x2228b90: push   rbp
    0x2228b91: push   r15
    0x2228b93: push   r14
    0x2228b95: push   r13
    0x2228b97: push   r12
    0x2228b99: push   rbx
    0x2228b9a: sub    rsp,0x18
    0x2228b9e: mov    r14,rdx
    0x2228ba1: mov    r12,rsi
    0x2228ba4: mov    rbx,rdi
    0x2228ba7: mov    rax,QWORD PTR [rbx]
    0x2228baa: mov    r15,QWORD PTR [rax+0x18]
    0x2228bae: call   1e0fe60 <GameCore::Definition::CivicGovernmentCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2228bb3: mov    edx,0xffffffff
    0x2228bb8: mov    rdi,rbx
    0x2228bbb: mov    rsi,rax
    0x2228bbe: call   r15
    0x2228bc1: mov    rbx,rax
    0x2228bc4: test   rbx,rbx
    0x2228bc7: je     2228c88
    0x2228bcd: mov    rdi,r12
    0x2228bd0: call   1e8f1d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin()@plt>
    0x2228bd5: mov    r15,rax
    0x2228bd8: mov    rdi,r12
    0x2228bdb: call   1e2f810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end()@plt>
    0x2228be0: mov    r12,rax
    0x2228be3: cmp    r15,r12
    0x2228be6: je     2228c80
    0x2228bec: mov    r13,rsp
    0x2228bef: mov    rdi,r13
    0x2228bf2: call   1ef0360 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::DefinitionReferenceCollection()@plt>
    0x2228bf7: mov    rax,QWORD PTR [rbx]
    0x2228bfa: mov    rbp,QWORD PTR [rax+0x68]
    0x2228bfe: mov    rdi,QWORD PTR [r15]
    0x2228c01: call   1e029c0 <GameCore::Definition::Civic::GetDatabaseRowId() const@plt>
    0x2228c06: mov    esi,0x1
    0x2228c0b: mov    rdi,rbx
    0x2228c0e: mov    edx,eax
    0x2228c10: call   rbp
    0x2228c12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2228c20: mov    rax,QWORD PTR [rbx]
    0x2228c23: mov    rdi,rbx
    0x2228c26: call   QWORD PTR [rax+0x20]
    0x2228c29: test   al,al
    0x2228c2b: je     2228c57
    0x2228c2d: mov    rax,QWORD PTR [rbx]
    0x2228c30: xor    esi,esi
    0x2228c32: mov    rdi,rbx
    0x2228c35: call   QWORD PTR [rax+0xf8]
    0x2228c3b: mov    rdi,r14
    0x2228c3e: mov    esi,eax
    0x2228c40: call   1e12d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::AtRow(int) const@plt>
    0x2228c45: test   rax,rax
    0x2228c48: je     2228c20
    0x2228c4a: mov    rdi,r13
    0x2228c4d: mov    rsi,rax
    0x2228c50: call   1f4efd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::push_back(GameCore::Definition::Government const*)@plt>
    0x2228c55: jmp    2228c20
    0x2228c57: mov    rdi,QWORD PTR [r15]
    0x2228c5a: mov    rsi,r13
    0x2228c5d: call   1e08a30 <GameCore::Definition::CivicGovernmentCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>&&)@plt>
    0x2228c62: mov    rax,QWORD PTR [rbx]
    0x2228c65: mov    rdi,rbx
    0x2228c68: call   QWORD PTR [rax+0x38]
    0x2228c6b: mov    rdi,r13
    0x2228c6e: call   1ea6d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::~DefinitionReferenceCollection()@plt>
    0x2228c73: add    r15,0x8
    0x2228c77: cmp    r15,r12
    0x2228c7a: jne    2228bef
    0x2228c80: mov    rdi,rbx
    0x2228c83: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228c88: add    rsp,0x18
    0x2228c8c: pop    rbx
    0x2228c8d: pop    r12
    0x2228c8f: pop    r13
    0x2228c91: pop    r14
    0x2228c93: pop    r15
    0x2228c95: pop    rbp
    0x2228c96: ret
    0x2228c97: jmp    2228c9d
    0x2228c99: jmp    2228c9d
    0x2228c9b: jmp    2228c9d
    0x2228c9d: mov    r14,rax
    0x2228ca0: mov    rdi,rsp
    0x2228ca3: call   1ea6d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::~DefinitionReferenceCollection()@plt>
    0x2228ca8: mov    rdi,rbx
    0x2228cab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228cb0: mov    rdi,r14
    0x2228cb3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228b90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicMandatoryObsoleteCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
// XP2 pending 0x2228df0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicMandatoryObsoleteCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2228df0: push   rbp
    0x2228df1: push   r15
    0x2228df3: push   r14
    0x2228df5: push   r13
    0x2228df7: push   r12
    0x2228df9: push   rbx
    0x2228dfa: sub    rsp,0x18
    0x2228dfe: mov    r14,rdx
    0x2228e01: mov    r12,rsi
    0x2228e04: mov    rbx,rdi
    0x2228e07: mov    rax,QWORD PTR [rbx]
    0x2228e0a: mov    r15,QWORD PTR [rax+0x18]
    0x2228e0e: call   1eb1700 <GameCore::Definition::CivicMandatoryObsoleteCivicCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2228e13: mov    edx,0xffffffff
    0x2228e18: mov    rdi,rbx
    0x2228e1b: mov    rsi,rax
    0x2228e1e: call   r15
    0x2228e21: mov    rbx,rax
    0x2228e24: test   rbx,rbx
    0x2228e27: je     2228ee8
    0x2228e2d: mov    rdi,r12
    0x2228e30: call   1e8f1d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin()@plt>
    0x2228e35: mov    r15,rax
    0x2228e38: mov    rdi,r12
    0x2228e3b: call   1e2f810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end()@plt>
    0x2228e40: mov    r12,rax
    0x2228e43: cmp    r15,r12
    0x2228e46: je     2228ee0
    0x2228e4c: mov    r13,rsp
    0x2228e4f: mov    rdi,r13
    0x2228e52: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x2228e57: mov    rax,QWORD PTR [rbx]
    0x2228e5a: mov    rbp,QWORD PTR [rax+0x68]
    0x2228e5e: mov    rdi,QWORD PTR [r15]
    0x2228e61: call   1e029c0 <GameCore::Definition::Civic::GetDatabaseRowId() const@plt>
    0x2228e66: mov    esi,0x1
    0x2228e6b: mov    rdi,rbx
    0x2228e6e: mov    edx,eax
    0x2228e70: call   rbp
    0x2228e72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2228e80: mov    rax,QWORD PTR [rbx]
    0x2228e83: mov    rdi,rbx
    0x2228e86: call   QWORD PTR [rax+0x20]
    0x2228e89: test   al,al
    0x2228e8b: je     2228eb7
    0x2228e8d: mov    rax,QWORD PTR [rbx]
    0x2228e90: xor    esi,esi
    0x2228e92: mov    rdi,rbx
    0x2228e95: call   QWORD PTR [rax+0xf8]
    0x2228e9b: mov    rdi,r14
    0x2228e9e: mov    esi,eax
    0x2228ea0: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2228ea5: test   rax,rax
    0x2228ea8: je     2228e80
    0x2228eaa: mov    rdi,r13
    0x2228ead: mov    rsi,rax
    0x2228eb0: call   1f08ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::push_back(GameCore::Definition::Unit const*)@plt>
    0x2228eb5: jmp    2228e80
    0x2228eb7: mov    rdi,QWORD PTR [r15]
    0x2228eba: mov    rsi,r13
    0x2228ebd: call   1e94d50 <GameCore::Definition::CivicMandatoryObsoleteCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    0x2228ec2: mov    rax,QWORD PTR [rbx]
    0x2228ec5: mov    rdi,rbx
    0x2228ec8: call   QWORD PTR [rax+0x38]
    0x2228ecb: mov    rdi,r13
    0x2228ece: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2228ed3: add    r15,0x8
    0x2228ed7: cmp    r15,r12
    0x2228eda: jne    2228e4f
    0x2228ee0: mov    rdi,rbx
    0x2228ee3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228ee8: add    rsp,0x18
    0x2228eec: pop    rbx
    0x2228eed: pop    r12
    0x2228eef: pop    r13
    0x2228ef1: pop    r14
    0x2228ef3: pop    r15
    0x2228ef5: pop    rbp
    0x2228ef6: ret
    0x2228ef7: jmp    2228efd
    0x2228ef9: jmp    2228efd
    0x2228efb: jmp    2228efd
    0x2228efd: mov    r14,rax
    0x2228f00: mov    rdi,rsp
    0x2228f03: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2228f08: mov    rdi,rbx
    0x2228f0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228f10: mov    rdi,r14
    0x2228f13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicObsoleteCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
// XP2 pending 0x2228f20
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicObsoleteCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2228f20: push   rbp
    0x2228f21: push   r15
    0x2228f23: push   r14
    0x2228f25: push   r13
    0x2228f27: push   r12
    0x2228f29: push   rbx
    0x2228f2a: sub    rsp,0x18
    0x2228f2e: mov    r14,rdx
    0x2228f31: mov    r12,rsi
    0x2228f34: mov    rbx,rdi
    0x2228f37: mov    rax,QWORD PTR [rbx]
    0x2228f3a: mov    r15,QWORD PTR [rax+0x18]
    0x2228f3e: call   1f0eb80 <GameCore::Definition::CivicObsoleteCivicCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2228f43: mov    edx,0xffffffff
    0x2228f48: mov    rdi,rbx
    0x2228f4b: mov    rsi,rax
    0x2228f4e: call   r15
    0x2228f51: mov    rbx,rax
    0x2228f54: test   rbx,rbx
    0x2228f57: je     2229018
    0x2228f5d: mov    rdi,r12
    0x2228f60: call   1e8f1d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin()@plt>
    0x2228f65: mov    r15,rax
    0x2228f68: mov    rdi,r12
    0x2228f6b: call   1e2f810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end()@plt>
    0x2228f70: mov    r12,rax
    0x2228f73: cmp    r15,r12
    0x2228f76: je     2229010
    0x2228f7c: mov    r13,rsp
    0x2228f7f: mov    rdi,r13
    0x2228f82: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x2228f87: mov    rax,QWORD PTR [rbx]
    0x2228f8a: mov    rbp,QWORD PTR [rax+0x68]
    0x2228f8e: mov    rdi,QWORD PTR [r15]
    0x2228f91: call   1e029c0 <GameCore::Definition::Civic::GetDatabaseRowId() const@plt>
    0x2228f96: mov    esi,0x1
    0x2228f9b: mov    rdi,rbx
    0x2228f9e: mov    edx,eax
    0x2228fa0: call   rbp
    0x2228fa2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2228fb0: mov    rax,QWORD PTR [rbx]
    0x2228fb3: mov    rdi,rbx
    0x2228fb6: call   QWORD PTR [rax+0x20]
    0x2228fb9: test   al,al
    0x2228fbb: je     2228fe7
    0x2228fbd: mov    rax,QWORD PTR [rbx]
    0x2228fc0: xor    esi,esi
    0x2228fc2: mov    rdi,rbx
    0x2228fc5: call   QWORD PTR [rax+0xf8]
    0x2228fcb: mov    rdi,r14
    0x2228fce: mov    esi,eax
    0x2228fd0: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2228fd5: test   rax,rax
    0x2228fd8: je     2228fb0
    0x2228fda: mov    rdi,r13
    0x2228fdd: mov    rsi,rax
    0x2228fe0: call   1f08ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::push_back(GameCore::Definition::Unit const*)@plt>
    0x2228fe5: jmp    2228fb0
    0x2228fe7: mov    rdi,QWORD PTR [r15]
    0x2228fea: mov    rsi,r13
    0x2228fed: call   1e4c9c0 <GameCore::Definition::CivicObsoleteCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    0x2228ff2: mov    rax,QWORD PTR [rbx]
    0x2228ff5: mov    rdi,rbx
    0x2228ff8: call   QWORD PTR [rax+0x38]
    0x2228ffb: mov    rdi,r13
    0x2228ffe: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2229003: add    r15,0x8
    0x2229007: cmp    r15,r12
    0x222900a: jne    2228f7f
    0x2229010: mov    rdi,rbx
    0x2229013: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229018: add    rsp,0x18
    0x222901c: pop    rbx
    0x222901d: pop    r12
    0x222901f: pop    r13
    0x2229021: pop    r14
    0x2229023: pop    r15
    0x2229025: pop    rbp
    0x2229026: ret
    0x2229027: jmp    222902d
    0x2229029: jmp    222902d
    0x222902b: jmp    222902d
    0x222902d: mov    r14,rax
    0x2229030: mov    rdi,rsp
    0x2229033: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2229038: mov    rdi,rbx
    0x222903b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229040: mov    rdi,r14
    0x2229043: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicPrereqCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq> >
// XP2 pending 0x2229180
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicPrereqCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> & referencedDefinitions) {
    /* XP2 assembly
    0x2229180: push   rbp
    0x2229181: push   r15
    0x2229183: push   r14
    0x2229185: push   r13
    0x2229187: push   r12
    0x2229189: push   rbx
    0x222918a: sub    rsp,0x18
    0x222918e: mov    r14,rdx
    0x2229191: mov    r12,rsi
    0x2229194: mov    rbx,rdi
    0x2229197: mov    rax,QWORD PTR [rbx]
    0x222919a: mov    r15,QWORD PTR [rax+0x18]
    0x222919e: call   1e1efd0 <GameCore::Definition::CivicPrereqCivicCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22291a3: mov    edx,0xffffffff
    0x22291a8: mov    rdi,rbx
    0x22291ab: mov    rsi,rax
    0x22291ae: call   r15
    0x22291b1: mov    rbx,rax
    0x22291b4: test   rbx,rbx
    0x22291b7: je     2229278
    0x22291bd: mov    rdi,r12
    0x22291c0: call   1e8f1d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin()@plt>
    0x22291c5: mov    r15,rax
    0x22291c8: mov    rdi,r12
    0x22291cb: call   1e2f810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end()@plt>
    0x22291d0: mov    r12,rax
    0x22291d3: cmp    r15,r12
    0x22291d6: je     2229270
    0x22291dc: mov    r13,rsp
    0x22291df: mov    rdi,r13
    0x22291e2: call   1ee8640 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>::DefinitionReferenceCollection()@plt>
    0x22291e7: mov    rax,QWORD PTR [rbx]
    0x22291ea: mov    rbp,QWORD PTR [rax+0x68]
    0x22291ee: mov    rdi,QWORD PTR [r15]
    0x22291f1: call   1e029c0 <GameCore::Definition::Civic::GetDatabaseRowId() const@plt>
    0x22291f6: mov    esi,0x1
    0x22291fb: mov    rdi,rbx
    0x22291fe: mov    edx,eax
    0x2229200: call   rbp
    0x2229202: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2229210: mov    rax,QWORD PTR [rbx]
    0x2229213: mov    rdi,rbx
    0x2229216: call   QWORD PTR [rax+0x20]
    0x2229219: test   al,al
    0x222921b: je     2229247
    0x222921d: mov    rax,QWORD PTR [rbx]
    0x2229220: xor    esi,esi
    0x2229222: mov    rdi,rbx
    0x2229225: call   QWORD PTR [rax+0xf8]
    0x222922b: mov    rdi,r14
    0x222922e: mov    esi,eax
    0x2229230: call   1e51960 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::AtRow(int) const@plt>
    0x2229235: test   rax,rax
    0x2229238: je     2229210
    0x222923a: mov    rdi,r13
    0x222923d: mov    rsi,rax
    0x2229240: call   1e37250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>::push_back(GameCore::Definition::CivicPrereq const*)@plt>
    0x2229245: jmp    2229210
    0x2229247: mov    rdi,QWORD PTR [r15]
    0x222924a: mov    rsi,r13
    0x222924d: call   1f98140 <GameCore::Definition::CivicPrereqCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>&&)@plt>
    0x2229252: mov    rax,QWORD PTR [rbx]
    0x2229255: mov    rdi,rbx
    0x2229258: call   QWORD PTR [rax+0x38]
    0x222925b: mov    rdi,r13
    0x222925e: call   1e48040 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>::~DefinitionReferenceCollection()@plt>
    0x2229263: add    r15,0x8
    0x2229267: cmp    r15,r12
    0x222926a: jne    22291df
    0x2229270: mov    rdi,rbx
    0x2229273: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229278: add    rsp,0x18
    0x222927c: pop    rbx
    0x222927d: pop    r12
    0x222927f: pop    r13
    0x2229281: pop    r14
    0x2229283: pop    r15
    0x2229285: pop    rbp
    0x2229286: ret
    0x2229287: jmp    222928d
    0x2229289: jmp    222928d
    0x222928b: jmp    222928d
    0x222928d: mov    r14,rax
    0x2229290: mov    rdi,rsp
    0x2229293: call   1e48040 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>::~DefinitionReferenceCollection()@plt>
    0x2229298: mov    rdi,rbx
    0x222929b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22292a0: mov    rdi,r14
    0x22292a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2229180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
// XP2 pending 0x22293e0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x22293e0: push   rbp
    0x22293e1: push   r15
    0x22293e3: push   r14
    0x22293e5: push   r13
    0x22293e7: push   r12
    0x22293e9: push   rbx
    0x22293ea: sub    rsp,0x18
    0x22293ee: mov    r14,rdx
    0x22293f1: mov    r12,rsi
    0x22293f4: mov    rbx,rdi
    0x22293f7: mov    rax,QWORD PTR [rbx]
    0x22293fa: mov    r15,QWORD PTR [rax+0x18]
    0x22293fe: call   1e60cd0 <GameCore::Definition::CivicUnitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2229403: mov    edx,0xffffffff
    0x2229408: mov    rdi,rbx
    0x222940b: mov    rsi,rax
    0x222940e: call   r15
    0x2229411: mov    rbx,rax
    0x2229414: test   rbx,rbx
    0x2229417: je     22294d8
    0x222941d: mov    rdi,r12
    0x2229420: call   1e8f1d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin()@plt>
    0x2229425: mov    r15,rax
    0x2229428: mov    rdi,r12
    0x222942b: call   1e2f810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end()@plt>
    0x2229430: mov    r12,rax
    0x2229433: cmp    r15,r12
    0x2229436: je     22294d0
    0x222943c: mov    r13,rsp
    0x222943f: mov    rdi,r13
    0x2229442: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x2229447: mov    rax,QWORD PTR [rbx]
    0x222944a: mov    rbp,QWORD PTR [rax+0x68]
    0x222944e: mov    rdi,QWORD PTR [r15]
    0x2229451: call   1e029c0 <GameCore::Definition::Civic::GetDatabaseRowId() const@plt>
    0x2229456: mov    esi,0x1
    0x222945b: mov    rdi,rbx
    0x222945e: mov    edx,eax
    0x2229460: call   rbp
    0x2229462: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2229470: mov    rax,QWORD PTR [rbx]
    0x2229473: mov    rdi,rbx
    0x2229476: call   QWORD PTR [rax+0x20]
    0x2229479: test   al,al
    0x222947b: je     22294a7
    0x222947d: mov    rax,QWORD PTR [rbx]
    0x2229480: xor    esi,esi
    0x2229482: mov    rdi,rbx
    0x2229485: call   QWORD PTR [rax+0xf8]
    0x222948b: mov    rdi,r14
    0x222948e: mov    esi,eax
    0x2229490: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2229495: test   rax,rax
    0x2229498: je     2229470
    0x222949a: mov    rdi,r13
    0x222949d: mov    rsi,rax
    0x22294a0: call   1f08ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::push_back(GameCore::Definition::Unit const*)@plt>
    0x22294a5: jmp    2229470
    0x22294a7: mov    rdi,QWORD PTR [r15]
    0x22294aa: mov    rsi,r13
    0x22294ad: call   1f2f8e0 <GameCore::Definition::CivicUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    0x22294b2: mov    rax,QWORD PTR [rbx]
    0x22294b5: mov    rdi,rbx
    0x22294b8: call   QWORD PTR [rax+0x38]
    0x22294bb: mov    rdi,r13
    0x22294be: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x22294c3: add    r15,0x8
    0x22294c7: cmp    r15,r12
    0x22294ca: jne    222943f
    0x22294d0: mov    rdi,rbx
    0x22294d3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22294d8: add    rsp,0x18
    0x22294dc: pop    rbx
    0x22294dd: pop    r12
    0x22294df: pop    r13
    0x22294e1: pop    r14
    0x22294e3: pop    r15
    0x22294e5: pop    rbp
    0x22294e6: ret
    0x22294e7: jmp    22294ed
    0x22294e9: jmp    22294ed
    0x22294eb: jmp    22294ed
    0x22294ed: mov    r14,rax
    0x22294f0: mov    rdi,rsp
    0x22294f3: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x22294f8: mov    rdi,rbx
    0x22294fb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229500: mov    rdi,r14
    0x2229503: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22293e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationCitizenNameCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName> >
// XP2 pending 0x2229aa0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationCitizenNameCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName> & referencedDefinitions) {
    /* XP2 assembly
    0x2229aa0: push   rbp
    0x2229aa1: push   r15
    0x2229aa3: push   r14
    0x2229aa5: push   r13
    0x2229aa7: push   r12
    0x2229aa9: push   rbx
    0x2229aaa: sub    rsp,0x18
    0x2229aae: mov    r14,rdx
    0x2229ab1: mov    r12,rsi
    0x2229ab4: mov    rbx,rdi
    0x2229ab7: mov    rax,QWORD PTR [rbx]
    0x2229aba: mov    r15,QWORD PTR [rax+0x18]
    0x2229abe: call   1e53ee0 <GameCore::Definition::CivilizationCitizenNameCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2229ac3: mov    edx,0xffffffff
    0x2229ac8: mov    rdi,rbx
    0x2229acb: mov    rsi,rax
    0x2229ace: call   r15
    0x2229ad1: mov    rbx,rax
    0x2229ad4: test   rbx,rbx
    0x2229ad7: je     2229b98
    0x2229add: mov    rdi,r12
    0x2229ae0: call   1fa6c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::begin()@plt>
    0x2229ae5: mov    r15,rax
    0x2229ae8: mov    rdi,r12
    0x2229aeb: call   1e3b350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::end()@plt>
    0x2229af0: mov    r12,rax
    0x2229af3: cmp    r15,r12
    0x2229af6: je     2229b90
    0x2229afc: mov    r13,rsp
    0x2229aff: mov    rdi,r13
    0x2229b02: call   1e66700 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>::DefinitionReferenceCollection()@plt>
    0x2229b07: mov    rax,QWORD PTR [rbx]
    0x2229b0a: mov    rbp,QWORD PTR [rax+0x68]
    0x2229b0e: mov    rdi,QWORD PTR [r15]
    0x2229b11: call   1e919b0 <GameCore::Definition::Civilization::GetDatabaseRowId() const@plt>
    0x2229b16: mov    esi,0x1
    0x2229b1b: mov    rdi,rbx
    0x2229b1e: mov    edx,eax
    0x2229b20: call   rbp
    0x2229b22: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2229b30: mov    rax,QWORD PTR [rbx]
    0x2229b33: mov    rdi,rbx
    0x2229b36: call   QWORD PTR [rax+0x20]
    0x2229b39: test   al,al
    0x2229b3b: je     2229b67
    0x2229b3d: mov    rax,QWORD PTR [rbx]
    0x2229b40: xor    esi,esi
    0x2229b42: mov    rdi,rbx
    0x2229b45: call   QWORD PTR [rax+0xf8]
    0x2229b4b: mov    rdi,r14
    0x2229b4e: mov    esi,eax
    0x2229b50: call   1ee2c30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>::AtRow(int) const@plt>
    0x2229b55: test   rax,rax
    0x2229b58: je     2229b30
    0x2229b5a: mov    rdi,r13
    0x2229b5d: mov    rsi,rax
    0x2229b60: call   1f0d7d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>::push_back(GameCore::Definition::CivilizationCitizenName const*)@plt>
    0x2229b65: jmp    2229b30
    0x2229b67: mov    rdi,QWORD PTR [r15]
    0x2229b6a: mov    rsi,r13
    0x2229b6d: call   1fb4550 <GameCore::Definition::CivilizationCitizenNameCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>&&)@plt>
    0x2229b72: mov    rax,QWORD PTR [rbx]
    0x2229b75: mov    rdi,rbx
    0x2229b78: call   QWORD PTR [rax+0x38]
    0x2229b7b: mov    rdi,r13
    0x2229b7e: call   1f3adc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>::~DefinitionReferenceCollection()@plt>
    0x2229b83: add    r15,0x8
    0x2229b87: cmp    r15,r12
    0x2229b8a: jne    2229aff
    0x2229b90: mov    rdi,rbx
    0x2229b93: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229b98: add    rsp,0x18
    0x2229b9c: pop    rbx
    0x2229b9d: pop    r12
    0x2229b9f: pop    r13
    0x2229ba1: pop    r14
    0x2229ba3: pop    r15
    0x2229ba5: pop    rbp
    0x2229ba6: ret
    0x2229ba7: jmp    2229bad
    0x2229ba9: jmp    2229bad
    0x2229bab: jmp    2229bad
    0x2229bad: mov    r14,rax
    0x2229bb0: mov    rdi,rsp
    0x2229bb3: call   1f3adc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>::~DefinitionReferenceCollection()@plt>
    0x2229bb8: mov    rdi,rbx
    0x2229bbb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229bc0: mov    rdi,r14
    0x2229bc3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2229aa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationCityNameCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName> >
// XP2 pending 0x2229bd0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationCityNameCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName> & referencedDefinitions) {
    /* XP2 assembly
    0x2229bd0: push   rbp
    0x2229bd1: push   r15
    0x2229bd3: push   r14
    0x2229bd5: push   r13
    0x2229bd7: push   r12
    0x2229bd9: push   rbx
    0x2229bda: sub    rsp,0x18
    0x2229bde: mov    r14,rdx
    0x2229be1: mov    r12,rsi
    0x2229be4: mov    rbx,rdi
    0x2229be7: mov    rax,QWORD PTR [rbx]
    0x2229bea: mov    r15,QWORD PTR [rax+0x18]
    0x2229bee: call   1f5ca80 <GameCore::Definition::CivilizationCityNameCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2229bf3: mov    edx,0xffffffff
    0x2229bf8: mov    rdi,rbx
    0x2229bfb: mov    rsi,rax
    0x2229bfe: call   r15
    0x2229c01: mov    rbx,rax
    0x2229c04: test   rbx,rbx
    0x2229c07: je     2229cc8
    0x2229c0d: mov    rdi,r12
    0x2229c10: call   1fa6c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::begin()@plt>
    0x2229c15: mov    r15,rax
    0x2229c18: mov    rdi,r12
    0x2229c1b: call   1e3b350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::end()@plt>
    0x2229c20: mov    r12,rax
    0x2229c23: cmp    r15,r12
    0x2229c26: je     2229cc0
    0x2229c2c: mov    r13,rsp
    0x2229c2f: mov    rdi,r13
    0x2229c32: call   1e3fa20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName>::DefinitionReferenceCollection()@plt>
    0x2229c37: mov    rax,QWORD PTR [rbx]
    0x2229c3a: mov    rbp,QWORD PTR [rax+0x68]
    0x2229c3e: mov    rdi,QWORD PTR [r15]
    0x2229c41: call   1e919b0 <GameCore::Definition::Civilization::GetDatabaseRowId() const@plt>
    0x2229c46: mov    esi,0x1
    0x2229c4b: mov    rdi,rbx
    0x2229c4e: mov    edx,eax
    0x2229c50: call   rbp
    0x2229c52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2229c60: mov    rax,QWORD PTR [rbx]
    0x2229c63: mov    rdi,rbx
    0x2229c66: call   QWORD PTR [rax+0x20]
    0x2229c69: test   al,al
    0x2229c6b: je     2229c97
    0x2229c6d: mov    rax,QWORD PTR [rbx]
    0x2229c70: xor    esi,esi
    0x2229c72: mov    rdi,rbx
    0x2229c75: call   QWORD PTR [rax+0xf8]
    0x2229c7b: mov    rdi,r14
    0x2229c7e: mov    esi,eax
    0x2229c80: call   1f37bd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>::AtRow(int) const@plt>
    0x2229c85: test   rax,rax
    0x2229c88: je     2229c60
    0x2229c8a: mov    rdi,r13
    0x2229c8d: mov    rsi,rax
    0x2229c90: call   1e79bc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName>::push_back(GameCore::Definition::CityName const*)@plt>
    0x2229c95: jmp    2229c60
    0x2229c97: mov    rdi,QWORD PTR [r15]
    0x2229c9a: mov    rsi,r13
    0x2229c9d: call   1f9e8f0 <GameCore::Definition::CivilizationCityNameCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName>&&)@plt>
    0x2229ca2: mov    rax,QWORD PTR [rbx]
    0x2229ca5: mov    rdi,rbx
    0x2229ca8: call   QWORD PTR [rax+0x38]
    0x2229cab: mov    rdi,r13
    0x2229cae: call   1e8c500 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName>::~DefinitionReferenceCollection()@plt>
    0x2229cb3: add    r15,0x8
    0x2229cb7: cmp    r15,r12
    0x2229cba: jne    2229c2f
    0x2229cc0: mov    rdi,rbx
    0x2229cc3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229cc8: add    rsp,0x18
    0x2229ccc: pop    rbx
    0x2229ccd: pop    r12
    0x2229ccf: pop    r13
    0x2229cd1: pop    r14
    0x2229cd3: pop    r15
    0x2229cd5: pop    rbp
    0x2229cd6: ret
    0x2229cd7: jmp    2229cdd
    0x2229cd9: jmp    2229cdd
    0x2229cdb: jmp    2229cdd
    0x2229cdd: mov    r14,rax
    0x2229ce0: mov    rdi,rsp
    0x2229ce3: call   1e8c500 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName>::~DefinitionReferenceCollection()@plt>
    0x2229ce8: mov    rdi,rbx
    0x2229ceb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229cf0: mov    rdi,r14
    0x2229cf3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2229bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationLevelDiplomaticStartCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState> >
// XP2 pending 0x222a6c0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationLevelDiplomaticStartCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> & referencedDefinitions) {
    /* XP2 assembly
    0x222a6c0: push   rbp
    0x222a6c1: push   r15
    0x222a6c3: push   r14
    0x222a6c5: push   r13
    0x222a6c7: push   r12
    0x222a6c9: push   rbx
    0x222a6ca: sub    rsp,0x18
    0x222a6ce: mov    r14,rdx
    0x222a6d1: mov    r12,rsi
    0x222a6d4: mov    rbx,rdi
    0x222a6d7: mov    rax,QWORD PTR [rbx]
    0x222a6da: mov    r15,QWORD PTR [rax+0x18]
    0x222a6de: call   1f54920 <GameCore::Definition::CivilizationLevelDiplomaticStartCollectionPropertyBuilder::GetPropertySql()@plt>
    0x222a6e3: mov    edx,0xffffffff
    0x222a6e8: mov    rdi,rbx
    0x222a6eb: mov    rsi,rax
    0x222a6ee: call   r15
    0x222a6f1: mov    rbx,rax
    0x222a6f4: test   rbx,rbx
    0x222a6f7: je     222a7b8
    0x222a6fd: mov    rdi,r12
    0x222a700: call   1f59860 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::begin()@plt>
    0x222a705: mov    r15,rax
    0x222a708: mov    rdi,r12
    0x222a70b: call   1fb2740 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::end()@plt>
    0x222a710: mov    r12,rax
    0x222a713: cmp    r15,r12
    0x222a716: je     222a7b0
    0x222a71c: mov    r13,rsp
    0x222a71f: mov    rdi,r13
    0x222a722: call   1ee6ae0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::DefinitionReferenceCollection()@plt>
    0x222a727: mov    rax,QWORD PTR [rbx]
    0x222a72a: mov    rbp,QWORD PTR [rax+0x68]
    0x222a72e: mov    rdi,QWORD PTR [r15]
    0x222a731: call   1f79790 <GameCore::Definition::CivilizationLevel::GetDatabaseRowId() const@plt>
    0x222a736: mov    esi,0x1
    0x222a73b: mov    rdi,rbx
    0x222a73e: mov    edx,eax
    0x222a740: call   rbp
    0x222a742: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222a750: mov    rax,QWORD PTR [rbx]
    0x222a753: mov    rdi,rbx
    0x222a756: call   QWORD PTR [rax+0x20]
    0x222a759: test   al,al
    0x222a75b: je     222a787
    0x222a75d: mov    rax,QWORD PTR [rbx]
    0x222a760: xor    esi,esi
    0x222a762: mov    rdi,rbx
    0x222a765: call   QWORD PTR [rax+0xf8]
    0x222a76b: mov    rdi,r14
    0x222a76e: mov    esi,eax
    0x222a770: call   1e73a60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::AtRow(int) const@plt>
    0x222a775: test   rax,rax
    0x222a778: je     222a750
    0x222a77a: mov    rdi,r13
    0x222a77d: mov    rsi,rax
    0x222a780: call   1f6d200 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::push_back(GameCore::Definition::DiplomaticStartState const*)@plt>
    0x222a785: jmp    222a750
    0x222a787: mov    rdi,QWORD PTR [r15]
    0x222a78a: mov    rsi,r13
    0x222a78d: call   1eb95e0 <GameCore::Definition::CivilizationLevelDiplomaticStartCollectionPropertyBuilder::AssignProperty(GameCore::Definition::CivilizationLevel*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>&&)@plt>
    0x222a792: mov    rax,QWORD PTR [rbx]
    0x222a795: mov    rdi,rbx
    0x222a798: call   QWORD PTR [rax+0x38]
    0x222a79b: mov    rdi,r13
    0x222a79e: call   1e2b8b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::~DefinitionReferenceCollection()@plt>
    0x222a7a3: add    r15,0x8
    0x222a7a7: cmp    r15,r12
    0x222a7aa: jne    222a71f
    0x222a7b0: mov    rdi,rbx
    0x222a7b3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222a7b8: add    rsp,0x18
    0x222a7bc: pop    rbx
    0x222a7bd: pop    r12
    0x222a7bf: pop    r13
    0x222a7c1: pop    r14
    0x222a7c3: pop    r15
    0x222a7c5: pop    rbp
    0x222a7c6: ret
    0x222a7c7: jmp    222a7cd
    0x222a7c9: jmp    222a7cd
    0x222a7cb: jmp    222a7cd
    0x222a7cd: mov    r14,rax
    0x222a7d0: mov    rdi,rsp
    0x222a7d3: call   1e2b8b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::~DefinitionReferenceCollection()@plt>
    0x222a7d8: mov    rdi,rbx
    0x222a7db: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222a7e0: mov    rdi,r14
    0x222a7e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222a6c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> >
// XP2 pending 0x2229d00
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> & referencedDefinitions) {
    /* XP2 assembly
    0x2229d00: push   rbp
    0x2229d01: push   r15
    0x2229d03: push   r14
    0x2229d05: push   r13
    0x2229d07: push   r12
    0x2229d09: push   rbx
    0x2229d0a: sub    rsp,0x18
    0x2229d0e: mov    r14,rdx
    0x2229d11: mov    r12,rsi
    0x2229d14: mov    rbx,rdi
    0x2229d17: mov    rax,QWORD PTR [rbx]
    0x2229d1a: mov    r15,QWORD PTR [rax+0x18]
    0x2229d1e: call   1e6c610 <GameCore::Definition::CivilizationReligionCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2229d23: mov    edx,0xffffffff
    0x2229d28: mov    rdi,rbx
    0x2229d2b: mov    rsi,rax
    0x2229d2e: call   r15
    0x2229d31: mov    rbx,rax
    0x2229d34: test   rbx,rbx
    0x2229d37: je     2229df8
    0x2229d3d: mov    rdi,r12
    0x2229d40: call   1fa6c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::begin()@plt>
    0x2229d45: mov    r15,rax
    0x2229d48: mov    rdi,r12
    0x2229d4b: call   1e3b350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::end()@plt>
    0x2229d50: mov    r12,rax
    0x2229d53: cmp    r15,r12
    0x2229d56: je     2229df0
    0x2229d5c: mov    r13,rsp
    0x2229d5f: mov    rdi,r13
    0x2229d62: call   1e829c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::DefinitionReferenceCollection()@plt>
    0x2229d67: mov    rax,QWORD PTR [rbx]
    0x2229d6a: mov    rbp,QWORD PTR [rax+0x68]
    0x2229d6e: mov    rdi,QWORD PTR [r15]
    0x2229d71: call   1e919b0 <GameCore::Definition::Civilization::GetDatabaseRowId() const@plt>
    0x2229d76: mov    esi,0x1
    0x2229d7b: mov    rdi,rbx
    0x2229d7e: mov    edx,eax
    0x2229d80: call   rbp
    0x2229d82: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2229d90: mov    rax,QWORD PTR [rbx]
    0x2229d93: mov    rdi,rbx
    0x2229d96: call   QWORD PTR [rax+0x20]
    0x2229d99: test   al,al
    0x2229d9b: je     2229dc7
    0x2229d9d: mov    rax,QWORD PTR [rbx]
    0x2229da0: xor    esi,esi
    0x2229da2: mov    rdi,rbx
    0x2229da5: call   QWORD PTR [rax+0xf8]
    0x2229dab: mov    rdi,r14
    0x2229dae: mov    esi,eax
    0x2229db0: call   1ef2190 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::AtRow(int) const@plt>
    0x2229db5: test   rax,rax
    0x2229db8: je     2229d90
    0x2229dba: mov    rdi,r13
    0x2229dbd: mov    rsi,rax
    0x2229dc0: call   1fa6420 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::push_back(GameCore::Definition::Religion const*)@plt>
    0x2229dc5: jmp    2229d90
    0x2229dc7: mov    rdi,QWORD PTR [r15]
    0x2229dca: mov    rsi,r13
    0x2229dcd: call   1f73ad0 <GameCore::Definition::CivilizationReligionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>&&)@plt>
    0x2229dd2: mov    rax,QWORD PTR [rbx]
    0x2229dd5: mov    rdi,rbx
    0x2229dd8: call   QWORD PTR [rax+0x38]
    0x2229ddb: mov    rdi,r13
    0x2229dde: call   1ea7960 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::~DefinitionReferenceCollection()@plt>
    0x2229de3: add    r15,0x8
    0x2229de7: cmp    r15,r12
    0x2229dea: jne    2229d5f
    0x2229df0: mov    rdi,rbx
    0x2229df3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229df8: add    rsp,0x18
    0x2229dfc: pop    rbx
    0x2229dfd: pop    r12
    0x2229dff: pop    r13
    0x2229e01: pop    r14
    0x2229e03: pop    r15
    0x2229e05: pop    rbp
    0x2229e06: ret
    0x2229e07: jmp    2229e0d
    0x2229e09: jmp    2229e0d
    0x2229e0b: jmp    2229e0d
    0x2229e0d: mov    r14,rax
    0x2229e10: mov    rdi,rsp
    0x2229e13: call   1ea7960 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::~DefinitionReferenceCollection()@plt>
    0x2229e18: mov    rdi,rbx
    0x2229e1b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229e20: mov    rdi,r14
    0x2229e23: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2229d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CommemorationTypeCommemorationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers> >
// XP2 pending 0x222aab0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CommemorationTypeCommemorationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>, GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers> & referencedDefinitions) {
    /* XP2 assembly
    0x222aab0: push   rbp
    0x222aab1: push   r15
    0x222aab3: push   r14
    0x222aab5: push   r13
    0x222aab7: push   r12
    0x222aab9: push   rbx
    0x222aaba: sub    rsp,0x18
    0x222aabe: mov    r14,rdx
    0x222aac1: mov    r12,rsi
    0x222aac4: mov    rbx,rdi
    0x222aac7: mov    rax,QWORD PTR [rbx]
    0x222aaca: mov    r15,QWORD PTR [rax+0x18]
    0x222aace: call   1f18040 <GameCore::Definition::CommemorationTypeCommemorationCollectionPropertyBuilder::GetPropertySql()@plt>
    0x222aad3: mov    edx,0xffffffff
    0x222aad8: mov    rdi,rbx
    0x222aadb: mov    rsi,rax
    0x222aade: call   r15
    0x222aae1: mov    rbx,rax
    0x222aae4: test   rbx,rbx
    0x222aae7: je     222aba8
    0x222aaed: mov    rdi,r12
    0x222aaf0: call   1ecb620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::begin()@plt>
    0x222aaf5: mov    r15,rax
    0x222aaf8: mov    rdi,r12
    0x222aafb: call   1e3e020 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::end()@plt>
    0x222ab00: mov    r12,rax
    0x222ab03: cmp    r15,r12
    0x222ab06: je     222aba0
    0x222ab0c: mov    r13,rsp
    0x222ab0f: mov    rdi,r13
    0x222ab12: call   1f94fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>::DefinitionReferenceCollection()@plt>
    0x222ab17: mov    rax,QWORD PTR [rbx]
    0x222ab1a: mov    rbp,QWORD PTR [rax+0x68]
    0x222ab1e: mov    rdi,QWORD PTR [r15]
    0x222ab21: call   1e155f0 <GameCore::Definition::CommemorationType::GetDatabaseRowId() const@plt>
    0x222ab26: mov    esi,0x1
    0x222ab2b: mov    rdi,rbx
    0x222ab2e: mov    edx,eax
    0x222ab30: call   rbp
    0x222ab32: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222ab40: mov    rax,QWORD PTR [rbx]
    0x222ab43: mov    rdi,rbx
    0x222ab46: call   QWORD PTR [rax+0x20]
    0x222ab49: test   al,al
    0x222ab4b: je     222ab77
    0x222ab4d: mov    rax,QWORD PTR [rbx]
    0x222ab50: xor    esi,esi
    0x222ab52: mov    rdi,rbx
    0x222ab55: call   QWORD PTR [rax+0xf8]
    0x222ab5b: mov    rdi,r14
    0x222ab5e: mov    esi,eax
    0x222ab60: call   1eff170 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>::AtRow(int) const@plt>
    0x222ab65: test   rax,rax
    0x222ab68: je     222ab40
    0x222ab6a: mov    rdi,r13
    0x222ab6d: mov    rsi,rax
    0x222ab70: call   1f55330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>::push_back(GameCore::Definition::CommemorationModifiers const*)@plt>
    0x222ab75: jmp    222ab40
    0x222ab77: mov    rdi,QWORD PTR [r15]
    0x222ab7a: mov    rsi,r13
    0x222ab7d: call   1f84e90 <GameCore::Definition::CommemorationTypeCommemorationCollectionPropertyBuilder::AssignProperty(GameCore::Definition::CommemorationType*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>&&)@plt>
    0x222ab82: mov    rax,QWORD PTR [rbx]
    0x222ab85: mov    rdi,rbx
    0x222ab88: call   QWORD PTR [rax+0x38]
    0x222ab8b: mov    rdi,r13
    0x222ab8e: call   1faa910 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>::~DefinitionReferenceCollection()@plt>
    0x222ab93: add    r15,0x8
    0x222ab97: cmp    r15,r12
    0x222ab9a: jne    222ab0f
    0x222aba0: mov    rdi,rbx
    0x222aba3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222aba8: add    rsp,0x18
    0x222abac: pop    rbx
    0x222abad: pop    r12
    0x222abaf: pop    r13
    0x222abb1: pop    r14
    0x222abb3: pop    r15
    0x222abb5: pop    rbp
    0x222abb6: ret
    0x222abb7: jmp    222abbd
    0x222abb9: jmp    222abbd
    0x222abbb: jmp    222abbd
    0x222abbd: mov    r14,rax
    0x222abc0: mov    rdi,rsp
    0x222abc3: call   1faa910 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>::~DefinitionReferenceCollection()@plt>
    0x222abc8: mov    rdi,rbx
    0x222abcb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222abd0: mov    rdi,r14
    0x222abd3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222aab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CommemorationTypeComplimentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers> >
// XP2 pending 0x222abe0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CommemorationTypeComplimentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>, GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers> & referencedDefinitions) {
    /* XP2 assembly
    0x222abe0: push   rbp
    0x222abe1: push   r15
    0x222abe3: push   r14
    0x222abe5: push   r13
    0x222abe7: push   r12
    0x222abe9: push   rbx
    0x222abea: sub    rsp,0x18
    0x222abee: mov    r14,rdx
    0x222abf1: mov    r12,rsi
    0x222abf4: mov    rbx,rdi
    0x222abf7: mov    rax,QWORD PTR [rbx]
    0x222abfa: mov    r15,QWORD PTR [rax+0x18]
    0x222abfe: call   1f9e630 <GameCore::Definition::CommemorationTypeComplimentCollectionPropertyBuilder::GetPropertySql()@plt>
    0x222ac03: mov    edx,0xffffffff
    0x222ac08: mov    rdi,rbx
    0x222ac0b: mov    rsi,rax
    0x222ac0e: call   r15
    0x222ac11: mov    rbx,rax
    0x222ac14: test   rbx,rbx
    0x222ac17: je     222acd8
    0x222ac1d: mov    rdi,r12
    0x222ac20: call   1ecb620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::begin()@plt>
    0x222ac25: mov    r15,rax
    0x222ac28: mov    rdi,r12
    0x222ac2b: call   1e3e020 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::end()@plt>
    0x222ac30: mov    r12,rax
    0x222ac33: cmp    r15,r12
    0x222ac36: je     222acd0
    0x222ac3c: mov    r13,rsp
    0x222ac3f: mov    rdi,r13
    0x222ac42: call   1fb63f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>::DefinitionReferenceCollection()@plt>
    0x222ac47: mov    rax,QWORD PTR [rbx]
    0x222ac4a: mov    rbp,QWORD PTR [rax+0x68]
    0x222ac4e: mov    rdi,QWORD PTR [r15]
    0x222ac51: call   1e155f0 <GameCore::Definition::CommemorationType::GetDatabaseRowId() const@plt>
    0x222ac56: mov    esi,0x1
    0x222ac5b: mov    rdi,rbx
    0x222ac5e: mov    edx,eax
    0x222ac60: call   rbp
    0x222ac62: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222ac70: mov    rax,QWORD PTR [rbx]
    0x222ac73: mov    rdi,rbx
    0x222ac76: call   QWORD PTR [rax+0x20]
    0x222ac79: test   al,al
    0x222ac7b: je     222aca7
    0x222ac7d: mov    rax,QWORD PTR [rbx]
    0x222ac80: xor    esi,esi
    0x222ac82: mov    rdi,rbx
    0x222ac85: call   QWORD PTR [rax+0xf8]
    0x222ac8b: mov    rdi,r14
    0x222ac8e: mov    esi,eax
    0x222ac90: call   1e0bc50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>::AtRow(int) const@plt>
    0x222ac95: test   rax,rax
    0x222ac98: je     222ac70
    0x222ac9a: mov    rdi,r13
    0x222ac9d: mov    rsi,rax
    0x222aca0: call   1e6ba30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>::push_back(GameCore::Definition::ComplimentModifiers const*)@plt>
    0x222aca5: jmp    222ac70
    0x222aca7: mov    rdi,QWORD PTR [r15]
    0x222acaa: mov    rsi,r13
    0x222acad: call   1e93fb0 <GameCore::Definition::CommemorationTypeComplimentCollectionPropertyBuilder::AssignProperty(GameCore::Definition::CommemorationType*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>&&)@plt>
    0x222acb2: mov    rax,QWORD PTR [rbx]
    0x222acb5: mov    rdi,rbx
    0x222acb8: call   QWORD PTR [rax+0x38]
    0x222acbb: mov    rdi,r13
    0x222acbe: call   1e715e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>::~DefinitionReferenceCollection()@plt>
    0x222acc3: add    r15,0x8
    0x222acc7: cmp    r15,r12
    0x222acca: jne    222ac3f
    0x222acd0: mov    rdi,rbx
    0x222acd3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222acd8: add    rsp,0x18
    0x222acdc: pop    rbx
    0x222acdd: pop    r12
    0x222acdf: pop    r13
    0x222ace1: pop    r14
    0x222ace3: pop    r15
    0x222ace5: pop    rbp
    0x222ace6: ret
    0x222ace7: jmp    222aced
    0x222ace9: jmp    222aced
    0x222aceb: jmp    222aced
    0x222aced: mov    r14,rax
    0x222acf0: mov    rdi,rsp
    0x222acf3: call   1e715e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>::~DefinitionReferenceCollection()@plt>
    0x222acf8: mov    rdi,rbx
    0x222acfb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ad00: mov    rdi,r14
    0x222ad03: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222abe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticActionValidStatesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState> >
// XP2 pending 0x222c190
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticActionValidStatesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & referencedDefinitions) {
    /* XP2 assembly
    0x222c190: push   rbp
    0x222c191: push   r15
    0x222c193: push   r14
    0x222c195: push   r13
    0x222c197: push   r12
    0x222c199: push   rbx
    0x222c19a: sub    rsp,0x18
    0x222c19e: mov    r14,rdx
    0x222c1a1: mov    r12,rsi
    0x222c1a4: mov    rbx,rdi
    0x222c1a7: mov    rax,QWORD PTR [rbx]
    0x222c1aa: mov    r15,QWORD PTR [rax+0x18]
    0x222c1ae: call   1f39890 <GameCore::Definition::DiplomaticActionValidStatesPropertyBuilder::GetPropertySql()@plt>
    0x222c1b3: mov    edx,0xffffffff
    0x222c1b8: mov    rdi,rbx
    0x222c1bb: mov    rsi,rax
    0x222c1be: call   r15
    0x222c1c1: mov    rbx,rax
    0x222c1c4: test   rbx,rbx
    0x222c1c7: je     222c288
    0x222c1cd: mov    rdi,r12
    0x222c1d0: call   1ed5700 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::begin()@plt>
    0x222c1d5: mov    r15,rax
    0x222c1d8: mov    rdi,r12
    0x222c1db: call   1f8e970 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::end()@plt>
    0x222c1e0: mov    r12,rax
    0x222c1e3: cmp    r15,r12
    0x222c1e6: je     222c280
    0x222c1ec: mov    r13,rsp
    0x222c1ef: mov    rdi,r13
    0x222c1f2: call   1e2ce10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::DefinitionReferenceCollection()@plt>
    0x222c1f7: mov    rax,QWORD PTR [rbx]
    0x222c1fa: mov    rbp,QWORD PTR [rax+0x68]
    0x222c1fe: mov    rdi,QWORD PTR [r15]
    0x222c201: call   1e0eb40 <GameCore::Definition::DiplomaticAction::GetDatabaseRowId() const@plt>
    0x222c206: mov    esi,0x1
    0x222c20b: mov    rdi,rbx
    0x222c20e: mov    edx,eax
    0x222c210: call   rbp
    0x222c212: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222c220: mov    rax,QWORD PTR [rbx]
    0x222c223: mov    rdi,rbx
    0x222c226: call   QWORD PTR [rax+0x20]
    0x222c229: test   al,al
    0x222c22b: je     222c257
    0x222c22d: mov    rax,QWORD PTR [rbx]
    0x222c230: xor    esi,esi
    0x222c232: mov    rdi,rbx
    0x222c235: call   QWORD PTR [rax+0xf8]
    0x222c23b: mov    rdi,r14
    0x222c23e: mov    esi,eax
    0x222c240: call   1fa4f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::AtRow(int) const@plt>
    0x222c245: test   rax,rax
    0x222c248: je     222c220
    0x222c24a: mov    rdi,r13
    0x222c24d: mov    rsi,rax
    0x222c250: call   1f6d7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::push_back(GameCore::Definition::DiplomaticState const*)@plt>
    0x222c255: jmp    222c220
    0x222c257: mov    rdi,QWORD PTR [r15]
    0x222c25a: mov    rsi,r13
    0x222c25d: call   1e63f60 <GameCore::Definition::DiplomaticActionValidStatesPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>&&)@plt>
    0x222c262: mov    rax,QWORD PTR [rbx]
    0x222c265: mov    rdi,rbx
    0x222c268: call   QWORD PTR [rax+0x38]
    0x222c26b: mov    rdi,r13
    0x222c26e: call   1f192e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::~DefinitionReferenceCollection()@plt>
    0x222c273: add    r15,0x8
    0x222c277: cmp    r15,r12
    0x222c27a: jne    222c1ef
    0x222c280: mov    rdi,rbx
    0x222c283: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c288: add    rsp,0x18
    0x222c28c: pop    rbx
    0x222c28d: pop    r12
    0x222c28f: pop    r13
    0x222c291: pop    r14
    0x222c293: pop    r15
    0x222c295: pop    rbp
    0x222c296: ret
    0x222c297: jmp    222c29d
    0x222c299: jmp    222c29d
    0x222c29b: jmp    222c29d
    0x222c29d: mov    r14,rax
    0x222c2a0: mov    rdi,rsp
    0x222c2a3: call   1f192e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::~DefinitionReferenceCollection()@plt>
    0x222c2a8: mov    rdi,rbx
    0x222c2ab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c2b0: mov    rdi,r14
    0x222c2b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222c190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionActionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction> >
// XP2 pending 0x222ca90
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionActionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> & referencedDefinitions) {
    /* XP2 assembly
    0x222ca90: push   rbp
    0x222ca91: push   r15
    0x222ca93: push   r14
    0x222ca95: push   r13
    0x222ca97: push   r12
    0x222ca99: push   rbx
    0x222ca9a: sub    rsp,0x18
    0x222ca9e: mov    r14,rdx
    0x222caa1: mov    r12,rsi
    0x222caa4: mov    rbx,rdi
    0x222caa7: mov    rax,QWORD PTR [rbx]
    0x222caaa: mov    r15,QWORD PTR [rax+0x18]
    0x222caae: call   1e43f20 <GameCore::Definition::DiplomaticStateTransitionActionCollectionPropertyBuilder::GetPropertySql()@plt>
    0x222cab3: mov    edx,0xffffffff
    0x222cab8: mov    rdi,rbx
    0x222cabb: mov    rsi,rax
    0x222cabe: call   r15
    0x222cac1: mov    rbx,rax
    0x222cac4: test   rbx,rbx
    0x222cac7: je     222cb88
    0x222cacd: mov    rdi,r12
    0x222cad0: call   1efeb60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::begin()@plt>
    0x222cad5: mov    r15,rax
    0x222cad8: mov    rdi,r12
    0x222cadb: call   1f3e010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::end()@plt>
    0x222cae0: mov    r12,rax
    0x222cae3: cmp    r15,r12
    0x222cae6: je     222cb80
    0x222caec: mov    r13,rsp
    0x222caef: mov    rdi,r13
    0x222caf2: call   1eebb90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::DefinitionReferenceCollection()@plt>
    0x222caf7: mov    rax,QWORD PTR [rbx]
    0x222cafa: mov    rbp,QWORD PTR [rax+0x68]
    0x222cafe: mov    rdi,QWORD PTR [r15]
    0x222cb01: call   1e447b0 <GameCore::Definition::DiplomaticState::GetDatabaseRowId() const@plt>
    0x222cb06: mov    esi,0x1
    0x222cb0b: mov    rdi,rbx
    0x222cb0e: mov    edx,eax
    0x222cb10: call   rbp
    0x222cb12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222cb20: mov    rax,QWORD PTR [rbx]
    0x222cb23: mov    rdi,rbx
    0x222cb26: call   QWORD PTR [rax+0x20]
    0x222cb29: test   al,al
    0x222cb2b: je     222cb57
    0x222cb2d: mov    rax,QWORD PTR [rbx]
    0x222cb30: xor    esi,esi
    0x222cb32: mov    rdi,rbx
    0x222cb35: call   QWORD PTR [rax+0xf8]
    0x222cb3b: mov    rdi,r14
    0x222cb3e: mov    esi,eax
    0x222cb40: call   1ebfcf0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::AtRow(int) const@plt>
    0x222cb45: test   rax,rax
    0x222cb48: je     222cb20
    0x222cb4a: mov    rdi,r13
    0x222cb4d: mov    rsi,rax
    0x222cb50: call   1eac520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::push_back(GameCore::Definition::DiplomaticStateAction const*)@plt>
    0x222cb55: jmp    222cb20
    0x222cb57: mov    rdi,QWORD PTR [r15]
    0x222cb5a: mov    rsi,r13
    0x222cb5d: call   1ea9cf0 <GameCore::Definition::DiplomaticStateTransitionActionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticState*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>&&)@plt>
    0x222cb62: mov    rax,QWORD PTR [rbx]
    0x222cb65: mov    rdi,rbx
    0x222cb68: call   QWORD PTR [rax+0x38]
    0x222cb6b: mov    rdi,r13
    0x222cb6e: call   1f9c990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::~DefinitionReferenceCollection()@plt>
    0x222cb73: add    r15,0x8
    0x222cb77: cmp    r15,r12
    0x222cb7a: jne    222caef
    0x222cb80: mov    rdi,rbx
    0x222cb83: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222cb88: add    rsp,0x18
    0x222cb8c: pop    rbx
    0x222cb8d: pop    r12
    0x222cb8f: pop    r13
    0x222cb91: pop    r14
    0x222cb93: pop    r15
    0x222cb95: pop    rbp
    0x222cb96: ret
    0x222cb97: jmp    222cb9d
    0x222cb99: jmp    222cb9d
    0x222cb9b: jmp    222cb9d
    0x222cb9d: mov    r14,rax
    0x222cba0: mov    rdi,rsp
    0x222cba3: call   1f9c990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::~DefinitionReferenceCollection()@plt>
    0x222cba8: mov    rdi,rbx
    0x222cbab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222cbb0: mov    rdi,r14
    0x222cbb3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222ca90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionsOutPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition> >
// XP2 pending 0x222cbc0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionsOutPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> & referencedDefinitions) {
    /* XP2 assembly
    0x222cbc0: push   rbp
    0x222cbc1: push   r15
    0x222cbc3: push   r14
    0x222cbc5: push   r13
    0x222cbc7: push   r12
    0x222cbc9: push   rbx
    0x222cbca: sub    rsp,0x18
    0x222cbce: mov    r14,rdx
    0x222cbd1: mov    r12,rsi
    0x222cbd4: mov    rbx,rdi
    0x222cbd7: mov    rax,QWORD PTR [rbx]
    0x222cbda: mov    r15,QWORD PTR [rax+0x18]
    0x222cbde: call   1f3f400 <GameCore::Definition::DiplomaticStateTransitionsOutPropertyBuilder::GetPropertySql()@plt>
    0x222cbe3: mov    edx,0xffffffff
    0x222cbe8: mov    rdi,rbx
    0x222cbeb: mov    rsi,rax
    0x222cbee: call   r15
    0x222cbf1: mov    rbx,rax
    0x222cbf4: test   rbx,rbx
    0x222cbf7: je     222ccb8
    0x222cbfd: mov    rdi,r12
    0x222cc00: call   1efeb60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::begin()@plt>
    0x222cc05: mov    r15,rax
    0x222cc08: mov    rdi,r12
    0x222cc0b: call   1f3e010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::end()@plt>
    0x222cc10: mov    r12,rax
    0x222cc13: cmp    r15,r12
    0x222cc16: je     222ccb0
    0x222cc1c: mov    r13,rsp
    0x222cc1f: mov    rdi,r13
    0x222cc22: call   1ea9550 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::DefinitionReferenceCollection()@plt>
    0x222cc27: mov    rax,QWORD PTR [rbx]
    0x222cc2a: mov    rbp,QWORD PTR [rax+0x68]
    0x222cc2e: mov    rdi,QWORD PTR [r15]
    0x222cc31: call   1e447b0 <GameCore::Definition::DiplomaticState::GetDatabaseRowId() const@plt>
    0x222cc36: mov    esi,0x1
    0x222cc3b: mov    rdi,rbx
    0x222cc3e: mov    edx,eax
    0x222cc40: call   rbp
    0x222cc42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222cc50: mov    rax,QWORD PTR [rbx]
    0x222cc53: mov    rdi,rbx
    0x222cc56: call   QWORD PTR [rax+0x20]
    0x222cc59: test   al,al
    0x222cc5b: je     222cc87
    0x222cc5d: mov    rax,QWORD PTR [rbx]
    0x222cc60: xor    esi,esi
    0x222cc62: mov    rdi,rbx
    0x222cc65: call   QWORD PTR [rax+0xf8]
    0x222cc6b: mov    rdi,r14
    0x222cc6e: mov    esi,eax
    0x222cc70: call   1f68220 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::AtRow(int) const@plt>
    0x222cc75: test   rax,rax
    0x222cc78: je     222cc50
    0x222cc7a: mov    rdi,r13
    0x222cc7d: mov    rsi,rax
    0x222cc80: call   1f91d20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::push_back(GameCore::Definition::DiplomaticStateTransition const*)@plt>
    0x222cc85: jmp    222cc50
    0x222cc87: mov    rdi,QWORD PTR [r15]
    0x222cc8a: mov    rsi,r13
    0x222cc8d: call   1e93d30 <GameCore::Definition::DiplomaticStateTransitionsOutPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticState*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>&&)@plt>
    0x222cc92: mov    rax,QWORD PTR [rbx]
    0x222cc95: mov    rdi,rbx
    0x222cc98: call   QWORD PTR [rax+0x38]
    0x222cc9b: mov    rdi,r13
    0x222cc9e: call   1edc2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::~DefinitionReferenceCollection()@plt>
    0x222cca3: add    r15,0x8
    0x222cca7: cmp    r15,r12
    0x222ccaa: jne    222cc1f
    0x222ccb0: mov    rdi,rbx
    0x222ccb3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ccb8: add    rsp,0x18
    0x222ccbc: pop    rbx
    0x222ccbd: pop    r12
    0x222ccbf: pop    r13
    0x222ccc1: pop    r14
    0x222ccc3: pop    r15
    0x222ccc5: pop    rbp
    0x222ccc6: ret
    0x222ccc7: jmp    222cccd
    0x222ccc9: jmp    222cccd
    0x222cccb: jmp    222cccd
    0x222cccd: mov    r14,rax
    0x222ccd0: mov    rdi,rsp
    0x222ccd3: call   1edc2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::~DefinitionReferenceCollection()@plt>
    0x222ccd8: mov    rdi,rbx
    0x222ccdb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222cce0: mov    rdi,r14
    0x222cce3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222cbc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateValidActionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction> >
// XP2 pending 0x222ccf0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateValidActionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> & referencedDefinitions) {
    /* XP2 assembly
    0x222ccf0: push   rbp
    0x222ccf1: push   r15
    0x222ccf3: push   r14
    0x222ccf5: push   r13
    0x222ccf7: push   r12
    0x222ccf9: push   rbx
    0x222ccfa: sub    rsp,0x18
    0x222ccfe: mov    r14,rdx
    0x222cd01: mov    r12,rsi
    0x222cd04: mov    rbx,rdi
    0x222cd07: mov    rax,QWORD PTR [rbx]
    0x222cd0a: mov    r15,QWORD PTR [rax+0x18]
    0x222cd0e: call   1e66040 <GameCore::Definition::DiplomaticStateValidActionsPropertyBuilder::GetPropertySql()@plt>
    0x222cd13: mov    edx,0xffffffff
    0x222cd18: mov    rdi,rbx
    0x222cd1b: mov    rsi,rax
    0x222cd1e: call   r15
    0x222cd21: mov    rbx,rax
    0x222cd24: test   rbx,rbx
    0x222cd27: je     222cde8
    0x222cd2d: mov    rdi,r12
    0x222cd30: call   1efeb60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::begin()@plt>
    0x222cd35: mov    r15,rax
    0x222cd38: mov    rdi,r12
    0x222cd3b: call   1f3e010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::end()@plt>
    0x222cd40: mov    r12,rax
    0x222cd43: cmp    r15,r12
    0x222cd46: je     222cde0
    0x222cd4c: mov    r13,rsp
    0x222cd4f: mov    rdi,r13
    0x222cd52: call   1eebb90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::DefinitionReferenceCollection()@plt>
    0x222cd57: mov    rax,QWORD PTR [rbx]
    0x222cd5a: mov    rbp,QWORD PTR [rax+0x68]
    0x222cd5e: mov    rdi,QWORD PTR [r15]
    0x222cd61: call   1e447b0 <GameCore::Definition::DiplomaticState::GetDatabaseRowId() const@plt>
    0x222cd66: mov    esi,0x1
    0x222cd6b: mov    rdi,rbx
    0x222cd6e: mov    edx,eax
    0x222cd70: call   rbp
    0x222cd72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222cd80: mov    rax,QWORD PTR [rbx]
    0x222cd83: mov    rdi,rbx
    0x222cd86: call   QWORD PTR [rax+0x20]
    0x222cd89: test   al,al
    0x222cd8b: je     222cdb7
    0x222cd8d: mov    rax,QWORD PTR [rbx]
    0x222cd90: xor    esi,esi
    0x222cd92: mov    rdi,rbx
    0x222cd95: call   QWORD PTR [rax+0xf8]
    0x222cd9b: mov    rdi,r14
    0x222cd9e: mov    esi,eax
    0x222cda0: call   1ebfcf0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::AtRow(int) const@plt>
    0x222cda5: test   rax,rax
    0x222cda8: je     222cd80
    0x222cdaa: mov    rdi,r13
    0x222cdad: mov    rsi,rax
    0x222cdb0: call   1eac520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::push_back(GameCore::Definition::DiplomaticStateAction const*)@plt>
    0x222cdb5: jmp    222cd80
    0x222cdb7: mov    rdi,QWORD PTR [r15]
    0x222cdba: mov    rsi,r13
    0x222cdbd: call   1fa4940 <GameCore::Definition::DiplomaticStateValidActionsPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticState*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>&&)@plt>
    0x222cdc2: mov    rax,QWORD PTR [rbx]
    0x222cdc5: mov    rdi,rbx
    0x222cdc8: call   QWORD PTR [rax+0x38]
    0x222cdcb: mov    rdi,r13
    0x222cdce: call   1f9c990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::~DefinitionReferenceCollection()@plt>
    0x222cdd3: add    r15,0x8
    0x222cdd7: cmp    r15,r12
    0x222cdda: jne    222cd4f
    0x222cde0: mov    rdi,rbx
    0x222cde3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222cde8: add    rsp,0x18
    0x222cdec: pop    rbx
    0x222cded: pop    r12
    0x222cdef: pop    r13
    0x222cdf1: pop    r14
    0x222cdf3: pop    r15
    0x222cdf5: pop    rbp
    0x222cdf6: ret
    0x222cdf7: jmp    222cdfd
    0x222cdf9: jmp    222cdfd
    0x222cdfb: jmp    222cdfd
    0x222cdfd: mov    r14,rax
    0x222ce00: mov    rdi,rsp
    0x222ce03: call   1f9c990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::~DefinitionReferenceCollection()@plt>
    0x222ce08: mov    rdi,rbx
    0x222ce0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ce10: mov    rdi,r14
    0x222ce13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222ccf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticTriggerRequiredStateCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState> >
// XP2 pending 0x222d450
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticTriggerRequiredStateCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & referencedDefinitions) {
    /* XP2 assembly
    0x222d450: push   rbp
    0x222d451: push   r15
    0x222d453: push   r14
    0x222d455: push   r13
    0x222d457: push   r12
    0x222d459: push   rbx
    0x222d45a: sub    rsp,0x18
    0x222d45e: mov    r14,rdx
    0x222d461: mov    r12,rsi
    0x222d464: mov    rbx,rdi
    0x222d467: mov    rax,QWORD PTR [rbx]
    0x222d46a: mov    r15,QWORD PTR [rax+0x18]
    0x222d46e: call   1f309a0 <GameCore::Definition::DiplomaticTriggerRequiredStateCollectionPropertyBuilder::GetPropertySql()@plt>
    0x222d473: mov    edx,0xffffffff
    0x222d478: mov    rdi,rbx
    0x222d47b: mov    rsi,rax
    0x222d47e: call   r15
    0x222d481: mov    rbx,rax
    0x222d484: test   rbx,rbx
    0x222d487: je     222d548
    0x222d48d: mov    rdi,r12
    0x222d490: call   1e8b040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::begin()@plt>
    0x222d495: mov    r15,rax
    0x222d498: mov    rdi,r12
    0x222d49b: call   1e7a980 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::end()@plt>
    0x222d4a0: mov    r12,rax
    0x222d4a3: cmp    r15,r12
    0x222d4a6: je     222d540
    0x222d4ac: mov    r13,rsp
    0x222d4af: mov    rdi,r13
    0x222d4b2: call   1e2ce10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::DefinitionReferenceCollection()@plt>
    0x222d4b7: mov    rax,QWORD PTR [rbx]
    0x222d4ba: mov    rbp,QWORD PTR [rax+0x68]
    0x222d4be: mov    rdi,QWORD PTR [r15]
    0x222d4c1: call   1f399e0 <GameCore::Definition::DiplomaticTrigger::GetDatabaseRowId() const@plt>
    0x222d4c6: mov    esi,0x1
    0x222d4cb: mov    rdi,rbx
    0x222d4ce: mov    edx,eax
    0x222d4d0: call   rbp
    0x222d4d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222d4e0: mov    rax,QWORD PTR [rbx]
    0x222d4e3: mov    rdi,rbx
    0x222d4e6: call   QWORD PTR [rax+0x20]
    0x222d4e9: test   al,al
    0x222d4eb: je     222d517
    0x222d4ed: mov    rax,QWORD PTR [rbx]
    0x222d4f0: xor    esi,esi
    0x222d4f2: mov    rdi,rbx
    0x222d4f5: call   QWORD PTR [rax+0xf8]
    0x222d4fb: mov    rdi,r14
    0x222d4fe: mov    esi,eax
    0x222d500: call   1fa4f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::AtRow(int) const@plt>
    0x222d505: test   rax,rax
    0x222d508: je     222d4e0
    0x222d50a: mov    rdi,r13
    0x222d50d: mov    rsi,rax
    0x222d510: call   1f6d7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::push_back(GameCore::Definition::DiplomaticState const*)@plt>
    0x222d515: jmp    222d4e0
    0x222d517: mov    rdi,QWORD PTR [r15]
    0x222d51a: mov    rsi,r13
    0x222d51d: call   1f9f9e0 <GameCore::Definition::DiplomaticTriggerRequiredStateCollectionPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTrigger*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>&&)@plt>
    0x222d522: mov    rax,QWORD PTR [rbx]
    0x222d525: mov    rdi,rbx
    0x222d528: call   QWORD PTR [rax+0x38]
    0x222d52b: mov    rdi,r13
    0x222d52e: call   1f192e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::~DefinitionReferenceCollection()@plt>
    0x222d533: add    r15,0x8
    0x222d537: cmp    r15,r12
    0x222d53a: jne    222d4af
    0x222d540: mov    rdi,rbx
    0x222d543: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d548: add    rsp,0x18
    0x222d54c: pop    rbx
    0x222d54d: pop    r12
    0x222d54f: pop    r13
    0x222d551: pop    r14
    0x222d553: pop    r15
    0x222d555: pop    rbp
    0x222d556: ret
    0x222d557: jmp    222d55d
    0x222d559: jmp    222d55d
    0x222d55b: jmp    222d55d
    0x222d55d: mov    r14,rax
    0x222d560: mov    rdi,rsp
    0x222d563: call   1f192e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::~DefinitionReferenceCollection()@plt>
    0x222d568: mov    rdi,rbx
    0x222d56b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d570: mov    rdi,r14
    0x222d573: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222d450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiscussionAiChangeCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange> >
// XP2 pending 0x222e240
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiscussionAiChangeCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> & referencedDefinitions) {
    /* XP2 assembly
    0x222e240: push   rbp
    0x222e241: push   r15
    0x222e243: push   r14
    0x222e245: push   r13
    0x222e247: push   r12
    0x222e249: push   rbx
    0x222e24a: sub    rsp,0x18
    0x222e24e: mov    r14,rdx
    0x222e251: mov    r12,rsi
    0x222e254: mov    rbx,rdi
    0x222e257: mov    rax,QWORD PTR [rbx]
    0x222e25a: mov    r15,QWORD PTR [rax+0x18]
    0x222e25e: call   1ea2a90 <GameCore::Definition::DiscussionAiChangeCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x222e263: mov    edx,0xffffffff
    0x222e268: mov    rdi,rbx
    0x222e26b: mov    rsi,rax
    0x222e26e: call   r15
    0x222e271: mov    rbx,rax
    0x222e274: test   rbx,rbx
    0x222e277: je     222e338
    0x222e27d: mov    rdi,r12
    0x222e280: call   1f6c9b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::begin()@plt>
    0x222e285: mov    r15,rax
    0x222e288: mov    rdi,r12
    0x222e28b: call   1faf950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::end()@plt>
    0x222e290: mov    r12,rax
    0x222e293: cmp    r15,r12
    0x222e296: je     222e330
    0x222e29c: mov    r13,rsp
    0x222e29f: mov    rdi,r13
    0x222e2a2: call   1e0ac60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::DefinitionReferenceCollection()@plt>
    0x222e2a7: mov    rax,QWORD PTR [rbx]
    0x222e2aa: mov    rbp,QWORD PTR [rax+0x68]
    0x222e2ae: mov    rdi,QWORD PTR [r15]
    0x222e2b1: call   1e3b7c0 <GameCore::Definition::Discussion::GetDatabaseRowId() const@plt>
    0x222e2b6: mov    esi,0x1
    0x222e2bb: mov    rdi,rbx
    0x222e2be: mov    edx,eax
    0x222e2c0: call   rbp
    0x222e2c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222e2d0: mov    rax,QWORD PTR [rbx]
    0x222e2d3: mov    rdi,rbx
    0x222e2d6: call   QWORD PTR [rax+0x20]
    0x222e2d9: test   al,al
    0x222e2db: je     222e307
    0x222e2dd: mov    rax,QWORD PTR [rbx]
    0x222e2e0: xor    esi,esi
    0x222e2e2: mov    rdi,rbx
    0x222e2e5: call   QWORD PTR [rax+0xf8]
    0x222e2eb: mov    rdi,r14
    0x222e2ee: mov    esi,eax
    0x222e2f0: call   1f4a1a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::AtRow(int) const@plt>
    0x222e2f5: test   rax,rax
    0x222e2f8: je     222e2d0
    0x222e2fa: mov    rdi,r13
    0x222e2fd: mov    rsi,rax
    0x222e300: call   1ed0120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::push_back(GameCore::Definition::CongressAiChange const*)@plt>
    0x222e305: jmp    222e2d0
    0x222e307: mov    rdi,QWORD PTR [r15]
    0x222e30a: mov    rsi,r13
    0x222e30d: call   1e9c4a0 <GameCore::Definition::DiscussionAiChangeCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Discussion*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>&&)@plt>
    0x222e312: mov    rax,QWORD PTR [rbx]
    0x222e315: mov    rdi,rbx
    0x222e318: call   QWORD PTR [rax+0x38]
    0x222e31b: mov    rdi,r13
    0x222e31e: call   1f52a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::~DefinitionReferenceCollection()@plt>
    0x222e323: add    r15,0x8
    0x222e327: cmp    r15,r12
    0x222e32a: jne    222e29f
    0x222e330: mov    rdi,rbx
    0x222e333: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222e338: add    rsp,0x18
    0x222e33c: pop    rbx
    0x222e33d: pop    r12
    0x222e33f: pop    r13
    0x222e341: pop    r14
    0x222e343: pop    r15
    0x222e345: pop    rbp
    0x222e346: ret
    0x222e347: jmp    222e34d
    0x222e349: jmp    222e34d
    0x222e34b: jmp    222e34d
    0x222e34d: mov    r14,rax
    0x222e350: mov    rdi,rsp
    0x222e353: call   1f52a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::~DefinitionReferenceCollection()@plt>
    0x222e358: mov    rdi,rbx
    0x222e35b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222e360: mov    rdi,r14
    0x222e363: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222e240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAdjacencyAppealYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange> >
// XP2 pending 0x222e9b0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAdjacencyAppealYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x222e9b0: push   rbp
    0x222e9b1: push   r15
    0x222e9b3: push   r14
    0x222e9b5: push   r13
    0x222e9b7: push   r12
    0x222e9b9: push   rbx
    0x222e9ba: sub    rsp,0x18
    0x222e9be: mov    r14,rdx
    0x222e9c1: mov    r12,rsi
    0x222e9c4: mov    rbx,rdi
    0x222e9c7: mov    rax,QWORD PTR [rbx]
    0x222e9ca: mov    r15,QWORD PTR [rax+0x18]
    0x222e9ce: call   1f5bfe0 <GameCore::Definition::DistrictAdjacencyAppealYieldChangesPropertyBuilder::GetPropertySql()@plt>
    0x222e9d3: mov    edx,0xffffffff
    0x222e9d8: mov    rdi,rbx
    0x222e9db: mov    rsi,rax
    0x222e9de: call   r15
    0x222e9e1: mov    rbx,rax
    0x222e9e4: test   rbx,rbx
    0x222e9e7: je     222eaa8
    0x222e9ed: mov    rdi,r12
    0x222e9f0: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222e9f5: mov    r15,rax
    0x222e9f8: mov    rdi,r12
    0x222e9fb: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222ea00: mov    r12,rax
    0x222ea03: cmp    r15,r12
    0x222ea06: je     222eaa0
    0x222ea0c: mov    r13,rsp
    0x222ea0f: mov    rdi,r13
    0x222ea12: call   1f94290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>::DefinitionReferenceCollection()@plt>
    0x222ea17: mov    rax,QWORD PTR [rbx]
    0x222ea1a: mov    rbp,QWORD PTR [rax+0x68]
    0x222ea1e: mov    rdi,QWORD PTR [r15]
    0x222ea21: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222ea26: mov    esi,0x1
    0x222ea2b: mov    rdi,rbx
    0x222ea2e: mov    edx,eax
    0x222ea30: call   rbp
    0x222ea32: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222ea40: mov    rax,QWORD PTR [rbx]
    0x222ea43: mov    rdi,rbx
    0x222ea46: call   QWORD PTR [rax+0x20]
    0x222ea49: test   al,al
    0x222ea4b: je     222ea77
    0x222ea4d: mov    rax,QWORD PTR [rbx]
    0x222ea50: xor    esi,esi
    0x222ea52: mov    rdi,rbx
    0x222ea55: call   QWORD PTR [rax+0xf8]
    0x222ea5b: mov    rdi,r14
    0x222ea5e: mov    esi,eax
    0x222ea60: call   1f0fe10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>::AtRow(int) const@plt>
    0x222ea65: test   rax,rax
    0x222ea68: je     222ea40
    0x222ea6a: mov    rdi,r13
    0x222ea6d: mov    rsi,rax
    0x222ea70: call   1f2a400 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>::push_back(GameCore::Definition::Adjacent_AppealYieldChange const*)@plt>
    0x222ea75: jmp    222ea40
    0x222ea77: mov    rdi,QWORD PTR [r15]
    0x222ea7a: mov    rsi,r13
    0x222ea7d: call   1ee8ee0 <GameCore::Definition::DistrictAdjacencyAppealYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>&&)@plt>
    0x222ea82: mov    rax,QWORD PTR [rbx]
    0x222ea85: mov    rdi,rbx
    0x222ea88: call   QWORD PTR [rax+0x38]
    0x222ea8b: mov    rdi,r13
    0x222ea8e: call   1fb79c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>::~DefinitionReferenceCollection()@plt>
    0x222ea93: add    r15,0x8
    0x222ea97: cmp    r15,r12
    0x222ea9a: jne    222ea0f
    0x222eaa0: mov    rdi,rbx
    0x222eaa3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222eaa8: add    rsp,0x18
    0x222eaac: pop    rbx
    0x222eaad: pop    r12
    0x222eaaf: pop    r13
    0x222eab1: pop    r14
    0x222eab3: pop    r15
    0x222eab5: pop    rbp
    0x222eab6: ret
    0x222eab7: jmp    222eabd
    0x222eab9: jmp    222eabd
    0x222eabb: jmp    222eabd
    0x222eabd: mov    r14,rax
    0x222eac0: mov    rdi,rsp
    0x222eac3: call   1fb79c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>::~DefinitionReferenceCollection()@plt>
    0x222eac8: mov    rdi,rbx
    0x222eacb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ead0: mov    rdi,r14
    0x222ead3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222e9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency> >
// XP2 pending 0x222eae0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> & referencedDefinitions) {
    /* XP2 assembly
    0x222eae0: push   rbp
    0x222eae1: push   r15
    0x222eae3: push   r14
    0x222eae5: push   r13
    0x222eae7: push   r12
    0x222eae9: push   rbx
    0x222eaea: sub    rsp,0x18
    0x222eaee: mov    r14,rdx
    0x222eaf1: mov    r12,rsi
    0x222eaf4: mov    rbx,rdi
    0x222eaf7: mov    rax,QWORD PTR [rbx]
    0x222eafa: mov    r15,QWORD PTR [rax+0x18]
    0x222eafe: call   1f2ed70 <GameCore::Definition::DistrictAdjacencyYieldChangesPropertyBuilder::GetPropertySql()@plt>
    0x222eb03: mov    edx,0xffffffff
    0x222eb08: mov    rdi,rbx
    0x222eb0b: mov    rsi,rax
    0x222eb0e: call   r15
    0x222eb11: mov    rbx,rax
    0x222eb14: test   rbx,rbx
    0x222eb17: je     222ebd8
    0x222eb1d: mov    rdi,r12
    0x222eb20: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222eb25: mov    r15,rax
    0x222eb28: mov    rdi,r12
    0x222eb2b: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222eb30: mov    r12,rax
    0x222eb33: cmp    r15,r12
    0x222eb36: je     222ebd0
    0x222eb3c: mov    r13,rsp
    0x222eb3f: mov    rdi,r13
    0x222eb42: call   1f492a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::DefinitionReferenceCollection()@plt>
    0x222eb47: mov    rax,QWORD PTR [rbx]
    0x222eb4a: mov    rbp,QWORD PTR [rax+0x68]
    0x222eb4e: mov    rdi,QWORD PTR [r15]
    0x222eb51: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222eb56: mov    esi,0x1
    0x222eb5b: mov    rdi,rbx
    0x222eb5e: mov    edx,eax
    0x222eb60: call   rbp
    0x222eb62: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222eb70: mov    rax,QWORD PTR [rbx]
    0x222eb73: mov    rdi,rbx
    0x222eb76: call   QWORD PTR [rax+0x20]
    0x222eb79: test   al,al
    0x222eb7b: je     222eba7
    0x222eb7d: mov    rax,QWORD PTR [rbx]
    0x222eb80: xor    esi,esi
    0x222eb82: mov    rdi,rbx
    0x222eb85: call   QWORD PTR [rax+0xf8]
    0x222eb8b: mov    rdi,r14
    0x222eb8e: mov    esi,eax
    0x222eb90: call   1f71850 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>::AtRow(int) const@plt>
    0x222eb95: test   rax,rax
    0x222eb98: je     222eb70
    0x222eb9a: mov    rdi,r13
    0x222eb9d: mov    rsi,rax
    0x222eba0: call   1eae110 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::push_back(GameCore::Definition::District_Adjacency const*)@plt>
    0x222eba5: jmp    222eb70
    0x222eba7: mov    rdi,QWORD PTR [r15]
    0x222ebaa: mov    rsi,r13
    0x222ebad: call   1e32820 <GameCore::Definition::DistrictAdjacencyYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>&&)@plt>
    0x222ebb2: mov    rax,QWORD PTR [rbx]
    0x222ebb5: mov    rdi,rbx
    0x222ebb8: call   QWORD PTR [rax+0x38]
    0x222ebbb: mov    rdi,r13
    0x222ebbe: call   1fae5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::~DefinitionReferenceCollection()@plt>
    0x222ebc3: add    r15,0x8
    0x222ebc7: cmp    r15,r12
    0x222ebca: jne    222eb3f
    0x222ebd0: mov    rdi,rbx
    0x222ebd3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ebd8: add    rsp,0x18
    0x222ebdc: pop    rbx
    0x222ebdd: pop    r12
    0x222ebdf: pop    r13
    0x222ebe1: pop    r14
    0x222ebe3: pop    r15
    0x222ebe5: pop    rbp
    0x222ebe6: ret
    0x222ebe7: jmp    222ebed
    0x222ebe9: jmp    222ebed
    0x222ebeb: jmp    222ebed
    0x222ebed: mov    r14,rax
    0x222ebf0: mov    rdi,rsp
    0x222ebf3: call   1fae5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::~DefinitionReferenceCollection()@plt>
    0x222ebf8: mov    rdi,rbx
    0x222ebfb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ec00: mov    rdi,r14
    0x222ec03: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222eae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAppealHousingChangeReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange> >
// XP2 pending 0x222ec10
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAppealHousingChangeReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange> & referencedDefinitions) {
    /* XP2 assembly
    0x222ec10: push   rbp
    0x222ec11: push   r15
    0x222ec13: push   r14
    0x222ec15: push   r13
    0x222ec17: push   r12
    0x222ec19: push   rbx
    0x222ec1a: sub    rsp,0x18
    0x222ec1e: mov    r14,rdx
    0x222ec21: mov    r12,rsi
    0x222ec24: mov    rbx,rdi
    0x222ec27: mov    rax,QWORD PTR [rbx]
    0x222ec2a: mov    r15,QWORD PTR [rax+0x18]
    0x222ec2e: call   1f77420 <GameCore::Definition::DistrictAppealHousingChangeReferencePropertyBuilder::GetPropertySql()@plt>
    0x222ec33: mov    edx,0xffffffff
    0x222ec38: mov    rdi,rbx
    0x222ec3b: mov    rsi,rax
    0x222ec3e: call   r15
    0x222ec41: mov    rbx,rax
    0x222ec44: test   rbx,rbx
    0x222ec47: je     222ed08
    0x222ec4d: mov    rdi,r12
    0x222ec50: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222ec55: mov    r15,rax
    0x222ec58: mov    rdi,r12
    0x222ec5b: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222ec60: mov    r12,rax
    0x222ec63: cmp    r15,r12
    0x222ec66: je     222ed00
    0x222ec6c: mov    r13,rsp
    0x222ec6f: mov    rdi,r13
    0x222ec72: call   1e7fb10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>::DefinitionReferenceCollection()@plt>
    0x222ec77: mov    rax,QWORD PTR [rbx]
    0x222ec7a: mov    rbp,QWORD PTR [rax+0x68]
    0x222ec7e: mov    rdi,QWORD PTR [r15]
    0x222ec81: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222ec86: mov    esi,0x1
    0x222ec8b: mov    rdi,rbx
    0x222ec8e: mov    edx,eax
    0x222ec90: call   rbp
    0x222ec92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222eca0: mov    rax,QWORD PTR [rbx]
    0x222eca3: mov    rdi,rbx
    0x222eca6: call   QWORD PTR [rax+0x20]
    0x222eca9: test   al,al
    0x222ecab: je     222ecd7
    0x222ecad: mov    rax,QWORD PTR [rbx]
    0x222ecb0: xor    esi,esi
    0x222ecb2: mov    rdi,rbx
    0x222ecb5: call   QWORD PTR [rax+0xf8]
    0x222ecbb: mov    rdi,r14
    0x222ecbe: mov    esi,eax
    0x222ecc0: call   1e56cc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>::AtRow(int) const@plt>
    0x222ecc5: test   rax,rax
    0x222ecc8: je     222eca0
    0x222ecca: mov    rdi,r13
    0x222eccd: mov    rsi,rax
    0x222ecd0: call   1ec9100 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>::push_back(GameCore::Definition::AppealHousingChange const*)@plt>
    0x222ecd5: jmp    222eca0
    0x222ecd7: mov    rdi,QWORD PTR [r15]
    0x222ecda: mov    rsi,r13
    0x222ecdd: call   1e42fb0 <GameCore::Definition::DistrictAppealHousingChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>&&)@plt>
    0x222ece2: mov    rax,QWORD PTR [rbx]
    0x222ece5: mov    rdi,rbx
    0x222ece8: call   QWORD PTR [rax+0x38]
    0x222eceb: mov    rdi,r13
    0x222ecee: call   1f7c5b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>::~DefinitionReferenceCollection()@plt>
    0x222ecf3: add    r15,0x8
    0x222ecf7: cmp    r15,r12
    0x222ecfa: jne    222ec6f
    0x222ed00: mov    rdi,rbx
    0x222ed03: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ed08: add    rsp,0x18
    0x222ed0c: pop    rbx
    0x222ed0d: pop    r12
    0x222ed0f: pop    r13
    0x222ed11: pop    r14
    0x222ed13: pop    r15
    0x222ed15: pop    rbp
    0x222ed16: ret
    0x222ed17: jmp    222ed1d
    0x222ed19: jmp    222ed1d
    0x222ed1b: jmp    222ed1d
    0x222ed1d: mov    r14,rax
    0x222ed20: mov    rdi,rsp
    0x222ed23: call   1f7c5b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>::~DefinitionReferenceCollection()@plt>
    0x222ed28: mov    rdi,rbx
    0x222ed2b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ed30: mov    rdi,r14
    0x222ed33: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222ec10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >
// XP2 pending 0x222ed40
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x222ed40: push   rbp
    0x222ed41: push   r15
    0x222ed43: push   r14
    0x222ed45: push   r13
    0x222ed47: push   r12
    0x222ed49: push   rbx
    0x222ed4a: sub    rsp,0x18
    0x222ed4e: mov    r14,rdx
    0x222ed51: mov    r12,rsi
    0x222ed54: mov    rbx,rdi
    0x222ed57: mov    rax,QWORD PTR [rbx]
    0x222ed5a: mov    r15,QWORD PTR [rax+0x18]
    0x222ed5e: call   1e542e0 <GameCore::Definition::DistrictBuildingCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x222ed63: mov    edx,0xffffffff
    0x222ed68: mov    rdi,rbx
    0x222ed6b: mov    rsi,rax
    0x222ed6e: call   r15
    0x222ed71: mov    rbx,rax
    0x222ed74: test   rbx,rbx
    0x222ed77: je     222ee38
    0x222ed7d: mov    rdi,r12
    0x222ed80: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222ed85: mov    r15,rax
    0x222ed88: mov    rdi,r12
    0x222ed8b: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222ed90: mov    r12,rax
    0x222ed93: cmp    r15,r12
    0x222ed96: je     222ee30
    0x222ed9c: mov    r13,rsp
    0x222ed9f: mov    rdi,r13
    0x222eda2: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x222eda7: mov    rax,QWORD PTR [rbx]
    0x222edaa: mov    rbp,QWORD PTR [rax+0x68]
    0x222edae: mov    rdi,QWORD PTR [r15]
    0x222edb1: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222edb6: mov    esi,0x1
    0x222edbb: mov    rdi,rbx
    0x222edbe: mov    edx,eax
    0x222edc0: call   rbp
    0x222edc2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222edd0: mov    rax,QWORD PTR [rbx]
    0x222edd3: mov    rdi,rbx
    0x222edd6: call   QWORD PTR [rax+0x20]
    0x222edd9: test   al,al
    0x222eddb: je     222ee07
    0x222eddd: mov    rax,QWORD PTR [rbx]
    0x222ede0: xor    esi,esi
    0x222ede2: mov    rdi,rbx
    0x222ede5: call   QWORD PTR [rax+0xf8]
    0x222edeb: mov    rdi,r14
    0x222edee: mov    esi,eax
    0x222edf0: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x222edf5: test   rax,rax
    0x222edf8: je     222edd0
    0x222edfa: mov    rdi,r13
    0x222edfd: mov    rsi,rax
    0x222ee00: call   1f5bd80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::push_back(GameCore::Definition::Building const*)@plt>
    0x222ee05: jmp    222edd0
    0x222ee07: mov    rdi,QWORD PTR [r15]
    0x222ee0a: mov    rsi,r13
    0x222ee0d: call   1fb0920 <GameCore::Definition::DistrictBuildingCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    0x222ee12: mov    rax,QWORD PTR [rbx]
    0x222ee15: mov    rdi,rbx
    0x222ee18: call   QWORD PTR [rax+0x38]
    0x222ee1b: mov    rdi,r13
    0x222ee1e: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x222ee23: add    r15,0x8
    0x222ee27: cmp    r15,r12
    0x222ee2a: jne    222ed9f
    0x222ee30: mov    rdi,rbx
    0x222ee33: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ee38: add    rsp,0x18
    0x222ee3c: pop    rbx
    0x222ee3d: pop    r12
    0x222ee3f: pop    r13
    0x222ee41: pop    r14
    0x222ee43: pop    r15
    0x222ee45: pop    rbp
    0x222ee46: ret
    0x222ee47: jmp    222ee4d
    0x222ee49: jmp    222ee4d
    0x222ee4b: jmp    222ee4d
    0x222ee4d: mov    r14,rax
    0x222ee50: mov    rdi,rsp
    0x222ee53: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x222ee58: mov    rdi,rbx
    0x222ee5b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ee60: mov    rdi,r14
    0x222ee63: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222ed40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictCitizenGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint> >
// XP2 pending 0x222ee70
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictCitizenGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> & referencedDefinitions) {
    /* XP2 assembly
    0x222ee70: push   rbp
    0x222ee71: push   r15
    0x222ee73: push   r14
    0x222ee75: push   r13
    0x222ee77: push   r12
    0x222ee79: push   rbx
    0x222ee7a: sub    rsp,0x18
    0x222ee7e: mov    r14,rdx
    0x222ee81: mov    r12,rsi
    0x222ee84: mov    rbx,rdi
    0x222ee87: mov    rax,QWORD PTR [rbx]
    0x222ee8a: mov    r15,QWORD PTR [rax+0x18]
    0x222ee8e: call   1f4b6b0 <GameCore::Definition::DistrictCitizenGreatPersonPointsReferencePropertyBuilder::GetPropertySql()@plt>
    0x222ee93: mov    edx,0xffffffff
    0x222ee98: mov    rdi,rbx
    0x222ee9b: mov    rsi,rax
    0x222ee9e: call   r15
    0x222eea1: mov    rbx,rax
    0x222eea4: test   rbx,rbx
    0x222eea7: je     222ef68
    0x222eead: mov    rdi,r12
    0x222eeb0: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222eeb5: mov    r15,rax
    0x222eeb8: mov    rdi,r12
    0x222eebb: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222eec0: mov    r12,rax
    0x222eec3: cmp    r15,r12
    0x222eec6: je     222ef60
    0x222eecc: mov    r13,rsp
    0x222eecf: mov    rdi,r13
    0x222eed2: call   1e4f6b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x222eed7: mov    rax,QWORD PTR [rbx]
    0x222eeda: mov    rbp,QWORD PTR [rax+0x68]
    0x222eede: mov    rdi,QWORD PTR [r15]
    0x222eee1: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222eee6: mov    esi,0x1
    0x222eeeb: mov    rdi,rbx
    0x222eeee: mov    edx,eax
    0x222eef0: call   rbp
    0x222eef2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222ef00: mov    rax,QWORD PTR [rbx]
    0x222ef03: mov    rdi,rbx
    0x222ef06: call   QWORD PTR [rax+0x20]
    0x222ef09: test   al,al
    0x222ef0b: je     222ef37
    0x222ef0d: mov    rax,QWORD PTR [rbx]
    0x222ef10: xor    esi,esi
    0x222ef12: mov    rdi,rbx
    0x222ef15: call   QWORD PTR [rax+0xf8]
    0x222ef1b: mov    rdi,r14
    0x222ef1e: mov    esi,eax
    0x222ef20: call   1ef7960 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::AtRow(int) const@plt>
    0x222ef25: test   rax,rax
    0x222ef28: je     222ef00
    0x222ef2a: mov    rdi,r13
    0x222ef2d: mov    rsi,rax
    0x222ef30: call   1ed5db0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::push_back(GameCore::Definition::District_CitizenGreatPersonPoint const*)@plt>
    0x222ef35: jmp    222ef00
    0x222ef37: mov    rdi,QWORD PTR [r15]
    0x222ef3a: mov    rsi,r13
    0x222ef3d: call   1e0abd0 <GameCore::Definition::DistrictCitizenGreatPersonPointsReferencePropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>&&)@plt>
    0x222ef42: mov    rax,QWORD PTR [rbx]
    0x222ef45: mov    rdi,rbx
    0x222ef48: call   QWORD PTR [rax+0x38]
    0x222ef4b: mov    rdi,r13
    0x222ef4e: call   1e9a130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x222ef53: add    r15,0x8
    0x222ef57: cmp    r15,r12
    0x222ef5a: jne    222eecf
    0x222ef60: mov    rdi,rbx
    0x222ef63: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ef68: add    rsp,0x18
    0x222ef6c: pop    rbx
    0x222ef6d: pop    r12
    0x222ef6f: pop    r13
    0x222ef71: pop    r14
    0x222ef73: pop    r15
    0x222ef75: pop    rbp
    0x222ef76: ret
    0x222ef77: jmp    222ef7d
    0x222ef79: jmp    222ef7d
    0x222ef7b: jmp    222ef7d
    0x222ef7d: mov    r14,rax
    0x222ef80: mov    rdi,rsp
    0x222ef83: call   1e9a130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x222ef88: mov    rdi,rbx
    0x222ef8b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ef90: mov    rdi,r14
    0x222ef93: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222ee70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictCitizenYieldChangesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange> >
// XP2 pending 0x222efa0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictCitizenYieldChangesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x222efa0: push   rbp
    0x222efa1: push   r15
    0x222efa3: push   r14
    0x222efa5: push   r13
    0x222efa7: push   r12
    0x222efa9: push   rbx
    0x222efaa: sub    rsp,0x18
    0x222efae: mov    r14,rdx
    0x222efb1: mov    r12,rsi
    0x222efb4: mov    rbx,rdi
    0x222efb7: mov    rax,QWORD PTR [rbx]
    0x222efba: mov    r15,QWORD PTR [rax+0x18]
    0x222efbe: call   1f5c740 <GameCore::Definition::DistrictCitizenYieldChangesReferencePropertyBuilder::GetPropertySql()@plt>
    0x222efc3: mov    edx,0xffffffff
    0x222efc8: mov    rdi,rbx
    0x222efcb: mov    rsi,rax
    0x222efce: call   r15
    0x222efd1: mov    rbx,rax
    0x222efd4: test   rbx,rbx
    0x222efd7: je     222f098
    0x222efdd: mov    rdi,r12
    0x222efe0: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222efe5: mov    r15,rax
    0x222efe8: mov    rdi,r12
    0x222efeb: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222eff0: mov    r12,rax
    0x222eff3: cmp    r15,r12
    0x222eff6: je     222f090
    0x222effc: mov    r13,rsp
    0x222efff: mov    rdi,r13
    0x222f002: call   1ef3a50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>::DefinitionReferenceCollection()@plt>
    0x222f007: mov    rax,QWORD PTR [rbx]
    0x222f00a: mov    rbp,QWORD PTR [rax+0x68]
    0x222f00e: mov    rdi,QWORD PTR [r15]
    0x222f011: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222f016: mov    esi,0x1
    0x222f01b: mov    rdi,rbx
    0x222f01e: mov    edx,eax
    0x222f020: call   rbp
    0x222f022: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222f030: mov    rax,QWORD PTR [rbx]
    0x222f033: mov    rdi,rbx
    0x222f036: call   QWORD PTR [rax+0x20]
    0x222f039: test   al,al
    0x222f03b: je     222f067
    0x222f03d: mov    rax,QWORD PTR [rbx]
    0x222f040: xor    esi,esi
    0x222f042: mov    rdi,rbx
    0x222f045: call   QWORD PTR [rax+0xf8]
    0x222f04b: mov    rdi,r14
    0x222f04e: mov    esi,eax
    0x222f050: call   1e0f710 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::AtRow(int) const@plt>
    0x222f055: test   rax,rax
    0x222f058: je     222f030
    0x222f05a: mov    rdi,r13
    0x222f05d: mov    rsi,rax
    0x222f060: call   1ed1720 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>::push_back(GameCore::Definition::District_CitizenYieldChange const*)@plt>
    0x222f065: jmp    222f030
    0x222f067: mov    rdi,QWORD PTR [r15]
    0x222f06a: mov    rsi,r13
    0x222f06d: call   1e1d8a0 <GameCore::Definition::DistrictCitizenYieldChangesReferencePropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>&&)@plt>
    0x222f072: mov    rax,QWORD PTR [rbx]
    0x222f075: mov    rdi,rbx
    0x222f078: call   QWORD PTR [rax+0x38]
    0x222f07b: mov    rdi,r13
    0x222f07e: call   1e03f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>::~DefinitionReferenceCollection()@plt>
    0x222f083: add    r15,0x8
    0x222f087: cmp    r15,r12
    0x222f08a: jne    222efff
    0x222f090: mov    rdi,rbx
    0x222f093: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f098: add    rsp,0x18
    0x222f09c: pop    rbx
    0x222f09d: pop    r12
    0x222f09f: pop    r13
    0x222f0a1: pop    r14
    0x222f0a3: pop    r15
    0x222f0a5: pop    rbp
    0x222f0a6: ret
    0x222f0a7: jmp    222f0ad
    0x222f0a9: jmp    222f0ad
    0x222f0ab: jmp    222f0ad
    0x222f0ad: mov    r14,rax
    0x222f0b0: mov    rdi,rsp
    0x222f0b3: call   1e03f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>::~DefinitionReferenceCollection()@plt>
    0x222f0b8: mov    rdi,rbx
    0x222f0bb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f0c0: mov    rdi,r14
    0x222f0c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222efa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictExclusionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict> >
// XP2 pending 0x222f0d0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictExclusionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> & referencedDefinitions) {
    /* XP2 assembly
    0x222f0d0: push   rbp
    0x222f0d1: push   r15
    0x222f0d3: push   r14
    0x222f0d5: push   r13
    0x222f0d7: push   r12
    0x222f0d9: push   rbx
    0x222f0da: sub    rsp,0x18
    0x222f0de: mov    r14,rdx
    0x222f0e1: mov    r12,rsi
    0x222f0e4: mov    rbx,rdi
    0x222f0e7: mov    rax,QWORD PTR [rbx]
    0x222f0ea: mov    r15,QWORD PTR [rax+0x18]
    0x222f0ee: call   1f3d220 <GameCore::Definition::DistrictExclusionReferencePropertyBuilder::GetPropertySql()@plt>
    0x222f0f3: mov    edx,0xffffffff
    0x222f0f8: mov    rdi,rbx
    0x222f0fb: mov    rsi,rax
    0x222f0fe: call   r15
    0x222f101: mov    rbx,rax
    0x222f104: test   rbx,rbx
    0x222f107: je     222f1c8
    0x222f10d: mov    rdi,r12
    0x222f110: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222f115: mov    r15,rax
    0x222f118: mov    rdi,r12
    0x222f11b: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222f120: mov    r12,rax
    0x222f123: cmp    r15,r12
    0x222f126: je     222f1c0
    0x222f12c: mov    r13,rsp
    0x222f12f: mov    rdi,r13
    0x222f132: call   1fb6210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>::DefinitionReferenceCollection()@plt>
    0x222f137: mov    rax,QWORD PTR [rbx]
    0x222f13a: mov    rbp,QWORD PTR [rax+0x68]
    0x222f13e: mov    rdi,QWORD PTR [r15]
    0x222f141: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222f146: mov    esi,0x1
    0x222f14b: mov    rdi,rbx
    0x222f14e: mov    edx,eax
    0x222f150: call   rbp
    0x222f152: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222f160: mov    rax,QWORD PTR [rbx]
    0x222f163: mov    rdi,rbx
    0x222f166: call   QWORD PTR [rax+0x20]
    0x222f169: test   al,al
    0x222f16b: je     222f197
    0x222f16d: mov    rax,QWORD PTR [rbx]
    0x222f170: xor    esi,esi
    0x222f172: mov    rdi,rbx
    0x222f175: call   QWORD PTR [rax+0xf8]
    0x222f17b: mov    rdi,r14
    0x222f17e: mov    esi,eax
    0x222f180: call   1fa55f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>::AtRow(int) const@plt>
    0x222f185: test   rax,rax
    0x222f188: je     222f160
    0x222f18a: mov    rdi,r13
    0x222f18d: mov    rsi,rax
    0x222f190: call   1e4bfa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>::push_back(GameCore::Definition::ExcludedDistrict const*)@plt>
    0x222f195: jmp    222f160
    0x222f197: mov    rdi,QWORD PTR [r15]
    0x222f19a: mov    rsi,r13
    0x222f19d: call   1f254d0 <GameCore::Definition::DistrictExclusionReferencePropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>&&)@plt>
    0x222f1a2: mov    rax,QWORD PTR [rbx]
    0x222f1a5: mov    rdi,rbx
    0x222f1a8: call   QWORD PTR [rax+0x38]
    0x222f1ab: mov    rdi,r13
    0x222f1ae: call   1f41050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>::~DefinitionReferenceCollection()@plt>
    0x222f1b3: add    r15,0x8
    0x222f1b7: cmp    r15,r12
    0x222f1ba: jne    222f12f
    0x222f1c0: mov    rdi,rbx
    0x222f1c3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f1c8: add    rsp,0x18
    0x222f1cc: pop    rbx
    0x222f1cd: pop    r12
    0x222f1cf: pop    r13
    0x222f1d1: pop    r14
    0x222f1d3: pop    r15
    0x222f1d5: pop    rbp
    0x222f1d6: ret
    0x222f1d7: jmp    222f1dd
    0x222f1d9: jmp    222f1dd
    0x222f1db: jmp    222f1dd
    0x222f1dd: mov    r14,rax
    0x222f1e0: mov    rdi,rsp
    0x222f1e3: call   1f41050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>::~DefinitionReferenceCollection()@plt>
    0x222f1e8: mov    rdi,rbx
    0x222f1eb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f1f0: mov    rdi,r14
    0x222f1f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222f0d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint> >
// XP2 pending 0x222f200
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> & referencedDefinitions) {
    /* XP2 assembly
    0x222f200: push   rbp
    0x222f201: push   r15
    0x222f203: push   r14
    0x222f205: push   r13
    0x222f207: push   r12
    0x222f209: push   rbx
    0x222f20a: sub    rsp,0x18
    0x222f20e: mov    r14,rdx
    0x222f211: mov    r12,rsi
    0x222f214: mov    rbx,rdi
    0x222f217: mov    rax,QWORD PTR [rbx]
    0x222f21a: mov    r15,QWORD PTR [rax+0x18]
    0x222f21e: call   1e4f920 <GameCore::Definition::DistrictGreatPersonPointsReferencePropertyBuilder::GetPropertySql()@plt>
    0x222f223: mov    edx,0xffffffff
    0x222f228: mov    rdi,rbx
    0x222f22b: mov    rsi,rax
    0x222f22e: call   r15
    0x222f231: mov    rbx,rax
    0x222f234: test   rbx,rbx
    0x222f237: je     222f2f8
    0x222f23d: mov    rdi,r12
    0x222f240: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222f245: mov    r15,rax
    0x222f248: mov    rdi,r12
    0x222f24b: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222f250: mov    r12,rax
    0x222f253: cmp    r15,r12
    0x222f256: je     222f2f0
    0x222f25c: mov    r13,rsp
    0x222f25f: mov    rdi,r13
    0x222f262: call   1f30ee0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x222f267: mov    rax,QWORD PTR [rbx]
    0x222f26a: mov    rbp,QWORD PTR [rax+0x68]
    0x222f26e: mov    rdi,QWORD PTR [r15]
    0x222f271: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222f276: mov    esi,0x1
    0x222f27b: mov    rdi,rbx
    0x222f27e: mov    edx,eax
    0x222f280: call   rbp
    0x222f282: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222f290: mov    rax,QWORD PTR [rbx]
    0x222f293: mov    rdi,rbx
    0x222f296: call   QWORD PTR [rax+0x20]
    0x222f299: test   al,al
    0x222f29b: je     222f2c7
    0x222f29d: mov    rax,QWORD PTR [rbx]
    0x222f2a0: xor    esi,esi
    0x222f2a2: mov    rdi,rbx
    0x222f2a5: call   QWORD PTR [rax+0xf8]
    0x222f2ab: mov    rdi,r14
    0x222f2ae: mov    esi,eax
    0x222f2b0: call   1eed710 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::AtRow(int) const@plt>
    0x222f2b5: test   rax,rax
    0x222f2b8: je     222f290
    0x222f2ba: mov    rdi,r13
    0x222f2bd: mov    rsi,rax
    0x222f2c0: call   1fa0e50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::push_back(GameCore::Definition::District_GreatPersonPoint const*)@plt>
    0x222f2c5: jmp    222f290
    0x222f2c7: mov    rdi,QWORD PTR [r15]
    0x222f2ca: mov    rsi,r13
    0x222f2cd: call   1e25ad0 <GameCore::Definition::DistrictGreatPersonPointsReferencePropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>&&)@plt>
    0x222f2d2: mov    rax,QWORD PTR [rbx]
    0x222f2d5: mov    rdi,rbx
    0x222f2d8: call   QWORD PTR [rax+0x38]
    0x222f2db: mov    rdi,r13
    0x222f2de: call   1f70660 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x222f2e3: add    r15,0x8
    0x222f2e7: cmp    r15,r12
    0x222f2ea: jne    222f25f
    0x222f2f0: mov    rdi,rbx
    0x222f2f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f2f8: add    rsp,0x18
    0x222f2fc: pop    rbx
    0x222f2fd: pop    r12
    0x222f2ff: pop    r13
    0x222f301: pop    r14
    0x222f303: pop    r15
    0x222f305: pop    rbp
    0x222f306: ret
    0x222f307: jmp    222f30d
    0x222f309: jmp    222f30d
    0x222f30b: jmp    222f30d
    0x222f30d: mov    r14,rax
    0x222f310: mov    rdi,rsp
    0x222f313: call   1f70660 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x222f318: mov    rdi,rbx
    0x222f31b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f320: mov    rdi,r14
    0x222f323: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222f200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace> >
// XP2 pending 0x222f790
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> & referencedDefinitions) {
    /* XP2 assembly
    0x222f790: push   rbp
    0x222f791: push   r15
    0x222f793: push   r14
    0x222f795: push   r13
    0x222f797: push   r12
    0x222f799: push   rbx
    0x222f79a: sub    rsp,0x18
    0x222f79e: mov    r14,rdx
    0x222f7a1: mov    r12,rsi
    0x222f7a4: mov    rbx,rdi
    0x222f7a7: mov    rax,QWORD PTR [rbx]
    0x222f7aa: mov    r15,QWORD PTR [rax+0x18]
    0x222f7ae: call   1f41d90 <GameCore::Definition::DistrictReplacedByCollectionPropertyBuilder::GetPropertySql()@plt>
    0x222f7b3: mov    edx,0xffffffff
    0x222f7b8: mov    rdi,rbx
    0x222f7bb: mov    rsi,rax
    0x222f7be: call   r15
    0x222f7c1: mov    rbx,rax
    0x222f7c4: test   rbx,rbx
    0x222f7c7: je     222f888
    0x222f7cd: mov    rdi,r12
    0x222f7d0: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222f7d5: mov    r15,rax
    0x222f7d8: mov    rdi,r12
    0x222f7db: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222f7e0: mov    r12,rax
    0x222f7e3: cmp    r15,r12
    0x222f7e6: je     222f880
    0x222f7ec: mov    r13,rsp
    0x222f7ef: mov    rdi,r13
    0x222f7f2: call   1fa6a30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::DefinitionReferenceCollection()@plt>
    0x222f7f7: mov    rax,QWORD PTR [rbx]
    0x222f7fa: mov    rbp,QWORD PTR [rax+0x68]
    0x222f7fe: mov    rdi,QWORD PTR [r15]
    0x222f801: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222f806: mov    esi,0x1
    0x222f80b: mov    rdi,rbx
    0x222f80e: mov    edx,eax
    0x222f810: call   rbp
    0x222f812: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222f820: mov    rax,QWORD PTR [rbx]
    0x222f823: mov    rdi,rbx
    0x222f826: call   QWORD PTR [rax+0x20]
    0x222f829: test   al,al
    0x222f82b: je     222f857
    0x222f82d: mov    rax,QWORD PTR [rbx]
    0x222f830: xor    esi,esi
    0x222f832: mov    rdi,rbx
    0x222f835: call   QWORD PTR [rax+0xf8]
    0x222f83b: mov    rdi,r14
    0x222f83e: mov    esi,eax
    0x222f840: call   1e6a640 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::AtRow(int) const@plt>
    0x222f845: test   rax,rax
    0x222f848: je     222f820
    0x222f84a: mov    rdi,r13
    0x222f84d: mov    rsi,rax
    0x222f850: call   1e54a80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::push_back(GameCore::Definition::DistrictReplace const*)@plt>
    0x222f855: jmp    222f820
    0x222f857: mov    rdi,QWORD PTR [r15]
    0x222f85a: mov    rsi,r13
    0x222f85d: call   1e2df50 <GameCore::Definition::DistrictReplacedByCollectionPropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>&&)@plt>
    0x222f862: mov    rax,QWORD PTR [rbx]
    0x222f865: mov    rdi,rbx
    0x222f868: call   QWORD PTR [rax+0x38]
    0x222f86b: mov    rdi,r13
    0x222f86e: call   1e4bc90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::~DefinitionReferenceCollection()@plt>
    0x222f873: add    r15,0x8
    0x222f877: cmp    r15,r12
    0x222f87a: jne    222f7ef
    0x222f880: mov    rdi,rbx
    0x222f883: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f888: add    rsp,0x18
    0x222f88c: pop    rbx
    0x222f88d: pop    r12
    0x222f88f: pop    r13
    0x222f891: pop    r14
    0x222f893: pop    r15
    0x222f895: pop    rbp
    0x222f896: ret
    0x222f897: jmp    222f89d
    0x222f899: jmp    222f89d
    0x222f89b: jmp    222f89d
    0x222f89d: mov    r14,rax
    0x222f8a0: mov    rdi,rsp
    0x222f8a3: call   1e4bc90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::~DefinitionReferenceCollection()@plt>
    0x222f8a8: mov    rdi,rbx
    0x222f8ab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f8b0: mov    rdi,r14
    0x222f8b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222f790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace> >
// XP2 pending 0x222f8c0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> & referencedDefinitions) {
    /* XP2 assembly
    0x222f8c0: push   rbp
    0x222f8c1: push   r15
    0x222f8c3: push   r14
    0x222f8c5: push   r13
    0x222f8c7: push   r12
    0x222f8c9: push   rbx
    0x222f8ca: sub    rsp,0x18
    0x222f8ce: mov    r14,rdx
    0x222f8d1: mov    r12,rsi
    0x222f8d4: mov    rbx,rdi
    0x222f8d7: mov    rax,QWORD PTR [rbx]
    0x222f8da: mov    r15,QWORD PTR [rax+0x18]
    0x222f8de: call   1faa6f0 <GameCore::Definition::DistrictReplacesCollectionPropertyBuilder::GetPropertySql()@plt>
    0x222f8e3: mov    edx,0xffffffff
    0x222f8e8: mov    rdi,rbx
    0x222f8eb: mov    rsi,rax
    0x222f8ee: call   r15
    0x222f8f1: mov    rbx,rax
    0x222f8f4: test   rbx,rbx
    0x222f8f7: je     222f9b8
    0x222f8fd: mov    rdi,r12
    0x222f900: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222f905: mov    r15,rax
    0x222f908: mov    rdi,r12
    0x222f90b: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222f910: mov    r12,rax
    0x222f913: cmp    r15,r12
    0x222f916: je     222f9b0
    0x222f91c: mov    r13,rsp
    0x222f91f: mov    rdi,r13
    0x222f922: call   1fa6a30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::DefinitionReferenceCollection()@plt>
    0x222f927: mov    rax,QWORD PTR [rbx]
    0x222f92a: mov    rbp,QWORD PTR [rax+0x68]
    0x222f92e: mov    rdi,QWORD PTR [r15]
    0x222f931: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222f936: mov    esi,0x1
    0x222f93b: mov    rdi,rbx
    0x222f93e: mov    edx,eax
    0x222f940: call   rbp
    0x222f942: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222f950: mov    rax,QWORD PTR [rbx]
    0x222f953: mov    rdi,rbx
    0x222f956: call   QWORD PTR [rax+0x20]
    0x222f959: test   al,al
    0x222f95b: je     222f987
    0x222f95d: mov    rax,QWORD PTR [rbx]
    0x222f960: xor    esi,esi
    0x222f962: mov    rdi,rbx
    0x222f965: call   QWORD PTR [rax+0xf8]
    0x222f96b: mov    rdi,r14
    0x222f96e: mov    esi,eax
    0x222f970: call   1e6a640 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::AtRow(int) const@plt>
    0x222f975: test   rax,rax
    0x222f978: je     222f950
    0x222f97a: mov    rdi,r13
    0x222f97d: mov    rsi,rax
    0x222f980: call   1e54a80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::push_back(GameCore::Definition::DistrictReplace const*)@plt>
    0x222f985: jmp    222f950
    0x222f987: mov    rdi,QWORD PTR [r15]
    0x222f98a: mov    rsi,r13
    0x222f98d: call   1ec6290 <GameCore::Definition::DistrictReplacesCollectionPropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>&&)@plt>
    0x222f992: mov    rax,QWORD PTR [rbx]
    0x222f995: mov    rdi,rbx
    0x222f998: call   QWORD PTR [rax+0x38]
    0x222f99b: mov    rdi,r13
    0x222f99e: call   1e4bc90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::~DefinitionReferenceCollection()@plt>
    0x222f9a3: add    r15,0x8
    0x222f9a7: cmp    r15,r12
    0x222f9aa: jne    222f91f
    0x222f9b0: mov    rdi,rbx
    0x222f9b3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f9b8: add    rsp,0x18
    0x222f9bc: pop    rbx
    0x222f9bd: pop    r12
    0x222f9bf: pop    r13
    0x222f9c1: pop    r14
    0x222f9c3: pop    r15
    0x222f9c5: pop    rbp
    0x222f9c6: ret
    0x222f9c7: jmp    222f9cd
    0x222f9c9: jmp    222f9cd
    0x222f9cb: jmp    222f9cd
    0x222f9cd: mov    r14,rax
    0x222f9d0: mov    rdi,rsp
    0x222f9d3: call   1e4bc90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::~DefinitionReferenceCollection()@plt>
    0x222f9d8: mov    rdi,rbx
    0x222f9db: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f9e0: mov    rdi,r14
    0x222f9e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222f8c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictRequiredFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> >
// XP2 pending 0x222f9f0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictRequiredFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x222f9f0: push   rbp
    0x222f9f1: push   r15
    0x222f9f3: push   r14
    0x222f9f5: push   r13
    0x222f9f7: push   r12
    0x222f9f9: push   rbx
    0x222f9fa: sub    rsp,0x18
    0x222f9fe: mov    r14,rdx
    0x222fa01: mov    r12,rsi
    0x222fa04: mov    rbx,rdi
    0x222fa07: mov    rax,QWORD PTR [rbx]
    0x222fa0a: mov    r15,QWORD PTR [rax+0x18]
    0x222fa0e: call   1f709b0 <GameCore::Definition::DistrictRequiredFeaturesPropertyBuilder::GetPropertySql()@plt>
    0x222fa13: mov    edx,0xffffffff
    0x222fa18: mov    rdi,rbx
    0x222fa1b: mov    rsi,rax
    0x222fa1e: call   r15
    0x222fa21: mov    rbx,rax
    0x222fa24: test   rbx,rbx
    0x222fa27: je     222fae8
    0x222fa2d: mov    rdi,r12
    0x222fa30: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222fa35: mov    r15,rax
    0x222fa38: mov    rdi,r12
    0x222fa3b: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222fa40: mov    r12,rax
    0x222fa43: cmp    r15,r12
    0x222fa46: je     222fae0
    0x222fa4c: mov    r13,rsp
    0x222fa4f: mov    rdi,r13
    0x222fa52: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x222fa57: mov    rax,QWORD PTR [rbx]
    0x222fa5a: mov    rbp,QWORD PTR [rax+0x68]
    0x222fa5e: mov    rdi,QWORD PTR [r15]
    0x222fa61: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222fa66: mov    esi,0x1
    0x222fa6b: mov    rdi,rbx
    0x222fa6e: mov    edx,eax
    0x222fa70: call   rbp
    0x222fa72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222fa80: mov    rax,QWORD PTR [rbx]
    0x222fa83: mov    rdi,rbx
    0x222fa86: call   QWORD PTR [rax+0x20]
    0x222fa89: test   al,al
    0x222fa8b: je     222fab7
    0x222fa8d: mov    rax,QWORD PTR [rbx]
    0x222fa90: xor    esi,esi
    0x222fa92: mov    rdi,rbx
    0x222fa95: call   QWORD PTR [rax+0xf8]
    0x222fa9b: mov    rdi,r14
    0x222fa9e: mov    esi,eax
    0x222faa0: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x222faa5: test   rax,rax
    0x222faa8: je     222fa80
    0x222faaa: mov    rdi,r13
    0x222faad: mov    rsi,rax
    0x222fab0: call   1f43f90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::push_back(GameCore::Definition::Feature const*)@plt>
    0x222fab5: jmp    222fa80
    0x222fab7: mov    rdi,QWORD PTR [r15]
    0x222faba: mov    rsi,r13
    0x222fabd: call   1e9eec0 <GameCore::Definition::DistrictRequiredFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    0x222fac2: mov    rax,QWORD PTR [rbx]
    0x222fac5: mov    rdi,rbx
    0x222fac8: call   QWORD PTR [rax+0x38]
    0x222facb: mov    rdi,r13
    0x222face: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x222fad3: add    r15,0x8
    0x222fad7: cmp    r15,r12
    0x222fada: jne    222fa4f
    0x222fae0: mov    rdi,rbx
    0x222fae3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222fae8: add    rsp,0x18
    0x222faec: pop    rbx
    0x222faed: pop    r12
    0x222faef: pop    r13
    0x222faf1: pop    r14
    0x222faf3: pop    r15
    0x222faf5: pop    rbp
    0x222faf6: ret
    0x222faf7: jmp    222fafd
    0x222faf9: jmp    222fafd
    0x222fafb: jmp    222fafd
    0x222fafd: mov    r14,rax
    0x222fb00: mov    rdi,rsp
    0x222fb03: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x222fb08: mov    rdi,rbx
    0x222fb0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222fb10: mov    rdi,r14
    0x222fb13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222f9f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield> >
// XP2 pending 0x222fc50
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> & referencedDefinitions) {
    /* XP2 assembly
    0x222fc50: push   rbp
    0x222fc51: push   r15
    0x222fc53: push   r14
    0x222fc55: push   r13
    0x222fc57: push   r12
    0x222fc59: push   rbx
    0x222fc5a: sub    rsp,0x18
    0x222fc5e: mov    r14,rdx
    0x222fc61: mov    r12,rsi
    0x222fc64: mov    rbx,rdi
    0x222fc67: mov    rax,QWORD PTR [rbx]
    0x222fc6a: mov    r15,QWORD PTR [rax+0x18]
    0x222fc6e: call   1e6c380 <GameCore::Definition::DistrictTradeRouteYieldChangesPropertyBuilder::GetPropertySql()@plt>
    0x222fc73: mov    edx,0xffffffff
    0x222fc78: mov    rdi,rbx
    0x222fc7b: mov    rsi,rax
    0x222fc7e: call   r15
    0x222fc81: mov    rbx,rax
    0x222fc84: test   rbx,rbx
    0x222fc87: je     222fd48
    0x222fc8d: mov    rdi,r12
    0x222fc90: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222fc95: mov    r15,rax
    0x222fc98: mov    rdi,r12
    0x222fc9b: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222fca0: mov    r12,rax
    0x222fca3: cmp    r15,r12
    0x222fca6: je     222fd40
    0x222fcac: mov    r13,rsp
    0x222fcaf: mov    rdi,r13
    0x222fcb2: call   1e848e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>::DefinitionReferenceCollection()@plt>
    0x222fcb7: mov    rax,QWORD PTR [rbx]
    0x222fcba: mov    rbp,QWORD PTR [rax+0x68]
    0x222fcbe: mov    rdi,QWORD PTR [r15]
    0x222fcc1: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222fcc6: mov    esi,0x1
    0x222fccb: mov    rdi,rbx
    0x222fcce: mov    edx,eax
    0x222fcd0: call   rbp
    0x222fcd2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222fce0: mov    rax,QWORD PTR [rbx]
    0x222fce3: mov    rdi,rbx
    0x222fce6: call   QWORD PTR [rax+0x20]
    0x222fce9: test   al,al
    0x222fceb: je     222fd17
    0x222fced: mov    rax,QWORD PTR [rbx]
    0x222fcf0: xor    esi,esi
    0x222fcf2: mov    rdi,rbx
    0x222fcf5: call   QWORD PTR [rax+0xf8]
    0x222fcfb: mov    rdi,r14
    0x222fcfe: mov    esi,eax
    0x222fd00: call   1f8abe0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::AtRow(int) const@plt>
    0x222fd05: test   rax,rax
    0x222fd08: je     222fce0
    0x222fd0a: mov    rdi,r13
    0x222fd0d: mov    rsi,rax
    0x222fd10: call   1f498b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>::push_back(GameCore::Definition::District_TradeRouteYield const*)@plt>
    0x222fd15: jmp    222fce0
    0x222fd17: mov    rdi,QWORD PTR [r15]
    0x222fd1a: mov    rsi,r13
    0x222fd1d: call   1dff030 <GameCore::Definition::DistrictTradeRouteYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>&&)@plt>
    0x222fd22: mov    rax,QWORD PTR [rbx]
    0x222fd25: mov    rdi,rbx
    0x222fd28: call   QWORD PTR [rax+0x38]
    0x222fd2b: mov    rdi,r13
    0x222fd2e: call   1e80c90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>::~DefinitionReferenceCollection()@plt>
    0x222fd33: add    r15,0x8
    0x222fd37: cmp    r15,r12
    0x222fd3a: jne    222fcaf
    0x222fd40: mov    rdi,rbx
    0x222fd43: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222fd48: add    rsp,0x18
    0x222fd4c: pop    rbx
    0x222fd4d: pop    r12
    0x222fd4f: pop    r13
    0x222fd51: pop    r14
    0x222fd53: pop    r15
    0x222fd55: pop    rbp
    0x222fd56: ret
    0x222fd57: jmp    222fd5d
    0x222fd59: jmp    222fd5d
    0x222fd5b: jmp    222fd5d
    0x222fd5d: mov    r14,rax
    0x222fd60: mov    rdi,rsp
    0x222fd63: call   1e80c90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>::~DefinitionReferenceCollection()@plt>
    0x222fd68: mov    rdi,rbx
    0x222fd6b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222fd70: mov    rdi,r14
    0x222fd73: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222fc50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAllianceEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff> >
// XP2 pending 0x22310f0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAllianceEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> & referencedDefinitions) {
    /* XP2 assembly
    0x22310f0: push   rbp
    0x22310f1: push   r15
    0x22310f3: push   r14
    0x22310f5: push   r13
    0x22310f7: push   r12
    0x22310f9: push   rbx
    0x22310fa: sub    rsp,0x18
    0x22310fe: mov    r14,rdx
    0x2231101: mov    r12,rsi
    0x2231104: mov    rbx,rdi
    0x2231107: mov    rax,QWORD PTR [rbx]
    0x223110a: mov    r15,QWORD PTR [rax+0x18]
    0x223110e: call   1e19ce0 <GameCore::Definition::EmergencyAllianceEffectsPropertyBuilder::GetPropertySql()@plt>
    0x2231113: mov    edx,0xffffffff
    0x2231118: mov    rdi,rbx
    0x223111b: mov    rsi,rax
    0x223111e: call   r15
    0x2231121: mov    rbx,rax
    0x2231124: test   rbx,rbx
    0x2231127: je     22311e8
    0x223112d: mov    rdi,r12
    0x2231130: call   1f56a80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::begin()@plt>
    0x2231135: mov    r15,rax
    0x2231138: mov    rdi,r12
    0x223113b: call   1f3bc40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::end()@plt>
    0x2231140: mov    r12,rax
    0x2231143: cmp    r15,r12
    0x2231146: je     22311e0
    0x223114c: mov    r13,rsp
    0x223114f: mov    rdi,r13
    0x2231152: call   1f78f20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::DefinitionReferenceCollection()@plt>
    0x2231157: mov    rax,QWORD PTR [rbx]
    0x223115a: mov    rbp,QWORD PTR [rax+0x68]
    0x223115e: mov    rdi,QWORD PTR [r15]
    0x2231161: call   1f1bff0 <GameCore::Definition::EmergencyAlliance::GetDatabaseRowId() const@plt>
    0x2231166: mov    esi,0x1
    0x223116b: mov    rdi,rbx
    0x223116e: mov    edx,eax
    0x2231170: call   rbp
    0x2231172: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2231180: mov    rax,QWORD PTR [rbx]
    0x2231183: mov    rdi,rbx
    0x2231186: call   QWORD PTR [rax+0x20]
    0x2231189: test   al,al
    0x223118b: je     22311b7
    0x223118d: mov    rax,QWORD PTR [rbx]
    0x2231190: xor    esi,esi
    0x2231192: mov    rdi,rbx
    0x2231195: call   QWORD PTR [rax+0xf8]
    0x223119b: mov    rdi,r14
    0x223119e: mov    esi,eax
    0x22311a0: call   1e57370 <GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>::AtRow(int) const@plt>
    0x22311a5: test   rax,rax
    0x22311a8: je     2231180
    0x22311aa: mov    rdi,r13
    0x22311ad: mov    rsi,rax
    0x22311b0: call   1f71870 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::push_back(GameCore::Definition::EmergencyBuff const*)@plt>
    0x22311b5: jmp    2231180
    0x22311b7: mov    rdi,QWORD PTR [r15]
    0x22311ba: mov    rsi,r13
    0x22311bd: call   1f2cb70 <GameCore::Definition::EmergencyAllianceEffectsPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>&&)@plt>
    0x22311c2: mov    rax,QWORD PTR [rbx]
    0x22311c5: mov    rdi,rbx
    0x22311c8: call   QWORD PTR [rax+0x38]
    0x22311cb: mov    rdi,r13
    0x22311ce: call   1f7f2f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::~DefinitionReferenceCollection()@plt>
    0x22311d3: add    r15,0x8
    0x22311d7: cmp    r15,r12
    0x22311da: jne    223114f
    0x22311e0: mov    rdi,rbx
    0x22311e3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22311e8: add    rsp,0x18
    0x22311ec: pop    rbx
    0x22311ed: pop    r12
    0x22311ef: pop    r13
    0x22311f1: pop    r14
    0x22311f3: pop    r15
    0x22311f5: pop    rbp
    0x22311f6: ret
    0x22311f7: jmp    22311fd
    0x22311f9: jmp    22311fd
    0x22311fb: jmp    22311fd
    0x22311fd: mov    r14,rax
    0x2231200: mov    rdi,rsp
    0x2231203: call   1f7f2f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::~DefinitionReferenceCollection()@plt>
    0x2231208: mov    rdi,rbx
    0x223120b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2231210: mov    rdi,r14
    0x2231213: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22310f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAllianceRewardsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward> >
// XP2 pending 0x2231420
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAllianceRewardsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward> & referencedDefinitions) {
    /* XP2 assembly
    0x2231420: push   rbp
    0x2231421: push   r15
    0x2231423: push   r14
    0x2231425: push   r13
    0x2231427: push   r12
    0x2231429: push   rbx
    0x223142a: sub    rsp,0x18
    0x223142e: mov    r14,rdx
    0x2231431: mov    r12,rsi
    0x2231434: mov    rbx,rdi
    0x2231437: mov    rax,QWORD PTR [rbx]
    0x223143a: mov    r15,QWORD PTR [rax+0x18]
    0x223143e: call   1eb5d70 <GameCore::Definition::EmergencyAllianceRewardsPropertyBuilder::GetPropertySql()@plt>
    0x2231443: mov    edx,0xffffffff
    0x2231448: mov    rdi,rbx
    0x223144b: mov    rsi,rax
    0x223144e: call   r15
    0x2231451: mov    rbx,rax
    0x2231454: test   rbx,rbx
    0x2231457: je     2231518
    0x223145d: mov    rdi,r12
    0x2231460: call   1f56a80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::begin()@plt>
    0x2231465: mov    r15,rax
    0x2231468: mov    rdi,r12
    0x223146b: call   1f3bc40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::end()@plt>
    0x2231470: mov    r12,rax
    0x2231473: cmp    r15,r12
    0x2231476: je     2231510
    0x223147c: mov    r13,rsp
    0x223147f: mov    rdi,r13
    0x2231482: call   1f086f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::DefinitionReferenceCollection()@plt>
    0x2231487: mov    rax,QWORD PTR [rbx]
    0x223148a: mov    rbp,QWORD PTR [rax+0x68]
    0x223148e: mov    rdi,QWORD PTR [r15]
    0x2231491: call   1f1bff0 <GameCore::Definition::EmergencyAlliance::GetDatabaseRowId() const@plt>
    0x2231496: mov    esi,0x1
    0x223149b: mov    rdi,rbx
    0x223149e: mov    edx,eax
    0x22314a0: call   rbp
    0x22314a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22314b0: mov    rax,QWORD PTR [rbx]
    0x22314b3: mov    rdi,rbx
    0x22314b6: call   QWORD PTR [rax+0x20]
    0x22314b9: test   al,al
    0x22314bb: je     22314e7
    0x22314bd: mov    rax,QWORD PTR [rbx]
    0x22314c0: xor    esi,esi
    0x22314c2: mov    rdi,rbx
    0x22314c5: call   QWORD PTR [rax+0xf8]
    0x22314cb: mov    rdi,r14
    0x22314ce: mov    esi,eax
    0x22314d0: call   1f804e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>::AtRow(int) const@plt>
    0x22314d5: test   rax,rax
    0x22314d8: je     22314b0
    0x22314da: mov    rdi,r13
    0x22314dd: mov    rsi,rax
    0x22314e0: call   1ece100 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::push_back(GameCore::Definition::EmergencyReward const*)@plt>
    0x22314e5: jmp    22314b0
    0x22314e7: mov    rdi,QWORD PTR [r15]
    0x22314ea: mov    rsi,r13
    0x22314ed: call   1e2ccd0 <GameCore::Definition::EmergencyAllianceRewardsPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>&&)@plt>
    0x22314f2: mov    rax,QWORD PTR [rbx]
    0x22314f5: mov    rdi,rbx
    0x22314f8: call   QWORD PTR [rax+0x38]
    0x22314fb: mov    rdi,r13
    0x22314fe: call   1f2bf10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::~DefinitionReferenceCollection()@plt>
    0x2231503: add    r15,0x8
    0x2231507: cmp    r15,r12
    0x223150a: jne    223147f
    0x2231510: mov    rdi,rbx
    0x2231513: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2231518: add    rsp,0x18
    0x223151c: pop    rbx
    0x223151d: pop    r12
    0x223151f: pop    r13
    0x2231521: pop    r14
    0x2231523: pop    r15
    0x2231525: pop    rbp
    0x2231526: ret
    0x2231527: jmp    223152d
    0x2231529: jmp    223152d
    0x223152b: jmp    223152d
    0x223152d: mov    r14,rax
    0x2231530: mov    rdi,rsp
    0x2231533: call   1f2bf10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::~DefinitionReferenceCollection()@plt>
    0x2231538: mov    rdi,rbx
    0x223153b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2231540: mov    rdi,r14
    0x2231543: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2231420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion> >
// XP2 pending 0x2231620
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> & referencedDefinitions) {
    /* XP2 assembly
    0x2231620: push   rbp
    0x2231621: push   r15
    0x2231623: push   r14
    0x2231625: push   r13
    0x2231627: push   r12
    0x2231629: push   rbx
    0x223162a: sub    rsp,0x18
    0x223162e: mov    r14,rdx
    0x2231631: mov    r12,rsi
    0x2231634: mov    rbx,rdi
    0x2231637: mov    rax,QWORD PTR [rbx]
    0x223163a: mov    r15,QWORD PTR [rax+0x18]
    0x223163e: call   1e3d760 <GameCore::Definition::EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x2231643: mov    edx,0xffffffff
    0x2231648: mov    rdi,rbx
    0x223164b: mov    rsi,rax
    0x223164e: call   r15
    0x2231651: mov    rbx,rax
    0x2231654: test   rbx,rbx
    0x2231657: je     2231718
    0x223165d: mov    rdi,r12
    0x2231660: call   1e39460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::begin()@plt>
    0x2231665: mov    r15,rax
    0x2231668: mov    rdi,r12
    0x223166b: call   1f06080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::end()@plt>
    0x2231670: mov    r12,rax
    0x2231673: cmp    r15,r12
    0x2231676: je     2231710
    0x223167c: mov    r13,rsp
    0x223167f: mov    rdi,r13
    0x2231682: call   1e51d50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::DefinitionReferenceCollection()@plt>
    0x2231687: mov    rax,QWORD PTR [rbx]
    0x223168a: mov    rbp,QWORD PTR [rax+0x68]
    0x223168e: mov    rdi,QWORD PTR [r15]
    0x2231691: call   1ed38b0 <GameCore::Definition::EmergencyAlliance_XP2::GetDatabaseRowId() const@plt>
    0x2231696: mov    esi,0x1
    0x223169b: mov    rdi,rbx
    0x223169e: mov    edx,eax
    0x22316a0: call   rbp
    0x22316a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22316b0: mov    rax,QWORD PTR [rbx]
    0x22316b3: mov    rdi,rbx
    0x22316b6: call   QWORD PTR [rax+0x20]
    0x22316b9: test   al,al
    0x22316bb: je     22316e7
    0x22316bd: mov    rax,QWORD PTR [rbx]
    0x22316c0: xor    esi,esi
    0x22316c2: mov    rdi,rbx
    0x22316c5: call   QWORD PTR [rax+0xf8]
    0x22316cb: mov    rdi,r14
    0x22316ce: mov    esi,eax
    0x22316d0: call   1e30fc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::AtRow(int) const@plt>
    0x22316d5: test   rax,rax
    0x22316d8: je     22316b0
    0x22316da: mov    rdi,r13
    0x22316dd: mov    rsi,rax
    0x22316e0: call   1fa1fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::push_back(GameCore::Definition::Discussion const*)@plt>
    0x22316e5: jmp    22316b0
    0x22316e7: mov    rdi,QWORD PTR [r15]
    0x22316ea: mov    rsi,r13
    0x22316ed: call   1e72100 <GameCore::Definition::EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance_XP2*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>&&)@plt>
    0x22316f2: mov    rax,QWORD PTR [rbx]
    0x22316f5: mov    rdi,rbx
    0x22316f8: call   QWORD PTR [rax+0x38]
    0x22316fb: mov    rdi,r13
    0x22316fe: call   1eac050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::~DefinitionReferenceCollection()@plt>
    0x2231703: add    r15,0x8
    0x2231707: cmp    r15,r12
    0x223170a: jne    223167f
    0x2231710: mov    rdi,rbx
    0x2231713: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2231718: add    rsp,0x18
    0x223171c: pop    rbx
    0x223171d: pop    r12
    0x223171f: pop    r13
    0x2231721: pop    r14
    0x2231723: pop    r15
    0x2231725: pop    rbp
    0x2231726: ret
    0x2231727: jmp    223172d
    0x2231729: jmp    223172d
    0x223172b: jmp    223172d
    0x223172d: mov    r14,rax
    0x2231730: mov    rdi,rsp
    0x2231733: call   1eac050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::~DefinitionReferenceCollection()@plt>
    0x2231738: mov    rdi,rbx
    0x223173b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2231740: mov    rdi,r14
    0x2231743: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2231620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2ScoreSourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource> >
// XP2 pending 0x2231850
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2ScoreSourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> & referencedDefinitions) {
    /* XP2 assembly
    0x2231850: push   rbp
    0x2231851: push   r15
    0x2231853: push   r14
    0x2231855: push   r13
    0x2231857: push   r12
    0x2231859: push   rbx
    0x223185a: sub    rsp,0x18
    0x223185e: mov    r14,rdx
    0x2231861: mov    r12,rsi
    0x2231864: mov    rbx,rdi
    0x2231867: mov    rax,QWORD PTR [rbx]
    0x223186a: mov    r15,QWORD PTR [rax+0x18]
    0x223186e: call   1f97050 <GameCore::Definition::EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::GetPropertySql()@plt>
    0x2231873: mov    edx,0xffffffff
    0x2231878: mov    rdi,rbx
    0x223187b: mov    rsi,rax
    0x223187e: call   r15
    0x2231881: mov    rbx,rax
    0x2231884: test   rbx,rbx
    0x2231887: je     2231948
    0x223188d: mov    rdi,r12
    0x2231890: call   1e39460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::begin()@plt>
    0x2231895: mov    r15,rax
    0x2231898: mov    rdi,r12
    0x223189b: call   1f06080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::end()@plt>
    0x22318a0: mov    r12,rax
    0x22318a3: cmp    r15,r12
    0x22318a6: je     2231940
    0x22318ac: mov    r13,rsp
    0x22318af: mov    rdi,r13
    0x22318b2: call   1f002a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::DefinitionReferenceCollection()@plt>
    0x22318b7: mov    rax,QWORD PTR [rbx]
    0x22318ba: mov    rbp,QWORD PTR [rax+0x68]
    0x22318be: mov    rdi,QWORD PTR [r15]
    0x22318c1: call   1ed38b0 <GameCore::Definition::EmergencyAlliance_XP2::GetDatabaseRowId() const@plt>
    0x22318c6: mov    esi,0x1
    0x22318cb: mov    rdi,rbx
    0x22318ce: mov    edx,eax
    0x22318d0: call   rbp
    0x22318d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22318e0: mov    rax,QWORD PTR [rbx]
    0x22318e3: mov    rdi,rbx
    0x22318e6: call   QWORD PTR [rax+0x20]
    0x22318e9: test   al,al
    0x22318eb: je     2231917
    0x22318ed: mov    rax,QWORD PTR [rbx]
    0x22318f0: xor    esi,esi
    0x22318f2: mov    rdi,rbx
    0x22318f5: call   QWORD PTR [rax+0xf8]
    0x22318fb: mov    rdi,r14
    0x22318fe: mov    esi,eax
    0x2231900: call   1f1f430 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::AtRow(int) const@plt>
    0x2231905: test   rax,rax
    0x2231908: je     22318e0
    0x223190a: mov    rdi,r13
    0x223190d: mov    rsi,rax
    0x2231910: call   1e76170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::push_back(GameCore::Definition::EmergencyScoreSource const*)@plt>
    0x2231915: jmp    22318e0
    0x2231917: mov    rdi,QWORD PTR [r15]
    0x223191a: mov    rsi,r13
    0x223191d: call   1e1dca0 <GameCore::Definition::EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance_XP2*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>&&)@plt>
    0x2231922: mov    rax,QWORD PTR [rbx]
    0x2231925: mov    rdi,rbx
    0x2231928: call   QWORD PTR [rax+0x38]
    0x223192b: mov    rdi,r13
    0x223192e: call   1eb3180 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::~DefinitionReferenceCollection()@plt>
    0x2231933: add    r15,0x8
    0x2231937: cmp    r15,r12
    0x223193a: jne    22318af
    0x2231940: mov    rdi,rbx
    0x2231943: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2231948: add    rsp,0x18
    0x223194c: pop    rbx
    0x223194d: pop    r12
    0x223194f: pop    r13
    0x2231951: pop    r14
    0x2231953: pop    r15
    0x2231955: pop    rbp
    0x2231956: ret
    0x2231957: jmp    223195d
    0x2231959: jmp    223195d
    0x223195b: jmp    223195d
    0x223195d: mov    r14,rax
    0x2231960: mov    rdi,rsp
    0x2231963: call   1eb3180 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::~DefinitionReferenceCollection()@plt>
    0x2231968: mov    rdi,rbx
    0x223196b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2231970: mov    rdi,r14
    0x2231973: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2231850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> >
// XP2 pending 0x22322a0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> & referencedDefinitions) {
    /* XP2 assembly
    0x22322a0: push   rbp
    0x22322a1: push   r15
    0x22322a3: push   r14
    0x22322a5: push   r13
    0x22322a7: push   r12
    0x22322a9: push   rbx
    0x22322aa: sub    rsp,0x18
    0x22322ae: mov    r14,rdx
    0x22322b1: mov    r12,rsi
    0x22322b4: mov    rbx,rdi
    0x22322b7: mov    rax,QWORD PTR [rbx]
    0x22322ba: mov    r15,QWORD PTR [rax+0x18]
    0x22322be: call   1e12f70 <GameCore::Definition::EraBonusMinorStartingUnitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22322c3: mov    edx,0xffffffff
    0x22322c8: mov    rdi,rbx
    0x22322cb: mov    rsi,rax
    0x22322ce: call   r15
    0x22322d1: mov    rbx,rax
    0x22322d4: test   rbx,rbx
    0x22322d7: je     2232398
    0x22322dd: mov    rdi,r12
    0x22322e0: call   1ec73d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin()@plt>
    0x22322e5: mov    r15,rax
    0x22322e8: mov    rdi,r12
    0x22322eb: call   1f696f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end()@plt>
    0x22322f0: mov    r12,rax
    0x22322f3: cmp    r15,r12
    0x22322f6: je     2232390
    0x22322fc: mov    r13,rsp
    0x22322ff: mov    rdi,r13
    0x2232302: call   1f68fe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x2232307: mov    rax,QWORD PTR [rbx]
    0x223230a: mov    rbp,QWORD PTR [rax+0x68]
    0x223230e: mov    rdi,QWORD PTR [r15]
    0x2232311: call   1f01b50 <GameCore::Definition::Era::GetDatabaseRowId() const@plt>
    0x2232316: mov    esi,0x1
    0x223231b: mov    rdi,rbx
    0x223231e: mov    edx,eax
    0x2232320: call   rbp
    0x2232322: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2232330: mov    rax,QWORD PTR [rbx]
    0x2232333: mov    rdi,rbx
    0x2232336: call   QWORD PTR [rax+0x20]
    0x2232339: test   al,al
    0x223233b: je     2232367
    0x223233d: mov    rax,QWORD PTR [rbx]
    0x2232340: xor    esi,esi
    0x2232342: mov    rdi,rbx
    0x2232345: call   QWORD PTR [rax+0xf8]
    0x223234b: mov    rdi,r14
    0x223234e: mov    esi,eax
    0x2232350: call   1f5fa60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::AtRow(int) const@plt>
    0x2232355: test   rax,rax
    0x2232358: je     2232330
    0x223235a: mov    rdi,r13
    0x223235d: mov    rsi,rax
    0x2232360: call   1ea95a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::push_back(GameCore::Definition::BonusMinorStartingUnit const*)@plt>
    0x2232365: jmp    2232330
    0x2232367: mov    rdi,QWORD PTR [r15]
    0x223236a: mov    rsi,r13
    0x223236d: call   1fa9870 <GameCore::Definition::EraBonusMinorStartingUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>&&)@plt>
    0x2232372: mov    rax,QWORD PTR [rbx]
    0x2232375: mov    rdi,rbx
    0x2232378: call   QWORD PTR [rax+0x38]
    0x223237b: mov    rdi,r13
    0x223237e: call   1e7e760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x2232383: add    r15,0x8
    0x2232387: cmp    r15,r12
    0x223238a: jne    22322ff
    0x2232390: mov    rdi,rbx
    0x2232393: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232398: add    rsp,0x18
    0x223239c: pop    rbx
    0x223239d: pop    r12
    0x223239f: pop    r13
    0x22323a1: pop    r14
    0x22323a3: pop    r15
    0x22323a5: pop    rbp
    0x22323a6: ret
    0x22323a7: jmp    22323ad
    0x22323a9: jmp    22323ad
    0x22323ab: jmp    22323ad
    0x22323ad: mov    r14,rax
    0x22323b0: mov    rdi,rsp
    0x22323b3: call   1e7e760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x22323b8: mov    rdi,rbx
    0x22323bb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22323c0: mov    rdi,r14
    0x22323c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22322a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraCivicCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic> >
// XP2 pending 0x22323d0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraCivicCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x22323d0: push   rbp
    0x22323d1: push   r15
    0x22323d3: push   r14
    0x22323d5: push   r13
    0x22323d7: push   r12
    0x22323d9: push   rbx
    0x22323da: sub    rsp,0x18
    0x22323de: mov    r14,rdx
    0x22323e1: mov    r12,rsi
    0x22323e4: mov    rbx,rdi
    0x22323e7: mov    rax,QWORD PTR [rbx]
    0x22323ea: mov    r15,QWORD PTR [rax+0x18]
    0x22323ee: call   1f5f960 <GameCore::Definition::EraCivicCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x22323f3: mov    edx,0xffffffff
    0x22323f8: mov    rdi,rbx
    0x22323fb: mov    rsi,rax
    0x22323fe: call   r15
    0x2232401: mov    rbx,rax
    0x2232404: test   rbx,rbx
    0x2232407: je     22324c8
    0x223240d: mov    rdi,r12
    0x2232410: call   1ec73d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin()@plt>
    0x2232415: mov    r15,rax
    0x2232418: mov    rdi,r12
    0x223241b: call   1f696f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end()@plt>
    0x2232420: mov    r12,rax
    0x2232423: cmp    r15,r12
    0x2232426: je     22324c0
    0x223242c: mov    r13,rsp
    0x223242f: mov    rdi,r13
    0x2232432: call   1ea1550 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::DefinitionReferenceCollection()@plt>
    0x2232437: mov    rax,QWORD PTR [rbx]
    0x223243a: mov    rbp,QWORD PTR [rax+0x68]
    0x223243e: mov    rdi,QWORD PTR [r15]
    0x2232441: call   1f01b50 <GameCore::Definition::Era::GetDatabaseRowId() const@plt>
    0x2232446: mov    esi,0x1
    0x223244b: mov    rdi,rbx
    0x223244e: mov    edx,eax
    0x2232450: call   rbp
    0x2232452: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2232460: mov    rax,QWORD PTR [rbx]
    0x2232463: mov    rdi,rbx
    0x2232466: call   QWORD PTR [rax+0x20]
    0x2232469: test   al,al
    0x223246b: je     2232497
    0x223246d: mov    rax,QWORD PTR [rbx]
    0x2232470: xor    esi,esi
    0x2232472: mov    rdi,rbx
    0x2232475: call   QWORD PTR [rax+0xf8]
    0x223247b: mov    rdi,r14
    0x223247e: mov    esi,eax
    0x2232480: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2232485: test   rax,rax
    0x2232488: je     2232460
    0x223248a: mov    rdi,r13
    0x223248d: mov    rsi,rax
    0x2232490: call   1e301f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::push_back(GameCore::Definition::Civic const*)@plt>
    0x2232495: jmp    2232460
    0x2232497: mov    rdi,QWORD PTR [r15]
    0x223249a: mov    rsi,r13
    0x223249d: call   1f1b350 <GameCore::Definition::EraCivicCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Era*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>&&)@plt>
    0x22324a2: mov    rax,QWORD PTR [rbx]
    0x22324a5: mov    rdi,rbx
    0x22324a8: call   QWORD PTR [rax+0x38]
    0x22324ab: mov    rdi,r13
    0x22324ae: call   1f7d3f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::~DefinitionReferenceCollection()@plt>
    0x22324b3: add    r15,0x8
    0x22324b7: cmp    r15,r12
    0x22324ba: jne    223242f
    0x22324c0: mov    rdi,rbx
    0x22324c3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22324c8: add    rsp,0x18
    0x22324cc: pop    rbx
    0x22324cd: pop    r12
    0x22324cf: pop    r13
    0x22324d1: pop    r14
    0x22324d3: pop    r15
    0x22324d5: pop    rbp
    0x22324d6: ret
    0x22324d7: jmp    22324dd
    0x22324d9: jmp    22324dd
    0x22324db: jmp    22324dd
    0x22324dd: mov    r14,rax
    0x22324e0: mov    rdi,rsp
    0x22324e3: call   1f7d3f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::~DefinitionReferenceCollection()@plt>
    0x22324e8: mov    rdi,rbx
    0x22324eb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22324f0: mov    rdi,r14
    0x22324f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22323d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> >
// XP2 pending 0x2233c90
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x2233c90: push   rbp
    0x2233c91: push   r15
    0x2233c93: push   r14
    0x2233c95: push   r13
    0x2233c97: push   r12
    0x2233c99: push   rbx
    0x2233c9a: sub    rsp,0x18
    0x2233c9e: mov    r14,rdx
    0x2233ca1: mov    r12,rsi
    0x2233ca4: mov    rbx,rdi
    0x2233ca7: mov    rax,QWORD PTR [rbx]
    0x2233caa: mov    r15,QWORD PTR [rax+0x18]
    0x2233cae: call   1e05ec0 <GameCore::Definition::FeatureAdjacentFeaturesPropertyBuilder::GetPropertySql()@plt>
    0x2233cb3: mov    edx,0xffffffff
    0x2233cb8: mov    rdi,rbx
    0x2233cbb: mov    rsi,rax
    0x2233cbe: call   r15
    0x2233cc1: mov    rbx,rax
    0x2233cc4: test   rbx,rbx
    0x2233cc7: je     2233d88
    0x2233ccd: mov    rdi,r12
    0x2233cd0: call   1e672a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin()@plt>
    0x2233cd5: mov    r15,rax
    0x2233cd8: mov    rdi,r12
    0x2233cdb: call   1e4faa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end()@plt>
    0x2233ce0: mov    r12,rax
    0x2233ce3: cmp    r15,r12
    0x2233ce6: je     2233d80
    0x2233cec: mov    r13,rsp
    0x2233cef: mov    rdi,r13
    0x2233cf2: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x2233cf7: mov    rax,QWORD PTR [rbx]
    0x2233cfa: mov    rbp,QWORD PTR [rax+0x68]
    0x2233cfe: mov    rdi,QWORD PTR [r15]
    0x2233d01: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x2233d06: mov    esi,0x1
    0x2233d0b: mov    rdi,rbx
    0x2233d0e: mov    edx,eax
    0x2233d10: call   rbp
    0x2233d12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2233d20: mov    rax,QWORD PTR [rbx]
    0x2233d23: mov    rdi,rbx
    0x2233d26: call   QWORD PTR [rax+0x20]
    0x2233d29: test   al,al
    0x2233d2b: je     2233d57
    0x2233d2d: mov    rax,QWORD PTR [rbx]
    0x2233d30: xor    esi,esi
    0x2233d32: mov    rdi,rbx
    0x2233d35: call   QWORD PTR [rax+0xf8]
    0x2233d3b: mov    rdi,r14
    0x2233d3e: mov    esi,eax
    0x2233d40: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x2233d45: test   rax,rax
    0x2233d48: je     2233d20
    0x2233d4a: mov    rdi,r13
    0x2233d4d: mov    rsi,rax
    0x2233d50: call   1f43f90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::push_back(GameCore::Definition::Feature const*)@plt>
    0x2233d55: jmp    2233d20
    0x2233d57: mov    rdi,QWORD PTR [r15]
    0x2233d5a: mov    rsi,r13
    0x2233d5d: call   1fa3860 <GameCore::Definition::FeatureAdjacentFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::Feature*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    0x2233d62: mov    rax,QWORD PTR [rbx]
    0x2233d65: mov    rdi,rbx
    0x2233d68: call   QWORD PTR [rax+0x38]
    0x2233d6b: mov    rdi,r13
    0x2233d6e: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2233d73: add    r15,0x8
    0x2233d77: cmp    r15,r12
    0x2233d7a: jne    2233cef
    0x2233d80: mov    rdi,rbx
    0x2233d83: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2233d88: add    rsp,0x18
    0x2233d8c: pop    rbx
    0x2233d8d: pop    r12
    0x2233d8f: pop    r13
    0x2233d91: pop    r14
    0x2233d93: pop    r15
    0x2233d95: pop    rbp
    0x2233d96: ret
    0x2233d97: jmp    2233d9d
    0x2233d99: jmp    2233d9d
    0x2233d9b: jmp    2233d9d
    0x2233d9d: mov    r14,rax
    0x2233da0: mov    rdi,rsp
    0x2233da3: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2233da8: mov    rdi,rbx
    0x2233dab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2233db0: mov    rdi,r14
    0x2233db3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentYieldsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield> >
// XP2 pending 0x2233ef0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentYieldsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> & referencedDefinitions) {
    /* XP2 assembly
    0x2233ef0: push   rbp
    0x2233ef1: push   r15
    0x2233ef3: push   r14
    0x2233ef5: push   r13
    0x2233ef7: push   r12
    0x2233ef9: push   rbx
    0x2233efa: sub    rsp,0x18
    0x2233efe: mov    r14,rdx
    0x2233f01: mov    r12,rsi
    0x2233f04: mov    rbx,rdi
    0x2233f07: mov    rax,QWORD PTR [rbx]
    0x2233f0a: mov    r15,QWORD PTR [rax+0x18]
    0x2233f0e: call   1e28810 <GameCore::Definition::FeatureAdjacentYieldsPropertyBuilder::GetPropertySql()@plt>
    0x2233f13: mov    edx,0xffffffff
    0x2233f18: mov    rdi,rbx
    0x2233f1b: mov    rsi,rax
    0x2233f1e: call   r15
    0x2233f21: mov    rbx,rax
    0x2233f24: test   rbx,rbx
    0x2233f27: je     2233fe8
    0x2233f2d: mov    rdi,r12
    0x2233f30: call   1e672a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin()@plt>
    0x2233f35: mov    r15,rax
    0x2233f38: mov    rdi,r12
    0x2233f3b: call   1e4faa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end()@plt>
    0x2233f40: mov    r12,rax
    0x2233f43: cmp    r15,r12
    0x2233f46: je     2233fe0
    0x2233f4c: mov    r13,rsp
    0x2233f4f: mov    rdi,r13
    0x2233f52: call   1ee9340 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>::DefinitionReferenceCollection()@plt>
    0x2233f57: mov    rax,QWORD PTR [rbx]
    0x2233f5a: mov    rbp,QWORD PTR [rax+0x68]
    0x2233f5e: mov    rdi,QWORD PTR [r15]
    0x2233f61: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x2233f66: mov    esi,0x1
    0x2233f6b: mov    rdi,rbx
    0x2233f6e: mov    edx,eax
    0x2233f70: call   rbp
    0x2233f72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2233f80: mov    rax,QWORD PTR [rbx]
    0x2233f83: mov    rdi,rbx
    0x2233f86: call   QWORD PTR [rax+0x20]
    0x2233f89: test   al,al
    0x2233f8b: je     2233fb7
    0x2233f8d: mov    rax,QWORD PTR [rbx]
    0x2233f90: xor    esi,esi
    0x2233f92: mov    rdi,rbx
    0x2233f95: call   QWORD PTR [rax+0xf8]
    0x2233f9b: mov    rdi,r14
    0x2233f9e: mov    esi,eax
    0x2233fa0: call   1f6ed40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>::AtRow(int) const@plt>
    0x2233fa5: test   rax,rax
    0x2233fa8: je     2233f80
    0x2233faa: mov    rdi,r13
    0x2233fad: mov    rsi,rax
    0x2233fb0: call   1f1afd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>::push_back(GameCore::Definition::Feature_AdjacentYield const*)@plt>
    0x2233fb5: jmp    2233f80
    0x2233fb7: mov    rdi,QWORD PTR [r15]
    0x2233fba: mov    rsi,r13
    0x2233fbd: call   1f13b70 <GameCore::Definition::FeatureAdjacentYieldsPropertyBuilder::AssignProperty(GameCore::Definition::Feature*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>&&)@plt>
    0x2233fc2: mov    rax,QWORD PTR [rbx]
    0x2233fc5: mov    rdi,rbx
    0x2233fc8: call   QWORD PTR [rax+0x38]
    0x2233fcb: mov    rdi,r13
    0x2233fce: call   1e4d250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>::~DefinitionReferenceCollection()@plt>
    0x2233fd3: add    r15,0x8
    0x2233fd7: cmp    r15,r12
    0x2233fda: jne    2233f4f
    0x2233fe0: mov    rdi,rbx
    0x2233fe3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2233fe8: add    rsp,0x18
    0x2233fec: pop    rbx
    0x2233fed: pop    r12
    0x2233fef: pop    r13
    0x2233ff1: pop    r14
    0x2233ff3: pop    r15
    0x2233ff5: pop    rbp
    0x2233ff6: ret
    0x2233ff7: jmp    2233ffd
    0x2233ff9: jmp    2233ffd
    0x2233ffb: jmp    2233ffd
    0x2233ffd: mov    r14,rax
    0x2234000: mov    rdi,rsp
    0x2234003: call   1e4d250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>::~DefinitionReferenceCollection()@plt>
    0x2234008: mov    rdi,rbx
    0x223400b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234010: mov    rdi,r14
    0x2234013: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233ef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureFeatureRemoveCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove> >
// XP2 pending 0x2234020
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureFeatureRemoveCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> & referencedDefinitions) {
    /* XP2 assembly
    0x2234020: push   rbp
    0x2234021: push   r15
    0x2234023: push   r14
    0x2234025: push   r13
    0x2234027: push   r12
    0x2234029: push   rbx
    0x223402a: sub    rsp,0x18
    0x223402e: mov    r14,rdx
    0x2234031: mov    r12,rsi
    0x2234034: mov    rbx,rdi
    0x2234037: mov    rax,QWORD PTR [rbx]
    0x223403a: mov    r15,QWORD PTR [rax+0x18]
    0x223403e: call   1f0acd0 <GameCore::Definition::FeatureFeatureRemoveCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2234043: mov    edx,0xffffffff
    0x2234048: mov    rdi,rbx
    0x223404b: mov    rsi,rax
    0x223404e: call   r15
    0x2234051: mov    rbx,rax
    0x2234054: test   rbx,rbx
    0x2234057: je     2234118
    0x223405d: mov    rdi,r12
    0x2234060: call   1e672a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin()@plt>
    0x2234065: mov    r15,rax
    0x2234068: mov    rdi,r12
    0x223406b: call   1e4faa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end()@plt>
    0x2234070: mov    r12,rax
    0x2234073: cmp    r15,r12
    0x2234076: je     2234110
    0x223407c: mov    r13,rsp
    0x223407f: mov    rdi,r13
    0x2234082: call   1e686b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::DefinitionReferenceCollection()@plt>
    0x2234087: mov    rax,QWORD PTR [rbx]
    0x223408a: mov    rbp,QWORD PTR [rax+0x68]
    0x223408e: mov    rdi,QWORD PTR [r15]
    0x2234091: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x2234096: mov    esi,0x1
    0x223409b: mov    rdi,rbx
    0x223409e: mov    edx,eax
    0x22340a0: call   rbp
    0x22340a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22340b0: mov    rax,QWORD PTR [rbx]
    0x22340b3: mov    rdi,rbx
    0x22340b6: call   QWORD PTR [rax+0x20]
    0x22340b9: test   al,al
    0x22340bb: je     22340e7
    0x22340bd: mov    rax,QWORD PTR [rbx]
    0x22340c0: xor    esi,esi
    0x22340c2: mov    rdi,rbx
    0x22340c5: call   QWORD PTR [rax+0xf8]
    0x22340cb: mov    rdi,r14
    0x22340ce: mov    esi,eax
    0x22340d0: call   1ede4b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::AtRow(int) const@plt>
    0x22340d5: test   rax,rax
    0x22340d8: je     22340b0
    0x22340da: mov    rdi,r13
    0x22340dd: mov    rsi,rax
    0x22340e0: call   1e76610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::push_back(GameCore::Definition::Feature_Remove const*)@plt>
    0x22340e5: jmp    22340b0
    0x22340e7: mov    rdi,QWORD PTR [r15]
    0x22340ea: mov    rsi,r13
    0x22340ed: call   1f71be0 <GameCore::Definition::FeatureFeatureRemoveCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Feature*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>&&)@plt>
    0x22340f2: mov    rax,QWORD PTR [rbx]
    0x22340f5: mov    rdi,rbx
    0x22340f8: call   QWORD PTR [rax+0x38]
    0x22340fb: mov    rdi,r13
    0x22340fe: call   1f98d60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::~DefinitionReferenceCollection()@plt>
    0x2234103: add    r15,0x8
    0x2234107: cmp    r15,r12
    0x223410a: jne    223407f
    0x2234110: mov    rdi,rbx
    0x2234113: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234118: add    rsp,0x18
    0x223411c: pop    rbx
    0x223411d: pop    r12
    0x223411f: pop    r13
    0x2234121: pop    r14
    0x2234123: pop    r15
    0x2234125: pop    rbp
    0x2234126: ret
    0x2234127: jmp    223412d
    0x2234129: jmp    223412d
    0x223412b: jmp    223412d
    0x223412d: mov    r14,rax
    0x2234130: mov    rdi,rsp
    0x2234133: call   1f98d60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::~DefinitionReferenceCollection()@plt>
    0x2234138: mov    rdi,rbx
    0x223413b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234140: mov    rdi,r14
    0x2234143: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureNotNearFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> >
// XP2 pending 0x2234280
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureNotNearFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x2234280: push   rbp
    0x2234281: push   r15
    0x2234283: push   r14
    0x2234285: push   r13
    0x2234287: push   r12
    0x2234289: push   rbx
    0x223428a: sub    rsp,0x18
    0x223428e: mov    r14,rdx
    0x2234291: mov    r12,rsi
    0x2234294: mov    rbx,rdi
    0x2234297: mov    rax,QWORD PTR [rbx]
    0x223429a: mov    r15,QWORD PTR [rax+0x18]
    0x223429e: call   1f197f0 <GameCore::Definition::FeatureNotNearFeaturesPropertyBuilder::GetPropertySql()@plt>
    0x22342a3: mov    edx,0xffffffff
    0x22342a8: mov    rdi,rbx
    0x22342ab: mov    rsi,rax
    0x22342ae: call   r15
    0x22342b1: mov    rbx,rax
    0x22342b4: test   rbx,rbx
    0x22342b7: je     2234378
    0x22342bd: mov    rdi,r12
    0x22342c0: call   1e672a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin()@plt>
    0x22342c5: mov    r15,rax
    0x22342c8: mov    rdi,r12
    0x22342cb: call   1e4faa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end()@plt>
    0x22342d0: mov    r12,rax
    0x22342d3: cmp    r15,r12
    0x22342d6: je     2234370
    0x22342dc: mov    r13,rsp
    0x22342df: mov    rdi,r13
    0x22342e2: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x22342e7: mov    rax,QWORD PTR [rbx]
    0x22342ea: mov    rbp,QWORD PTR [rax+0x68]
    0x22342ee: mov    rdi,QWORD PTR [r15]
    0x22342f1: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x22342f6: mov    esi,0x1
    0x22342fb: mov    rdi,rbx
    0x22342fe: mov    edx,eax
    0x2234300: call   rbp
    0x2234302: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2234310: mov    rax,QWORD PTR [rbx]
    0x2234313: mov    rdi,rbx
    0x2234316: call   QWORD PTR [rax+0x20]
    0x2234319: test   al,al
    0x223431b: je     2234347
    0x223431d: mov    rax,QWORD PTR [rbx]
    0x2234320: xor    esi,esi
    0x2234322: mov    rdi,rbx
    0x2234325: call   QWORD PTR [rax+0xf8]
    0x223432b: mov    rdi,r14
    0x223432e: mov    esi,eax
    0x2234330: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x2234335: test   rax,rax
    0x2234338: je     2234310
    0x223433a: mov    rdi,r13
    0x223433d: mov    rsi,rax
    0x2234340: call   1f43f90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::push_back(GameCore::Definition::Feature const*)@plt>
    0x2234345: jmp    2234310
    0x2234347: mov    rdi,QWORD PTR [r15]
    0x223434a: mov    rsi,r13
    0x223434d: call   1fb11b0 <GameCore::Definition::FeatureNotNearFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::Feature*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    0x2234352: mov    rax,QWORD PTR [rbx]
    0x2234355: mov    rdi,rbx
    0x2234358: call   QWORD PTR [rax+0x38]
    0x223435b: mov    rdi,r13
    0x223435e: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2234363: add    r15,0x8
    0x2234367: cmp    r15,r12
    0x223436a: jne    22342df
    0x2234370: mov    rdi,rbx
    0x2234373: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234378: add    rsp,0x18
    0x223437c: pop    rbx
    0x223437d: pop    r12
    0x223437f: pop    r13
    0x2234381: pop    r14
    0x2234383: pop    r15
    0x2234385: pop    rbp
    0x2234386: ret
    0x2234387: jmp    223438d
    0x2234389: jmp    223438d
    0x223438b: jmp    223438d
    0x223438d: mov    r14,rax
    0x2234390: mov    rdi,rsp
    0x2234393: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2234398: mov    rdi,rbx
    0x223439b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22343a0: mov    rdi,r14
    0x22343a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureUnitMovementsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> >
// XP2 pending 0x22345e0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureUnitMovementsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> & referencedDefinitions) {
    /* XP2 assembly
    0x22345e0: push   rbp
    0x22345e1: push   r15
    0x22345e3: push   r14
    0x22345e5: push   r13
    0x22345e7: push   r12
    0x22345e9: push   rbx
    0x22345ea: sub    rsp,0x18
    0x22345ee: mov    r14,rdx
    0x22345f1: mov    r12,rsi
    0x22345f4: mov    rbx,rdi
    0x22345f7: mov    rax,QWORD PTR [rbx]
    0x22345fa: mov    r15,QWORD PTR [rax+0x18]
    0x22345fe: call   1e0ee90 <GameCore::Definition::FeatureUnitMovementsPropertyBuilder::GetPropertySql()@plt>
    0x2234603: mov    edx,0xffffffff
    0x2234608: mov    rdi,rbx
    0x223460b: mov    rsi,rax
    0x223460e: call   r15
    0x2234611: mov    rbx,rax
    0x2234614: test   rbx,rbx
    0x2234617: je     22346d8
    0x223461d: mov    rdi,r12
    0x2234620: call   1e672a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin()@plt>
    0x2234625: mov    r15,rax
    0x2234628: mov    rdi,r12
    0x223462b: call   1e4faa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end()@plt>
    0x2234630: mov    r12,rax
    0x2234633: cmp    r15,r12
    0x2234636: je     22346d0
    0x223463c: mov    r13,rsp
    0x223463f: mov    rdi,r13
    0x2234642: call   1ed8870 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>::DefinitionReferenceCollection()@plt>
    0x2234647: mov    rax,QWORD PTR [rbx]
    0x223464a: mov    rbp,QWORD PTR [rax+0x68]
    0x223464e: mov    rdi,QWORD PTR [r15]
    0x2234651: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x2234656: mov    esi,0x1
    0x223465b: mov    rdi,rbx
    0x223465e: mov    edx,eax
    0x2234660: call   rbp
    0x2234662: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2234670: mov    rax,QWORD PTR [rbx]
    0x2234673: mov    rdi,rbx
    0x2234676: call   QWORD PTR [rax+0x20]
    0x2234679: test   al,al
    0x223467b: je     22346a7
    0x223467d: mov    rax,QWORD PTR [rbx]
    0x2234680: xor    esi,esi
    0x2234682: mov    rdi,rbx
    0x2234685: call   QWORD PTR [rax+0xf8]
    0x223468b: mov    rdi,r14
    0x223468e: mov    esi,eax
    0x2234690: call   1fa2c40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::AtRow(int) const@plt>
    0x2234695: test   rax,rax
    0x2234698: je     2234670
    0x223469a: mov    rdi,r13
    0x223469d: mov    rsi,rax
    0x22346a0: call   1f050b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>::push_back(GameCore::Definition::Feature_UnitMovement const*)@plt>
    0x22346a5: jmp    2234670
    0x22346a7: mov    rdi,QWORD PTR [r15]
    0x22346aa: mov    rsi,r13
    0x22346ad: call   1e612d0 <GameCore::Definition::FeatureUnitMovementsPropertyBuilder::AssignProperty(GameCore::Definition::Feature*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>&&)@plt>
    0x22346b2: mov    rax,QWORD PTR [rbx]
    0x22346b5: mov    rdi,rbx
    0x22346b8: call   QWORD PTR [rax+0x38]
    0x22346bb: mov    rdi,r13
    0x22346be: call   1f06a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>::~DefinitionReferenceCollection()@plt>
    0x22346c3: add    r15,0x8
    0x22346c7: cmp    r15,r12
    0x22346ca: jne    223463f
    0x22346d0: mov    rdi,rbx
    0x22346d3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22346d8: add    rsp,0x18
    0x22346dc: pop    rbx
    0x22346dd: pop    r12
    0x22346df: pop    r13
    0x22346e1: pop    r14
    0x22346e3: pop    r15
    0x22346e5: pop    rbp
    0x22346e6: ret
    0x22346e7: jmp    22346ed
    0x22346e9: jmp    22346ed
    0x22346eb: jmp    22346ed
    0x22346ed: mov    r14,rax
    0x22346f0: mov    rdi,rsp
    0x22346f3: call   1f06a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>::~DefinitionReferenceCollection()@plt>
    0x22346f8: mov    rdi,rbx
    0x22346fb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234700: mov    rdi,r14
    0x2234703: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22345e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange> >
// XP2 pending 0x2234840
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x2234840: push   rbp
    0x2234841: push   r15
    0x2234843: push   r14
    0x2234845: push   r13
    0x2234847: push   r12
    0x2234849: push   rbx
    0x223484a: sub    rsp,0x18
    0x223484e: mov    r14,rdx
    0x2234851: mov    r12,rsi
    0x2234854: mov    rbx,rdi
    0x2234857: mov    rax,QWORD PTR [rbx]
    0x223485a: mov    r15,QWORD PTR [rax+0x18]
    0x223485e: call   1ee5130 <GameCore::Definition::FeatureYieldChangesPropertyBuilder::GetPropertySql()@plt>
    0x2234863: mov    edx,0xffffffff
    0x2234868: mov    rdi,rbx
    0x223486b: mov    rsi,rax
    0x223486e: call   r15
    0x2234871: mov    rbx,rax
    0x2234874: test   rbx,rbx
    0x2234877: je     2234938
    0x223487d: mov    rdi,r12
    0x2234880: call   1e672a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin()@plt>
    0x2234885: mov    r15,rax
    0x2234888: mov    rdi,r12
    0x223488b: call   1e4faa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end()@plt>
    0x2234890: mov    r12,rax
    0x2234893: cmp    r15,r12
    0x2234896: je     2234930
    0x223489c: mov    r13,rsp
    0x223489f: mov    rdi,r13
    0x22348a2: call   1f8e990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::DefinitionReferenceCollection()@plt>
    0x22348a7: mov    rax,QWORD PTR [rbx]
    0x22348aa: mov    rbp,QWORD PTR [rax+0x68]
    0x22348ae: mov    rdi,QWORD PTR [r15]
    0x22348b1: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x22348b6: mov    esi,0x1
    0x22348bb: mov    rdi,rbx
    0x22348be: mov    edx,eax
    0x22348c0: call   rbp
    0x22348c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22348d0: mov    rax,QWORD PTR [rbx]
    0x22348d3: mov    rdi,rbx
    0x22348d6: call   QWORD PTR [rax+0x20]
    0x22348d9: test   al,al
    0x22348db: je     2234907
    0x22348dd: mov    rax,QWORD PTR [rbx]
    0x22348e0: xor    esi,esi
    0x22348e2: mov    rdi,rbx
    0x22348e5: call   QWORD PTR [rax+0xf8]
    0x22348eb: mov    rdi,r14
    0x22348ee: mov    esi,eax
    0x22348f0: call   1ea5070 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::AtRow(int) const@plt>
    0x22348f5: test   rax,rax
    0x22348f8: je     22348d0
    0x22348fa: mov    rdi,r13
    0x22348fd: mov    rsi,rax
    0x2234900: call   1f63210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::push_back(GameCore::Definition::Feature_YieldChange const*)@plt>
    0x2234905: jmp    22348d0
    0x2234907: mov    rdi,QWORD PTR [r15]
    0x223490a: mov    rsi,r13
    0x223490d: call   1f11fa0 <GameCore::Definition::FeatureYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Feature*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>&&)@plt>
    0x2234912: mov    rax,QWORD PTR [rbx]
    0x2234915: mov    rdi,rbx
    0x2234918: call   QWORD PTR [rax+0x38]
    0x223491b: mov    rdi,r13
    0x223491e: call   1e58ea0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2234923: add    r15,0x8
    0x2234927: cmp    r15,r12
    0x223492a: jne    223489f
    0x2234930: mov    rdi,rbx
    0x2234933: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234938: add    rsp,0x18
    0x223493c: pop    rbx
    0x223493d: pop    r12
    0x223493f: pop    r13
    0x2234941: pop    r14
    0x2234943: pop    r15
    0x2234945: pop    rbp
    0x2234946: ret
    0x2234947: jmp    223494d
    0x2234949: jmp    223494d
    0x223494b: jmp    223494d
    0x223494d: mov    r14,rax
    0x2234950: mov    rdi,rsp
    0x2234953: call   1e58ea0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2234958: mov    rdi,rbx
    0x223495b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234960: mov    rdi,r14
    0x2234963: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeedGameSpeedScalingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling> >
// XP2 pending 0x2235180
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeedGameSpeedScalingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> & referencedDefinitions) {
    /* XP2 assembly
    0x2235180: push   rbp
    0x2235181: push   r15
    0x2235183: push   r14
    0x2235185: push   r13
    0x2235187: push   r12
    0x2235189: push   rbx
    0x223518a: sub    rsp,0x18
    0x223518e: mov    r14,rdx
    0x2235191: mov    r12,rsi
    0x2235194: mov    rbx,rdi
    0x2235197: mov    rax,QWORD PTR [rbx]
    0x223519a: mov    r15,QWORD PTR [rax+0x18]
    0x223519e: call   1eaf560 <GameCore::Definition::GameSpeedGameSpeedScalingCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22351a3: mov    edx,0xffffffff
    0x22351a8: mov    rdi,rbx
    0x22351ab: mov    rsi,rax
    0x22351ae: call   r15
    0x22351b1: mov    rbx,rax
    0x22351b4: test   rbx,rbx
    0x22351b7: je     2235278
    0x22351bd: mov    rdi,r12
    0x22351c0: call   1e408f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::begin()@plt>
    0x22351c5: mov    r15,rax
    0x22351c8: mov    rdi,r12
    0x22351cb: call   1f488e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::end()@plt>
    0x22351d0: mov    r12,rax
    0x22351d3: cmp    r15,r12
    0x22351d6: je     2235270
    0x22351dc: mov    r13,rsp
    0x22351df: mov    rdi,r13
    0x22351e2: call   1e991f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>::DefinitionReferenceCollection()@plt>
    0x22351e7: mov    rax,QWORD PTR [rbx]
    0x22351ea: mov    rbp,QWORD PTR [rax+0x68]
    0x22351ee: mov    rdi,QWORD PTR [r15]
    0x22351f1: call   1e036f0 <GameCore::Definition::GameSpeed::GetDatabaseRowId() const@plt>
    0x22351f6: mov    esi,0x1
    0x22351fb: mov    rdi,rbx
    0x22351fe: mov    edx,eax
    0x2235200: call   rbp
    0x2235202: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2235210: mov    rax,QWORD PTR [rbx]
    0x2235213: mov    rdi,rbx
    0x2235216: call   QWORD PTR [rax+0x20]
    0x2235219: test   al,al
    0x223521b: je     2235247
    0x223521d: mov    rax,QWORD PTR [rbx]
    0x2235220: xor    esi,esi
    0x2235222: mov    rdi,rbx
    0x2235225: call   QWORD PTR [rax+0xf8]
    0x223522b: mov    rdi,r14
    0x223522e: mov    esi,eax
    0x2235230: call   1e0fdd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::AtRow(int) const@plt>
    0x2235235: test   rax,rax
    0x2235238: je     2235210
    0x223523a: mov    rdi,r13
    0x223523d: mov    rsi,rax
    0x2235240: call   1f7e950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>::push_back(GameCore::Definition::GameSpeed_Scaling const*)@plt>
    0x2235245: jmp    2235210
    0x2235247: mov    rdi,QWORD PTR [r15]
    0x223524a: mov    rsi,r13
    0x223524d: call   1ed5430 <GameCore::Definition::GameSpeedGameSpeedScalingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>&&)@plt>
    0x2235252: mov    rax,QWORD PTR [rbx]
    0x2235255: mov    rdi,rbx
    0x2235258: call   QWORD PTR [rax+0x38]
    0x223525b: mov    rdi,r13
    0x223525e: call   1e743c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>::~DefinitionReferenceCollection()@plt>
    0x2235263: add    r15,0x8
    0x2235267: cmp    r15,r12
    0x223526a: jne    22351df
    0x2235270: mov    rdi,rbx
    0x2235273: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2235278: add    rsp,0x18
    0x223527c: pop    rbx
    0x223527d: pop    r12
    0x223527f: pop    r13
    0x2235281: pop    r14
    0x2235283: pop    r15
    0x2235285: pop    rbp
    0x2235286: ret
    0x2235287: jmp    223528d
    0x2235289: jmp    223528d
    0x223528b: jmp    223528d
    0x223528d: mov    r14,rax
    0x2235290: mov    rdi,rsp
    0x2235293: call   1e743c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>::~DefinitionReferenceCollection()@plt>
    0x2235298: mov    rdi,rbx
    0x223529b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22352a0: mov    rdi,r14
    0x22352a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2235180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeedGameSpeedTurnCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn> >
// XP2 pending 0x22352b0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeedGameSpeedTurnCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> & referencedDefinitions) {
    /* XP2 assembly
    0x22352b0: push   rbp
    0x22352b1: push   r15
    0x22352b3: push   r14
    0x22352b5: push   r13
    0x22352b7: push   r12
    0x22352b9: push   rbx
    0x22352ba: sub    rsp,0x18
    0x22352be: mov    r14,rdx
    0x22352c1: mov    r12,rsi
    0x22352c4: mov    rbx,rdi
    0x22352c7: mov    rax,QWORD PTR [rbx]
    0x22352ca: mov    r15,QWORD PTR [rax+0x18]
    0x22352ce: call   1f9c310 <GameCore::Definition::GameSpeedGameSpeedTurnCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22352d3: mov    edx,0xffffffff
    0x22352d8: mov    rdi,rbx
    0x22352db: mov    rsi,rax
    0x22352de: call   r15
    0x22352e1: mov    rbx,rax
    0x22352e4: test   rbx,rbx
    0x22352e7: je     22353a8
    0x22352ed: mov    rdi,r12
    0x22352f0: call   1e408f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::begin()@plt>
    0x22352f5: mov    r15,rax
    0x22352f8: mov    rdi,r12
    0x22352fb: call   1f488e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::end()@plt>
    0x2235300: mov    r12,rax
    0x2235303: cmp    r15,r12
    0x2235306: je     22353a0
    0x223530c: mov    r13,rsp
    0x223530f: mov    rdi,r13
    0x2235312: call   1e762b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>::DefinitionReferenceCollection()@plt>
    0x2235317: mov    rax,QWORD PTR [rbx]
    0x223531a: mov    rbp,QWORD PTR [rax+0x68]
    0x223531e: mov    rdi,QWORD PTR [r15]
    0x2235321: call   1e036f0 <GameCore::Definition::GameSpeed::GetDatabaseRowId() const@plt>
    0x2235326: mov    esi,0x1
    0x223532b: mov    rdi,rbx
    0x223532e: mov    edx,eax
    0x2235330: call   rbp
    0x2235332: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2235340: mov    rax,QWORD PTR [rbx]
    0x2235343: mov    rdi,rbx
    0x2235346: call   QWORD PTR [rax+0x20]
    0x2235349: test   al,al
    0x223534b: je     2235377
    0x223534d: mov    rax,QWORD PTR [rbx]
    0x2235350: xor    esi,esi
    0x2235352: mov    rdi,rbx
    0x2235355: call   QWORD PTR [rax+0xf8]
    0x223535b: mov    rdi,r14
    0x223535e: mov    esi,eax
    0x2235360: call   1e5cd80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>::AtRow(int) const@plt>
    0x2235365: test   rax,rax
    0x2235368: je     2235340
    0x223536a: mov    rdi,r13
    0x223536d: mov    rsi,rax
    0x2235370: call   1f53f00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>::push_back(GameCore::Definition::GameSpeed_Turn const*)@plt>
    0x2235375: jmp    2235340
    0x2235377: mov    rdi,QWORD PTR [r15]
    0x223537a: mov    rsi,r13
    0x223537d: call   1f808c0 <GameCore::Definition::GameSpeedGameSpeedTurnCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>&&)@plt>
    0x2235382: mov    rax,QWORD PTR [rbx]
    0x2235385: mov    rdi,rbx
    0x2235388: call   QWORD PTR [rax+0x38]
    0x223538b: mov    rdi,r13
    0x223538e: call   1e60d20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>::~DefinitionReferenceCollection()@plt>
    0x2235393: add    r15,0x8
    0x2235397: cmp    r15,r12
    0x223539a: jne    223530f
    0x22353a0: mov    rdi,rbx
    0x22353a3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22353a8: add    rsp,0x18
    0x22353ac: pop    rbx
    0x22353ad: pop    r12
    0x22353af: pop    r13
    0x22353b1: pop    r14
    0x22353b3: pop    r15
    0x22353b5: pop    rbp
    0x22353b6: ret
    0x22353b7: jmp    22353bd
    0x22353b9: jmp    22353bd
    0x22353bb: jmp    22353bd
    0x22353bd: mov    r14,rax
    0x22353c0: mov    rdi,rsp
    0x22353c3: call   1e60d20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>::~DefinitionReferenceCollection()@plt>
    0x22353c8: mov    rdi,rbx
    0x22353cb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22353d0: mov    rdi,r14
    0x22353d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22352b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration> >
// XP2 pending 0x2235500
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration> & referencedDefinitions) {
    /* XP2 assembly
    0x2235500: push   rbp
    0x2235501: push   r15
    0x2235503: push   r14
    0x2235505: push   r13
    0x2235507: push   r12
    0x2235509: push   rbx
    0x223550a: sub    rsp,0x18
    0x223550e: mov    r14,rdx
    0x2235511: mov    r12,rsi
    0x2235514: mov    rbx,rdi
    0x2235517: mov    rax,QWORD PTR [rbx]
    0x223551a: mov    r15,QWORD PTR [rax+0x18]
    0x223551e: call   1e7a6a0 <GameCore::Definition::GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2235523: mov    edx,0xffffffff
    0x2235528: mov    rdi,rbx
    0x223552b: mov    rsi,rax
    0x223552e: call   r15
    0x2235531: mov    rbx,rax
    0x2235534: test   rbx,rbx
    0x2235537: je     22355f8
    0x223553d: mov    rdi,r12
    0x2235540: call   1eb8ab0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::begin()@plt>
    0x2235545: mov    r15,rax
    0x2235548: mov    rdi,r12
    0x223554b: call   1e8e450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::end()@plt>
    0x2235550: mov    r12,rax
    0x2235553: cmp    r15,r12
    0x2235556: je     22355f0
    0x223555c: mov    r13,rsp
    0x223555f: mov    rdi,r13
    0x2235562: call   1f3f6c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>::DefinitionReferenceCollection()@plt>
    0x2235567: mov    rax,QWORD PTR [rbx]
    0x223556a: mov    rbp,QWORD PTR [rax+0x68]
    0x223556e: mov    rdi,QWORD PTR [r15]
    0x2235571: call   1f3db80 <GameCore::Definition::GameSpeed_Scaling::GetDatabaseRowId() const@plt>
    0x2235576: mov    esi,0x1
    0x223557b: mov    rdi,rbx
    0x223557e: mov    edx,eax
    0x2235580: call   rbp
    0x2235582: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2235590: mov    rax,QWORD PTR [rbx]
    0x2235593: mov    rdi,rbx
    0x2235596: call   QWORD PTR [rax+0x20]
    0x2235599: test   al,al
    0x223559b: je     22355c7
    0x223559d: mov    rax,QWORD PTR [rbx]
    0x22355a0: xor    esi,esi
    0x22355a2: mov    rdi,rbx
    0x22355a5: call   QWORD PTR [rax+0xf8]
    0x22355ab: mov    rdi,r14
    0x22355ae: mov    esi,eax
    0x22355b0: call   1e507b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>::AtRow(int) const@plt>
    0x22355b5: test   rax,rax
    0x22355b8: je     2235590
    0x22355ba: mov    rdi,r13
    0x22355bd: mov    rsi,rax
    0x22355c0: call   1ebffe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>::push_back(GameCore::Definition::GameSpeed_Duration const*)@plt>
    0x22355c5: jmp    2235590
    0x22355c7: mov    rdi,QWORD PTR [r15]
    0x22355ca: mov    rsi,r13
    0x22355cd: call   1ef4a20 <GameCore::Definition::GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed_Scaling*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>&&)@plt>
    0x22355d2: mov    rax,QWORD PTR [rbx]
    0x22355d5: mov    rdi,rbx
    0x22355d8: call   QWORD PTR [rax+0x38]
    0x22355db: mov    rdi,r13
    0x22355de: call   1f8a760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>::~DefinitionReferenceCollection()@plt>
    0x22355e3: add    r15,0x8
    0x22355e7: cmp    r15,r12
    0x22355ea: jne    223555f
    0x22355f0: mov    rdi,rbx
    0x22355f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22355f8: add    rsp,0x18
    0x22355fc: pop    rbx
    0x22355fd: pop    r12
    0x22355ff: pop    r13
    0x2235601: pop    r14
    0x2235603: pop    r15
    0x2235605: pop    rbp
    0x2235606: ret
    0x2235607: jmp    223560d
    0x2235609: jmp    223560d
    0x223560b: jmp    223560d
    0x223560d: mov    r14,rax
    0x2235610: mov    rdi,rsp
    0x2235613: call   1f8a760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>::~DefinitionReferenceCollection()@plt>
    0x2235618: mov    rdi,rbx
    0x223561b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2235620: mov    rdi,r14
    0x2235623: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2235500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GoodyHutSubTypeGoodyHutCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType> >
// XP2 pending 0x2235940
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GoodyHutSubTypeGoodyHutCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> & referencedDefinitions) {
    /* XP2 assembly
    0x2235940: push   rbp
    0x2235941: push   r15
    0x2235943: push   r14
    0x2235945: push   r13
    0x2235947: push   r12
    0x2235949: push   rbx
    0x223594a: sub    rsp,0x18
    0x223594e: mov    r14,rdx
    0x2235951: mov    r12,rsi
    0x2235954: mov    rbx,rdi
    0x2235957: mov    rax,QWORD PTR [rbx]
    0x223595a: mov    r15,QWORD PTR [rax+0x18]
    0x223595e: call   1e1f670 <GameCore::Definition::GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2235963: mov    edx,0xffffffff
    0x2235968: mov    rdi,rbx
    0x223596b: mov    rsi,rax
    0x223596e: call   r15
    0x2235971: mov    rbx,rax
    0x2235974: test   rbx,rbx
    0x2235977: je     2235a38
    0x223597d: mov    rdi,r12
    0x2235980: call   1e35540 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::begin()@plt>
    0x2235985: mov    r15,rax
    0x2235988: mov    rdi,r12
    0x223598b: call   1ef81c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::end()@plt>
    0x2235990: mov    r12,rax
    0x2235993: cmp    r15,r12
    0x2235996: je     2235a30
    0x223599c: mov    r13,rsp
    0x223599f: mov    rdi,r13
    0x22359a2: call   1e7aff0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>::DefinitionReferenceCollection()@plt>
    0x22359a7: mov    rax,QWORD PTR [rbx]
    0x22359aa: mov    rbp,QWORD PTR [rax+0x68]
    0x22359ae: mov    rdi,QWORD PTR [r15]
    0x22359b1: call   1ee4710 <GameCore::Definition::GoodyHut::GetDatabaseRowId() const@plt>
    0x22359b6: mov    esi,0x1
    0x22359bb: mov    rdi,rbx
    0x22359be: mov    edx,eax
    0x22359c0: call   rbp
    0x22359c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22359d0: mov    rax,QWORD PTR [rbx]
    0x22359d3: mov    rdi,rbx
    0x22359d6: call   QWORD PTR [rax+0x20]
    0x22359d9: test   al,al
    0x22359db: je     2235a07
    0x22359dd: mov    rax,QWORD PTR [rbx]
    0x22359e0: xor    esi,esi
    0x22359e2: mov    rdi,rbx
    0x22359e5: call   QWORD PTR [rax+0xf8]
    0x22359eb: mov    rdi,r14
    0x22359ee: mov    esi,eax
    0x22359f0: call   1f57430 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::AtRow(int) const@plt>
    0x22359f5: test   rax,rax
    0x22359f8: je     22359d0
    0x22359fa: mov    rdi,r13
    0x22359fd: mov    rsi,rax
    0x2235a00: call   1f7e830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>::push_back(GameCore::Definition::GoodyHutSubType const*)@plt>
    0x2235a05: jmp    22359d0
    0x2235a07: mov    rdi,QWORD PTR [r15]
    0x2235a0a: mov    rsi,r13
    0x2235a0d: call   1f70fd0 <GameCore::Definition::GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GoodyHut*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>&&)@plt>
    0x2235a12: mov    rax,QWORD PTR [rbx]
    0x2235a15: mov    rdi,rbx
    0x2235a18: call   QWORD PTR [rax+0x38]
    0x2235a1b: mov    rdi,r13
    0x2235a1e: call   1ef98a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>::~DefinitionReferenceCollection()@plt>
    0x2235a23: add    r15,0x8
    0x2235a27: cmp    r15,r12
    0x2235a2a: jne    223599f
    0x2235a30: mov    rdi,rbx
    0x2235a33: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2235a38: add    rsp,0x18
    0x2235a3c: pop    rbx
    0x2235a3d: pop    r12
    0x2235a3f: pop    r13
    0x2235a41: pop    r14
    0x2235a43: pop    r15
    0x2235a45: pop    rbp
    0x2235a46: ret
    0x2235a47: jmp    2235a4d
    0x2235a49: jmp    2235a4d
    0x2235a4b: jmp    2235a4d
    0x2235a4d: mov    r14,rax
    0x2235a50: mov    rdi,rsp
    0x2235a53: call   1ef98a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>::~DefinitionReferenceCollection()@plt>
    0x2235a58: mov    rdi,rbx
    0x2235a5b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2235a60: mov    rdi,r14
    0x2235a63: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2235940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentGovernmentSlotsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount> >
// XP2 pending 0x2235ea0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentGovernmentSlotsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> & referencedDefinitions) {
    /* XP2 assembly
    0x2235ea0: push   rbp
    0x2235ea1: push   r15
    0x2235ea3: push   r14
    0x2235ea5: push   r13
    0x2235ea7: push   r12
    0x2235ea9: push   rbx
    0x2235eaa: sub    rsp,0x18
    0x2235eae: mov    r14,rdx
    0x2235eb1: mov    r12,rsi
    0x2235eb4: mov    rbx,rdi
    0x2235eb7: mov    rax,QWORD PTR [rbx]
    0x2235eba: mov    r15,QWORD PTR [rax+0x18]
    0x2235ebe: call   1f4cc30 <GameCore::Definition::GovernmentGovernmentSlotsReferencePropertyBuilder::GetPropertySql()@plt>
    0x2235ec3: mov    edx,0xffffffff
    0x2235ec8: mov    rdi,rbx
    0x2235ecb: mov    rsi,rax
    0x2235ece: call   r15
    0x2235ed1: mov    rbx,rax
    0x2235ed4: test   rbx,rbx
    0x2235ed7: je     2235f98
    0x2235edd: mov    rdi,r12
    0x2235ee0: call   1f31c90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::begin()@plt>
    0x2235ee5: mov    r15,rax
    0x2235ee8: mov    rdi,r12
    0x2235eeb: call   1eb9a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::end()@plt>
    0x2235ef0: mov    r12,rax
    0x2235ef3: cmp    r15,r12
    0x2235ef6: je     2235f90
    0x2235efc: mov    r13,rsp
    0x2235eff: mov    rdi,r13
    0x2235f02: call   1f8d4a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::DefinitionReferenceCollection()@plt>
    0x2235f07: mov    rax,QWORD PTR [rbx]
    0x2235f0a: mov    rbp,QWORD PTR [rax+0x68]
    0x2235f0e: mov    rdi,QWORD PTR [r15]
    0x2235f11: call   1e9ae20 <GameCore::Definition::Government::GetDatabaseRowId() const@plt>
    0x2235f16: mov    esi,0x1
    0x2235f1b: mov    rdi,rbx
    0x2235f1e: mov    edx,eax
    0x2235f20: call   rbp
    0x2235f22: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2235f30: mov    rax,QWORD PTR [rbx]
    0x2235f33: mov    rdi,rbx
    0x2235f36: call   QWORD PTR [rax+0x20]
    0x2235f39: test   al,al
    0x2235f3b: je     2235f67
    0x2235f3d: mov    rax,QWORD PTR [rbx]
    0x2235f40: xor    esi,esi
    0x2235f42: mov    rdi,rbx
    0x2235f45: call   QWORD PTR [rax+0xf8]
    0x2235f4b: mov    rdi,r14
    0x2235f4e: mov    esi,eax
    0x2235f50: call   1eab7d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::AtRow(int) const@plt>
    0x2235f55: test   rax,rax
    0x2235f58: je     2235f30
    0x2235f5a: mov    rdi,r13
    0x2235f5d: mov    rsi,rax
    0x2235f60: call   1e46480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::push_back(GameCore::Definition::Government_SlotCount const*)@plt>
    0x2235f65: jmp    2235f30
    0x2235f67: mov    rdi,QWORD PTR [r15]
    0x2235f6a: mov    rsi,r13
    0x2235f6d: call   1eb4650 <GameCore::Definition::GovernmentGovernmentSlotsReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>&&)@plt>
    0x2235f72: mov    rax,QWORD PTR [rbx]
    0x2235f75: mov    rdi,rbx
    0x2235f78: call   QWORD PTR [rax+0x38]
    0x2235f7b: mov    rdi,r13
    0x2235f7e: call   1f20470 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::~DefinitionReferenceCollection()@plt>
    0x2235f83: add    r15,0x8
    0x2235f87: cmp    r15,r12
    0x2235f8a: jne    2235eff
    0x2235f90: mov    rdi,rbx
    0x2235f93: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2235f98: add    rsp,0x18
    0x2235f9c: pop    rbx
    0x2235f9d: pop    r12
    0x2235f9f: pop    r13
    0x2235fa1: pop    r14
    0x2235fa3: pop    r15
    0x2235fa5: pop    rbp
    0x2235fa6: ret
    0x2235fa7: jmp    2235fad
    0x2235fa9: jmp    2235fad
    0x2235fab: jmp    2235fad
    0x2235fad: mov    r14,rax
    0x2235fb0: mov    rdi,rsp
    0x2235fb3: call   1f20470 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::~DefinitionReferenceCollection()@plt>
    0x2235fb8: mov    rdi,rbx
    0x2235fbb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2235fc0: mov    rdi,r14
    0x2235fc3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2235ea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government> >
// XP2 pending 0x2236440
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & referencedDefinitions) {
    /* XP2 assembly
    0x2236440: push   rbp
    0x2236441: push   r15
    0x2236443: push   r14
    0x2236445: push   r13
    0x2236447: push   r12
    0x2236449: push   rbx
    0x223644a: sub    rsp,0x18
    0x223644e: mov    r14,rdx
    0x2236451: mov    r12,rsi
    0x2236454: mov    rbx,rdi
    0x2236457: mov    rax,QWORD PTR [rbx]
    0x223645a: mov    r15,QWORD PTR [rax+0x18]
    0x223645e: call   1faa500 <GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder::GetPropertySql()@plt>
    0x2236463: mov    edx,0xffffffff
    0x2236468: mov    rdi,rbx
    0x223646b: mov    rsi,rax
    0x223646e: call   r15
    0x2236471: mov    rbx,rax
    0x2236474: test   rbx,rbx
    0x2236477: je     2236538
    0x223647d: mov    rdi,r12
    0x2236480: call   1eaa340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::begin()@plt>
    0x2236485: mov    r15,rax
    0x2236488: mov    rdi,r12
    0x223648b: call   1e8c5a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::end()@plt>
    0x2236490: mov    r12,rax
    0x2236493: cmp    r15,r12
    0x2236496: je     2236530
    0x223649c: mov    r13,rsp
    0x223649f: mov    rdi,r13
    0x22364a2: call   1ef0360 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::DefinitionReferenceCollection()@plt>
    0x22364a7: mov    rax,QWORD PTR [rbx]
    0x22364aa: mov    rbp,QWORD PTR [rax+0x68]
    0x22364ae: mov    rdi,QWORD PTR [r15]
    0x22364b1: call   1f3a070 <GameCore::Definition::GovernmentTier::GetDatabaseRowId() const@plt>
    0x22364b6: mov    esi,0x1
    0x22364bb: mov    rdi,rbx
    0x22364be: mov    edx,eax
    0x22364c0: call   rbp
    0x22364c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22364d0: mov    rax,QWORD PTR [rbx]
    0x22364d3: mov    rdi,rbx
    0x22364d6: call   QWORD PTR [rax+0x20]
    0x22364d9: test   al,al
    0x22364db: je     2236507
    0x22364dd: mov    rax,QWORD PTR [rbx]
    0x22364e0: xor    esi,esi
    0x22364e2: mov    rdi,rbx
    0x22364e5: call   QWORD PTR [rax+0xf8]
    0x22364eb: mov    rdi,r14
    0x22364ee: mov    esi,eax
    0x22364f0: call   1e12d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::AtRow(int) const@plt>
    0x22364f5: test   rax,rax
    0x22364f8: je     22364d0
    0x22364fa: mov    rdi,r13
    0x22364fd: mov    rsi,rax
    0x2236500: call   1f4efd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::push_back(GameCore::Definition::Government const*)@plt>
    0x2236505: jmp    22364d0
    0x2236507: mov    rdi,QWORD PTR [r15]
    0x223650a: mov    rsi,r13
    0x223650d: call   1f75cf0 <GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder::AssignProperty(GameCore::Definition::GovernmentTier*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>&&)@plt>
    0x2236512: mov    rax,QWORD PTR [rbx]
    0x2236515: mov    rdi,rbx
    0x2236518: call   QWORD PTR [rax+0x38]
    0x223651b: mov    rdi,r13
    0x223651e: call   1ea6d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::~DefinitionReferenceCollection()@plt>
    0x2236523: add    r15,0x8
    0x2236527: cmp    r15,r12
    0x223652a: jne    223649f
    0x2236530: mov    rdi,rbx
    0x2236533: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2236538: add    rsp,0x18
    0x223653c: pop    rbx
    0x223653d: pop    r12
    0x223653f: pop    r13
    0x2236541: pop    r14
    0x2236543: pop    r15
    0x2236545: pop    rbp
    0x2236546: ret
    0x2236547: jmp    223654d
    0x2236549: jmp    223654d
    0x223654b: jmp    223654d
    0x223654d: mov    r14,rax
    0x2236550: mov    rdi,rsp
    0x2236553: call   1ea6d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::~DefinitionReferenceCollection()@plt>
    0x2236558: mov    rdi,rbx
    0x223655b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2236560: mov    rdi,r14
    0x2236563: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2236440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion> >
// XP2 pending 0x22369a0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & referencedDefinitions) {
    /* XP2 assembly
    0x22369a0: push   rbp
    0x22369a1: push   r15
    0x22369a3: push   r14
    0x22369a5: push   r13
    0x22369a7: push   r12
    0x22369a9: push   rbx
    0x22369aa: sub    rsp,0x18
    0x22369ae: mov    r14,rdx
    0x22369b1: mov    r12,rsi
    0x22369b4: mov    rbx,rdi
    0x22369b7: mov    rax,QWORD PTR [rbx]
    0x22369ba: mov    r15,QWORD PTR [rax+0x18]
    0x22369be: call   1edc920 <GameCore::Definition::GovernorPromotionCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22369c3: mov    edx,0xffffffff
    0x22369c8: mov    rdi,rbx
    0x22369cb: mov    rsi,rax
    0x22369ce: call   r15
    0x22369d1: mov    rbx,rax
    0x22369d4: test   rbx,rbx
    0x22369d7: je     2236a98
    0x22369dd: mov    rdi,r12
    0x22369e0: call   1f3cab0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::begin()@plt>
    0x22369e5: mov    r15,rax
    0x22369e8: mov    rdi,r12
    0x22369eb: call   1e04dc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::end()@plt>
    0x22369f0: mov    r12,rax
    0x22369f3: cmp    r15,r12
    0x22369f6: je     2236a90
    0x22369fc: mov    r13,rsp
    0x22369ff: mov    rdi,r13
    0x2236a02: call   1e7bc40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::DefinitionReferenceCollection()@plt>
    0x2236a07: mov    rax,QWORD PTR [rbx]
    0x2236a0a: mov    rbp,QWORD PTR [rax+0x68]
    0x2236a0e: mov    rdi,QWORD PTR [r15]
    0x2236a11: call   1f0b180 <GameCore::Definition::Governor::GetDatabaseRowId() const@plt>
    0x2236a16: mov    esi,0x1
    0x2236a1b: mov    rdi,rbx
    0x2236a1e: mov    edx,eax
    0x2236a20: call   rbp
    0x2236a22: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2236a30: mov    rax,QWORD PTR [rbx]
    0x2236a33: mov    rdi,rbx
    0x2236a36: call   QWORD PTR [rax+0x20]
    0x2236a39: test   al,al
    0x2236a3b: je     2236a67
    0x2236a3d: mov    rax,QWORD PTR [rbx]
    0x2236a40: xor    esi,esi
    0x2236a42: mov    rdi,rbx
    0x2236a45: call   QWORD PTR [rax+0xf8]
    0x2236a4b: mov    rdi,r14
    0x2236a4e: mov    esi,eax
    0x2236a50: call   1e3e7b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::AtRow(int) const@plt>
    0x2236a55: test   rax,rax
    0x2236a58: je     2236a30
    0x2236a5a: mov    rdi,r13
    0x2236a5d: mov    rsi,rax
    0x2236a60: call   1e9ee20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::push_back(GameCore::Definition::GovernorPromotion const*)@plt>
    0x2236a65: jmp    2236a30
    0x2236a67: mov    rdi,QWORD PTR [r15]
    0x2236a6a: mov    rsi,r13
    0x2236a6d: call   1f8d7e0 <GameCore::Definition::GovernorPromotionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Governor*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>&&)@plt>
    0x2236a72: mov    rax,QWORD PTR [rbx]
    0x2236a75: mov    rdi,rbx
    0x2236a78: call   QWORD PTR [rax+0x38]
    0x2236a7b: mov    rdi,r13
    0x2236a7e: call   1ed7670 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::~DefinitionReferenceCollection()@plt>
    0x2236a83: add    r15,0x8
    0x2236a87: cmp    r15,r12
    0x2236a8a: jne    22369ff
    0x2236a90: mov    rdi,rbx
    0x2236a93: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2236a98: add    rsp,0x18
    0x2236a9c: pop    rbx
    0x2236a9d: pop    r12
    0x2236a9f: pop    r13
    0x2236aa1: pop    r14
    0x2236aa3: pop    r15
    0x2236aa5: pop    rbp
    0x2236aa6: ret
    0x2236aa7: jmp    2236aad
    0x2236aa9: jmp    2236aad
    0x2236aab: jmp    2236aad
    0x2236aad: mov    r14,rax
    0x2236ab0: mov    rdi,rsp
    0x2236ab3: call   1ed7670 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::~DefinitionReferenceCollection()@plt>
    0x2236ab8: mov    rdi,rbx
    0x2236abb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2236ac0: mov    rdi,r14
    0x2236ac3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22369a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionGovernorCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor> >
// XP2 pending 0x2236da0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionGovernorCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & referencedDefinitions) {
    /* XP2 assembly
    0x2236da0: push   rbp
    0x2236da1: push   r15
    0x2236da3: push   r14
    0x2236da5: push   r13
    0x2236da7: push   r12
    0x2236da9: push   rbx
    0x2236daa: sub    rsp,0x18
    0x2236dae: mov    r14,rdx
    0x2236db1: mov    r12,rsi
    0x2236db4: mov    rbx,rdi
    0x2236db7: mov    rax,QWORD PTR [rbx]
    0x2236dba: mov    r15,QWORD PTR [rax+0x18]
    0x2236dbe: call   1fa9340 <GameCore::Definition::GovernorPromotionGovernorCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2236dc3: mov    edx,0xffffffff
    0x2236dc8: mov    rdi,rbx
    0x2236dcb: mov    rsi,rax
    0x2236dce: call   r15
    0x2236dd1: mov    rbx,rax
    0x2236dd4: test   rbx,rbx
    0x2236dd7: je     2236e98
    0x2236ddd: mov    rdi,r12
    0x2236de0: call   1f58ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::begin()@plt>
    0x2236de5: mov    r15,rax
    0x2236de8: mov    rdi,r12
    0x2236deb: call   1e80fc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::end()@plt>
    0x2236df0: mov    r12,rax
    0x2236df3: cmp    r15,r12
    0x2236df6: je     2236e90
    0x2236dfc: mov    r13,rsp
    0x2236dff: mov    rdi,r13
    0x2236e02: call   1e16c40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::DefinitionReferenceCollection()@plt>
    0x2236e07: mov    rax,QWORD PTR [rbx]
    0x2236e0a: mov    rbp,QWORD PTR [rax+0x68]
    0x2236e0e: mov    rdi,QWORD PTR [r15]
    0x2236e11: call   1e5f4f0 <GameCore::Definition::GovernorPromotion::GetDatabaseRowId() const@plt>
    0x2236e16: mov    esi,0x1
    0x2236e1b: mov    rdi,rbx
    0x2236e1e: mov    edx,eax
    0x2236e20: call   rbp
    0x2236e22: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2236e30: mov    rax,QWORD PTR [rbx]
    0x2236e33: mov    rdi,rbx
    0x2236e36: call   QWORD PTR [rax+0x20]
    0x2236e39: test   al,al
    0x2236e3b: je     2236e67
    0x2236e3d: mov    rax,QWORD PTR [rbx]
    0x2236e40: xor    esi,esi
    0x2236e42: mov    rdi,rbx
    0x2236e45: call   QWORD PTR [rax+0xf8]
    0x2236e4b: mov    rdi,r14
    0x2236e4e: mov    esi,eax
    0x2236e50: call   1e26b10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::AtRow(int) const@plt>
    0x2236e55: test   rax,rax
    0x2236e58: je     2236e30
    0x2236e5a: mov    rdi,r13
    0x2236e5d: mov    rsi,rax
    0x2236e60: call   1e2b8f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::push_back(GameCore::Definition::Governor const*)@plt>
    0x2236e65: jmp    2236e30
    0x2236e67: mov    rdi,QWORD PTR [r15]
    0x2236e6a: mov    rsi,r13
    0x2236e6d: call   1e12f80 <GameCore::Definition::GovernorPromotionGovernorCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotion*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>&&)@plt>
    0x2236e72: mov    rax,QWORD PTR [rbx]
    0x2236e75: mov    rdi,rbx
    0x2236e78: call   QWORD PTR [rax+0x38]
    0x2236e7b: mov    rdi,r13
    0x2236e7e: call   1fb1330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::~DefinitionReferenceCollection()@plt>
    0x2236e83: add    r15,0x8
    0x2236e87: cmp    r15,r12
    0x2236e8a: jne    2236dff
    0x2236e90: mov    rdi,rbx
    0x2236e93: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2236e98: add    rsp,0x18
    0x2236e9c: pop    rbx
    0x2236e9d: pop    r12
    0x2236e9f: pop    r13
    0x2236ea1: pop    r14
    0x2236ea3: pop    r15
    0x2236ea5: pop    rbp
    0x2236ea6: ret
    0x2236ea7: jmp    2236ead
    0x2236ea9: jmp    2236ead
    0x2236eab: jmp    2236ead
    0x2236ead: mov    r14,rax
    0x2236eb0: mov    rdi,rsp
    0x2236eb3: call   1fb1330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::~DefinitionReferenceCollection()@plt>
    0x2236eb8: mov    rdi,rbx
    0x2236ebb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2236ec0: mov    rdi,r14
    0x2236ec3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2236da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionPrereqGovernorPromotionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion> >
// XP2 pending 0x2236ed0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionPrereqGovernorPromotionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & referencedDefinitions) {
    /* XP2 assembly
    0x2236ed0: push   rbp
    0x2236ed1: push   r15
    0x2236ed3: push   r14
    0x2236ed5: push   r13
    0x2236ed7: push   r12
    0x2236ed9: push   rbx
    0x2236eda: sub    rsp,0x18
    0x2236ede: mov    r14,rdx
    0x2236ee1: mov    r12,rsi
    0x2236ee4: mov    rbx,rdi
    0x2236ee7: mov    rax,QWORD PTR [rbx]
    0x2236eea: mov    r15,QWORD PTR [rax+0x18]
    0x2236eee: call   1eb40f0 <GameCore::Definition::GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::GetPropertySql()@plt>
    0x2236ef3: mov    edx,0xffffffff
    0x2236ef8: mov    rdi,rbx
    0x2236efb: mov    rsi,rax
    0x2236efe: call   r15
    0x2236f01: mov    rbx,rax
    0x2236f04: test   rbx,rbx
    0x2236f07: je     2236fc8
    0x2236f0d: mov    rdi,r12
    0x2236f10: call   1f58ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::begin()@plt>
    0x2236f15: mov    r15,rax
    0x2236f18: mov    rdi,r12
    0x2236f1b: call   1e80fc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::end()@plt>
    0x2236f20: mov    r12,rax
    0x2236f23: cmp    r15,r12
    0x2236f26: je     2236fc0
    0x2236f2c: mov    r13,rsp
    0x2236f2f: mov    rdi,r13
    0x2236f32: call   1e7bc40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::DefinitionReferenceCollection()@plt>
    0x2236f37: mov    rax,QWORD PTR [rbx]
    0x2236f3a: mov    rbp,QWORD PTR [rax+0x68]
    0x2236f3e: mov    rdi,QWORD PTR [r15]
    0x2236f41: call   1e5f4f0 <GameCore::Definition::GovernorPromotion::GetDatabaseRowId() const@plt>
    0x2236f46: mov    esi,0x1
    0x2236f4b: mov    rdi,rbx
    0x2236f4e: mov    edx,eax
    0x2236f50: call   rbp
    0x2236f52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2236f60: mov    rax,QWORD PTR [rbx]
    0x2236f63: mov    rdi,rbx
    0x2236f66: call   QWORD PTR [rax+0x20]
    0x2236f69: test   al,al
    0x2236f6b: je     2236f97
    0x2236f6d: mov    rax,QWORD PTR [rbx]
    0x2236f70: xor    esi,esi
    0x2236f72: mov    rdi,rbx
    0x2236f75: call   QWORD PTR [rax+0xf8]
    0x2236f7b: mov    rdi,r14
    0x2236f7e: mov    esi,eax
    0x2236f80: call   1e3e7b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::AtRow(int) const@plt>
    0x2236f85: test   rax,rax
    0x2236f88: je     2236f60
    0x2236f8a: mov    rdi,r13
    0x2236f8d: mov    rsi,rax
    0x2236f90: call   1e9ee20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::push_back(GameCore::Definition::GovernorPromotion const*)@plt>
    0x2236f95: jmp    2236f60
    0x2236f97: mov    rdi,QWORD PTR [r15]
    0x2236f9a: mov    rsi,r13
    0x2236f9d: call   1f63f30 <GameCore::Definition::GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotion*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>&&)@plt>
    0x2236fa2: mov    rax,QWORD PTR [rbx]
    0x2236fa5: mov    rdi,rbx
    0x2236fa8: call   QWORD PTR [rax+0x38]
    0x2236fab: mov    rdi,r13
    0x2236fae: call   1ed7670 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::~DefinitionReferenceCollection()@plt>
    0x2236fb3: add    r15,0x8
    0x2236fb7: cmp    r15,r12
    0x2236fba: jne    2236f2f
    0x2236fc0: mov    rdi,rbx
    0x2236fc3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2236fc8: add    rsp,0x18
    0x2236fcc: pop    rbx
    0x2236fcd: pop    r12
    0x2236fcf: pop    r13
    0x2236fd1: pop    r14
    0x2236fd3: pop    r15
    0x2236fd5: pop    rbp
    0x2236fd6: ret
    0x2236fd7: jmp    2236fdd
    0x2236fd9: jmp    2236fdd
    0x2236fdb: jmp    2236fdd
    0x2236fdd: mov    r14,rax
    0x2236fe0: mov    rdi,rsp
    0x2236fe3: call   1ed7670 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::~DefinitionReferenceCollection()@plt>
    0x2236fe8: mov    rdi,rbx
    0x2236feb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2236ff0: mov    rdi,r14
    0x2236ff3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2236ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatPersonClassExclusionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass> >
// XP2 pending 0x22378f0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatPersonClassExclusionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> & referencedDefinitions) {
    /* XP2 assembly
    0x22378f0: push   rbp
    0x22378f1: push   r15
    0x22378f3: push   r14
    0x22378f5: push   r13
    0x22378f7: push   r12
    0x22378f9: push   rbx
    0x22378fa: sub    rsp,0x18
    0x22378fe: mov    r14,rdx
    0x2237901: mov    r12,rsi
    0x2237904: mov    rbx,rdi
    0x2237907: mov    rax,QWORD PTR [rbx]
    0x223790a: mov    r15,QWORD PTR [rax+0x18]
    0x223790e: call   1eba8c0 <GameCore::Definition::GreatPersonClassExclusionReferencePropertyBuilder::GetPropertySql()@plt>
    0x2237913: mov    edx,0xffffffff
    0x2237918: mov    rdi,rbx
    0x223791b: mov    rsi,rax
    0x223791e: call   r15
    0x2237921: mov    rbx,rax
    0x2237924: test   rbx,rbx
    0x2237927: je     22379e8
    0x223792d: mov    rdi,r12
    0x2237930: call   1e8ded0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin()@plt>
    0x2237935: mov    r15,rax
    0x2237938: mov    rdi,r12
    0x223793b: call   1e8cfb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end()@plt>
    0x2237940: mov    r12,rax
    0x2237943: cmp    r15,r12
    0x2237946: je     22379e0
    0x223794c: mov    r13,rsp
    0x223794f: mov    rdi,r13
    0x2237952: call   1e7b980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>::DefinitionReferenceCollection()@plt>
    0x2237957: mov    rax,QWORD PTR [rbx]
    0x223795a: mov    rbp,QWORD PTR [rax+0x68]
    0x223795e: mov    rdi,QWORD PTR [r15]
    0x2237961: call   1f13a30 <GameCore::Definition::GreatPersonClass::GetDatabaseRowId() const@plt>
    0x2237966: mov    esi,0x1
    0x223796b: mov    rdi,rbx
    0x223796e: mov    edx,eax
    0x2237970: call   rbp
    0x2237972: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2237980: mov    rax,QWORD PTR [rbx]
    0x2237983: mov    rdi,rbx
    0x2237986: call   QWORD PTR [rax+0x20]
    0x2237989: test   al,al
    0x223798b: je     22379b7
    0x223798d: mov    rax,QWORD PTR [rbx]
    0x2237990: xor    esi,esi
    0x2237992: mov    rdi,rbx
    0x2237995: call   QWORD PTR [rax+0xf8]
    0x223799b: mov    rdi,r14
    0x223799e: mov    esi,eax
    0x22379a0: call   1e19c80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>::AtRow(int) const@plt>
    0x22379a5: test   rax,rax
    0x22379a8: je     2237980
    0x22379aa: mov    rdi,r13
    0x22379ad: mov    rsi,rax
    0x22379b0: call   1fadc40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>::push_back(GameCore::Definition::ExcludedGreatPersonClass const*)@plt>
    0x22379b5: jmp    2237980
    0x22379b7: mov    rdi,QWORD PTR [r15]
    0x22379ba: mov    rsi,r13
    0x22379bd: call   1e40050 <GameCore::Definition::GreatPersonClassExclusionReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>&&)@plt>
    0x22379c2: mov    rax,QWORD PTR [rbx]
    0x22379c5: mov    rdi,rbx
    0x22379c8: call   QWORD PTR [rax+0x38]
    0x22379cb: mov    rdi,r13
    0x22379ce: call   1f8fd90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>::~DefinitionReferenceCollection()@plt>
    0x22379d3: add    r15,0x8
    0x22379d7: cmp    r15,r12
    0x22379da: jne    223794f
    0x22379e0: mov    rdi,rbx
    0x22379e3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22379e8: add    rsp,0x18
    0x22379ec: pop    rbx
    0x22379ed: pop    r12
    0x22379ef: pop    r13
    0x22379f1: pop    r14
    0x22379f3: pop    r15
    0x22379f5: pop    rbp
    0x22379f6: ret
    0x22379f7: jmp    22379fd
    0x22379f9: jmp    22379fd
    0x22379fb: jmp    22379fd
    0x22379fd: mov    r14,rax
    0x2237a00: mov    rdi,rsp
    0x2237a03: call   1f8fd90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>::~DefinitionReferenceCollection()@plt>
    0x2237a08: mov    rdi,rbx
    0x2237a0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2237a10: mov    rdi,r14
    0x2237a13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22378f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatPersonIndividualGreatWorkCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork> >
// XP2 pending 0x2238730
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatPersonIndividualGreatWorkCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> & referencedDefinitions) {
    /* XP2 assembly
    0x2238730: push   rbp
    0x2238731: push   r15
    0x2238733: push   r14
    0x2238735: push   r13
    0x2238737: push   r12
    0x2238739: push   rbx
    0x223873a: sub    rsp,0x18
    0x223873e: mov    r14,rdx
    0x2238741: mov    r12,rsi
    0x2238744: mov    rbx,rdi
    0x2238747: mov    rax,QWORD PTR [rbx]
    0x223874a: mov    r15,QWORD PTR [rax+0x18]
    0x223874e: call   1e7c1d0 <GameCore::Definition::GreatPersonIndividualGreatWorkCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2238753: mov    edx,0xffffffff
    0x2238758: mov    rdi,rbx
    0x223875b: mov    rsi,rax
    0x223875e: call   r15
    0x2238761: mov    rbx,rax
    0x2238764: test   rbx,rbx
    0x2238767: je     2238828
    0x223876d: mov    rdi,r12
    0x2238770: call   1e2d3d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::begin()@plt>
    0x2238775: mov    r15,rax
    0x2238778: mov    rdi,r12
    0x223877b: call   1f76d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::end()@plt>
    0x2238780: mov    r12,rax
    0x2238783: cmp    r15,r12
    0x2238786: je     2238820
    0x223878c: mov    r13,rsp
    0x223878f: mov    rdi,r13
    0x2238792: call   1eae810 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::DefinitionReferenceCollection()@plt>
    0x2238797: mov    rax,QWORD PTR [rbx]
    0x223879a: mov    rbp,QWORD PTR [rax+0x68]
    0x223879e: mov    rdi,QWORD PTR [r15]
    0x22387a1: call   1f4f810 <GameCore::Definition::GreatPersonIndividual::GetDatabaseRowId() const@plt>
    0x22387a6: mov    esi,0x1
    0x22387ab: mov    rdi,rbx
    0x22387ae: mov    edx,eax
    0x22387b0: call   rbp
    0x22387b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22387c0: mov    rax,QWORD PTR [rbx]
    0x22387c3: mov    rdi,rbx
    0x22387c6: call   QWORD PTR [rax+0x20]
    0x22387c9: test   al,al
    0x22387cb: je     22387f7
    0x22387cd: mov    rax,QWORD PTR [rbx]
    0x22387d0: xor    esi,esi
    0x22387d2: mov    rdi,rbx
    0x22387d5: call   QWORD PTR [rax+0xf8]
    0x22387db: mov    rdi,r14
    0x22387de: mov    esi,eax
    0x22387e0: call   1e02e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::AtRow(int) const@plt>
    0x22387e5: test   rax,rax
    0x22387e8: je     22387c0
    0x22387ea: mov    rdi,r13
    0x22387ed: mov    rsi,rax
    0x22387f0: call   1e04110 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::push_back(GameCore::Definition::GreatWork const*)@plt>
    0x22387f5: jmp    22387c0
    0x22387f7: mov    rdi,QWORD PTR [r15]
    0x22387fa: mov    rsi,r13
    0x22387fd: call   1e18d60 <GameCore::Definition::GreatPersonIndividualGreatWorkCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>&&)@plt>
    0x2238802: mov    rax,QWORD PTR [rbx]
    0x2238805: mov    rdi,rbx
    0x2238808: call   QWORD PTR [rax+0x38]
    0x223880b: mov    rdi,r13
    0x223880e: call   1f9c480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::~DefinitionReferenceCollection()@plt>
    0x2238813: add    r15,0x8
    0x2238817: cmp    r15,r12
    0x223881a: jne    223878f
    0x2238820: mov    rdi,rbx
    0x2238823: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238828: add    rsp,0x18
    0x223882c: pop    rbx
    0x223882d: pop    r12
    0x223882f: pop    r13
    0x2238831: pop    r14
    0x2238833: pop    r15
    0x2238835: pop    rbp
    0x2238836: ret
    0x2238837: jmp    223883d
    0x2238839: jmp    223883d
    0x223883b: jmp    223883d
    0x223883d: mov    r14,rax
    0x2238840: mov    rdi,rsp
    0x2238843: call   1f9c480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::~DefinitionReferenceCollection()@plt>
    0x2238848: mov    rdi,rbx
    0x223884b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238850: mov    rdi,r14
    0x2238853: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2238730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >
// XP2 pending 0x22389c0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x22389c0: push   rbp
    0x22389c1: push   r15
    0x22389c3: push   r14
    0x22389c5: push   r13
    0x22389c7: push   r12
    0x22389c9: push   rbx
    0x22389ca: sub    rsp,0x18
    0x22389ce: mov    r14,rdx
    0x22389d1: mov    r12,rsi
    0x22389d4: mov    rbx,rdi
    0x22389d7: mov    rax,QWORD PTR [rbx]
    0x22389da: mov    r15,QWORD PTR [rax+0x18]
    0x22389de: call   1ecbbd0 <GameCore::Definition::GreatWorkBuildingCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22389e3: mov    edx,0xffffffff
    0x22389e8: mov    rdi,rbx
    0x22389eb: mov    rsi,rax
    0x22389ee: call   r15
    0x22389f1: mov    rbx,rax
    0x22389f4: test   rbx,rbx
    0x22389f7: je     2238ab8
    0x22389fd: mov    rdi,r12
    0x2238a00: call   1f1e1e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::begin()@plt>
    0x2238a05: mov    r15,rax
    0x2238a08: mov    rdi,r12
    0x2238a0b: call   1f14010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::end()@plt>
    0x2238a10: mov    r12,rax
    0x2238a13: cmp    r15,r12
    0x2238a16: je     2238ab0
    0x2238a1c: mov    r13,rsp
    0x2238a1f: mov    rdi,r13
    0x2238a22: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x2238a27: mov    rax,QWORD PTR [rbx]
    0x2238a2a: mov    rbp,QWORD PTR [rax+0x68]
    0x2238a2e: mov    rdi,QWORD PTR [r15]
    0x2238a31: call   1eff7f0 <GameCore::Definition::GreatWork::GetDatabaseRowId() const@plt>
    0x2238a36: mov    esi,0x1
    0x2238a3b: mov    rdi,rbx
    0x2238a3e: mov    edx,eax
    0x2238a40: call   rbp
    0x2238a42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2238a50: mov    rax,QWORD PTR [rbx]
    0x2238a53: mov    rdi,rbx
    0x2238a56: call   QWORD PTR [rax+0x20]
    0x2238a59: test   al,al
    0x2238a5b: je     2238a87
    0x2238a5d: mov    rax,QWORD PTR [rbx]
    0x2238a60: xor    esi,esi
    0x2238a62: mov    rdi,rbx
    0x2238a65: call   QWORD PTR [rax+0xf8]
    0x2238a6b: mov    rdi,r14
    0x2238a6e: mov    esi,eax
    0x2238a70: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2238a75: test   rax,rax
    0x2238a78: je     2238a50
    0x2238a7a: mov    rdi,r13
    0x2238a7d: mov    rsi,rax
    0x2238a80: call   1f5bd80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::push_back(GameCore::Definition::Building const*)@plt>
    0x2238a85: jmp    2238a50
    0x2238a87: mov    rdi,QWORD PTR [r15]
    0x2238a8a: mov    rsi,r13
    0x2238a8d: call   1eeea50 <GameCore::Definition::GreatWorkBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GreatWork*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    0x2238a92: mov    rax,QWORD PTR [rbx]
    0x2238a95: mov    rdi,rbx
    0x2238a98: call   QWORD PTR [rax+0x38]
    0x2238a9b: mov    rdi,r13
    0x2238a9e: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2238aa3: add    r15,0x8
    0x2238aa7: cmp    r15,r12
    0x2238aaa: jne    2238a1f
    0x2238ab0: mov    rdi,rbx
    0x2238ab3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238ab8: add    rsp,0x18
    0x2238abc: pop    rbx
    0x2238abd: pop    r12
    0x2238abf: pop    r13
    0x2238ac1: pop    r14
    0x2238ac3: pop    r15
    0x2238ac5: pop    rbp
    0x2238ac6: ret
    0x2238ac7: jmp    2238acd
    0x2238ac9: jmp    2238acd
    0x2238acb: jmp    2238acd
    0x2238acd: mov    r14,rax
    0x2238ad0: mov    rdi,rsp
    0x2238ad3: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2238ad8: mov    rdi,rbx
    0x2238adb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238ae0: mov    rdi,r14
    0x2238ae3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22389c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkObjectTypeBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >
// XP2 pending 0x2239050
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkObjectTypeBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2239050: push   rbp
    0x2239051: push   r15
    0x2239053: push   r14
    0x2239055: push   r13
    0x2239057: push   r12
    0x2239059: push   rbx
    0x223905a: sub    rsp,0x18
    0x223905e: mov    r14,rdx
    0x2239061: mov    r12,rsi
    0x2239064: mov    rbx,rdi
    0x2239067: mov    rax,QWORD PTR [rbx]
    0x223906a: mov    r15,QWORD PTR [rax+0x18]
    0x223906e: call   1e4f0a0 <GameCore::Definition::GreatWorkObjectTypeBuildingCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2239073: mov    edx,0xffffffff
    0x2239078: mov    rdi,rbx
    0x223907b: mov    rsi,rax
    0x223907e: call   r15
    0x2239081: mov    rbx,rax
    0x2239084: test   rbx,rbx
    0x2239087: je     2239148
    0x223908d: mov    rdi,r12
    0x2239090: call   1e4d030 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::begin()@plt>
    0x2239095: mov    r15,rax
    0x2239098: mov    rdi,r12
    0x223909b: call   1e0af90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::end()@plt>
    0x22390a0: mov    r12,rax
    0x22390a3: cmp    r15,r12
    0x22390a6: je     2239140
    0x22390ac: mov    r13,rsp
    0x22390af: mov    rdi,r13
    0x22390b2: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x22390b7: mov    rax,QWORD PTR [rbx]
    0x22390ba: mov    rbp,QWORD PTR [rax+0x68]
    0x22390be: mov    rdi,QWORD PTR [r15]
    0x22390c1: call   1e2b8d0 <GameCore::Definition::GreatWorkObjectType::GetDatabaseRowId() const@plt>
    0x22390c6: mov    esi,0x1
    0x22390cb: mov    rdi,rbx
    0x22390ce: mov    edx,eax
    0x22390d0: call   rbp
    0x22390d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22390e0: mov    rax,QWORD PTR [rbx]
    0x22390e3: mov    rdi,rbx
    0x22390e6: call   QWORD PTR [rax+0x20]
    0x22390e9: test   al,al
    0x22390eb: je     2239117
    0x22390ed: mov    rax,QWORD PTR [rbx]
    0x22390f0: xor    esi,esi
    0x22390f2: mov    rdi,rbx
    0x22390f5: call   QWORD PTR [rax+0xf8]
    0x22390fb: mov    rdi,r14
    0x22390fe: mov    esi,eax
    0x2239100: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2239105: test   rax,rax
    0x2239108: je     22390e0
    0x223910a: mov    rdi,r13
    0x223910d: mov    rsi,rax
    0x2239110: call   1f5bd80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::push_back(GameCore::Definition::Building const*)@plt>
    0x2239115: jmp    22390e0
    0x2239117: mov    rdi,QWORD PTR [r15]
    0x223911a: mov    rsi,r13
    0x223911d: call   1f304e0 <GameCore::Definition::GreatWorkObjectTypeBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GreatWorkObjectType*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    0x2239122: mov    rax,QWORD PTR [rbx]
    0x2239125: mov    rdi,rbx
    0x2239128: call   QWORD PTR [rax+0x38]
    0x223912b: mov    rdi,r13
    0x223912e: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2239133: add    r15,0x8
    0x2239137: cmp    r15,r12
    0x223913a: jne    22390af
    0x2239140: mov    rdi,rbx
    0x2239143: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239148: add    rsp,0x18
    0x223914c: pop    rbx
    0x223914d: pop    r12
    0x223914f: pop    r13
    0x2239151: pop    r14
    0x2239153: pop    r15
    0x2239155: pop    rbp
    0x2239156: ret
    0x2239157: jmp    223915d
    0x2239159: jmp    223915d
    0x223915b: jmp    223915d
    0x223915d: mov    r14,rax
    0x2239160: mov    rdi,rsp
    0x2239163: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2239168: mov    rdi,rbx
    0x223916b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239170: mov    rdi,r14
    0x2239173: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2239050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange> >
// XP2 pending 0x2238df0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x2238df0: push   rbp
    0x2238df1: push   r15
    0x2238df3: push   r14
    0x2238df5: push   r13
    0x2238df7: push   r12
    0x2238df9: push   rbx
    0x2238dfa: sub    rsp,0x18
    0x2238dfe: mov    r14,rdx
    0x2238e01: mov    r12,rsi
    0x2238e04: mov    rbx,rdi
    0x2238e07: mov    rax,QWORD PTR [rbx]
    0x2238e0a: mov    r15,QWORD PTR [rax+0x18]
    0x2238e0e: call   1ebf0c0 <GameCore::Definition::GreatWorkYieldChangesPropertyBuilder::GetPropertySql()@plt>
    0x2238e13: mov    edx,0xffffffff
    0x2238e18: mov    rdi,rbx
    0x2238e1b: mov    rsi,rax
    0x2238e1e: call   r15
    0x2238e21: mov    rbx,rax
    0x2238e24: test   rbx,rbx
    0x2238e27: je     2238ee8
    0x2238e2d: mov    rdi,r12
    0x2238e30: call   1f1e1e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::begin()@plt>
    0x2238e35: mov    r15,rax
    0x2238e38: mov    rdi,r12
    0x2238e3b: call   1f14010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::end()@plt>
    0x2238e40: mov    r12,rax
    0x2238e43: cmp    r15,r12
    0x2238e46: je     2238ee0
    0x2238e4c: mov    r13,rsp
    0x2238e4f: mov    rdi,r13
    0x2238e52: call   1f0da50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2238e57: mov    rax,QWORD PTR [rbx]
    0x2238e5a: mov    rbp,QWORD PTR [rax+0x68]
    0x2238e5e: mov    rdi,QWORD PTR [r15]
    0x2238e61: call   1eff7f0 <GameCore::Definition::GreatWork::GetDatabaseRowId() const@plt>
    0x2238e66: mov    esi,0x1
    0x2238e6b: mov    rdi,rbx
    0x2238e6e: mov    edx,eax
    0x2238e70: call   rbp
    0x2238e72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2238e80: mov    rax,QWORD PTR [rbx]
    0x2238e83: mov    rdi,rbx
    0x2238e86: call   QWORD PTR [rax+0x20]
    0x2238e89: test   al,al
    0x2238e8b: je     2238eb7
    0x2238e8d: mov    rax,QWORD PTR [rbx]
    0x2238e90: xor    esi,esi
    0x2238e92: mov    rdi,rbx
    0x2238e95: call   QWORD PTR [rax+0xf8]
    0x2238e9b: mov    rdi,r14
    0x2238e9e: mov    esi,eax
    0x2238ea0: call   1e34610 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>::AtRow(int) const@plt>
    0x2238ea5: test   rax,rax
    0x2238ea8: je     2238e80
    0x2238eaa: mov    rdi,r13
    0x2238ead: mov    rsi,rax
    0x2238eb0: call   1e23f50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::push_back(GameCore::Definition::GreatWork_YieldChange const*)@plt>
    0x2238eb5: jmp    2238e80
    0x2238eb7: mov    rdi,QWORD PTR [r15]
    0x2238eba: mov    rsi,r13
    0x2238ebd: call   1f9b5d0 <GameCore::Definition::GreatWorkYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::GreatWork*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>&&)@plt>
    0x2238ec2: mov    rax,QWORD PTR [rbx]
    0x2238ec5: mov    rdi,rbx
    0x2238ec8: call   QWORD PTR [rax+0x38]
    0x2238ecb: mov    rdi,r13
    0x2238ece: call   1e7d140 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2238ed3: add    r15,0x8
    0x2238ed7: cmp    r15,r12
    0x2238eda: jne    2238e4f
    0x2238ee0: mov    rdi,rbx
    0x2238ee3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238ee8: add    rsp,0x18
    0x2238eec: pop    rbx
    0x2238eed: pop    r12
    0x2238eef: pop    r13
    0x2238ef1: pop    r14
    0x2238ef3: pop    r15
    0x2238ef5: pop    rbp
    0x2238ef6: ret
    0x2238ef7: jmp    2238efd
    0x2238ef9: jmp    2238efd
    0x2238efb: jmp    2238efd
    0x2238efd: mov    r14,rax
    0x2238f00: mov    rdi,rsp
    0x2238f03: call   1e7d140 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2238f08: mov    rdi,rbx
    0x2238f0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238f10: mov    rdi,r14
    0x2238f13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2238df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> >
// XP2 pending 0x223b1f0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x223b1f0: push   rbp
    0x223b1f1: push   r15
    0x223b1f3: push   r14
    0x223b1f5: push   r13
    0x223b1f7: push   r12
    0x223b1f9: push   rbx
    0x223b1fa: sub    rsp,0x18
    0x223b1fe: mov    r14,rdx
    0x223b201: mov    r12,rsi
    0x223b204: mov    rbx,rdi
    0x223b207: mov    rax,QWORD PTR [rbx]
    0x223b20a: mov    r15,QWORD PTR [rax+0x18]
    0x223b20e: call   1f44fc0 <GameCore::Definition::ImprovementValidFeaturesPropertyBuilder::GetPropertySql()@plt>
    0x223b213: mov    edx,0xffffffff
    0x223b218: mov    rdi,rbx
    0x223b21b: mov    rsi,rax
    0x223b21e: call   r15
    0x223b221: mov    rbx,rax
    0x223b224: test   rbx,rbx
    0x223b227: je     223b2e8
    0x223b22d: mov    rdi,r12
    0x223b230: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223b235: mov    r15,rax
    0x223b238: mov    rdi,r12
    0x223b23b: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223b240: mov    r12,rax
    0x223b243: cmp    r15,r12
    0x223b246: je     223b2e0
    0x223b24c: mov    r13,rsp
    0x223b24f: mov    rdi,r13
    0x223b252: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x223b257: mov    rax,QWORD PTR [rbx]
    0x223b25a: mov    rbp,QWORD PTR [rax+0x68]
    0x223b25e: mov    rdi,QWORD PTR [r15]
    0x223b261: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223b266: mov    esi,0x1
    0x223b26b: mov    rdi,rbx
    0x223b26e: mov    edx,eax
    0x223b270: call   rbp
    0x223b272: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223b280: mov    rax,QWORD PTR [rbx]
    0x223b283: mov    rdi,rbx
    0x223b286: call   QWORD PTR [rax+0x20]
    0x223b289: test   al,al
    0x223b28b: je     223b2b7
    0x223b28d: mov    rax,QWORD PTR [rbx]
    0x223b290: xor    esi,esi
    0x223b292: mov    rdi,rbx
    0x223b295: call   QWORD PTR [rax+0xf8]
    0x223b29b: mov    rdi,r14
    0x223b29e: mov    esi,eax
    0x223b2a0: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x223b2a5: test   rax,rax
    0x223b2a8: je     223b280
    0x223b2aa: mov    rdi,r13
    0x223b2ad: mov    rsi,rax
    0x223b2b0: call   1f43f90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::push_back(GameCore::Definition::Feature const*)@plt>
    0x223b2b5: jmp    223b280
    0x223b2b7: mov    rdi,QWORD PTR [r15]
    0x223b2ba: mov    rsi,r13
    0x223b2bd: call   1fb4db0 <GameCore::Definition::ImprovementValidFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    0x223b2c2: mov    rax,QWORD PTR [rbx]
    0x223b2c5: mov    rdi,rbx
    0x223b2c8: call   QWORD PTR [rax+0x38]
    0x223b2cb: mov    rdi,r13
    0x223b2ce: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x223b2d3: add    r15,0x8
    0x223b2d7: cmp    r15,r12
    0x223b2da: jne    223b24f
    0x223b2e0: mov    rdi,rbx
    0x223b2e3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b2e8: add    rsp,0x18
    0x223b2ec: pop    rbx
    0x223b2ed: pop    r12
    0x223b2ef: pop    r13
    0x223b2f1: pop    r14
    0x223b2f3: pop    r15
    0x223b2f5: pop    rbp
    0x223b2f6: ret
    0x223b2f7: jmp    223b2fd
    0x223b2f9: jmp    223b2fd
    0x223b2fb: jmp    223b2fd
    0x223b2fd: mov    r14,rax
    0x223b300: mov    rdi,rsp
    0x223b303: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x223b308: mov    rdi,rbx
    0x223b30b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b310: mov    rdi,r14
    0x223b313: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223b1f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderCivilizationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >
// XP2 pending 0x223da80
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderCivilizationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & referencedDefinitions) {
    /* XP2 assembly
    0x223da80: push   rbp
    0x223da81: push   r15
    0x223da83: push   r14
    0x223da85: push   r13
    0x223da87: push   r12
    0x223da89: push   rbx
    0x223da8a: sub    rsp,0x18
    0x223da8e: mov    r14,rdx
    0x223da91: mov    r12,rsi
    0x223da94: mov    rbx,rdi
    0x223da97: mov    rax,QWORD PTR [rbx]
    0x223da9a: mov    r15,QWORD PTR [rax+0x18]
    0x223da9e: call   1ec72f0 <GameCore::Definition::LeaderCivilizationCollectionPropertyBuilder::GetPropertySql()@plt>
    0x223daa3: mov    edx,0xffffffff
    0x223daa8: mov    rdi,rbx
    0x223daab: mov    rsi,rax
    0x223daae: call   r15
    0x223dab1: mov    rbx,rax
    0x223dab4: test   rbx,rbx
    0x223dab7: je     223db78
    0x223dabd: mov    rdi,r12
    0x223dac0: call   1ee5dc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::begin()@plt>
    0x223dac5: mov    r15,rax
    0x223dac8: mov    rdi,r12
    0x223dacb: call   1e61f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::end()@plt>
    0x223dad0: mov    r12,rax
    0x223dad3: cmp    r15,r12
    0x223dad6: je     223db70
    0x223dadc: mov    r13,rsp
    0x223dadf: mov    rdi,r13
    0x223dae2: call   1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x223dae7: mov    rax,QWORD PTR [rbx]
    0x223daea: mov    rbp,QWORD PTR [rax+0x68]
    0x223daee: mov    rdi,QWORD PTR [r15]
    0x223daf1: call   1ef5d00 <GameCore::Definition::Leader::GetDatabaseRowId() const@plt>
    0x223daf6: mov    esi,0x1
    0x223dafb: mov    rdi,rbx
    0x223dafe: mov    edx,eax
    0x223db00: call   rbp
    0x223db02: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223db10: mov    rax,QWORD PTR [rbx]
    0x223db13: mov    rdi,rbx
    0x223db16: call   QWORD PTR [rax+0x20]
    0x223db19: test   al,al
    0x223db1b: je     223db47
    0x223db1d: mov    rax,QWORD PTR [rbx]
    0x223db20: xor    esi,esi
    0x223db22: mov    rdi,rbx
    0x223db25: call   QWORD PTR [rax+0xf8]
    0x223db2b: mov    rdi,r14
    0x223db2e: mov    esi,eax
    0x223db30: call   1ecebe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int) const@plt>
    0x223db35: test   rax,rax
    0x223db38: je     223db10
    0x223db3a: mov    rdi,r13
    0x223db3d: mov    rsi,rax
    0x223db40: call   1efbd00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::push_back(GameCore::Definition::Civilization const*)@plt>
    0x223db45: jmp    223db10
    0x223db47: mov    rdi,QWORD PTR [r15]
    0x223db4a: mov    rsi,r13
    0x223db4d: call   1e809a0 <GameCore::Definition::LeaderCivilizationCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Leader*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    0x223db52: mov    rax,QWORD PTR [rbx]
    0x223db55: mov    rdi,rbx
    0x223db58: call   QWORD PTR [rax+0x38]
    0x223db5b: mov    rdi,r13
    0x223db5e: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x223db63: add    r15,0x8
    0x223db67: cmp    r15,r12
    0x223db6a: jne    223dadf
    0x223db70: mov    rdi,rbx
    0x223db73: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223db78: add    rsp,0x18
    0x223db7c: pop    rbx
    0x223db7d: pop    r12
    0x223db7f: pop    r13
    0x223db81: pop    r14
    0x223db83: pop    r15
    0x223db85: pop    rbp
    0x223db86: ret
    0x223db87: jmp    223db8d
    0x223db89: jmp    223db8d
    0x223db8b: jmp    223db8d
    0x223db8d: mov    r14,rax
    0x223db90: mov    rdi,rsp
    0x223db93: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x223db98: mov    rdi,rbx
    0x223db9b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223dba0: mov    rdi,r14
    0x223dba3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223da80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader> >
// XP2 pending 0x223dcb0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> & referencedDefinitions) {
    /* XP2 assembly
    0x223dcb0: push   rbp
    0x223dcb1: push   r15
    0x223dcb3: push   r14
    0x223dcb5: push   r13
    0x223dcb7: push   r12
    0x223dcb9: push   rbx
    0x223dcba: sub    rsp,0x18
    0x223dcbe: mov    r14,rdx
    0x223dcc1: mov    r12,rsi
    0x223dcc4: mov    rbx,rdi
    0x223dcc7: mov    rax,QWORD PTR [rbx]
    0x223dcca: mov    r15,QWORD PTR [rax+0x18]
    0x223dcce: call   1e78cd0 <GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder::GetPropertySql()@plt>
    0x223dcd3: mov    edx,0xffffffff
    0x223dcd8: mov    rdi,rbx
    0x223dcdb: mov    rsi,rax
    0x223dcde: call   r15
    0x223dce1: mov    rbx,rax
    0x223dce4: test   rbx,rbx
    0x223dce7: je     223dda8
    0x223dced: mov    rdi,r12
    0x223dcf0: call   1ee5dc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::begin()@plt>
    0x223dcf5: mov    r15,rax
    0x223dcf8: mov    rdi,r12
    0x223dcfb: call   1e61f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::end()@plt>
    0x223dd00: mov    r12,rax
    0x223dd03: cmp    r15,r12
    0x223dd06: je     223dda0
    0x223dd0c: mov    r13,rsp
    0x223dd0f: mov    rdi,r13
    0x223dd12: call   1fa5c20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>::DefinitionReferenceCollection()@plt>
    0x223dd17: mov    rax,QWORD PTR [rbx]
    0x223dd1a: mov    rbp,QWORD PTR [rax+0x68]
    0x223dd1e: mov    rdi,QWORD PTR [r15]
    0x223dd21: call   1ef5d00 <GameCore::Definition::Leader::GetDatabaseRowId() const@plt>
    0x223dd26: mov    esi,0x1
    0x223dd2b: mov    rdi,rbx
    0x223dd2e: mov    edx,eax
    0x223dd30: call   rbp
    0x223dd32: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223dd40: mov    rax,QWORD PTR [rbx]
    0x223dd43: mov    rdi,rbx
    0x223dd46: call   QWORD PTR [rax+0x20]
    0x223dd49: test   al,al
    0x223dd4b: je     223dd77
    0x223dd4d: mov    rax,QWORD PTR [rbx]
    0x223dd50: xor    esi,esi
    0x223dd52: mov    rdi,rbx
    0x223dd55: call   QWORD PTR [rax+0xf8]
    0x223dd5b: mov    rdi,r14
    0x223dd5e: mov    esi,eax
    0x223dd60: call   1e37f80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::AtRow(int) const@plt>
    0x223dd65: test   rax,rax
    0x223dd68: je     223dd40
    0x223dd6a: mov    rdi,r13
    0x223dd6d: mov    rsi,rax
    0x223dd70: call   1e6c310 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>::push_back(GameCore::Definition::AgendaPreferredLeader const*)@plt>
    0x223dd75: jmp    223dd40
    0x223dd77: mov    rdi,QWORD PTR [r15]
    0x223dd7a: mov    rsi,r13
    0x223dd7d: call   1ed5f90 <GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Leader*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>&&)@plt>
    0x223dd82: mov    rax,QWORD PTR [rbx]
    0x223dd85: mov    rdi,rbx
    0x223dd88: call   QWORD PTR [rax+0x38]
    0x223dd8b: mov    rdi,r13
    0x223dd8e: call   1e0d5c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>::~DefinitionReferenceCollection()@plt>
    0x223dd93: add    r15,0x8
    0x223dd97: cmp    r15,r12
    0x223dd9a: jne    223dd0f
    0x223dda0: mov    rdi,rbx
    0x223dda3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223dda8: add    rsp,0x18
    0x223ddac: pop    rbx
    0x223ddad: pop    r12
    0x223ddaf: pop    r13
    0x223ddb1: pop    r14
    0x223ddb3: pop    r15
    0x223ddb5: pop    rbp
    0x223ddb6: ret
    0x223ddb7: jmp    223ddbd
    0x223ddb9: jmp    223ddbd
    0x223ddbb: jmp    223ddbd
    0x223ddbd: mov    r14,rax
    0x223ddc0: mov    rdi,rsp
    0x223ddc3: call   1e0d5c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>::~DefinitionReferenceCollection()@plt>
    0x223ddc8: mov    rdi,rbx
    0x223ddcb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ddd0: mov    rdi,r14
    0x223ddd3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223dcb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedDesertDesertCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >
// XP2 pending 0x223fa50
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedDesertDesertCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & referencedDefinitions) {
    /* XP2 assembly
    0x223fa50: push   rbp
    0x223fa51: push   r15
    0x223fa53: push   r14
    0x223fa55: push   r13
    0x223fa57: push   r12
    0x223fa59: push   rbx
    0x223fa5a: sub    rsp,0x18
    0x223fa5e: mov    r14,rdx
    0x223fa61: mov    r12,rsi
    0x223fa64: mov    rbx,rdi
    0x223fa67: mov    rax,QWORD PTR [rbx]
    0x223fa6a: mov    r15,QWORD PTR [rax+0x18]
    0x223fa6e: call   1e0abe0 <GameCore::Definition::NamedDesertDesertCivilizationsPropertyBuilder::GetPropertySql()@plt>
    0x223fa73: mov    edx,0xffffffff
    0x223fa78: mov    rdi,rbx
    0x223fa7b: mov    rsi,rax
    0x223fa7e: call   r15
    0x223fa81: mov    rbx,rax
    0x223fa84: test   rbx,rbx
    0x223fa87: je     223fb48
    0x223fa8d: mov    rdi,r12
    0x223fa90: call   1f938a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::begin()@plt>
    0x223fa95: mov    r15,rax
    0x223fa98: mov    rdi,r12
    0x223fa9b: call   1e2b200 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::end()@plt>
    0x223faa0: mov    r12,rax
    0x223faa3: cmp    r15,r12
    0x223faa6: je     223fb40
    0x223faac: mov    r13,rsp
    0x223faaf: mov    rdi,r13
    0x223fab2: call   1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x223fab7: mov    rax,QWORD PTR [rbx]
    0x223faba: mov    rbp,QWORD PTR [rax+0x68]
    0x223fabe: mov    rdi,QWORD PTR [r15]
    0x223fac1: call   1ef89d0 <GameCore::Definition::NamedDesert::GetDatabaseRowId() const@plt>
    0x223fac6: mov    esi,0x1
    0x223facb: mov    rdi,rbx
    0x223face: mov    edx,eax
    0x223fad0: call   rbp
    0x223fad2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223fae0: mov    rax,QWORD PTR [rbx]
    0x223fae3: mov    rdi,rbx
    0x223fae6: call   QWORD PTR [rax+0x20]
    0x223fae9: test   al,al
    0x223faeb: je     223fb17
    0x223faed: mov    rax,QWORD PTR [rbx]
    0x223faf0: xor    esi,esi
    0x223faf2: mov    rdi,rbx
    0x223faf5: call   QWORD PTR [rax+0xf8]
    0x223fafb: mov    rdi,r14
    0x223fafe: mov    esi,eax
    0x223fb00: call   1ecebe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int) const@plt>
    0x223fb05: test   rax,rax
    0x223fb08: je     223fae0
    0x223fb0a: mov    rdi,r13
    0x223fb0d: mov    rsi,rax
    0x223fb10: call   1efbd00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::push_back(GameCore::Definition::Civilization const*)@plt>
    0x223fb15: jmp    223fae0
    0x223fb17: mov    rdi,QWORD PTR [r15]
    0x223fb1a: mov    rsi,r13
    0x223fb1d: call   1f03340 <GameCore::Definition::NamedDesertDesertCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedDesert*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    0x223fb22: mov    rax,QWORD PTR [rbx]
    0x223fb25: mov    rdi,rbx
    0x223fb28: call   QWORD PTR [rax+0x38]
    0x223fb2b: mov    rdi,r13
    0x223fb2e: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x223fb33: add    r15,0x8
    0x223fb37: cmp    r15,r12
    0x223fb3a: jne    223faaf
    0x223fb40: mov    rdi,rbx
    0x223fb43: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223fb48: add    rsp,0x18
    0x223fb4c: pop    rbx
    0x223fb4d: pop    r12
    0x223fb4f: pop    r13
    0x223fb51: pop    r14
    0x223fb53: pop    r15
    0x223fb55: pop    rbp
    0x223fb56: ret
    0x223fb57: jmp    223fb5d
    0x223fb59: jmp    223fb5d
    0x223fb5b: jmp    223fb5d
    0x223fb5d: mov    r14,rax
    0x223fb60: mov    rdi,rsp
    0x223fb63: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x223fb68: mov    rdi,rbx
    0x223fb6b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223fb70: mov    rdi,r14
    0x223fb73: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223fa50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedLakeLakeCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >
// XP2 pending 0x223fd70
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedLakeLakeCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & referencedDefinitions) {
    /* XP2 assembly
    0x223fd70: push   rbp
    0x223fd71: push   r15
    0x223fd73: push   r14
    0x223fd75: push   r13
    0x223fd77: push   r12
    0x223fd79: push   rbx
    0x223fd7a: sub    rsp,0x18
    0x223fd7e: mov    r14,rdx
    0x223fd81: mov    r12,rsi
    0x223fd84: mov    rbx,rdi
    0x223fd87: mov    rax,QWORD PTR [rbx]
    0x223fd8a: mov    r15,QWORD PTR [rax+0x18]
    0x223fd8e: call   1eaf440 <GameCore::Definition::NamedLakeLakeCivilizationsPropertyBuilder::GetPropertySql()@plt>
    0x223fd93: mov    edx,0xffffffff
    0x223fd98: mov    rdi,rbx
    0x223fd9b: mov    rsi,rax
    0x223fd9e: call   r15
    0x223fda1: mov    rbx,rax
    0x223fda4: test   rbx,rbx
    0x223fda7: je     223fe68
    0x223fdad: mov    rdi,r12
    0x223fdb0: call   1f6ba50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::begin()@plt>
    0x223fdb5: mov    r15,rax
    0x223fdb8: mov    rdi,r12
    0x223fdbb: call   1e34730 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::end()@plt>
    0x223fdc0: mov    r12,rax
    0x223fdc3: cmp    r15,r12
    0x223fdc6: je     223fe60
    0x223fdcc: mov    r13,rsp
    0x223fdcf: mov    rdi,r13
    0x223fdd2: call   1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x223fdd7: mov    rax,QWORD PTR [rbx]
    0x223fdda: mov    rbp,QWORD PTR [rax+0x68]
    0x223fdde: mov    rdi,QWORD PTR [r15]
    0x223fde1: call   1fab240 <GameCore::Definition::NamedLake::GetDatabaseRowId() const@plt>
    0x223fde6: mov    esi,0x1
    0x223fdeb: mov    rdi,rbx
    0x223fdee: mov    edx,eax
    0x223fdf0: call   rbp
    0x223fdf2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223fe00: mov    rax,QWORD PTR [rbx]
    0x223fe03: mov    rdi,rbx
    0x223fe06: call   QWORD PTR [rax+0x20]
    0x223fe09: test   al,al
    0x223fe0b: je     223fe37
    0x223fe0d: mov    rax,QWORD PTR [rbx]
    0x223fe10: xor    esi,esi
    0x223fe12: mov    rdi,rbx
    0x223fe15: call   QWORD PTR [rax+0xf8]
    0x223fe1b: mov    rdi,r14
    0x223fe1e: mov    esi,eax
    0x223fe20: call   1ecebe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int) const@plt>
    0x223fe25: test   rax,rax
    0x223fe28: je     223fe00
    0x223fe2a: mov    rdi,r13
    0x223fe2d: mov    rsi,rax
    0x223fe30: call   1efbd00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::push_back(GameCore::Definition::Civilization const*)@plt>
    0x223fe35: jmp    223fe00
    0x223fe37: mov    rdi,QWORD PTR [r15]
    0x223fe3a: mov    rsi,r13
    0x223fe3d: call   1f10580 <GameCore::Definition::NamedLakeLakeCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedLake*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    0x223fe42: mov    rax,QWORD PTR [rbx]
    0x223fe45: mov    rdi,rbx
    0x223fe48: call   QWORD PTR [rax+0x38]
    0x223fe4b: mov    rdi,r13
    0x223fe4e: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x223fe53: add    r15,0x8
    0x223fe57: cmp    r15,r12
    0x223fe5a: jne    223fdcf
    0x223fe60: mov    rdi,rbx
    0x223fe63: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223fe68: add    rsp,0x18
    0x223fe6c: pop    rbx
    0x223fe6d: pop    r12
    0x223fe6f: pop    r13
    0x223fe71: pop    r14
    0x223fe73: pop    r15
    0x223fe75: pop    rbp
    0x223fe76: ret
    0x223fe77: jmp    223fe7d
    0x223fe79: jmp    223fe7d
    0x223fe7b: jmp    223fe7d
    0x223fe7d: mov    r14,rax
    0x223fe80: mov    rdi,rsp
    0x223fe83: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x223fe88: mov    rdi,rbx
    0x223fe8b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223fe90: mov    rdi,r14
    0x223fe93: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223fd70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedMountainMountainCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >
// XP2 pending 0x2240090
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedMountainMountainCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & referencedDefinitions) {
    /* XP2 assembly
    0x2240090: push   rbp
    0x2240091: push   r15
    0x2240093: push   r14
    0x2240095: push   r13
    0x2240097: push   r12
    0x2240099: push   rbx
    0x224009a: sub    rsp,0x18
    0x224009e: mov    r14,rdx
    0x22400a1: mov    r12,rsi
    0x22400a4: mov    rbx,rdi
    0x22400a7: mov    rax,QWORD PTR [rbx]
    0x22400aa: mov    r15,QWORD PTR [rax+0x18]
    0x22400ae: call   1f20660 <GameCore::Definition::NamedMountainMountainCivilizationsPropertyBuilder::GetPropertySql()@plt>
    0x22400b3: mov    edx,0xffffffff
    0x22400b8: mov    rdi,rbx
    0x22400bb: mov    rsi,rax
    0x22400be: call   r15
    0x22400c1: mov    rbx,rax
    0x22400c4: test   rbx,rbx
    0x22400c7: je     2240188
    0x22400cd: mov    rdi,r12
    0x22400d0: call   1f4db10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::begin()@plt>
    0x22400d5: mov    r15,rax
    0x22400d8: mov    rdi,r12
    0x22400db: call   1edaa30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::end()@plt>
    0x22400e0: mov    r12,rax
    0x22400e3: cmp    r15,r12
    0x22400e6: je     2240180
    0x22400ec: mov    r13,rsp
    0x22400ef: mov    rdi,r13
    0x22400f2: call   1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x22400f7: mov    rax,QWORD PTR [rbx]
    0x22400fa: mov    rbp,QWORD PTR [rax+0x68]
    0x22400fe: mov    rdi,QWORD PTR [r15]
    0x2240101: call   1ebca10 <GameCore::Definition::NamedMountain::GetDatabaseRowId() const@plt>
    0x2240106: mov    esi,0x1
    0x224010b: mov    rdi,rbx
    0x224010e: mov    edx,eax
    0x2240110: call   rbp
    0x2240112: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2240120: mov    rax,QWORD PTR [rbx]
    0x2240123: mov    rdi,rbx
    0x2240126: call   QWORD PTR [rax+0x20]
    0x2240129: test   al,al
    0x224012b: je     2240157
    0x224012d: mov    rax,QWORD PTR [rbx]
    0x2240130: xor    esi,esi
    0x2240132: mov    rdi,rbx
    0x2240135: call   QWORD PTR [rax+0xf8]
    0x224013b: mov    rdi,r14
    0x224013e: mov    esi,eax
    0x2240140: call   1ecebe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int) const@plt>
    0x2240145: test   rax,rax
    0x2240148: je     2240120
    0x224014a: mov    rdi,r13
    0x224014d: mov    rsi,rax
    0x2240150: call   1efbd00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::push_back(GameCore::Definition::Civilization const*)@plt>
    0x2240155: jmp    2240120
    0x2240157: mov    rdi,QWORD PTR [r15]
    0x224015a: mov    rsi,r13
    0x224015d: call   1f31cc0 <GameCore::Definition::NamedMountainMountainCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedMountain*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    0x2240162: mov    rax,QWORD PTR [rbx]
    0x2240165: mov    rdi,rbx
    0x2240168: call   QWORD PTR [rax+0x38]
    0x224016b: mov    rdi,r13
    0x224016e: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x2240173: add    r15,0x8
    0x2240177: cmp    r15,r12
    0x224017a: jne    22400ef
    0x2240180: mov    rdi,rbx
    0x2240183: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2240188: add    rsp,0x18
    0x224018c: pop    rbx
    0x224018d: pop    r12
    0x224018f: pop    r13
    0x2240191: pop    r14
    0x2240193: pop    r15
    0x2240195: pop    rbp
    0x2240196: ret
    0x2240197: jmp    224019d
    0x2240199: jmp    224019d
    0x224019b: jmp    224019d
    0x224019d: mov    r14,rax
    0x22401a0: mov    rdi,rsp
    0x22401a3: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x22401a8: mov    rdi,rbx
    0x22401ab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22401b0: mov    rdi,r14
    0x22401b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedOceanOceanCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >
// XP2 pending 0x22403b0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedOceanOceanCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & referencedDefinitions) {
    /* XP2 assembly
    0x22403b0: push   rbp
    0x22403b1: push   r15
    0x22403b3: push   r14
    0x22403b5: push   r13
    0x22403b7: push   r12
    0x22403b9: push   rbx
    0x22403ba: sub    rsp,0x18
    0x22403be: mov    r14,rdx
    0x22403c1: mov    r12,rsi
    0x22403c4: mov    rbx,rdi
    0x22403c7: mov    rax,QWORD PTR [rbx]
    0x22403ca: mov    r15,QWORD PTR [rax+0x18]
    0x22403ce: call   1e1d480 <GameCore::Definition::NamedOceanOceanCivilizationsPropertyBuilder::GetPropertySql()@plt>
    0x22403d3: mov    edx,0xffffffff
    0x22403d8: mov    rdi,rbx
    0x22403db: mov    rsi,rax
    0x22403de: call   r15
    0x22403e1: mov    rbx,rax
    0x22403e4: test   rbx,rbx
    0x22403e7: je     22404a8
    0x22403ed: mov    rdi,r12
    0x22403f0: call   1f31dd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::begin()@plt>
    0x22403f5: mov    r15,rax
    0x22403f8: mov    rdi,r12
    0x22403fb: call   1ea71f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::end()@plt>
    0x2240400: mov    r12,rax
    0x2240403: cmp    r15,r12
    0x2240406: je     22404a0
    0x224040c: mov    r13,rsp
    0x224040f: mov    rdi,r13
    0x2240412: call   1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240417: mov    rax,QWORD PTR [rbx]
    0x224041a: mov    rbp,QWORD PTR [rax+0x68]
    0x224041e: mov    rdi,QWORD PTR [r15]
    0x2240421: call   1f4d990 <GameCore::Definition::NamedOcean::GetDatabaseRowId() const@plt>
    0x2240426: mov    esi,0x1
    0x224042b: mov    rdi,rbx
    0x224042e: mov    edx,eax
    0x2240430: call   rbp
    0x2240432: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2240440: mov    rax,QWORD PTR [rbx]
    0x2240443: mov    rdi,rbx
    0x2240446: call   QWORD PTR [rax+0x20]
    0x2240449: test   al,al
    0x224044b: je     2240477
    0x224044d: mov    rax,QWORD PTR [rbx]
    0x2240450: xor    esi,esi
    0x2240452: mov    rdi,rbx
    0x2240455: call   QWORD PTR [rax+0xf8]
    0x224045b: mov    rdi,r14
    0x224045e: mov    esi,eax
    0x2240460: call   1ecebe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int) const@plt>
    0x2240465: test   rax,rax
    0x2240468: je     2240440
    0x224046a: mov    rdi,r13
    0x224046d: mov    rsi,rax
    0x2240470: call   1efbd00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::push_back(GameCore::Definition::Civilization const*)@plt>
    0x2240475: jmp    2240440
    0x2240477: mov    rdi,QWORD PTR [r15]
    0x224047a: mov    rsi,r13
    0x224047d: call   1f8aba0 <GameCore::Definition::NamedOceanOceanCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedOcean*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    0x2240482: mov    rax,QWORD PTR [rbx]
    0x2240485: mov    rdi,rbx
    0x2240488: call   QWORD PTR [rax+0x38]
    0x224048b: mov    rdi,r13
    0x224048e: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x2240493: add    r15,0x8
    0x2240497: cmp    r15,r12
    0x224049a: jne    224040f
    0x22404a0: mov    rdi,rbx
    0x22404a3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22404a8: add    rsp,0x18
    0x22404ac: pop    rbx
    0x22404ad: pop    r12
    0x22404af: pop    r13
    0x22404b1: pop    r14
    0x22404b3: pop    r15
    0x22404b5: pop    rbp
    0x22404b6: ret
    0x22404b7: jmp    22404bd
    0x22404b9: jmp    22404bd
    0x22404bb: jmp    22404bd
    0x22404bd: mov    r14,rax
    0x22404c0: mov    rdi,rsp
    0x22404c3: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x22404c8: mov    rdi,rbx
    0x22404cb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22404d0: mov    rdi,r14
    0x22404d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22403b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedRiverRiverCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >
// XP2 pending 0x22406d0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedRiverRiverCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & referencedDefinitions) {
    /* XP2 assembly
    0x22406d0: push   rbp
    0x22406d1: push   r15
    0x22406d3: push   r14
    0x22406d5: push   r13
    0x22406d7: push   r12
    0x22406d9: push   rbx
    0x22406da: sub    rsp,0x18
    0x22406de: mov    r14,rdx
    0x22406e1: mov    r12,rsi
    0x22406e4: mov    rbx,rdi
    0x22406e7: mov    rax,QWORD PTR [rbx]
    0x22406ea: mov    r15,QWORD PTR [rax+0x18]
    0x22406ee: call   1fa4480 <GameCore::Definition::NamedRiverRiverCivilizationsPropertyBuilder::GetPropertySql()@plt>
    0x22406f3: mov    edx,0xffffffff
    0x22406f8: mov    rdi,rbx
    0x22406fb: mov    rsi,rax
    0x22406fe: call   r15
    0x2240701: mov    rbx,rax
    0x2240704: test   rbx,rbx
    0x2240707: je     22407c8
    0x224070d: mov    rdi,r12
    0x2240710: call   1e07100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::begin()@plt>
    0x2240715: mov    r15,rax
    0x2240718: mov    rdi,r12
    0x224071b: call   1fb2bf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::end()@plt>
    0x2240720: mov    r12,rax
    0x2240723: cmp    r15,r12
    0x2240726: je     22407c0
    0x224072c: mov    r13,rsp
    0x224072f: mov    rdi,r13
    0x2240732: call   1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240737: mov    rax,QWORD PTR [rbx]
    0x224073a: mov    rbp,QWORD PTR [rax+0x68]
    0x224073e: mov    rdi,QWORD PTR [r15]
    0x2240741: call   1f04000 <GameCore::Definition::NamedRiver::GetDatabaseRowId() const@plt>
    0x2240746: mov    esi,0x1
    0x224074b: mov    rdi,rbx
    0x224074e: mov    edx,eax
    0x2240750: call   rbp
    0x2240752: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2240760: mov    rax,QWORD PTR [rbx]
    0x2240763: mov    rdi,rbx
    0x2240766: call   QWORD PTR [rax+0x20]
    0x2240769: test   al,al
    0x224076b: je     2240797
    0x224076d: mov    rax,QWORD PTR [rbx]
    0x2240770: xor    esi,esi
    0x2240772: mov    rdi,rbx
    0x2240775: call   QWORD PTR [rax+0xf8]
    0x224077b: mov    rdi,r14
    0x224077e: mov    esi,eax
    0x2240780: call   1ecebe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int) const@plt>
    0x2240785: test   rax,rax
    0x2240788: je     2240760
    0x224078a: mov    rdi,r13
    0x224078d: mov    rsi,rax
    0x2240790: call   1efbd00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::push_back(GameCore::Definition::Civilization const*)@plt>
    0x2240795: jmp    2240760
    0x2240797: mov    rdi,QWORD PTR [r15]
    0x224079a: mov    rsi,r13
    0x224079d: call   1e445c0 <GameCore::Definition::NamedRiverRiverCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedRiver*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    0x22407a2: mov    rax,QWORD PTR [rbx]
    0x22407a5: mov    rdi,rbx
    0x22407a8: call   QWORD PTR [rax+0x38]
    0x22407ab: mov    rdi,r13
    0x22407ae: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x22407b3: add    r15,0x8
    0x22407b7: cmp    r15,r12
    0x22407ba: jne    224072f
    0x22407c0: mov    rdi,rbx
    0x22407c3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22407c8: add    rsp,0x18
    0x22407cc: pop    rbx
    0x22407cd: pop    r12
    0x22407cf: pop    r13
    0x22407d1: pop    r14
    0x22407d3: pop    r15
    0x22407d5: pop    rbp
    0x22407d6: ret
    0x22407d7: jmp    22407dd
    0x22407d9: jmp    22407dd
    0x22407db: jmp    22407dd
    0x22407dd: mov    r14,rax
    0x22407e0: mov    rdi,rsp
    0x22407e3: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x22407e8: mov    rdi,rbx
    0x22407eb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22407f0: mov    rdi,r14
    0x22407f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22406d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedSeaSeaCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >
// XP2 pending 0x22409f0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedSeaSeaCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & referencedDefinitions) {
    /* XP2 assembly
    0x22409f0: push   rbp
    0x22409f1: push   r15
    0x22409f3: push   r14
    0x22409f5: push   r13
    0x22409f7: push   r12
    0x22409f9: push   rbx
    0x22409fa: sub    rsp,0x18
    0x22409fe: mov    r14,rdx
    0x2240a01: mov    r12,rsi
    0x2240a04: mov    rbx,rdi
    0x2240a07: mov    rax,QWORD PTR [rbx]
    0x2240a0a: mov    r15,QWORD PTR [rax+0x18]
    0x2240a0e: call   1fa78e0 <GameCore::Definition::NamedSeaSeaCivilizationsPropertyBuilder::GetPropertySql()@plt>
    0x2240a13: mov    edx,0xffffffff
    0x2240a18: mov    rdi,rbx
    0x2240a1b: mov    rsi,rax
    0x2240a1e: call   r15
    0x2240a21: mov    rbx,rax
    0x2240a24: test   rbx,rbx
    0x2240a27: je     2240ae8
    0x2240a2d: mov    rdi,r12
    0x2240a30: call   1ef2440 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::begin()@plt>
    0x2240a35: mov    r15,rax
    0x2240a38: mov    rdi,r12
    0x2240a3b: call   1e1bd20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::end()@plt>
    0x2240a40: mov    r12,rax
    0x2240a43: cmp    r15,r12
    0x2240a46: je     2240ae0
    0x2240a4c: mov    r13,rsp
    0x2240a4f: mov    rdi,r13
    0x2240a52: call   1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240a57: mov    rax,QWORD PTR [rbx]
    0x2240a5a: mov    rbp,QWORD PTR [rax+0x68]
    0x2240a5e: mov    rdi,QWORD PTR [r15]
    0x2240a61: call   1e28a40 <GameCore::Definition::NamedSea::GetDatabaseRowId() const@plt>
    0x2240a66: mov    esi,0x1
    0x2240a6b: mov    rdi,rbx
    0x2240a6e: mov    edx,eax
    0x2240a70: call   rbp
    0x2240a72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2240a80: mov    rax,QWORD PTR [rbx]
    0x2240a83: mov    rdi,rbx
    0x2240a86: call   QWORD PTR [rax+0x20]
    0x2240a89: test   al,al
    0x2240a8b: je     2240ab7
    0x2240a8d: mov    rax,QWORD PTR [rbx]
    0x2240a90: xor    esi,esi
    0x2240a92: mov    rdi,rbx
    0x2240a95: call   QWORD PTR [rax+0xf8]
    0x2240a9b: mov    rdi,r14
    0x2240a9e: mov    esi,eax
    0x2240aa0: call   1ecebe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int) const@plt>
    0x2240aa5: test   rax,rax
    0x2240aa8: je     2240a80
    0x2240aaa: mov    rdi,r13
    0x2240aad: mov    rsi,rax
    0x2240ab0: call   1efbd00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::push_back(GameCore::Definition::Civilization const*)@plt>
    0x2240ab5: jmp    2240a80
    0x2240ab7: mov    rdi,QWORD PTR [r15]
    0x2240aba: mov    rsi,r13
    0x2240abd: call   1e41f80 <GameCore::Definition::NamedSeaSeaCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedSea*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    0x2240ac2: mov    rax,QWORD PTR [rbx]
    0x2240ac5: mov    rdi,rbx
    0x2240ac8: call   QWORD PTR [rax+0x38]
    0x2240acb: mov    rdi,r13
    0x2240ace: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x2240ad3: add    r15,0x8
    0x2240ad7: cmp    r15,r12
    0x2240ada: jne    2240a4f
    0x2240ae0: mov    rdi,rbx
    0x2240ae3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2240ae8: add    rsp,0x18
    0x2240aec: pop    rbx
    0x2240aed: pop    r12
    0x2240aef: pop    r13
    0x2240af1: pop    r14
    0x2240af3: pop    r15
    0x2240af5: pop    rbp
    0x2240af6: ret
    0x2240af7: jmp    2240afd
    0x2240af9: jmp    2240afd
    0x2240afb: jmp    2240afd
    0x2240afd: mov    r14,rax
    0x2240b00: mov    rdi,rsp
    0x2240b03: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x2240b08: mov    rdi,rbx
    0x2240b0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2240b10: mov    rdi,r14
    0x2240b13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22409f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedVolcanoVolcanoCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >
// XP2 pending 0x2240d10
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedVolcanoVolcanoCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & referencedDefinitions) {
    /* XP2 assembly
    0x2240d10: push   rbp
    0x2240d11: push   r15
    0x2240d13: push   r14
    0x2240d15: push   r13
    0x2240d17: push   r12
    0x2240d19: push   rbx
    0x2240d1a: sub    rsp,0x18
    0x2240d1e: mov    r14,rdx
    0x2240d21: mov    r12,rsi
    0x2240d24: mov    rbx,rdi
    0x2240d27: mov    rax,QWORD PTR [rbx]
    0x2240d2a: mov    r15,QWORD PTR [rax+0x18]
    0x2240d2e: call   1f633f0 <GameCore::Definition::NamedVolcanoVolcanoCivilizationsPropertyBuilder::GetPropertySql()@plt>
    0x2240d33: mov    edx,0xffffffff
    0x2240d38: mov    rdi,rbx
    0x2240d3b: mov    rsi,rax
    0x2240d3e: call   r15
    0x2240d41: mov    rbx,rax
    0x2240d44: test   rbx,rbx
    0x2240d47: je     2240e08
    0x2240d4d: mov    rdi,r12
    0x2240d50: call   1f7c040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::begin()@plt>
    0x2240d55: mov    r15,rax
    0x2240d58: mov    rdi,r12
    0x2240d5b: call   1f8f370 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::end()@plt>
    0x2240d60: mov    r12,rax
    0x2240d63: cmp    r15,r12
    0x2240d66: je     2240e00
    0x2240d6c: mov    r13,rsp
    0x2240d6f: mov    rdi,r13
    0x2240d72: call   1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240d77: mov    rax,QWORD PTR [rbx]
    0x2240d7a: mov    rbp,QWORD PTR [rax+0x68]
    0x2240d7e: mov    rdi,QWORD PTR [r15]
    0x2240d81: call   1f813c0 <GameCore::Definition::NamedVolcano::GetDatabaseRowId() const@plt>
    0x2240d86: mov    esi,0x1
    0x2240d8b: mov    rdi,rbx
    0x2240d8e: mov    edx,eax
    0x2240d90: call   rbp
    0x2240d92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2240da0: mov    rax,QWORD PTR [rbx]
    0x2240da3: mov    rdi,rbx
    0x2240da6: call   QWORD PTR [rax+0x20]
    0x2240da9: test   al,al
    0x2240dab: je     2240dd7
    0x2240dad: mov    rax,QWORD PTR [rbx]
    0x2240db0: xor    esi,esi
    0x2240db2: mov    rdi,rbx
    0x2240db5: call   QWORD PTR [rax+0xf8]
    0x2240dbb: mov    rdi,r14
    0x2240dbe: mov    esi,eax
    0x2240dc0: call   1ecebe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int) const@plt>
    0x2240dc5: test   rax,rax
    0x2240dc8: je     2240da0
    0x2240dca: mov    rdi,r13
    0x2240dcd: mov    rsi,rax
    0x2240dd0: call   1efbd00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::push_back(GameCore::Definition::Civilization const*)@plt>
    0x2240dd5: jmp    2240da0
    0x2240dd7: mov    rdi,QWORD PTR [r15]
    0x2240dda: mov    rsi,r13
    0x2240ddd: call   1f2aba0 <GameCore::Definition::NamedVolcanoVolcanoCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedVolcano*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    0x2240de2: mov    rax,QWORD PTR [rbx]
    0x2240de5: mov    rdi,rbx
    0x2240de8: call   QWORD PTR [rax+0x38]
    0x2240deb: mov    rdi,r13
    0x2240dee: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x2240df3: add    r15,0x8
    0x2240df7: cmp    r15,r12
    0x2240dfa: jne    2240d6f
    0x2240e00: mov    rdi,rbx
    0x2240e03: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2240e08: add    rsp,0x18
    0x2240e0c: pop    rbx
    0x2240e0d: pop    r12
    0x2240e0f: pop    r13
    0x2240e11: pop    r14
    0x2240e13: pop    r15
    0x2240e15: pop    rbp
    0x2240e16: ret
    0x2240e17: jmp    2240e1d
    0x2240e19: jmp    2240e1d
    0x2240e1b: jmp    2240e1d
    0x2240e1d: mov    r14,rax
    0x2240e20: mov    rdi,rsp
    0x2240e23: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x2240e28: mov    rdi,rbx
    0x2240e2b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2240e30: mov    rdi,r14
    0x2240e33: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Project_XP2EmergencyScoreCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource> >
// XP2 pending 0x2243bc0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Project_XP2EmergencyScoreCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> & referencedDefinitions) {
    /* XP2 assembly
    0x2243bc0: push   rbp
    0x2243bc1: push   r15
    0x2243bc3: push   r14
    0x2243bc5: push   r13
    0x2243bc7: push   r12
    0x2243bc9: push   rbx
    0x2243bca: sub    rsp,0x18
    0x2243bce: mov    r14,rdx
    0x2243bd1: mov    r12,rsi
    0x2243bd4: mov    rbx,rdi
    0x2243bd7: mov    rax,QWORD PTR [rbx]
    0x2243bda: mov    r15,QWORD PTR [rax+0x18]
    0x2243bde: call   1e12090 <GameCore::Definition::Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x2243be3: mov    edx,0xffffffff
    0x2243be8: mov    rdi,rbx
    0x2243beb: mov    rsi,rax
    0x2243bee: call   r15
    0x2243bf1: mov    rbx,rax
    0x2243bf4: test   rbx,rbx
    0x2243bf7: je     2243cb8
    0x2243bfd: mov    rdi,r12
    0x2243c00: call   1f6be00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::begin()@plt>
    0x2243c05: mov    r15,rax
    0x2243c08: mov    rdi,r12
    0x2243c0b: call   1f5b440 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::end()@plt>
    0x2243c10: mov    r12,rax
    0x2243c13: cmp    r15,r12
    0x2243c16: je     2243cb0
    0x2243c1c: mov    r13,rsp
    0x2243c1f: mov    rdi,r13
    0x2243c22: call   1f002a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::DefinitionReferenceCollection()@plt>
    0x2243c27: mov    rax,QWORD PTR [rbx]
    0x2243c2a: mov    rbp,QWORD PTR [rax+0x68]
    0x2243c2e: mov    rdi,QWORD PTR [r15]
    0x2243c31: call   1e9bbf0 <GameCore::Definition::Project_XP2::GetDatabaseRowId() const@plt>
    0x2243c36: mov    esi,0x1
    0x2243c3b: mov    rdi,rbx
    0x2243c3e: mov    edx,eax
    0x2243c40: call   rbp
    0x2243c42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2243c50: mov    rax,QWORD PTR [rbx]
    0x2243c53: mov    rdi,rbx
    0x2243c56: call   QWORD PTR [rax+0x20]
    0x2243c59: test   al,al
    0x2243c5b: je     2243c87
    0x2243c5d: mov    rax,QWORD PTR [rbx]
    0x2243c60: xor    esi,esi
    0x2243c62: mov    rdi,rbx
    0x2243c65: call   QWORD PTR [rax+0xf8]
    0x2243c6b: mov    rdi,r14
    0x2243c6e: mov    esi,eax
    0x2243c70: call   1f1f430 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::AtRow(int) const@plt>
    0x2243c75: test   rax,rax
    0x2243c78: je     2243c50
    0x2243c7a: mov    rdi,r13
    0x2243c7d: mov    rsi,rax
    0x2243c80: call   1e76170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::push_back(GameCore::Definition::EmergencyScoreSource const*)@plt>
    0x2243c85: jmp    2243c50
    0x2243c87: mov    rdi,QWORD PTR [r15]
    0x2243c8a: mov    rsi,r13
    0x2243c8d: call   1f89920 <GameCore::Definition::Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>&&)@plt>
    0x2243c92: mov    rax,QWORD PTR [rbx]
    0x2243c95: mov    rdi,rbx
    0x2243c98: call   QWORD PTR [rax+0x38]
    0x2243c9b: mov    rdi,r13
    0x2243c9e: call   1eb3180 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::~DefinitionReferenceCollection()@plt>
    0x2243ca3: add    r15,0x8
    0x2243ca7: cmp    r15,r12
    0x2243caa: jne    2243c1f
    0x2243cb0: mov    rdi,rbx
    0x2243cb3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2243cb8: add    rsp,0x18
    0x2243cbc: pop    rbx
    0x2243cbd: pop    r12
    0x2243cbf: pop    r13
    0x2243cc1: pop    r14
    0x2243cc3: pop    r15
    0x2243cc5: pop    rbp
    0x2243cc6: ret
    0x2243cc7: jmp    2243ccd
    0x2243cc9: jmp    2243ccd
    0x2243ccb: jmp    2243ccd
    0x2243ccd: mov    r14,rax
    0x2243cd0: mov    rdi,rsp
    0x2243cd3: call   1eb3180 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::~DefinitionReferenceCollection()@plt>
    0x2243cd8: mov    rdi,rbx
    0x2243cdb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2243ce0: mov    rdi,r14
    0x2243ce3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaForCivicAgendaTagCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag> >
// XP2 pending 0x2244750
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaForCivicAgendaTagCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> & referencedDefinitions) {
    /* XP2 assembly
    0x2244750: push   rbp
    0x2244751: push   r15
    0x2244753: push   r14
    0x2244755: push   r13
    0x2244757: push   r12
    0x2244759: push   rbx
    0x224475a: sub    rsp,0x18
    0x224475e: mov    r14,rdx
    0x2244761: mov    r12,rsi
    0x2244764: mov    rbx,rdi
    0x2244767: mov    rax,QWORD PTR [rbx]
    0x224476a: mov    r15,QWORD PTR [rax+0x18]
    0x224476e: call   1f7e650 <GameCore::Definition::RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2244773: mov    edx,0xffffffff
    0x2244778: mov    rdi,rbx
    0x224477b: mov    rsi,rax
    0x224477e: call   r15
    0x2244781: mov    rbx,rax
    0x2244784: test   rbx,rbx
    0x2244787: je     2244848
    0x224478d: mov    rdi,r12
    0x2244790: call   1f95950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::begin()@plt>
    0x2244795: mov    r15,rax
    0x2244798: mov    rdi,r12
    0x224479b: call   1e23800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::end()@plt>
    0x22447a0: mov    r12,rax
    0x22447a3: cmp    r15,r12
    0x22447a6: je     2244840
    0x22447ac: mov    r13,rsp
    0x22447af: mov    rdi,r13
    0x22447b2: call   1f4a0d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::DefinitionReferenceCollection()@plt>
    0x22447b7: mov    rax,QWORD PTR [rbx]
    0x22447ba: mov    rbp,QWORD PTR [rax+0x68]
    0x22447be: mov    rdi,QWORD PTR [r15]
    0x22447c1: call   1edccc0 <GameCore::Definition::RandomAgendaForCivic::GetDatabaseRowId() const@plt>
    0x22447c6: mov    esi,0x1
    0x22447cb: mov    rdi,rbx
    0x22447ce: mov    edx,eax
    0x22447d0: call   rbp
    0x22447d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22447e0: mov    rax,QWORD PTR [rbx]
    0x22447e3: mov    rdi,rbx
    0x22447e6: call   QWORD PTR [rax+0x20]
    0x22447e9: test   al,al
    0x22447eb: je     2244817
    0x22447ed: mov    rax,QWORD PTR [rbx]
    0x22447f0: xor    esi,esi
    0x22447f2: mov    rdi,rbx
    0x22447f5: call   QWORD PTR [rax+0xf8]
    0x22447fb: mov    rdi,r14
    0x22447fe: mov    esi,eax
    0x2244800: call   1f30260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::AtRow(int) const@plt>
    0x2244805: test   rax,rax
    0x2244808: je     22447e0
    0x224480a: mov    rdi,r13
    0x224480d: mov    rsi,rax
    0x2244810: call   1e7b400 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::push_back(GameCore::Definition::AgendaTag const*)@plt>
    0x2244815: jmp    22447e0
    0x2244817: mov    rdi,QWORD PTR [r15]
    0x224481a: mov    rsi,r13
    0x224481d: call   1f34850 <GameCore::Definition::RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>&&)@plt>
    0x2244822: mov    rax,QWORD PTR [rbx]
    0x2244825: mov    rdi,rbx
    0x2244828: call   QWORD PTR [rax+0x38]
    0x224482b: mov    rdi,r13
    0x224482e: call   1f11930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::~DefinitionReferenceCollection()@plt>
    0x2244833: add    r15,0x8
    0x2244837: cmp    r15,r12
    0x224483a: jne    22447af
    0x2244840: mov    rdi,rbx
    0x2244843: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244848: add    rsp,0x18
    0x224484c: pop    rbx
    0x224484d: pop    r12
    0x224484f: pop    r13
    0x2244851: pop    r14
    0x2244853: pop    r15
    0x2244855: pop    rbp
    0x2244856: ret
    0x2244857: jmp    224485d
    0x2244859: jmp    224485d
    0x224485b: jmp    224485d
    0x224485d: mov    r14,rax
    0x2244860: mov    rdi,rsp
    0x2244863: call   1f11930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::~DefinitionReferenceCollection()@plt>
    0x2244868: mov    rdi,rbx
    0x224486b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244870: mov    rdi,r14
    0x2244873: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaInEraAgendaTagCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag> >
// XP2 pending 0x2244b10
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaInEraAgendaTagCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> & referencedDefinitions) {
    /* XP2 assembly
    0x2244b10: push   rbp
    0x2244b11: push   r15
    0x2244b13: push   r14
    0x2244b15: push   r13
    0x2244b17: push   r12
    0x2244b19: push   rbx
    0x2244b1a: sub    rsp,0x18
    0x2244b1e: mov    r14,rdx
    0x2244b21: mov    r12,rsi
    0x2244b24: mov    rbx,rdi
    0x2244b27: mov    rax,QWORD PTR [rbx]
    0x2244b2a: mov    r15,QWORD PTR [rax+0x18]
    0x2244b2e: call   1f3fd70 <GameCore::Definition::RandomAgendaInEraAgendaTagCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2244b33: mov    edx,0xffffffff
    0x2244b38: mov    rdi,rbx
    0x2244b3b: mov    rsi,rax
    0x2244b3e: call   r15
    0x2244b41: mov    rbx,rax
    0x2244b44: test   rbx,rbx
    0x2244b47: je     2244c08
    0x2244b4d: mov    rdi,r12
    0x2244b50: call   1e0abf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::begin()@plt>
    0x2244b55: mov    r15,rax
    0x2244b58: mov    rdi,r12
    0x2244b5b: call   1f02b30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::end()@plt>
    0x2244b60: mov    r12,rax
    0x2244b63: cmp    r15,r12
    0x2244b66: je     2244c00
    0x2244b6c: mov    r13,rsp
    0x2244b6f: mov    rdi,r13
    0x2244b72: call   1f4a0d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::DefinitionReferenceCollection()@plt>
    0x2244b77: mov    rax,QWORD PTR [rbx]
    0x2244b7a: mov    rbp,QWORD PTR [rax+0x68]
    0x2244b7e: mov    rdi,QWORD PTR [r15]
    0x2244b81: call   1f96970 <GameCore::Definition::RandomAgendaInEra::GetDatabaseRowId() const@plt>
    0x2244b86: mov    esi,0x1
    0x2244b8b: mov    rdi,rbx
    0x2244b8e: mov    edx,eax
    0x2244b90: call   rbp
    0x2244b92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2244ba0: mov    rax,QWORD PTR [rbx]
    0x2244ba3: mov    rdi,rbx
    0x2244ba6: call   QWORD PTR [rax+0x20]
    0x2244ba9: test   al,al
    0x2244bab: je     2244bd7
    0x2244bad: mov    rax,QWORD PTR [rbx]
    0x2244bb0: xor    esi,esi
    0x2244bb2: mov    rdi,rbx
    0x2244bb5: call   QWORD PTR [rax+0xf8]
    0x2244bbb: mov    rdi,r14
    0x2244bbe: mov    esi,eax
    0x2244bc0: call   1f30260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::AtRow(int) const@plt>
    0x2244bc5: test   rax,rax
    0x2244bc8: je     2244ba0
    0x2244bca: mov    rdi,r13
    0x2244bcd: mov    rsi,rax
    0x2244bd0: call   1e7b400 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::push_back(GameCore::Definition::AgendaTag const*)@plt>
    0x2244bd5: jmp    2244ba0
    0x2244bd7: mov    rdi,QWORD PTR [r15]
    0x2244bda: mov    rsi,r13
    0x2244bdd: call   1eb50e0 <GameCore::Definition::RandomAgendaInEraAgendaTagCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>&&)@plt>
    0x2244be2: mov    rax,QWORD PTR [rbx]
    0x2244be5: mov    rdi,rbx
    0x2244be8: call   QWORD PTR [rax+0x38]
    0x2244beb: mov    rdi,r13
    0x2244bee: call   1f11930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::~DefinitionReferenceCollection()@plt>
    0x2244bf3: add    r15,0x8
    0x2244bf7: cmp    r15,r12
    0x2244bfa: jne    2244b6f
    0x2244c00: mov    rdi,rbx
    0x2244c03: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244c08: add    rsp,0x18
    0x2244c0c: pop    rbx
    0x2244c0d: pop    r12
    0x2244c0f: pop    r13
    0x2244c11: pop    r14
    0x2244c13: pop    r15
    0x2244c15: pop    rbp
    0x2244c16: ret
    0x2244c17: jmp    2244c1d
    0x2244c19: jmp    2244c1d
    0x2244c1b: jmp    2244c1d
    0x2244c1d: mov    r14,rax
    0x2244c20: mov    rdi,rsp
    0x2244c23: call   1f11930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::~DefinitionReferenceCollection()@plt>
    0x2244c28: mov    rdi,rbx
    0x2244c2b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244c30: mov    rdi,r14
    0x2244c33: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResolutionAiChangeCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange> >
// XP2 pending 0x226b210
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResolutionAiChangeCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> & referencedDefinitions) {
    /* XP2 assembly
    0x226b210: push   rbp
    0x226b211: push   r15
    0x226b213: push   r14
    0x226b215: push   r13
    0x226b217: push   r12
    0x226b219: push   rbx
    0x226b21a: sub    rsp,0x18
    0x226b21e: mov    r14,rdx
    0x226b221: mov    r12,rsi
    0x226b224: mov    rbx,rdi
    0x226b227: mov    rax,QWORD PTR [rbx]
    0x226b22a: mov    r15,QWORD PTR [rax+0x18]
    0x226b22e: call   1f05200 <GameCore::Definition::ResolutionAiChangeCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x226b233: mov    edx,0xffffffff
    0x226b238: mov    rdi,rbx
    0x226b23b: mov    rsi,rax
    0x226b23e: call   r15
    0x226b241: mov    rbx,rax
    0x226b244: test   rbx,rbx
    0x226b247: je     226b308
    0x226b24d: mov    rdi,r12
    0x226b250: call   1f6c2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::begin()@plt>
    0x226b255: mov    r15,rax
    0x226b258: mov    rdi,r12
    0x226b25b: call   1ed8e10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::end()@plt>
    0x226b260: mov    r12,rax
    0x226b263: cmp    r15,r12
    0x226b266: je     226b300
    0x226b26c: mov    r13,rsp
    0x226b26f: mov    rdi,r13
    0x226b272: call   1e0ac60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::DefinitionReferenceCollection()@plt>
    0x226b277: mov    rax,QWORD PTR [rbx]
    0x226b27a: mov    rbp,QWORD PTR [rax+0x68]
    0x226b27e: mov    rdi,QWORD PTR [r15]
    0x226b281: call   1ebe5e0 <GameCore::Definition::Resolution::GetDatabaseRowId() const@plt>
    0x226b286: mov    esi,0x1
    0x226b28b: mov    rdi,rbx
    0x226b28e: mov    edx,eax
    0x226b290: call   rbp
    0x226b292: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226b2a0: mov    rax,QWORD PTR [rbx]
    0x226b2a3: mov    rdi,rbx
    0x226b2a6: call   QWORD PTR [rax+0x20]
    0x226b2a9: test   al,al
    0x226b2ab: je     226b2d7
    0x226b2ad: mov    rax,QWORD PTR [rbx]
    0x226b2b0: xor    esi,esi
    0x226b2b2: mov    rdi,rbx
    0x226b2b5: call   QWORD PTR [rax+0xf8]
    0x226b2bb: mov    rdi,r14
    0x226b2be: mov    esi,eax
    0x226b2c0: call   1f4a1a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::AtRow(int) const@plt>
    0x226b2c5: test   rax,rax
    0x226b2c8: je     226b2a0
    0x226b2ca: mov    rdi,r13
    0x226b2cd: mov    rsi,rax
    0x226b2d0: call   1ed0120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::push_back(GameCore::Definition::CongressAiChange const*)@plt>
    0x226b2d5: jmp    226b2a0
    0x226b2d7: mov    rdi,QWORD PTR [r15]
    0x226b2da: mov    rsi,r13
    0x226b2dd: call   1e17f30 <GameCore::Definition::ResolutionAiChangeCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resolution*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>&&)@plt>
    0x226b2e2: mov    rax,QWORD PTR [rbx]
    0x226b2e5: mov    rdi,rbx
    0x226b2e8: call   QWORD PTR [rax+0x38]
    0x226b2eb: mov    rdi,r13
    0x226b2ee: call   1f52a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::~DefinitionReferenceCollection()@plt>
    0x226b2f3: add    r15,0x8
    0x226b2f7: cmp    r15,r12
    0x226b2fa: jne    226b26f
    0x226b300: mov    rdi,rbx
    0x226b303: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226b308: add    rsp,0x18
    0x226b30c: pop    rbx
    0x226b30d: pop    r12
    0x226b30f: pop    r13
    0x226b311: pop    r14
    0x226b313: pop    r15
    0x226b315: pop    rbp
    0x226b316: ret
    0x226b317: jmp    226b31d
    0x226b319: jmp    226b31d
    0x226b31b: jmp    226b31d
    0x226b31d: mov    r14,rax
    0x226b320: mov    rdi,rsp
    0x226b323: call   1f52a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::~DefinitionReferenceCollection()@plt>
    0x226b328: mov    rdi,rbx
    0x226b32b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226b330: mov    rdi,r14
    0x226b333: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226b210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyBoostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost> >
// XP2 pending 0x2270b90
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyBoostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & referencedDefinitions) {
    /* XP2 assembly
    0x2270b90: push   rbp
    0x2270b91: push   r15
    0x2270b93: push   r14
    0x2270b95: push   r13
    0x2270b97: push   r12
    0x2270b99: push   rbx
    0x2270b9a: sub    rsp,0x18
    0x2270b9e: mov    r14,rdx
    0x2270ba1: mov    r12,rsi
    0x2270ba4: mov    rbx,rdi
    0x2270ba7: mov    rax,QWORD PTR [rbx]
    0x2270baa: mov    r15,QWORD PTR [rax+0x18]
    0x2270bae: call   1e24180 <GameCore::Definition::TechnologyBoostCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x2270bb3: mov    edx,0xffffffff
    0x2270bb8: mov    rdi,rbx
    0x2270bbb: mov    rsi,rax
    0x2270bbe: call   r15
    0x2270bc1: mov    rbx,rax
    0x2270bc4: test   rbx,rbx
    0x2270bc7: je     2270c88
    0x2270bcd: mov    rdi,r12
    0x2270bd0: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x2270bd5: mov    r15,rax
    0x2270bd8: mov    rdi,r12
    0x2270bdb: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x2270be0: mov    r12,rax
    0x2270be3: cmp    r15,r12
    0x2270be6: je     2270c80
    0x2270bec: mov    r13,rsp
    0x2270bef: mov    rdi,r13
    0x2270bf2: call   1ef0d90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::DefinitionReferenceCollection()@plt>
    0x2270bf7: mov    rax,QWORD PTR [rbx]
    0x2270bfa: mov    rbp,QWORD PTR [rax+0x68]
    0x2270bfe: mov    rdi,QWORD PTR [r15]
    0x2270c01: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x2270c06: mov    esi,0x1
    0x2270c0b: mov    rdi,rbx
    0x2270c0e: mov    edx,eax
    0x2270c10: call   rbp
    0x2270c12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2270c20: mov    rax,QWORD PTR [rbx]
    0x2270c23: mov    rdi,rbx
    0x2270c26: call   QWORD PTR [rax+0x20]
    0x2270c29: test   al,al
    0x2270c2b: je     2270c57
    0x2270c2d: mov    rax,QWORD PTR [rbx]
    0x2270c30: xor    esi,esi
    0x2270c32: mov    rdi,rbx
    0x2270c35: call   QWORD PTR [rax+0xf8]
    0x2270c3b: mov    rdi,r14
    0x2270c3e: mov    esi,eax
    0x2270c40: call   1e7bf30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::AtRow(int) const@plt>
    0x2270c45: test   rax,rax
    0x2270c48: je     2270c20
    0x2270c4a: mov    rdi,r13
    0x2270c4d: mov    rsi,rax
    0x2270c50: call   1f607c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::push_back(GameCore::Definition::Boost const*)@plt>
    0x2270c55: jmp    2270c20
    0x2270c57: mov    rdi,QWORD PTR [r15]
    0x2270c5a: mov    rsi,r13
    0x2270c5d: call   1ec9050 <GameCore::Definition::TechnologyBoostCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>&&)@plt>
    0x2270c62: mov    rax,QWORD PTR [rbx]
    0x2270c65: mov    rdi,rbx
    0x2270c68: call   QWORD PTR [rax+0x38]
    0x2270c6b: mov    rdi,r13
    0x2270c6e: call   1f41690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::~DefinitionReferenceCollection()@plt>
    0x2270c73: add    r15,0x8
    0x2270c77: cmp    r15,r12
    0x2270c7a: jne    2270bef
    0x2270c80: mov    rdi,rbx
    0x2270c83: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270c88: add    rsp,0x18
    0x2270c8c: pop    rbx
    0x2270c8d: pop    r12
    0x2270c8f: pop    r13
    0x2270c91: pop    r14
    0x2270c93: pop    r15
    0x2270c95: pop    rbp
    0x2270c96: ret
    0x2270c97: jmp    2270c9d
    0x2270c99: jmp    2270c9d
    0x2270c9b: jmp    2270c9d
    0x2270c9d: mov    r14,rax
    0x2270ca0: mov    rdi,rsp
    0x2270ca3: call   1f41690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::~DefinitionReferenceCollection()@plt>
    0x2270ca8: mov    rdi,rbx
    0x2270cab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270cb0: mov    rdi,r14
    0x2270cb3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270b90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >
// XP2 pending 0x2270cc0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2270cc0: push   rbp
    0x2270cc1: push   r15
    0x2270cc3: push   r14
    0x2270cc5: push   r13
    0x2270cc7: push   r12
    0x2270cc9: push   rbx
    0x2270cca: sub    rsp,0x18
    0x2270cce: mov    r14,rdx
    0x2270cd1: mov    r12,rsi
    0x2270cd4: mov    rbx,rdi
    0x2270cd7: mov    rax,QWORD PTR [rbx]
    0x2270cda: mov    r15,QWORD PTR [rax+0x18]
    0x2270cde: call   1f3b2a0 <GameCore::Definition::TechnologyBuildingCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x2270ce3: mov    edx,0xffffffff
    0x2270ce8: mov    rdi,rbx
    0x2270ceb: mov    rsi,rax
    0x2270cee: call   r15
    0x2270cf1: mov    rbx,rax
    0x2270cf4: test   rbx,rbx
    0x2270cf7: je     2270db8
    0x2270cfd: mov    rdi,r12
    0x2270d00: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x2270d05: mov    r15,rax
    0x2270d08: mov    rdi,r12
    0x2270d0b: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x2270d10: mov    r12,rax
    0x2270d13: cmp    r15,r12
    0x2270d16: je     2270db0
    0x2270d1c: mov    r13,rsp
    0x2270d1f: mov    rdi,r13
    0x2270d22: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x2270d27: mov    rax,QWORD PTR [rbx]
    0x2270d2a: mov    rbp,QWORD PTR [rax+0x68]
    0x2270d2e: mov    rdi,QWORD PTR [r15]
    0x2270d31: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x2270d36: mov    esi,0x1
    0x2270d3b: mov    rdi,rbx
    0x2270d3e: mov    edx,eax
    0x2270d40: call   rbp
    0x2270d42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2270d50: mov    rax,QWORD PTR [rbx]
    0x2270d53: mov    rdi,rbx
    0x2270d56: call   QWORD PTR [rax+0x20]
    0x2270d59: test   al,al
    0x2270d5b: je     2270d87
    0x2270d5d: mov    rax,QWORD PTR [rbx]
    0x2270d60: xor    esi,esi
    0x2270d62: mov    rdi,rbx
    0x2270d65: call   QWORD PTR [rax+0xf8]
    0x2270d6b: mov    rdi,r14
    0x2270d6e: mov    esi,eax
    0x2270d70: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2270d75: test   rax,rax
    0x2270d78: je     2270d50
    0x2270d7a: mov    rdi,r13
    0x2270d7d: mov    rsi,rax
    0x2270d80: call   1f5bd80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::push_back(GameCore::Definition::Building const*)@plt>
    0x2270d85: jmp    2270d50
    0x2270d87: mov    rdi,QWORD PTR [r15]
    0x2270d8a: mov    rsi,r13
    0x2270d8d: call   1f4f3b0 <GameCore::Definition::TechnologyBuildingCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    0x2270d92: mov    rax,QWORD PTR [rbx]
    0x2270d95: mov    rdi,rbx
    0x2270d98: call   QWORD PTR [rax+0x38]
    0x2270d9b: mov    rdi,r13
    0x2270d9e: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2270da3: add    r15,0x8
    0x2270da7: cmp    r15,r12
    0x2270daa: jne    2270d1f
    0x2270db0: mov    rdi,rbx
    0x2270db3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270db8: add    rsp,0x18
    0x2270dbc: pop    rbx
    0x2270dbd: pop    r12
    0x2270dbf: pop    r13
    0x2270dc1: pop    r14
    0x2270dc3: pop    r15
    0x2270dc5: pop    rbp
    0x2270dc6: ret
    0x2270dc7: jmp    2270dcd
    0x2270dc9: jmp    2270dcd
    0x2270dcb: jmp    2270dcd
    0x2270dcd: mov    r14,rax
    0x2270dd0: mov    rdi,rsp
    0x2270dd3: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2270dd8: mov    rdi,rbx
    0x2270ddb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270de0: mov    rdi,r14
    0x2270de3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyDistrictCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District> >
// XP2 pending 0x2270df0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyDistrictCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2270df0: push   rbp
    0x2270df1: push   r15
    0x2270df3: push   r14
    0x2270df5: push   r13
    0x2270df7: push   r12
    0x2270df9: push   rbx
    0x2270dfa: sub    rsp,0x18
    0x2270dfe: mov    r14,rdx
    0x2270e01: mov    r12,rsi
    0x2270e04: mov    rbx,rdi
    0x2270e07: mov    rax,QWORD PTR [rbx]
    0x2270e0a: mov    r15,QWORD PTR [rax+0x18]
    0x2270e0e: call   1f10160 <GameCore::Definition::TechnologyDistrictCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x2270e13: mov    edx,0xffffffff
    0x2270e18: mov    rdi,rbx
    0x2270e1b: mov    rsi,rax
    0x2270e1e: call   r15
    0x2270e21: mov    rbx,rax
    0x2270e24: test   rbx,rbx
    0x2270e27: je     2270ee8
    0x2270e2d: mov    rdi,r12
    0x2270e30: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x2270e35: mov    r15,rax
    0x2270e38: mov    rdi,r12
    0x2270e3b: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x2270e40: mov    r12,rax
    0x2270e43: cmp    r15,r12
    0x2270e46: je     2270ee0
    0x2270e4c: mov    r13,rsp
    0x2270e4f: mov    rdi,r13
    0x2270e52: call   1e50490 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::DefinitionReferenceCollection()@plt>
    0x2270e57: mov    rax,QWORD PTR [rbx]
    0x2270e5a: mov    rbp,QWORD PTR [rax+0x68]
    0x2270e5e: mov    rdi,QWORD PTR [r15]
    0x2270e61: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x2270e66: mov    esi,0x1
    0x2270e6b: mov    rdi,rbx
    0x2270e6e: mov    edx,eax
    0x2270e70: call   rbp
    0x2270e72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2270e80: mov    rax,QWORD PTR [rbx]
    0x2270e83: mov    rdi,rbx
    0x2270e86: call   QWORD PTR [rax+0x20]
    0x2270e89: test   al,al
    0x2270e8b: je     2270eb7
    0x2270e8d: mov    rax,QWORD PTR [rbx]
    0x2270e90: xor    esi,esi
    0x2270e92: mov    rdi,rbx
    0x2270e95: call   QWORD PTR [rax+0xf8]
    0x2270e9b: mov    rdi,r14
    0x2270e9e: mov    esi,eax
    0x2270ea0: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x2270ea5: test   rax,rax
    0x2270ea8: je     2270e80
    0x2270eaa: mov    rdi,r13
    0x2270ead: mov    rsi,rax
    0x2270eb0: call   1e44820 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::push_back(GameCore::Definition::District const*)@plt>
    0x2270eb5: jmp    2270e80
    0x2270eb7: mov    rdi,QWORD PTR [r15]
    0x2270eba: mov    rsi,r13
    0x2270ebd: call   1f2b840 <GameCore::Definition::TechnologyDistrictCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>&&)@plt>
    0x2270ec2: mov    rax,QWORD PTR [rbx]
    0x2270ec5: mov    rdi,rbx
    0x2270ec8: call   QWORD PTR [rax+0x38]
    0x2270ecb: mov    rdi,r13
    0x2270ece: call   1f87b20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::~DefinitionReferenceCollection()@plt>
    0x2270ed3: add    r15,0x8
    0x2270ed7: cmp    r15,r12
    0x2270eda: jne    2270e4f
    0x2270ee0: mov    rdi,rbx
    0x2270ee3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270ee8: add    rsp,0x18
    0x2270eec: pop    rbx
    0x2270eed: pop    r12
    0x2270eef: pop    r13
    0x2270ef1: pop    r14
    0x2270ef3: pop    r15
    0x2270ef5: pop    rbp
    0x2270ef6: ret
    0x2270ef7: jmp    2270efd
    0x2270ef9: jmp    2270efd
    0x2270efb: jmp    2270efd
    0x2270efd: mov    r14,rax
    0x2270f00: mov    rdi,rsp
    0x2270f03: call   1f87b20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::~DefinitionReferenceCollection()@plt>
    0x2270f08: mov    rdi,rbx
    0x2270f0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270f10: mov    rdi,r14
    0x2270f13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement> >
// XP2 pending 0x2271120
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x2271120: push   rbp
    0x2271121: push   r15
    0x2271123: push   r14
    0x2271125: push   r13
    0x2271127: push   r12
    0x2271129: push   rbx
    0x227112a: sub    rsp,0x18
    0x227112e: mov    r14,rdx
    0x2271131: mov    r12,rsi
    0x2271134: mov    rbx,rdi
    0x2271137: mov    rax,QWORD PTR [rbx]
    0x227113a: mov    r15,QWORD PTR [rax+0x18]
    0x227113e: call   1e82e50 <GameCore::Definition::TechnologyImprovementCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2271143: mov    edx,0xffffffff
    0x2271148: mov    rdi,rbx
    0x227114b: mov    rsi,rax
    0x227114e: call   r15
    0x2271151: mov    rbx,rax
    0x2271154: test   rbx,rbx
    0x2271157: je     2271218
    0x227115d: mov    rdi,r12
    0x2271160: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x2271165: mov    r15,rax
    0x2271168: mov    rdi,r12
    0x227116b: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x2271170: mov    r12,rax
    0x2271173: cmp    r15,r12
    0x2271176: je     2271210
    0x227117c: mov    r13,rsp
    0x227117f: mov    rdi,r13
    0x2271182: call   1e9f080 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::DefinitionReferenceCollection()@plt>
    0x2271187: mov    rax,QWORD PTR [rbx]
    0x227118a: mov    rbp,QWORD PTR [rax+0x68]
    0x227118e: mov    rdi,QWORD PTR [r15]
    0x2271191: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x2271196: mov    esi,0x1
    0x227119b: mov    rdi,rbx
    0x227119e: mov    edx,eax
    0x22711a0: call   rbp
    0x22711a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22711b0: mov    rax,QWORD PTR [rbx]
    0x22711b3: mov    rdi,rbx
    0x22711b6: call   QWORD PTR [rax+0x20]
    0x22711b9: test   al,al
    0x22711bb: je     22711e7
    0x22711bd: mov    rax,QWORD PTR [rbx]
    0x22711c0: xor    esi,esi
    0x22711c2: mov    rdi,rbx
    0x22711c5: call   QWORD PTR [rax+0xf8]
    0x22711cb: mov    rdi,r14
    0x22711ce: mov    esi,eax
    0x22711d0: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x22711d5: test   rax,rax
    0x22711d8: je     22711b0
    0x22711da: mov    rdi,r13
    0x22711dd: mov    rsi,rax
    0x22711e0: call   1ebaa50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::push_back(GameCore::Definition::Improvement const*)@plt>
    0x22711e5: jmp    22711b0
    0x22711e7: mov    rdi,QWORD PTR [r15]
    0x22711ea: mov    rsi,r13
    0x22711ed: call   1f57550 <GameCore::Definition::TechnologyImprovementCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>&&)@plt>
    0x22711f2: mov    rax,QWORD PTR [rbx]
    0x22711f5: mov    rdi,rbx
    0x22711f8: call   QWORD PTR [rax+0x38]
    0x22711fb: mov    rdi,r13
    0x22711fe: call   1fa4670 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::~DefinitionReferenceCollection()@plt>
    0x2271203: add    r15,0x8
    0x2271207: cmp    r15,r12
    0x227120a: jne    227117f
    0x2271210: mov    rdi,rbx
    0x2271213: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271218: add    rsp,0x18
    0x227121c: pop    rbx
    0x227121d: pop    r12
    0x227121f: pop    r13
    0x2271221: pop    r14
    0x2271223: pop    r15
    0x2271225: pop    rbp
    0x2271226: ret
    0x2271227: jmp    227122d
    0x2271229: jmp    227122d
    0x227122b: jmp    227122d
    0x227122d: mov    r14,rax
    0x2271230: mov    rdi,rsp
    0x2271233: call   1fa4670 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::~DefinitionReferenceCollection()@plt>
    0x2271238: mov    rdi,rbx
    0x227123b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271240: mov    rdi,r14
    0x2271243: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2271120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> >
// XP2 pending 0x2273dc0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> & referencedDefinitions) {
    /* XP2 assembly
    0x2273dc0: push   rbp
    0x2273dc1: push   r15
    0x2273dc3: push   r14
    0x2273dc5: push   r13
    0x2273dc7: push   r12
    0x2273dc9: push   rbx
    0x2273dca: sub    rsp,0x18
    0x2273dce: mov    r14,rdx
    0x2273dd1: mov    r12,rsi
    0x2273dd4: mov    rbx,rdi
    0x2273dd7: mov    rax,QWORD PTR [rbx]
    0x2273dda: mov    r15,QWORD PTR [rax+0x18]
    0x2273dde: call   1e06b60 <GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2273de3: mov    edx,0xffffffff
    0x2273de8: mov    rdi,rbx
    0x2273deb: mov    rsi,rax
    0x2273dee: call   r15
    0x2273df1: mov    rbx,rax
    0x2273df4: test   rbx,rbx
    0x2273df7: je     2273eb8
    0x2273dfd: mov    rdi,r12
    0x2273e00: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2273e05: mov    r15,rax
    0x2273e08: mov    rdi,r12
    0x2273e0b: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x2273e10: mov    r12,rax
    0x2273e13: cmp    r15,r12
    0x2273e16: je     2273eb0
    0x2273e1c: mov    r13,rsp
    0x2273e1f: mov    rdi,r13
    0x2273e22: call   1f68fe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x2273e27: mov    rax,QWORD PTR [rbx]
    0x2273e2a: mov    rbp,QWORD PTR [rax+0x68]
    0x2273e2e: mov    rdi,QWORD PTR [r15]
    0x2273e31: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x2273e36: mov    esi,0x1
    0x2273e3b: mov    rdi,rbx
    0x2273e3e: mov    edx,eax
    0x2273e40: call   rbp
    0x2273e42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2273e50: mov    rax,QWORD PTR [rbx]
    0x2273e53: mov    rdi,rbx
    0x2273e56: call   QWORD PTR [rax+0x20]
    0x2273e59: test   al,al
    0x2273e5b: je     2273e87
    0x2273e5d: mov    rax,QWORD PTR [rbx]
    0x2273e60: xor    esi,esi
    0x2273e62: mov    rdi,rbx
    0x2273e65: call   QWORD PTR [rax+0xf8]
    0x2273e6b: mov    rdi,r14
    0x2273e6e: mov    esi,eax
    0x2273e70: call   1f5fa60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::AtRow(int) const@plt>
    0x2273e75: test   rax,rax
    0x2273e78: je     2273e50
    0x2273e7a: mov    rdi,r13
    0x2273e7d: mov    rsi,rax
    0x2273e80: call   1ea95a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::push_back(GameCore::Definition::BonusMinorStartingUnit const*)@plt>
    0x2273e85: jmp    2273e50
    0x2273e87: mov    rdi,QWORD PTR [r15]
    0x2273e8a: mov    rsi,r13
    0x2273e8d: call   1e73950 <GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>&&)@plt>
    0x2273e92: mov    rax,QWORD PTR [rbx]
    0x2273e95: mov    rdi,rbx
    0x2273e98: call   QWORD PTR [rax+0x38]
    0x2273e9b: mov    rdi,r13
    0x2273e9e: call   1e7e760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x2273ea3: add    r15,0x8
    0x2273ea7: cmp    r15,r12
    0x2273eaa: jne    2273e1f
    0x2273eb0: mov    rdi,rbx
    0x2273eb3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2273eb8: add    rsp,0x18
    0x2273ebc: pop    rbx
    0x2273ebd: pop    r12
    0x2273ebf: pop    r13
    0x2273ec1: pop    r14
    0x2273ec3: pop    r15
    0x2273ec5: pop    rbp
    0x2273ec6: ret
    0x2273ec7: jmp    2273ecd
    0x2273ec9: jmp    2273ecd
    0x2273ecb: jmp    2273ecd
    0x2273ecd: mov    r14,rax
    0x2273ed0: mov    rdi,rsp
    0x2273ed3: call   1e7e760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x2273ed8: mov    rdi,rbx
    0x2273edb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2273ee0: mov    rdi,r14
    0x2273ee3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2273dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >
// XP2 pending 0x2274550
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2274550: push   rbp
    0x2274551: push   r15
    0x2274553: push   r14
    0x2274555: push   r13
    0x2274557: push   r12
    0x2274559: push   rbx
    0x227455a: sub    rsp,0x18
    0x227455e: mov    r14,rdx
    0x2274561: mov    r12,rsi
    0x2274564: mov    rbx,rdi
    0x2274567: mov    rax,QWORD PTR [rbx]
    0x227456a: mov    r15,QWORD PTR [rax+0x18]
    0x227456e: call   1f46df0 <GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2274573: mov    edx,0xffffffff
    0x2274578: mov    rdi,rbx
    0x227457b: mov    rsi,rax
    0x227457e: call   r15
    0x2274581: mov    rbx,rax
    0x2274584: test   rbx,rbx
    0x2274587: je     2274648
    0x227458d: mov    rdi,r12
    0x2274590: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2274595: mov    r15,rax
    0x2274598: mov    rdi,r12
    0x227459b: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x22745a0: mov    r12,rax
    0x22745a3: cmp    r15,r12
    0x22745a6: je     2274640
    0x22745ac: mov    r13,rsp
    0x22745af: mov    rdi,r13
    0x22745b2: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x22745b7: mov    rax,QWORD PTR [rbx]
    0x22745ba: mov    rbp,QWORD PTR [rax+0x68]
    0x22745be: mov    rdi,QWORD PTR [r15]
    0x22745c1: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x22745c6: mov    esi,0x1
    0x22745cb: mov    rdi,rbx
    0x22745ce: mov    edx,eax
    0x22745d0: call   rbp
    0x22745d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22745e0: mov    rax,QWORD PTR [rbx]
    0x22745e3: mov    rdi,rbx
    0x22745e6: call   QWORD PTR [rax+0x20]
    0x22745e9: test   al,al
    0x22745eb: je     2274617
    0x22745ed: mov    rax,QWORD PTR [rbx]
    0x22745f0: xor    esi,esi
    0x22745f2: mov    rdi,rbx
    0x22745f5: call   QWORD PTR [rax+0xf8]
    0x22745fb: mov    rdi,r14
    0x22745fe: mov    esi,eax
    0x2274600: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2274605: test   rax,rax
    0x2274608: je     22745e0
    0x227460a: mov    rdi,r13
    0x227460d: mov    rsi,rax
    0x2274610: call   1f5bd80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::push_back(GameCore::Definition::Building const*)@plt>
    0x2274615: jmp    22745e0
    0x2274617: mov    rdi,QWORD PTR [r15]
    0x227461a: mov    rsi,r13
    0x227461d: call   1e7c2f0 <GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    0x2274622: mov    rax,QWORD PTR [rbx]
    0x2274625: mov    rdi,rbx
    0x2274628: call   QWORD PTR [rax+0x38]
    0x227462b: mov    rdi,r13
    0x227462e: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2274633: add    r15,0x8
    0x2274637: cmp    r15,r12
    0x227463a: jne    22745af
    0x2274640: mov    rdi,rbx
    0x2274643: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274648: add    rsp,0x18
    0x227464c: pop    rbx
    0x227464d: pop    r12
    0x227464f: pop    r13
    0x2274651: pop    r14
    0x2274653: pop    r15
    0x2274655: pop    rbp
    0x2274656: ret
    0x2274657: jmp    227465d
    0x2274659: jmp    227465d
    0x227465b: jmp    227465d
    0x227465d: mov    r14,rax
    0x2274660: mov    rdi,rsp
    0x2274663: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2274668: mov    rdi,rbx
    0x227466b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274670: mov    rdi,r14
    0x2274673: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldFeatureChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange> >
// XP2 pending 0x2277b50
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldFeatureChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x2277b50: push   rbp
    0x2277b51: push   r15
    0x2277b53: push   r14
    0x2277b55: push   r13
    0x2277b57: push   r12
    0x2277b59: push   rbx
    0x2277b5a: sub    rsp,0x18
    0x2277b5e: mov    r14,rdx
    0x2277b61: mov    r12,rsi
    0x2277b64: mov    rbx,rdi
    0x2277b67: mov    rax,QWORD PTR [rbx]
    0x2277b6a: mov    r15,QWORD PTR [rax+0x18]
    0x2277b6e: call   1e797c0 <GameCore::Definition::YieldFeatureChange_RefsPropertyBuilder::GetPropertySql()@plt>
    0x2277b73: mov    edx,0xffffffff
    0x2277b78: mov    rdi,rbx
    0x2277b7b: mov    rsi,rax
    0x2277b7e: call   r15
    0x2277b81: mov    rbx,rax
    0x2277b84: test   rbx,rbx
    0x2277b87: je     2277c48
    0x2277b8d: mov    rdi,r12
    0x2277b90: call   1e1d0a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin()@plt>
    0x2277b95: mov    r15,rax
    0x2277b98: mov    rdi,r12
    0x2277b9b: call   1e0a400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end()@plt>
    0x2277ba0: mov    r12,rax
    0x2277ba3: cmp    r15,r12
    0x2277ba6: je     2277c40
    0x2277bac: mov    r13,rsp
    0x2277baf: mov    rdi,r13
    0x2277bb2: call   1f8e990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2277bb7: mov    rax,QWORD PTR [rbx]
    0x2277bba: mov    rbp,QWORD PTR [rax+0x68]
    0x2277bbe: mov    rdi,QWORD PTR [r15]
    0x2277bc1: call   1ed5630 <GameCore::Definition::Yield::GetDatabaseRowId() const@plt>
    0x2277bc6: mov    esi,0x1
    0x2277bcb: mov    rdi,rbx
    0x2277bce: mov    edx,eax
    0x2277bd0: call   rbp
    0x2277bd2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2277be0: mov    rax,QWORD PTR [rbx]
    0x2277be3: mov    rdi,rbx
    0x2277be6: call   QWORD PTR [rax+0x20]
    0x2277be9: test   al,al
    0x2277beb: je     2277c17
    0x2277bed: mov    rax,QWORD PTR [rbx]
    0x2277bf0: xor    esi,esi
    0x2277bf2: mov    rdi,rbx
    0x2277bf5: call   QWORD PTR [rax+0xf8]
    0x2277bfb: mov    rdi,r14
    0x2277bfe: mov    esi,eax
    0x2277c00: call   1ea5070 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::AtRow(int) const@plt>
    0x2277c05: test   rax,rax
    0x2277c08: je     2277be0
    0x2277c0a: mov    rdi,r13
    0x2277c0d: mov    rsi,rax
    0x2277c10: call   1f63210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::push_back(GameCore::Definition::Feature_YieldChange const*)@plt>
    0x2277c15: jmp    2277be0
    0x2277c17: mov    rdi,QWORD PTR [r15]
    0x2277c1a: mov    rsi,r13
    0x2277c1d: call   1e8f160 <GameCore::Definition::YieldFeatureChange_RefsPropertyBuilder::AssignProperty(GameCore::Definition::Yield*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>&&)@plt>
    0x2277c22: mov    rax,QWORD PTR [rbx]
    0x2277c25: mov    rdi,rbx
    0x2277c28: call   QWORD PTR [rax+0x38]
    0x2277c2b: mov    rdi,r13
    0x2277c2e: call   1e58ea0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2277c33: add    r15,0x8
    0x2277c37: cmp    r15,r12
    0x2277c3a: jne    2277baf
    0x2277c40: mov    rdi,rbx
    0x2277c43: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2277c48: add    rsp,0x18
    0x2277c4c: pop    rbx
    0x2277c4d: pop    r12
    0x2277c4f: pop    r13
    0x2277c51: pop    r14
    0x2277c53: pop    r15
    0x2277c55: pop    rbp
    0x2277c56: ret
    0x2277c57: jmp    2277c5d
    0x2277c59: jmp    2277c5d
    0x2277c5b: jmp    2277c5d
    0x2277c5d: mov    r14,rax
    0x2277c60: mov    rdi,rsp
    0x2277c63: call   1e58ea0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2277c68: mov    rdi,rbx
    0x2277c6b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2277c70: mov    rdi,r14
    0x2277c73: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277b50";
}
#endif // XP2 scaffold
