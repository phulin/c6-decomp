
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Unit::Serializer
// XP2 pending 0x2d745e0
bool GameCore::WorldBuilder::Unit::Serializer::Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d745e0: push   rbp
    0x2d745e1: push   r15
    0x2d745e3: push   r14
    0x2d745e5: push   r13
    0x2d745e7: push   r12
    0x2d745e9: push   rbx
    0x2d745ea: sub    rsp,0x18
    0x2d745ee: call   1f542f0 <GameCore::WorldBuilder::Unit::InitializeWriteQueries(Database::IDatabaseConnection1*)@plt>
    0x2d745f3: mov    DWORD PTR [rsp+0x4],0x0
    0x2d745fb: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d74600: mov    rdi,rax
    0x2d74603: call   1ead430 <GameCore::Player::Manager::GetWasEverAlive() const@plt>
    0x2d74608: mov    rbx,rax
    0x2d7460b: mov    rdi,rbx
    0x2d7460e: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2d74613: mov    r15,rax
    0x2d74616: mov    rdi,rbx
    0x2d74619: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2d7461e: mov    r14,rax
    0x2d74621: cmp    r15,r14
    0x2d74624: je     2d746a0
    0x2d74626: lea    rbx,[rsp+0x10]
    0x2d7462b: lea    r12,[rsp+0x8]
    0x2d74630: lea    r13,[rsp+0x4]
    0x2d74635: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d74640: mov    rdi,QWORD PTR [r15]
    0x2d74643: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2d74648: mov    rbp,rax
    0x2d7464b: mov    rdi,rbp
    0x2d7464e: call   1e0ea10 <GameCore::Player::Units::Begin() const@plt>
    0x2d74653: mov    QWORD PTR [rsp+0x10],rax
    0x2d74658: jmp    2d7467b
    0x2d7465a: nop    WORD PTR [rax+rax*1+0x0]
    0x2d74660: mov    rdi,rbx
    0x2d74663: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2d74668: mov    rsi,rax
    0x2d7466b: mov    rdx,r13
    0x2d7466e: call   1e35130 <GameCore::WorldBuilder::Unit::WriteUnit(Database::IDatabaseConnection1*, GameCore::Unit::Instance const&, int&)@plt>
    0x2d74673: mov    rdi,rbx
    0x2d74676: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2d7467b: mov    rdi,rbp
    0x2d7467e: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x2d74683: mov    QWORD PTR [rsp+0x8],rax
    0x2d74688: mov    rdi,rbx
    0x2d7468b: mov    rsi,r12
    0x2d7468e: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2d74693: test   al,al
    0x2d74695: jne    2d74660
    0x2d74697: add    r15,0x8
    0x2d7469b: cmp    r15,r14
    0x2d7469e: jne    2d74640
    0x2d746a0: call   1fb0370 <GameCore::WorldBuilder::Unit::UninitializeWriteQueries()@plt>
    0x2d746a5: mov    al,0x1
    0x2d746a7: add    rsp,0x18
    0x2d746ab: pop    rbx
    0x2d746ac: pop    r12
    0x2d746ae: pop    r13
    0x2d746b0: pop    r14
    0x2d746b2: pop    r15
    0x2d746b4: pop    rbp
    0x2d746b5: ret
    */
    throw "TODO: reconstruct 0x2d745e0";
}
// XP2 pending 0x2d746c0
bool GameCore::WorldBuilder::Unit::Serializer::Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d746c0: push   rbp
    0x2d746c1: push   r15
    0x2d746c3: push   r14
    0x2d746c5: push   r13
    0x2d746c7: push   r12
    0x2d746c9: push   rbx
    0x2d746ca: sub    rsp,0x38
    0x2d746ce: mov    rbx,rdi
    0x2d746d1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d746d6: mov    r15,rax
    0x2d746d9: mov    rdi,r15
    0x2d746dc: call   1e1aa60 <GameCore::Player::Manager::Initialize()@plt>
    0x2d746e1: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d746e6: mov    QWORD PTR [rsp+0x8],rax
    0x2d746eb: mov    rax,QWORD PTR [rbx]
    0x2d746ee: lea    rsi,[rip+0x2192f2]        # 2f8d9e7 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::Unit::CommandCreate>+0x87>
    0x2d746f5: mov    edx,0xffffffff
    0x2d746fa: mov    rdi,rbx
    0x2d746fd: call   QWORD PTR [rax+0x18]
    0x2d74700: mov    r12,rax
    0x2d74703: lea    r14,[rsp+0x18]
    0x2d74708: jmp    2d74710
    0x2d7470a: mov    r15,QWORD PTR [rsp]
    0x2d7470e: xchg   ax,ax
    0x2d74710: mov    rax,QWORD PTR [r12]
    0x2d74714: mov    rdi,r12
    0x2d74717: call   QWORD PTR [rax+0x20]
    0x2d7471a: test   al,al
    0x2d7471c: je     2d7482a
    0x2d74722: mov    rax,QWORD PTR [r12]
    0x2d74726: xor    esi,esi
    0x2d74728: mov    rdi,r12
    0x2d7472b: call   QWORD PTR [rax+0xf8]
    0x2d74731: mov    rax,QWORD PTR [r12]
    0x2d74735: mov    esi,0x1
    0x2d7473a: mov    rdi,r12
    0x2d7473d: call   QWORD PTR [rax+0xe8]
    0x2d74743: mov    rdi,rax
    0x2d74746: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d7474b: mov    edi,eax
    0x2d7474d: call   1ee7a10 <GameCore::Types::GetIndex(GameCore::UnitTypes)@plt>
    0x2d74752: mov    ebp,eax
    0x2d74754: cmp    ebp,0xffffffff
    0x2d74757: je     2d74710
    0x2d74759: mov    rax,QWORD PTR [r12]
    0x2d7475d: mov    esi,0x2
    0x2d74762: mov    rdi,r12
    0x2d74765: call   QWORD PTR [rax+0xf8]
    0x2d7476b: mov    edi,eax
    0x2d7476d: call   1e4fdd0 <GameCore::WorldBuilder::Player::Serializer::SerializedIDToPlayerID(int)@plt>
    0x2d74772: mov    ebx,eax
    0x2d74774: mov    rdi,r15
    0x2d74777: mov    esi,ebx
    0x2d74779: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d7477e: test   al,al
    0x2d74780: je     2d74710
    0x2d74782: mov    rdi,r15
    0x2d74785: mov    esi,ebx
    0x2d74787: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d7478c: mov    r13,rax
    0x2d7478f: mov    rax,QWORD PTR [r12]
    0x2d74793: mov    esi,0x3
    0x2d74798: mov    rdi,r12
    0x2d7479b: call   QWORD PTR [rax+0xf8]
    0x2d747a1: lea    rbx,[rsp+0x10]
    0x2d747a6: mov    rdi,rbx
    0x2d747a9: mov    rsi,QWORD PTR [rsp+0x8]
    0x2d747ae: mov    edx,eax
    0x2d747b0: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x2d747b5: mov    rdi,rbx
    0x2d747b8: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d747bd: test   al,al
    0x2d747bf: je     2d74710
    0x2d747c5: mov    QWORD PTR [rsp],r15
    0x2d747c9: mov    r15,r14
    0x2d747cc: mov    rdi,r15
    0x2d747cf: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x2d747d4: mov    DWORD PTR [rsp+0x1c],ebp
    0x2d747d8: mov    rdi,r13
    0x2d747db: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d747e0: mov    rdi,rax
    0x2d747e3: mov    rsi,r15
    0x2d747e6: call   1e27100 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&)@plt>
    0x2d747eb: mov    rbp,rax
    0x2d747ee: test   rbp,rbp
    0x2d747f1: je     2d7470a
    0x2d747f7: mov    edx,0x1
    0x2d747fc: xor    ecx,ecx
    0x2d747fe: mov    rdi,rbp
    0x2d74801: mov    rsi,rbx
    0x2d74804: call   1e820d0 <GameCore::Unit::Placement::Set(GameCore::Unit::Instance*, GameCore::PlotCoord const&, unsigned int, unsigned int)@plt>
    0x2d74809: cmp    eax,0x1
    0x2d7480c: je     2d7470a
    0x2d74812: mov    rdi,r13
    0x2d74815: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d7481a: mov    rdi,rax
    0x2d7481d: mov    rsi,rbp
    0x2d74820: call   1e41660 <GameCore::Player::Units::Destroy(GameCore::Unit::Instance*)@plt>
    0x2d74825: jmp    2d7470a
    0x2d7482a: mov    rdi,r12
    0x2d7482d: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d74832: mov    al,0x1
    0x2d74834: add    rsp,0x38
    0x2d74838: pop    rbx
    0x2d74839: pop    r12
    0x2d7483b: pop    r13
    0x2d7483d: pop    r14
    0x2d7483f: pop    r15
    0x2d74841: pop    rbp
    0x2d74842: ret
    0x2d74843: jmp    2d74855
    0x2d74845: jmp    2d74855
    0x2d74847: jmp    2d74855
    0x2d74849: jmp    2d74855
    0x2d7484b: jmp    2d74855
    0x2d7484d: jmp    2d74855
    0x2d7484f: jmp    2d74855
    0x2d74851: jmp    2d74855
    0x2d74853: jmp    2d74855
    0x2d74855: mov    rbp,rax
    0x2d74858: mov    rdi,r12
    0x2d7485b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d74860: mov    rdi,rbp
    0x2d74863: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d746c0";
}
// XP2 pending 0x2d74870
bool GameCore::WorldBuilder::Unit::Serializer::GetRemappingList(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::WorldBuilder::Player::Remapping::RemapList & kList) {
    /* XP2 assembly
    0x2d74870: mov    al,0x1
    0x2d74872: ret
    */
    throw "TODO: reconstruct 0x2d74870";
}
// XP2 pending 0x2d74880
int GameCore::WorldBuilder::Unit::Serializer::UnitIDToSerializedID(const GameCore::Player::UnitID & kUnitID) {
    /* XP2 assembly
    0x2d74880: push   rbp
    0x2d74881: push   r15
    0x2d74883: push   r14
    0x2d74885: push   r13
    0x2d74887: push   r12
    0x2d74889: push   rbx
    0x2d7488a: sub    rsp,0x18
    0x2d7488e: mov    r14,rdi
    0x2d74891: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d74896: mov    rdi,rax
    0x2d74899: call   1ead430 <GameCore::Player::Manager::GetWasEverAlive() const@plt>
    0x2d7489e: mov    rbp,rax
    0x2d748a1: mov    rdi,rbp
    0x2d748a4: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2d748a9: mov    r12,rax
    0x2d748ac: mov    rdi,rbp
    0x2d748af: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2d748b4: mov    QWORD PTR [rsp+0x8],rax
    0x2d748b9: xor    ebp,ebp
    0x2d748bb: cmp    r12,rax
    0x2d748be: je     2d7499c
    0x2d748c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d748d0: mov    r13,QWORD PTR [r12]
    0x2d748d4: mov    rdi,r13
    0x2d748d7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2d748dc: mov    r15,rax
    0x2d748df: mov    rbx,r14
    0x2d748e2: mov    rdi,r14
    0x2d748e5: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d748ea: mov    r14d,eax
    0x2d748ed: mov    rdi,r13
    0x2d748f0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2d748f5: cmp    r14d,eax
    0x2d748f8: jne    2d74980
    0x2d748fe: mov    rdi,r15
    0x2d74901: call   1e0ea10 <GameCore::Player::Units::Begin() const@plt>
    0x2d74906: mov    QWORD PTR [rsp+0x10],rax
    0x2d7490b: mov    rdi,r15
    0x2d7490e: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x2d74913: mov    QWORD PTR [rsp],rax
    0x2d74917: lea    r13,[rsp+0x10]
    0x2d7491c: mov    rdi,r13
    0x2d7491f: mov    rsi,rsp
    0x2d74922: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2d74927: test   al,al
    0x2d74929: mov    r14,rbx
    0x2d7492c: je     2d7498d
    0x2d7492e: xchg   ax,ax
    0x2d74930: mov    rdi,r13
    0x2d74933: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2d74938: mov    rdi,rax
    0x2d7493b: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2d74940: mov    ebx,eax
    0x2d74942: mov    rdi,r14
    0x2d74945: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d7494a: cmp    ebx,eax
    0x2d7494c: je     2d7499c
    0x2d7494e: add    ebp,0x1
    0x2d74951: mov    rdi,r13
    0x2d74954: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2d74959: mov    rdi,r15
    0x2d7495c: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x2d74961: mov    QWORD PTR [rsp],rax
    0x2d74965: mov    rdi,r13
    0x2d74968: mov    rsi,rsp
    0x2d7496b: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2d74970: test   al,al
    0x2d74972: jne    2d74930
    0x2d74974: jmp    2d7498d
    0x2d74976: cs nop WORD PTR [rax+rax*1+0x0]
    0x2d74980: mov    rdi,r15
    0x2d74983: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x2d74988: add    ebp,eax
    0x2d7498a: mov    r14,rbx
    0x2d7498d: add    r12,0x8
    0x2d74991: cmp    r12,QWORD PTR [rsp+0x8]
    0x2d74996: jne    2d748d0
    0x2d7499c: mov    eax,ebp
    0x2d7499e: add    rsp,0x18
    0x2d749a2: pop    rbx
    0x2d749a3: pop    r12
    0x2d749a5: pop    r13
    0x2d749a7: pop    r14
    0x2d749a9: pop    r15
    0x2d749ab: pop    rbp
    0x2d749ac: ret
    */
    throw "TODO: reconstruct 0x2d74880";
}
#endif // XP2 scaffold
