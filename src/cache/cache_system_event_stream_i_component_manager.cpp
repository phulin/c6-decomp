
#if 0 // XP2 scaffold
// GameCore::Cache::System::EventStream::EntryStatus
// XP2 pending 0x2706dc0
GameCore::Cache::System::EventStream::EntryStatus::EntryStatus() {
    /* XP2 assembly
    0x2706dc0: xorps  xmm0,xmm0
    0x2706dc3: movups XMMWORD PTR [rdi],xmm0
    0x2706dc6: mov    QWORD PTR [rdi+0x10],0x0
    0x2706dce: ret
    */
    throw "TODO: reconstruct 0x2706dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::System::EventStream::IComponentManager
// XP2 pending 0x2707100
GameCore::Cache::System::EventStream::IComponentManager::IComponentManager() {
    /* XP2 assembly
    0x2707100: mov    rax,QWORD PTR [rip+0x140c989]        # 3b13a90 <vtable for GameCore::Cache::System::EventStream::IComponentManager+0x5b518>
    0x2707107: add    rax,0x10
    0x270710b: mov    QWORD PTR [rdi],rax
    0x270710e: ret
    */
    throw "TODO: reconstruct 0x2707100";
}
// XP2 pending 0x27f8e50
const char * GameCore::Cache::System::EventStream::IComponentManager::GetName() const {
    /* XP2 assembly
    0x27f8e50: lea    rax,[rip+0x71cafd]        # 2f15954 <typeinfo name for GameCore::Cache::Map::Plot::Instance+0x24>
    0x27f8e57: ret
    */
    throw "TODO: reconstruct 0x27f8e50";
}
// XP2 pending 0x27f9000
GameCore::Interfaces::ILogFile1 * GameCore::Cache::System::EventStream::IComponentManager::GetLogFile() const {
    /* XP2 assembly
    0x27f9000: jmp    1e41530 <GameCore::Cache::Dispatcher::GetLogFile()@plt>
    */
    throw "TODO: reconstruct 0x27f9000";
}
// XP2 pending 0x27f8e60
void GameCore::Cache::System::EventStream::IComponentManager::LogStatus() const {
    /* XP2 assembly
    0x27f8e60: push   rbp
    0x27f8e61: push   r15
    0x27f8e63: push   r14
    0x27f8e65: push   r13
    0x27f8e67: push   r12
    0x27f8e69: push   rbx
    0x27f8e6a: sub    rsp,0x28
    0x27f8e6e: mov    r13,rdi
    0x27f8e71: mov    rax,QWORD PTR [r13+0x0]
    0x27f8e75: call   QWORD PTR [rax+0x8]
    0x27f8e78: mov    r14,rax
    0x27f8e7b: test   r14,r14
    0x27f8e7e: je     27f8fd2
    0x27f8e84: mov    rax,QWORD PTR [r14]
    0x27f8e87: mov    rdi,r14
    0x27f8e8a: call   QWORD PTR [rax+0x38]
    0x27f8e8d: test   al,al
    0x27f8e8f: je     27f8fd2
    0x27f8e95: lea    rbp,[rsp+0x10]
    0x27f8e9a: mov    rdi,rbp
    0x27f8e9d: call   1e8cc90 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::list()@plt>
    0x27f8ea2: mov    rax,QWORD PTR [r13+0x0]
    0x27f8ea6: mov    rdi,r13
    0x27f8ea9: mov    rsi,rbp
    0x27f8eac: call   QWORD PTR [rax+0x18]
    0x27f8eaf: lea    rdi,[rsp+0x10]
    0x27f8eb4: call   1e666d0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::empty() const@plt>
    0x27f8eb9: test   al,al
    0x27f8ebb: jne    27f8fc8
    0x27f8ec1: lea    rdi,[rsp+0x8]
    0x27f8ec6: lea    rsi,[rsp+0x10]
    0x27f8ecb: call   1e3dbf0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::begin()@plt>
    0x27f8ed0: mov    rdi,rsp
    0x27f8ed3: lea    rsi,[rsp+0x10]
    0x27f8ed8: call   1e38210 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::end()@plt>
    0x27f8edd: lea    rdi,[rsp+0x8]
    0x27f8ee2: mov    rsi,rsp
    0x27f8ee5: call   1e170f0 <bool eastl::operator!=<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&>(eastl::ListIterator<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&> const&, eastl::ListIterator<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&> const&)@plt>
    0x27f8eea: test   al,al
    0x27f8eec: je     27f8fc8
    0x27f8ef2: lea    r15,[rsp+0x8]
    0x27f8ef7: nop    WORD PTR [rax+rax*1+0x0]
    0x27f8f00: mov    rdi,r15
    0x27f8f03: call   1e9b1a0 <eastl::ListIterator<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&>::operator*() const@plt>
    0x27f8f08: mov    rbp,rax
    0x27f8f0b: mov    edi,DWORD PTR [rbp+0x0]
    0x27f8f0e: call   1f6a2c0 <GameCore::Cache::Dispatcher::GetEntryTypeName(unsigned int)@plt>
    0x27f8f13: mov    r12,rax
    0x27f8f16: test   r12,r12
    0x27f8f19: je     27f8f70
    0x27f8f1b: cmp    BYTE PTR [r12],0x0
    0x27f8f20: je     27f8f70
    0x27f8f22: mov    rax,QWORD PTR [r14]
    0x27f8f25: mov    rbx,QWORD PTR [rax+0x10]
    0x27f8f29: mov    rax,QWORD PTR [r13+0x0]
    0x27f8f2d: mov    rdi,r13
    0x27f8f30: call   QWORD PTR [rax]
    0x27f8f32: mov    rcx,rax
    0x27f8f35: mov    r9d,DWORD PTR [rbp+0xc]
    0x27f8f39: mov    r8d,DWORD PTR [rbp+0x4]
    0x27f8f3d: mov    r10d,DWORD PTR [rbp+0x8]
    0x27f8f41: mov    ebp,DWORD PTR [rbp+0x14]
    0x27f8f44: mov    eax,0x0
    0x27f8f49: mov    rdi,r14
    0x27f8f4c: lea    rsi,[rip+0x71ca56]        # 2f159a9 <typeinfo name for GameCore::Cache::Map::Plot::Instance+0x79>
    0x27f8f53: mov    rdx,rcx
    0x27f8f56: mov    rcx,r12
    0x27f8f59: push   rbp
    0x27f8f5a: push   r10
    0x27f8f5c: call   rbx
    0x27f8f5e: add    rsp,0x10
    0x27f8f62: jmp    27f8fad
    0x27f8f64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27f8f70: mov    rax,QWORD PTR [r14]
    0x27f8f73: mov    rbx,QWORD PTR [rax+0x10]
    0x27f8f77: mov    rax,QWORD PTR [r13+0x0]
    0x27f8f7b: mov    rdi,r13
    0x27f8f7e: call   QWORD PTR [rax]
    0x27f8f80: mov    rdx,rax
    0x27f8f83: mov    ecx,DWORD PTR [rbp+0x0]
    0x27f8f86: mov    r8d,DWORD PTR [rbp+0x4]
    0x27f8f8a: mov    r9d,DWORD PTR [rbp+0xc]
    0x27f8f8e: mov    r10d,DWORD PTR [rbp+0x8]
    0x27f8f92: mov    ebp,DWORD PTR [rbp+0x14]
    0x27f8f95: mov    eax,0x0
    0x27f8f9a: mov    rdi,r14
    0x27f8f9d: lea    rsi,[rip+0x71c9ba]        # 2f1595e <typeinfo name for GameCore::Cache::Map::Plot::Instance+0x2e>
    0x27f8fa4: push   rbp
    0x27f8fa5: push   r10
    0x27f8fa7: call   rbx
    0x27f8fa9: add    rsp,0x10
    0x27f8fad: mov    rdi,r15
    0x27f8fb0: call   1f250b0 <eastl::ListIterator<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&>::operator++()@plt>
    0x27f8fb5: mov    rdi,r15
    0x27f8fb8: mov    rsi,rsp
    0x27f8fbb: call   1e170f0 <bool eastl::operator!=<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&>(eastl::ListIterator<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&> const&, eastl::ListIterator<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&> const&)@plt>
    0x27f8fc0: test   al,al
    0x27f8fc2: jne    27f8f00
    0x27f8fc8: lea    rdi,[rsp+0x10]
    0x27f8fcd: call   1f5cdd0 <eastl::ListBase<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::~ListBase()@plt>
    0x27f8fd2: add    rsp,0x28
    0x27f8fd6: pop    rbx
    0x27f8fd7: pop    r12
    0x27f8fd9: pop    r13
    0x27f8fdb: pop    r14
    0x27f8fdd: pop    r15
    0x27f8fdf: pop    rbp
    0x27f8fe0: ret
    0x27f8fe1: jmp    27f8fe7
    0x27f8fe3: jmp    27f8fe7
    0x27f8fe5: jmp    27f8fe7
    0x27f8fe7: mov    rbx,rax
    0x27f8fea: lea    rdi,[rsp+0x10]
    0x27f8fef: call   1f5cdd0 <eastl::ListBase<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::~ListBase()@plt>
    0x27f8ff4: mov    rdi,rbx
    0x27f8ff7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27f8e60";
}
// XP2 pending 0x27f9010
void GameCore::Cache::System::EventStream::IComponentManager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27f9010: mov    rdi,rsi
    0x27f9013: jmp    1e35660 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27f9010";
}
// XP2 pending 0x27f9020
void GameCore::Cache::System::EventStream::IComponentManager::CachingEventPlaybackComplete() const {
    /* XP2 assembly
    0x27f9020: push   rbp
    0x27f9021: push   r15
    0x27f9023: push   r14
    0x27f9025: push   r13
    0x27f9027: push   r12
    0x27f9029: push   rbx
    0x27f902a: sub    rsp,0x28
    0x27f902e: mov    r14,rdi
    0x27f9031: mov    rax,QWORD PTR [r14]
    0x27f9034: call   QWORD PTR [rax+0x8]
    0x27f9037: mov    r15,rax
    0x27f903a: test   r15,r15
    0x27f903d: je     27f9195
    0x27f9043: mov    rax,QWORD PTR [r15]
    0x27f9046: mov    rdi,r15
    0x27f9049: call   QWORD PTR [rax+0x38]
    0x27f904c: test   al,al
    0x27f904e: je     27f9195
    0x27f9054: lea    rbp,[rsp+0x10]
    0x27f9059: mov    rdi,rbp
    0x27f905c: call   1e8cc90 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::list()@plt>
    0x27f9061: mov    rax,QWORD PTR [r14]
    0x27f9064: mov    rdi,r14
    0x27f9067: mov    rsi,rbp
    0x27f906a: call   QWORD PTR [rax+0x18]
    0x27f906d: lea    rdi,[rsp+0x10]
    0x27f9072: call   1e666d0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::empty() const@plt>
    0x27f9077: test   al,al
    0x27f9079: jne    27f918b
    0x27f907f: mov    rdi,rsp
    0x27f9082: lea    rsi,[rsp+0x10]
    0x27f9087: call   1e3dbf0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::begin()@plt>
    0x27f908c: lea    rdi,[rsp+0x8]
    0x27f9091: lea    rsi,[rsp+0x10]
    0x27f9096: call   1e38210 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::end()@plt>
    0x27f909b: mov    rdi,rsp
    0x27f909e: lea    rsi,[rsp+0x8]
    0x27f90a3: call   1e170f0 <bool eastl::operator!=<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&>(eastl::ListIterator<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&> const&, eastl::ListIterator<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&> const&)@plt>
    0x27f90a8: test   al,al
    0x27f90aa: je     27f918b
    0x27f90b0: mov    r12b,0x1
    0x27f90b3: mov    rbx,rsp
    0x27f90b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x27f90c0: mov    rdi,rbx
    0x27f90c3: call   1e9b1a0 <eastl::ListIterator<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&>::operator*() const@plt>
    0x27f90c8: mov    rbp,rax
    0x27f90cb: cmp    DWORD PTR [rbp+0x4],0x0
    0x27f90cf: je     27f916b
    0x27f90d5: test   r12b,0x1
    0x27f90d9: je     27f90f0
    0x27f90db: mov    rcx,QWORD PTR [r15]
    0x27f90de: xor    r12d,r12d
    0x27f90e1: xor    eax,eax
    0x27f90e3: mov    rdi,r15
    0x27f90e6: lea    rsi,[rip+0x71c903]        # 2f159f0 <typeinfo name for GameCore::Cache::Map::Plot::Instance+0xc0>
    0x27f90ed: call   QWORD PTR [rcx+0x10]
    0x27f90f0: mov    edi,DWORD PTR [rbp+0x0]
    0x27f90f3: call   1f6a2c0 <GameCore::Cache::Dispatcher::GetEntryTypeName(unsigned int)@plt>
    0x27f90f8: mov    r13,rax
    0x27f90fb: test   r13,r13
    0x27f90fe: je     27f9140
    0x27f9100: cmp    BYTE PTR [r13+0x0],0x0
    0x27f9105: je     27f9140
    0x27f9107: mov    rax,QWORD PTR [r15]
    0x27f910a: mov    rbx,QWORD PTR [rax+0x10]
    0x27f910e: mov    rax,QWORD PTR [r14]
    0x27f9111: mov    rdi,r14
    0x27f9114: call   QWORD PTR [rax]
    0x27f9116: mov    rcx,rax
    0x27f9119: mov    r8d,DWORD PTR [rbp+0x4]
    0x27f911d: mov    r9d,DWORD PTR [rbp+0x8]
    0x27f9121: xor    eax,eax
    0x27f9123: mov    rdi,r15
    0x27f9126: lea    rsi,[rip+0x71c92b]        # 2f15a58 <typeinfo name for GameCore::Cache::Map::Plot::Instance+0x128>
    0x27f912d: mov    rdx,rcx
    0x27f9130: mov    rcx,r13
    0x27f9133: call   rbx
    0x27f9135: jmp    27f916b
    0x27f9137: nop    WORD PTR [rax+rax*1+0x0]
    0x27f9140: mov    rax,QWORD PTR [r15]
    0x27f9143: mov    rbx,QWORD PTR [rax+0x10]
    0x27f9147: mov    rax,QWORD PTR [r14]
    0x27f914a: mov    rdi,r14
    0x27f914d: call   QWORD PTR [rax]
    0x27f914f: mov    rdx,rax
    0x27f9152: mov    ecx,DWORD PTR [rbp+0x0]
    0x27f9155: mov    r8d,DWORD PTR [rbp+0x4]
    0x27f9159: mov    r9d,DWORD PTR [rbp+0x8]
    0x27f915d: xor    eax,eax
    0x27f915f: mov    rdi,r15
    0x27f9162: lea    rsi,[rip+0x71c8c3]        # 2f15a2c <typeinfo name for GameCore::Cache::Map::Plot::Instance+0xfc>
    0x27f9169: call   rbx
    0x27f916b: mov    rbx,rsp
    0x27f916e: mov    rdi,rbx
    0x27f9171: call   1f250b0 <eastl::ListIterator<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&>::operator++()@plt>
    0x27f9176: mov    rdi,rbx
    0x27f9179: lea    rsi,[rsp+0x8]
    0x27f917e: call   1e170f0 <bool eastl::operator!=<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&>(eastl::ListIterator<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&> const&, eastl::ListIterator<GameCore::Cache::System::EventStream::EntryStatus, GameCore::Cache::System::EventStream::EntryStatus*, GameCore::Cache::System::EventStream::EntryStatus&> const&)@plt>
    0x27f9183: test   al,al
    0x27f9185: jne    27f90c0
    0x27f918b: lea    rdi,[rsp+0x10]
    0x27f9190: call   1f5cdd0 <eastl::ListBase<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::~ListBase()@plt>
    0x27f9195: add    rsp,0x28
    0x27f9199: pop    rbx
    0x27f919a: pop    r12
    0x27f919c: pop    r13
    0x27f919e: pop    r14
    0x27f91a0: pop    r15
    0x27f91a2: pop    rbp
    0x27f91a3: ret
    0x27f91a4: jmp    27f91ac
    0x27f91a6: jmp    27f91ac
    0x27f91a8: jmp    27f91ac
    0x27f91aa: jmp    27f91ac
    0x27f91ac: mov    rbx,rax
    0x27f91af: lea    rdi,[rsp+0x10]
    0x27f91b4: call   1f5cdd0 <eastl::ListBase<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::~ListBase()@plt>
    0x27f91b9: mov    rdi,rbx
    0x27f91bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27f9020";
}
#endif // XP2 scaffold
