
#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildImprovement
// XP2 pending 0x2d98920
GameCore::Unit::Operations::BuildImprovement::~BuildImprovement() {
    /* XP2 assembly
    0x2d98920: push   rbx
    0x2d98921: mov    rbx,rdi
    0x2d98924: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d98929: mov    rdi,rbx
    0x2d9892c: pop    rbx
    0x2d9892d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d98920";
}
// XP2 pending 0x2d970e0
void GameCore::Unit::Operations::BuildImprovement::Register() {
    /* XP2 assembly
    0x2d970e0: push   r14
    0x2d970e2: push   rbx
    0x2d970e3: push   rax
    0x2d970e4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2d970e9: mov    rbx,rax
    0x2d970ec: mov    rax,QWORD PTR [rbx]
    0x2d970ef: mov    r14,QWORD PTR [rax+0xb8]
    0x2d970f6: call   1e84660 <GameCore::Unit::Operations::BuildImprovement::Create()@plt>
    0x2d970fb: mov    rdi,rbx
    0x2d970fe: mov    rsi,rax
    0x2d97101: mov    rax,r14
    0x2d97104: add    rsp,0x8
    0x2d97108: pop    rbx
    0x2d97109: pop    r14
    0x2d9710b: jmp    rax
    */
    throw "TODO: reconstruct 0x2d970e0";
}
// XP2 pending 0x2d97110
GameCore::Unit::Operations::BuildImprovement * GameCore::Unit::Operations::BuildImprovement::Create() {
    /* XP2 assembly
    0x2d97110: push   rbx
    0x2d97111: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d97116: lea    rdx,[rip+0x1fddda]        # 2f94ef7 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x57>
    0x2d9711d: mov    edi,0x10
    0x2d97122: mov    ecx,0x35
    0x2d97127: mov    r8d,0x33
    0x2d9712d: xor    r9d,r9d
    0x2d97130: mov    esi,eax
    0x2d97132: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d97137: mov    rbx,rax
    0x2d9713a: mov    rdi,rbx
    0x2d9713d: call   1eb7200 <GameCore::Unit::Operations::BuildImprovement::BuildImprovement()@plt>
    0x2d97142: mov    rax,rbx
    0x2d97145: pop    rbx
    0x2d97146: ret
    */
    throw "TODO: reconstruct 0x2d97110";
}
// XP2 pending 0x2d98720
GameCore::Unit::Operations::Types::TypeHash GameCore::Unit::Operations::BuildImprovement::GetOperationHash() {
    /* XP2 assembly
    0x2d98720: mov    eax,0x1d60e778
    0x2d98725: ret
    */
    throw "TODO: reconstruct 0x2d98720";
}
// XP2 pending 0x2d97150
GameCore::UnitOperationTypes GameCore::Unit::Operations::BuildImprovement::GetOperationType() {
    /* XP2 assembly
    0x2d97150: push   r14
    0x2d97152: push   rbx
    0x2d97153: push   rax
    0x2d97154: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d97159: mov    rbx,rax
    0x2d9715c: mov    rax,QWORD PTR [rbx]
    0x2d9715f: mov    r14,QWORD PTR [rax+0xa0]
    0x2d97166: call   1f1c2e0 <GameCore::Unit::Operations::BuildImprovement::GetOperationHash()@plt>
    0x2d9716b: mov    rdi,rbx
    0x2d9716e: mov    esi,eax
    0x2d97170: mov    rax,r14
    0x2d97173: add    rsp,0x8
    0x2d97177: pop    rbx
    0x2d97178: pop    r14
    0x2d9717a: jmp    rax
    */
    throw "TODO: reconstruct 0x2d97150";
}
// XP2 pending 0x2d972c0
GameCore::Unit::Operations::BuildImprovement::BuildImprovement() {
    /* XP2 assembly
    0x2d972c0: push   rbx
    0x2d972c1: mov    rbx,rdi
    0x2d972c4: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2d972c9: mov    rax,QWORD PTR [rip+0xd81ff0]        # 3b192c0 <vtable for GameCore::Unit::Operations::BuildImprovement+0x1b1e0>
    0x2d972d0: add    rax,0x10
    0x2d972d4: mov    QWORD PTR [rbx],rax
    0x2d972d7: call   1f1c2e0 <GameCore::Unit::Operations::BuildImprovement::GetOperationHash()@plt>
    0x2d972dc: mov    DWORD PTR [rbx+0xc],eax
    0x2d972df: pop    rbx
    0x2d972e0: ret
    */
    throw "TODO: reconstruct 0x2d972c0";
}
// XP2 pending 0x2d972f0
bool GameCore::Unit::Operations::BuildImprovement::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2d972f0: push   rbp
    0x2d972f1: push   r15
    0x2d972f3: push   r14
    0x2d972f5: push   r13
    0x2d972f7: push   r12
    0x2d972f9: push   rbx
    0x2d972fa: sub    rsp,0x188
    0x2d97301: mov    QWORD PTR [rsp],r9
    0x2d97305: mov    ebx,r8d
    0x2d97308: mov    r14,rcx
    0x2d9730b: mov    r12,rdx
    0x2d9730e: mov    r13,rsi
    0x2d97311: mov    rdi,r13
    0x2d97314: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x2d97319: test   eax,eax
    0x2d9731b: jle    2d97e10
    0x2d97321: mov    rdi,r13
    0x2d97324: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x2d97329: test   al,al
    0x2d9732b: je     2d97e10
    0x2d97331: call   1f8ec00 <GameCore::Game::Fallout::Manager::GetInstance()@plt>
    0x2d97336: mov    rbp,rax
    0x2d97339: mov    rdi,r14
    0x2d9733c: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d97341: mov    rdi,rbp
    0x2d97344: mov    esi,eax
    0x2d97346: call   1f49cf0 <GameCore::Game::Fallout::Manager::HasFallout(int) const@plt>
    0x2d9734b: test   al,al
    0x2d9734d: je     2d97399
    0x2d9734f: mov    QWORD PTR [rsp+0x18],r13
    0x2d97354: call   1f02c90 <GameCore::Rules::Players::Get()@plt>
    0x2d97359: mov    r13,rax
    0x2d9735c: mov    rdi,r14
    0x2d9735f: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d97364: mov    ebp,eax
    0x2d97366: mov    r15,r14
    0x2d97369: mov    rdi,r14
    0x2d9736c: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d97371: mov    rdi,r13
    0x2d97374: mov    esi,ebp
    0x2d97376: mov    edx,eax
    0x2d97378: call   1f40440 <GameCore::Rules::Players::Instance::IsAllowedToWorkFallout(GameCore::PlayerTypes, int)@plt>
    0x2d9737d: mov    ebp,eax
    0x2d9737f: test   bpl,bpl
    0x2d97382: je     2d97e12
    0x2d97388: test   bl,bl
    0x2d9738a: mov    r13,QWORD PTR [rsp+0x18]
    0x2d9738f: mov    r14,r15
    0x2d97392: je     2d973a4
    0x2d97394: jmp    2d97e12
    0x2d97399: mov    bpl,0x1
    0x2d9739c: test   bl,bl
    0x2d9739e: jne    2d97e12
    0x2d973a4: mov    rax,QWORD PTR [r12+0x8]
    0x2d973a9: test   rax,rax
    0x2d973ac: je     2d97664
    0x2d973b2: mov    r12d,DWORD PTR [rax+0xc]
    0x2d973b6: cmp    r12d,0xffffffff
    0x2d973ba: je     2d97664
    0x2d973c0: mov    edi,r12d
    0x2d973c3: call   2d97f20 <GameCore::Unit::Operations::GetImprovementReference(GameCore::ImprovementTypes)>
    0x2d973c8: mov    r15,rax
    0x2d973cb: test   r15,r15
    0x2d973ce: je     2d97664
    0x2d973d4: cmp    QWORD PTR [rsp],0x0
    0x2d973d9: je     2d97ae4
    0x2d973df: mov    QWORD PTR [rsp+0x20],r15
    0x2d973e4: mov    DWORD PTR [rsp+0xc],r12d
    0x2d973e9: mov    QWORD PTR [rsp+0x18],r13
    0x2d973ee: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d973f3: mov    rdi,rax
    0x2d973f6: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x2d973fb: mov    QWORD PTR [rsp+0x10],rax
    0x2d97400: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2d97405: mov    rbx,rax
    0x2d97408: mov    rdi,rbx
    0x2d9740b: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x2d97410: mov    r12,rax
    0x2d97413: mov    rdi,rbx
    0x2d97416: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x2d9741b: mov    r15,rax
    0x2d9741e: cmp    r12,rax
    0x2d97421: je     2d974d8
    0x2d97427: lea    rbp,[rsp+0x30]
    0x2d9742c: lea    r13,[rsp+0x60]
    0x2d97431: mov    rdi,QWORD PTR [r12]
    0x2d97435: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x2d9743a: mov    QWORD PTR [rsp+0x30],rbp
    0x2d9743f: mov    QWORD PTR [rsp+0x38],rbp
    0x2d97444: mov    QWORD PTR [rsp+0x40],0x0
    0x2d9744d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d97452: mov    esi,DWORD PTR [rsp+0xc]
    0x2d97456: mov    edx,eax
    0x2d97458: mov    rcx,r14
    0x2d9745b: mov    r8,rbp
    0x2d9745e: call   1e4c6a0 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::ImprovementTypes, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, std::__1::list<GameCore::Map::Improvement::Yields::YieldContributions, std::__1::allocator<GameCore::Map::Improvement::Yields::YieldContributions> >*) const@plt>
    0x2d97463: mov    ebx,eax
    0x2d97465: test   ebx,ebx
    0x2d97467: jle    2d974c3
    0x2d97469: mov    rdi,r13
    0x2d9746c: lea    rsi,[rip+0x1fdb1b]        # 2f94f8e <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0xee>
    0x2d97473: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d97478: mov    rdi,r13
    0x2d9747b: mov    esi,ebx
    0x2d9747d: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d97482: mov    rdi,QWORD PTR [r12]
    0x2d97486: call   1ede390 <GameCore::Definition::Yield::GetIconString() const@plt>
    0x2d9748b: mov    rdi,r13
    0x2d9748e: mov    rsi,rax
    0x2d97491: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2d97496: mov    rdi,QWORD PTR [r12]
    0x2d9749a: call   1e13630 <GameCore::Definition::Yield::GetName() const@plt>
    0x2d9749f: mov    rdi,r13
    0x2d974a2: mov    rsi,rax
    0x2d974a5: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2d974aa: mov    esi,0xa3540d8d
    0x2d974af: mov    rdi,QWORD PTR [rsp]
    0x2d974b3: mov    rdx,r13
    0x2d974b6: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d974bb: mov    rdi,r13
    0x2d974be: call   1e2f960 <Localization::String::~String()@plt>
    0x2d974c3: mov    rdi,rbp
    0x2d974c6: call   1f6abe0 <std::__1::__list_imp<GameCore::Map::Improvement::Yields::YieldContributions, std::__1::allocator<GameCore::Map::Improvement::Yields::YieldContributions> >::~__list_imp()@plt>
    0x2d974cb: add    r12,0x8
    0x2d974cf: cmp    r15,r12
    0x2d974d2: jne    2d97431
    0x2d974d8: mov    r15,QWORD PTR [rsp+0x20]
    0x2d974dd: mov    rdi,r15
    0x2d974e0: call   1e35840 <GameCore::Definition::Improvement::GetYieldFromAppealReference() const@plt>
    0x2d974e5: test   rax,rax
    0x2d974e8: je     2d975fd
    0x2d974ee: mov    rdi,r15
    0x2d974f1: call   1e35840 <GameCore::Definition::Improvement::GetYieldFromAppealReference() const@plt>
    0x2d974f6: mov    rdi,rax
    0x2d974f9: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x2d974fe: mov    r12d,eax
    0x2d97501: cmp    r12d,0xffffffff
    0x2d97505: je     2d975fd
    0x2d9750b: mov    rax,QWORD PTR [r14]
    0x2d9750e: mov    rdi,r14
    0x2d97511: call   QWORD PTR [rax+0x30]
    0x2d97514: lea    rbx,[rsp+0x58]
    0x2d97519: mov    rdi,rbx
    0x2d9751c: mov    esi,eax
    0x2d9751e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d97523: mov    rdi,r15
    0x2d97526: call   1f83480 <GameCore::Definition::Improvement::GetYieldFromAppealPercent() const@plt>
    0x2d9752b: lea    rbp,[rsp+0x30]
    0x2d97530: mov    rdi,rbp
    0x2d97533: mov    esi,eax
    0x2d97535: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d9753a: lea    r13,[rsp+0x50]
    0x2d9753f: mov    rdi,r13
    0x2d97542: mov    rsi,rbx
    0x2d97545: mov    rdx,rbp
    0x2d97548: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2d9754d: lea    rbp,[rsp+0x48]
    0x2d97552: mov    esi,0x64
    0x2d97557: mov    rdi,rbp
    0x2d9755a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d9755f: lea    rbx,[rsp+0x60]
    0x2d97564: mov    rdi,rbx
    0x2d97567: mov    rsi,r13
    0x2d9756a: mov    rdx,rbp
    0x2d9756d: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2d97572: mov    rdi,rbx
    0x2d97575: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2d9757a: mov    ebp,eax
    0x2d9757c: test   ebp,ebp
    0x2d9757e: jle    2d975fd
    0x2d97580: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2d97585: mov    rdi,rax
    0x2d97588: mov    esi,r12d
    0x2d9758b: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2d97590: mov    rbx,rax
    0x2d97593: test   rbx,rbx
    0x2d97596: je     2d975fd
    0x2d97598: lea    rsi,[rip+0x1fda16]        # 2f94fb5 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x115>
    0x2d9759f: lea    r12,[rsp+0x60]
    0x2d975a4: mov    rdi,r12
    0x2d975a7: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d975ac: mov    rdi,r12
    0x2d975af: mov    esi,ebp
    0x2d975b1: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d975b6: mov    rdi,rbx
    0x2d975b9: call   1ede390 <GameCore::Definition::Yield::GetIconString() const@plt>
    0x2d975be: lea    rdi,[rsp+0x60]
    0x2d975c3: mov    rsi,rax
    0x2d975c6: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2d975cb: mov    rdi,rbx
    0x2d975ce: call   1e13630 <GameCore::Definition::Yield::GetName() const@plt>
    0x2d975d3: lea    rdi,[rsp+0x60]
    0x2d975d8: mov    rsi,rax
    0x2d975db: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2d975e0: lea    rdx,[rsp+0x60]
    0x2d975e5: mov    esi,0xa3540d8d
    0x2d975ea: mov    rdi,QWORD PTR [rsp]
    0x2d975ee: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d975f3: lea    rdi,[rsp+0x60]
    0x2d975f8: call   1e2f960 <Localization::String::~String()@plt>
    0x2d975fd: mov    rdi,r15
    0x2d97600: call   1f568c0 <GameCore::Definition::Improvement::GetHousing() const@plt>
    0x2d97605: mov    ebx,eax
    0x2d97607: test   ebx,ebx
    0x2d97609: mov    r12d,DWORD PTR [rsp+0xc]
    0x2d9760e: jle    2d978d7
    0x2d97614: lea    rsi,[rip+0x1fd9cc]        # 2f94fe7 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x147>
    0x2d9761b: lea    rdi,[rsp+0x60]
    0x2d97620: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d97625: mov    rdi,r15
    0x2d97628: call   1efba40 <GameCore::Definition::Improvement::GetTilesRequired() const@plt>
    0x2d9762d: test   eax,eax
    0x2d9762f: jle    2d978ae
    0x2d97635: cvtsi2ss xmm0,ebx
    0x2d97639: movss  DWORD PTR [rsp+0x10],xmm0
    0x2d9763f: mov    rdi,r15
    0x2d97642: call   1efba40 <GameCore::Definition::Improvement::GetTilesRequired() const@plt>
    0x2d97647: cvtsi2ss xmm1,eax
    0x2d9764b: movss  xmm0,DWORD PTR [rsp+0x10]
    0x2d97651: divss  xmm0,xmm1
    0x2d97655: lea    rdi,[rsp+0x60]
    0x2d9765a: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2d9765f: jmp    2d978ba
    0x2d97664: cmp    QWORD PTR [rsp],0x0
    0x2d97669: je     2d97e10
    0x2d9766f: mov    rdi,r13
    0x2d97672: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d97677: mov    DWORD PTR [rsp+0xc],eax
    0x2d9767b: mov    rbx,r14
    0x2d9767e: test   r14,r14
    0x2d97681: jne    2d9768e
    0x2d97683: mov    rdi,r13
    0x2d97686: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2d9768b: mov    rbx,rax
    0x2d9768e: lea    rdi,[rsp+0x60]
    0x2d97693: call   1f52560 <eastl::fixed_vector<int, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x2d97698: test   rbx,rbx
    0x2d9769b: je     2d97830
    0x2d976a1: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2d976a6: mov    r15,rax
    0x2d976a9: mov    rdi,r15
    0x2d976ac: call   1e7a2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin() const@plt>
    0x2d976b1: mov    r12,rax
    0x2d976b4: mov    rdi,r15
    0x2d976b7: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x2d976bc: cmp    r12,rax
    0x2d976bf: je     2d97830
    0x2d976c5: mov    QWORD PTR [rsp+0x28],r14
    0x2d976ca: mov    QWORD PTR [rsp+0x10],r15
    0x2d976cf: nop
    0x2d976d0: mov    rdi,QWORD PTR [r12]
    0x2d976d4: call   1ef74e0 <GameCore::Definition::Improvement::GetPrereqTechReference() const@plt>
    0x2d976d9: mov    rbx,rax
    0x2d976dc: test   rbx,rbx
    0x2d976df: je     2d97717
    0x2d976e1: mov    rdi,r13
    0x2d976e4: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d976e9: mov    edi,eax
    0x2d976eb: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d976f0: mov    rbp,rax
    0x2d976f3: mov    rdi,rbx
    0x2d976f6: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x2d976fb: mov    ebx,eax
    0x2d976fd: mov    rdi,rbp
    0x2d97700: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2d97705: mov    rdi,rax
    0x2d97708: mov    esi,ebx
    0x2d9770a: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2d9770f: test   al,al
    0x2d97711: je     2d9781b
    0x2d97717: mov    rdi,QWORD PTR [r12]
    0x2d9771b: call   1eabd00 <GameCore::Definition::Improvement::GetPrereqCivicReference() const@plt>
    0x2d97720: mov    rbx,rax
    0x2d97723: test   rbx,rbx
    0x2d97726: je     2d9775e
    0x2d97728: mov    rdi,r13
    0x2d9772b: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d97730: mov    edi,eax
    0x2d97732: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d97737: mov    rbp,rax
    0x2d9773a: mov    rdi,rbx
    0x2d9773d: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x2d97742: mov    ebx,eax
    0x2d97744: mov    rdi,rbp
    0x2d97747: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2d9774c: mov    rdi,rax
    0x2d9774f: mov    esi,ebx
    0x2d97751: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x2d97756: test   al,al
    0x2d97758: je     2d9781b
    0x2d9775e: mov    QWORD PTR [rsp+0x18],r12
    0x2d97763: mov    rdi,QWORD PTR [r12]
    0x2d97767: call   1e05010 <GameCore::Definition::Improvement::GetValidBuildUnits() const@plt>
    0x2d9776c: mov    rbp,rax
    0x2d9776f: mov    rdi,rbp
    0x2d97772: call   1e1d6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::begin() const@plt>
    0x2d97777: mov    rbx,rax
    0x2d9777a: mov    rdi,rbp
    0x2d9777d: call   1f69780 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::end() const@plt>
    0x2d97782: mov    r12,rax
    0x2d97785: cmp    rbx,r12
    0x2d97788: je     2d977ca
    0x2d9778a: xor    r15d,r15d
    0x2d9778d: nop    DWORD PTR [rax]
    0x2d97790: mov    rdi,QWORD PTR [rbx]
    0x2d97793: call   1f89870 <GameCore::Definition::Improvement_ValidBuildUnit::GetUnitReference() const@plt>
    0x2d97798: mov    rdi,rax
    0x2d9779b: call   1f1f110 <GameCore::Definition::Unit::GetUnitTypeHash() const@plt>
    0x2d977a0: mov    ebp,eax
    0x2d977a2: mov    rdi,r13
    0x2d977a5: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2d977aa: mov    rdi,rax
    0x2d977ad: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x2d977b2: mov    r14b,0x1
    0x2d977b5: cmp    ebp,eax
    0x2d977b7: je     2d977bc
    0x2d977b9: mov    r14d,r15d
    0x2d977bc: add    rbx,0x8
    0x2d977c0: mov    r15d,r14d
    0x2d977c3: cmp    r12,rbx
    0x2d977c6: jne    2d97790
    0x2d977c8: jmp    2d977cd
    0x2d977ca: xor    r14d,r14d
    0x2d977cd: mov    r12,QWORD PTR [rsp+0x18]
    0x2d977d2: mov    rdi,QWORD PTR [r12]
    0x2d977d6: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x2d977db: mov    ebx,eax
    0x2d977dd: test   r14b,0x1
    0x2d977e1: mov    r14,QWORD PTR [rsp+0x28]
    0x2d977e6: mov    r15,QWORD PTR [rsp+0x10]
    0x2d977eb: je     2d9781b
    0x2d977ed: mov    rdi,r13
    0x2d977f0: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2d977f5: xor    ecx,ecx
    0x2d977f7: mov    edi,ebx
    0x2d977f9: mov    esi,DWORD PTR [rsp+0xc]
    0x2d977fd: mov    edx,eax
    0x2d977ff: call   1f64700 <GameCore::Map::Improvement::Builder::CanBuildImprovement(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::UnitTypes, bool)@plt>
    0x2d97804: test   al,al
    0x2d97806: je     2d9781b
    0x2d97808: mov    DWORD PTR [rsp+0x30],ebx
    0x2d9780c: lea    rdi,[rsp+0x60]
    0x2d97811: lea    rsi,[rsp+0x30]
    0x2d97816: call   1f835d0 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::push_back(int&&)@plt>
    0x2d9781b: add    r12,0x8
    0x2d9781f: mov    rdi,r15
    0x2d97822: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x2d97827: cmp    r12,rax
    0x2d9782a: jne    2d976d0
    0x2d97830: mov    rdi,r14
    0x2d97833: mov    rsi,r13
    0x2d97836: mov    edx,DWORD PTR [rsp+0xc]
    0x2d9783a: call   1ec54f0 <GameCore::Unit::Operations::BuildImprovement::GetBestValidImprovement(GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::PlayerTypes)@plt>
    0x2d9783f: mov    r14d,eax
    0x2d97842: mov    rax,QWORD PTR [rsp]
    0x2d97846: mov    rax,QWORD PTR [rax]
    0x2d97849: mov    r15,QWORD PTR [rax+0xe8]
    0x2d97850: lea    rbp,[rsp+0x60]
    0x2d97855: mov    rdi,rbp
    0x2d97858: call   1e68da0 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::front()@plt>
    0x2d9785d: mov    rbx,rax
    0x2d97860: mov    rdi,rbp
    0x2d97863: call   1e885e0 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2d97868: mov    esi,0x85339de1
    0x2d9786d: mov    rdi,QWORD PTR [rsp]
    0x2d97871: mov    rdx,rbx
    0x2d97874: mov    ecx,eax
    0x2d97876: call   r15
    0x2d97879: mov    rdi,QWORD PTR [rsp]
    0x2d9787d: mov    rax,QWORD PTR [rdi]
    0x2d97880: mov    esi,0xab9bf27c
    0x2d97885: mov    edx,r14d
    0x2d97888: call   QWORD PTR [rax+0x98]
    0x2d9788e: lea    rbx,[rsp+0x60]
    0x2d97893: mov    rdi,rbx
    0x2d97896: call   1e885e0 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2d9789b: test   eax,eax
    0x2d9789d: setne  bpl
    0x2d978a1: mov    rdi,rbx
    0x2d978a4: call   1e14d90 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2d978a9: jmp    2d97e12
    0x2d978ae: lea    rdi,[rsp+0x60]
    0x2d978b3: mov    esi,ebx
    0x2d978b5: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d978ba: lea    rdx,[rsp+0x60]
    0x2d978bf: mov    esi,0xa3540d8d
    0x2d978c4: mov    rdi,QWORD PTR [rsp]
    0x2d978c8: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d978cd: lea    rdi,[rsp+0x60]
    0x2d978d2: call   1e2f960 <Localization::String::~String()@plt>
    0x2d978d7: mov    rdi,r15
    0x2d978da: call   1e8eb60 <GameCore::Definition::Improvement::GetDefenseModifier() const@plt>
    0x2d978df: mov    ebx,eax
    0x2d978e1: test   ebx,ebx
    0x2d978e3: mov    r13,QWORD PTR [rsp+0x18]
    0x2d978e8: jle    2d97925
    0x2d978ea: lea    rsi,[rip+0x1fd71e]        # 2f9500f <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x16f>
    0x2d978f1: lea    rbp,[rsp+0x60]
    0x2d978f6: mov    rdi,rbp
    0x2d978f9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d978fe: mov    rdi,rbp
    0x2d97901: mov    esi,ebx
    0x2d97903: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d97908: lea    rdx,[rsp+0x60]
    0x2d9790d: mov    esi,0xa3540d8d
    0x2d97912: mov    rdi,QWORD PTR [rsp]
    0x2d97916: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d9791b: lea    rdi,[rsp+0x60]
    0x2d97920: call   1e2f960 <Localization::String::~String()@plt>
    0x2d97925: mov    rdi,r15
    0x2d97928: call   1f5b240 <GameCore::Definition::Improvement::GetGrantFortification() const@plt>
    0x2d9792d: test   eax,eax
    0x2d9792f: je     2d9796c
    0x2d97931: lea    rsi,[rip+0x1fd705]        # 2f9503d <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x19d>
    0x2d97938: lea    rbp,[rsp+0x60]
    0x2d9793d: mov    rdi,rbp
    0x2d97940: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d97945: mov    rdi,rbp
    0x2d97948: mov    esi,ebx
    0x2d9794a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d9794f: lea    rdx,[rsp+0x60]
    0x2d97954: mov    esi,0xa3540d8d
    0x2d97959: mov    rdi,QWORD PTR [rsp]
    0x2d9795d: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d97962: lea    rdi,[rsp+0x60]
    0x2d97967: call   1e2f960 <Localization::String::~String()@plt>
    0x2d9796c: mov    rdi,r15
    0x2d9796f: call   1f4eaa0 <GameCore::Definition::Improvement::GetAirSlots() const@plt>
    0x2d97974: test   eax,eax
    0x2d97976: jle    2d979bb
    0x2d97978: lea    rsi,[rip+0x1fd6f2]        # 2f95071 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x1d1>
    0x2d9797f: lea    rbx,[rsp+0x60]
    0x2d97984: mov    rdi,rbx
    0x2d97987: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d9798c: mov    rdi,r15
    0x2d9798f: call   1f4eaa0 <GameCore::Definition::Improvement::GetAirSlots() const@plt>
    0x2d97994: mov    rdi,rbx
    0x2d97997: mov    esi,eax
    0x2d97999: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d9799e: lea    rdx,[rsp+0x60]
    0x2d979a3: mov    esi,0xa3540d8d
    0x2d979a8: mov    rdi,QWORD PTR [rsp]
    0x2d979ac: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d979b1: lea    rdi,[rsp+0x60]
    0x2d979b6: call   1e2f960 <Localization::String::~String()@plt>
    0x2d979bb: call   1e4dd50 <GameCore::Definitions::GetImprovement_MODEDefinitions()@plt>
    0x2d979c0: mov    rbx,rax
    0x2d979c3: mov    rdi,r15
    0x2d979c6: call   1f0d300 <GameCore::Definition::Improvement::GetTypeHash() const@plt>
    0x2d979cb: mov    rdi,rbx
    0x2d979ce: mov    esi,eax
    0x2d979d0: call   1f2a930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::Find(unsigned int) const@plt>
    0x2d979d5: mov    rbp,rax
    0x2d979d8: test   rbp,rbp
    0x2d979db: je     2d97ae4
    0x2d979e1: mov    rdi,rbp
    0x2d979e4: call   1e36f60 <GameCore::Definition::Improvement_MODE::IsIndustry() const@plt>
    0x2d979e9: test   al,al
    0x2d979eb: je     2d97a65
    0x2d979ed: mov    rdi,r14
    0x2d979f0: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d979f5: mov    ebx,eax
    0x2d979f7: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2d979fc: mov    rdi,rax
    0x2d979ff: mov    esi,ebx
    0x2d97a01: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2d97a06: mov    rbx,rax
    0x2d97a09: test   rbx,rbx
    0x2d97a0c: je     2d97a65
    0x2d97a0e: call   1f9faa0 <GameCore::Definitions::GetResourceIndustryDefinitions()@plt>
    0x2d97a13: mov    r12,rax
    0x2d97a16: mov    rdi,rbx
    0x2d97a19: call   1ecc690 <GameCore::Definition::Resource::GetTypeHash() const@plt>
    0x2d97a1e: mov    rdi,r12
    0x2d97a21: mov    r12d,DWORD PTR [rsp+0xc]
    0x2d97a26: mov    esi,eax
    0x2d97a28: call   1f1d270 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::Find(unsigned int) const@plt>
    0x2d97a2d: test   rax,rax
    0x2d97a30: je     2d97a65
    0x2d97a32: mov    rdi,rax
    0x2d97a35: call   1e3b6d0 <GameCore::Definition::ResourceIndustry::GetResourceEffectTExt() const@plt>
    0x2d97a3a: lea    rbx,[rsp+0x60]
    0x2d97a3f: mov    rdi,rbx
    0x2d97a42: mov    rsi,rax
    0x2d97a45: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d97a4a: mov    esi,0xa3540d8d
    0x2d97a4f: mov    rdi,QWORD PTR [rsp]
    0x2d97a53: mov    rdx,rbx
    0x2d97a56: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d97a5b: lea    rdi,[rsp+0x60]
    0x2d97a60: call   1e2f960 <Localization::String::~String()@plt>
    0x2d97a65: mov    rdi,rbp
    0x2d97a68: call   1e64010 <GameCore::Definition::Improvement_MODE::IsCorporation() const@plt>
    0x2d97a6d: test   al,al
    0x2d97a6f: je     2d97ae4
    0x2d97a71: mov    rdi,r14
    0x2d97a74: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d97a79: mov    ebx,eax
    0x2d97a7b: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2d97a80: mov    rdi,rax
    0x2d97a83: mov    esi,ebx
    0x2d97a85: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2d97a8a: mov    rbx,rax
    0x2d97a8d: test   rbx,rbx
    0x2d97a90: je     2d97ae4
    0x2d97a92: call   1f5ab30 <GameCore::Definitions::GetResourceCorporationDefinitions()@plt>
    0x2d97a97: mov    rbp,rax
    0x2d97a9a: mov    rdi,rbx
    0x2d97a9d: call   1ecc690 <GameCore::Definition::Resource::GetTypeHash() const@plt>
    0x2d97aa2: mov    rdi,rbp
    0x2d97aa5: mov    esi,eax
    0x2d97aa7: call   1e632a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::Find(unsigned int) const@plt>
    0x2d97aac: test   rax,rax
    0x2d97aaf: je     2d97ae4
    0x2d97ab1: mov    rdi,rax
    0x2d97ab4: call   1fa4520 <GameCore::Definition::ResourceCorporation::GetResourceEffectTExt() const@plt>
    0x2d97ab9: lea    rbx,[rsp+0x60]
    0x2d97abe: mov    rdi,rbx
    0x2d97ac1: mov    rsi,rax
    0x2d97ac4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d97ac9: mov    esi,0xa3540d8d
    0x2d97ace: mov    rdi,QWORD PTR [rsp]
    0x2d97ad2: mov    rdx,rbx
    0x2d97ad5: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d97ada: lea    rdi,[rsp+0x60]
    0x2d97adf: call   1e2f960 <Localization::String::~String()@plt>
    0x2d97ae4: mov    rdi,r15
    0x2d97ae7: call   1ef74e0 <GameCore::Definition::Improvement::GetPrereqTechReference() const@plt>
    0x2d97aec: mov    rbx,rax
    0x2d97aef: test   rbx,rbx
    0x2d97af2: je     2d97b2a
    0x2d97af4: mov    rdi,r13
    0x2d97af7: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d97afc: mov    edi,eax
    0x2d97afe: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d97b03: mov    rbp,rax
    0x2d97b06: mov    rdi,rbx
    0x2d97b09: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x2d97b0e: mov    ebx,eax
    0x2d97b10: mov    rdi,rbp
    0x2d97b13: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2d97b18: mov    rdi,rax
    0x2d97b1b: mov    esi,ebx
    0x2d97b1d: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2d97b22: test   al,al
    0x2d97b24: je     2d97bcd
    0x2d97b2a: mov    rdi,r15
    0x2d97b2d: call   1eabd00 <GameCore::Definition::Improvement::GetPrereqCivicReference() const@plt>
    0x2d97b32: mov    rbx,rax
    0x2d97b35: test   rbx,rbx
    0x2d97b38: je     2d97b70
    0x2d97b3a: mov    rdi,r13
    0x2d97b3d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d97b42: mov    edi,eax
    0x2d97b44: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d97b49: mov    rbp,rax
    0x2d97b4c: mov    rdi,rbx
    0x2d97b4f: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x2d97b54: mov    ebx,eax
    0x2d97b56: mov    rdi,rbp
    0x2d97b59: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2d97b5e: mov    rdi,rax
    0x2d97b61: mov    esi,ebx
    0x2d97b63: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x2d97b68: test   al,al
    0x2d97b6a: je     2d97c22
    0x2d97b70: mov    rdi,r13
    0x2d97b73: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x2d97b78: test   al,al
    0x2d97b7a: je     2d97cba
    0x2d97b80: mov    rdi,r13
    0x2d97b83: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x2d97b88: mov    rdi,rax
    0x2d97b8b: call   1e5d1f0 <GameCore::Unit::GreatPerson::HasUsedActionCharges() const@plt>
    0x2d97b90: test   al,al
    0x2d97b92: je     2d97c84
    0x2d97b98: cmp    QWORD PTR [rsp],0x0
    0x2d97b9d: je     2d97e10
    0x2d97ba3: lea    rsi,[rip+0x1fd535]        # 2f950df <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x23f>
    0x2d97baa: lea    rbx,[rsp+0x60]
    0x2d97baf: mov    rdi,rbx
    0x2d97bb2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d97bb7: mov    esi,0x87150719
    0x2d97bbc: mov    rdi,QWORD PTR [rsp]
    0x2d97bc0: mov    rdx,rbx
    0x2d97bc3: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d97bc8: jmp    2d97c75
    0x2d97bcd: cmp    QWORD PTR [rsp],0x0
    0x2d97bd2: je     2d97e10
    0x2d97bd8: lea    rsi,[rip+0x1fd4bb]        # 2f9509a <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x1fa>
    0x2d97bdf: lea    rdi,[rsp+0x60]
    0x2d97be4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d97be9: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2d97bee: mov    rdi,rax
    0x2d97bf1: mov    esi,ebx
    0x2d97bf3: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2d97bf8: mov    rdi,rax
    0x2d97bfb: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2d97c00: lea    rdi,[rsp+0x60]
    0x2d97c05: mov    rsi,rax
    0x2d97c08: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2d97c0d: lea    rdx,[rsp+0x60]
    0x2d97c12: mov    esi,0x87150719
    0x2d97c17: mov    rdi,QWORD PTR [rsp]
    0x2d97c1b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d97c20: jmp    2d97c75
    0x2d97c22: cmp    QWORD PTR [rsp],0x0
    0x2d97c27: je     2d97e10
    0x2d97c2d: lea    rsi,[rip+0x1fd488]        # 2f950bc <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x21c>
    0x2d97c34: lea    rdi,[rsp+0x60]
    0x2d97c39: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d97c3e: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2d97c43: mov    rdi,rax
    0x2d97c46: mov    esi,ebx
    0x2d97c48: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2d97c4d: mov    rdi,rax
    0x2d97c50: call   1e33710 <GameCore::Definition::Civic::GetName() const@plt>
    0x2d97c55: lea    rdi,[rsp+0x60]
    0x2d97c5a: mov    rsi,rax
    0x2d97c5d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2d97c62: lea    rdx,[rsp+0x60]
    0x2d97c67: mov    esi,0x87150719
    0x2d97c6c: mov    rdi,QWORD PTR [rsp]
    0x2d97c70: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d97c75: lea    rdi,[rsp+0x60]
    0x2d97c7a: call   1e2f960 <Localization::String::~String()@plt>
    0x2d97c7f: jmp    2d97e10
    0x2d97c84: cmp    QWORD PTR [rsp],0x0
    0x2d97c89: je     2d97cba
    0x2d97c8b: lea    rsi,[rip+0x1fd485]        # 2f95117 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x277>
    0x2d97c92: lea    rbx,[rsp+0x60]
    0x2d97c97: mov    rdi,rbx
    0x2d97c9a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d97c9f: mov    esi,0xa3540d8d
    0x2d97ca4: mov    rdi,QWORD PTR [rsp]
    0x2d97ca8: mov    rdx,rbx
    0x2d97cab: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d97cb0: lea    rdi,[rsp+0x60]
    0x2d97cb5: call   1e2f960 <Localization::String::~String()@plt>
    0x2d97cba: call   1e4dd50 <GameCore::Definitions::GetImprovement_MODEDefinitions()@plt>
    0x2d97cbf: mov    rbx,rax
    0x2d97cc2: mov    rdi,r15
    0x2d97cc5: call   1f0d300 <GameCore::Definition::Improvement::GetTypeHash() const@plt>
    0x2d97cca: mov    rdi,rbx
    0x2d97ccd: mov    esi,eax
    0x2d97ccf: call   1f2a930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::Find(unsigned int) const@plt>
    0x2d97cd4: mov    rbp,rax
    0x2d97cd7: test   rbp,rbp
    0x2d97cda: je     2d97d55
    0x2d97cdc: mov    rdi,r13
    0x2d97cdf: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d97ce4: mov    ebx,eax
    0x2d97ce6: call   1f19c20 <GameCore::Game::Economic::Manager::Edit()@plt>
    0x2d97ceb: mov    rdi,rax
    0x2d97cee: mov    esi,ebx
    0x2d97cf0: call   1f60820 <GameCore::Game::Economic::Manager::IsAllowedToUse(GameCore::PlayerTypes) const@plt>
    0x2d97cf5: test   al,al
    0x2d97cf7: je     2d97d55
    0x2d97cf9: mov    rdi,rbp
    0x2d97cfc: call   1e36f60 <GameCore::Definition::Improvement_MODE::IsIndustry() const@plt>
    0x2d97d01: test   al,al
    0x2d97d03: je     2d97d28
    0x2d97d05: call   1f19c20 <GameCore::Game::Economic::Manager::Edit()@plt>
    0x2d97d0a: mov    rdi,rax
    0x2d97d0d: mov    esi,ebx
    0x2d97d0f: mov    edx,r12d
    0x2d97d12: mov    rcx,r14
    0x2d97d15: mov    r8,QWORD PTR [rsp]
    0x2d97d19: call   1ec7c90 <GameCore::Game::Economic::Manager::CanCreateIndustryAt(GameCore::PlayerTypes, GameCore::ImprovementTypes, GameCore::Map::Plot::Instance const*, Data::TypedVariantMap*) const@plt>
    0x2d97d1e: test   al,al
    0x2d97d20: je     2d97e10
    0x2d97d26: jmp    2d97d55
    0x2d97d28: mov    rdi,rbp
    0x2d97d2b: call   1e64010 <GameCore::Definition::Improvement_MODE::IsCorporation() const@plt>
    0x2d97d30: test   al,al
    0x2d97d32: je     2d97d55
    0x2d97d34: call   1f19c20 <GameCore::Game::Economic::Manager::Edit()@plt>
    0x2d97d39: mov    rdi,rax
    0x2d97d3c: mov    esi,ebx
    0x2d97d3e: mov    edx,r12d
    0x2d97d41: mov    rcx,r14
    0x2d97d44: mov    r8,QWORD PTR [rsp]
    0x2d97d48: call   1edbad0 <GameCore::Game::Economic::Manager::CanFoundCorporationAt(GameCore::PlayerTypes, GameCore::ImprovementTypes, GameCore::Map::Plot::Instance const*, Data::TypedVariantMap*) const@plt>
    0x2d97d4d: test   al,al
    0x2d97d4f: je     2d97e26
    0x2d97d55: mov    r12,r15
    0x2d97d58: mov    r15,r13
    0x2d97d5b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d97d60: mov    rdi,rax
    0x2d97d63: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x2d97d68: mov    QWORD PTR [rsp],rax
    0x2d97d6c: mov    rdi,r12
    0x2d97d6f: call   1e05010 <GameCore::Definition::Improvement::GetValidBuildUnits() const@plt>
    0x2d97d74: mov    rbp,rax
    0x2d97d77: mov    rdi,rbp
    0x2d97d7a: call   1e1d6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::begin() const@plt>
    0x2d97d7f: mov    rbx,rax
    0x2d97d82: mov    rdi,rbp
    0x2d97d85: call   1f69780 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::end() const@plt>
    0x2d97d8a: mov    r13,rax
    0x2d97d8d: cmp    rbx,r13
    0x2d97d90: je     2d97e08
    0x2d97d92: mov    QWORD PTR [rsp+0x20],r12
    0x2d97d97: mov    QWORD PTR [rsp+0x28],r14
    0x2d97d9c: xor    r12d,r12d
    0x2d97d9f: mov    rdi,QWORD PTR [rbx]
    0x2d97da2: call   1f89870 <GameCore::Definition::Improvement_ValidBuildUnit::GetUnitReference() const@plt>
    0x2d97da7: mov    rdi,rax
    0x2d97daa: call   1f1f110 <GameCore::Definition::Unit::GetUnitTypeHash() const@plt>
    0x2d97daf: mov    ebp,eax
    0x2d97db1: mov    rdi,r15
    0x2d97db4: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2d97db9: mov    rdi,rax
    0x2d97dbc: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x2d97dc1: mov    r14b,0x1
    0x2d97dc4: cmp    ebp,eax
    0x2d97dc6: je     2d97dcb
    0x2d97dc8: mov    r14d,r12d
    0x2d97dcb: add    rbx,0x8
    0x2d97dcf: mov    r12d,r14d
    0x2d97dd2: cmp    r13,rbx
    0x2d97dd5: jne    2d97d9f
    0x2d97dd7: mov    rdi,QWORD PTR [rsp+0x20]
    0x2d97ddc: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x2d97de1: mov    ebx,eax
    0x2d97de3: test   r14b,0x1
    0x2d97de7: je     2d97e10
    0x2d97de9: mov    rdi,r15
    0x2d97dec: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d97df1: xor    r8d,r8d
    0x2d97df4: mov    rdi,QWORD PTR [rsp]
    0x2d97df8: mov    rsi,QWORD PTR [rsp+0x28]
    0x2d97dfd: mov    edx,ebx
    0x2d97dff: mov    ecx,eax
    0x2d97e01: call   1e3fb40 <GameCore::Map::Improvement::Builder::CanHaveImprovement(GameCore::Map::Plot::Instance const*, GameCore::ImprovementTypes, GameCore::PlayerTypes, bool) const@plt>
    0x2d97e06: jmp    2d97e14
    0x2d97e08: mov    rdi,r12
    0x2d97e0b: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x2d97e10: xor    ebp,ebp
    0x2d97e12: mov    eax,ebp
    0x2d97e14: add    rsp,0x188
    0x2d97e1b: pop    rbx
    0x2d97e1c: pop    r12
    0x2d97e1e: pop    r13
    0x2d97e20: pop    r14
    0x2d97e22: pop    r15
    0x2d97e24: pop    rbp
    0x2d97e25: ret
    0x2d97e26: mov    rdi,r14
    0x2d97e29: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2d97e2e: mov    ebx,eax
    0x2d97e30: cmp    ebx,0xffffffff
    0x2d97e33: je     2d97e6d
    0x2d97e35: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2d97e3a: mov    rdi,rax
    0x2d97e3d: mov    esi,ebx
    0x2d97e3f: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x2d97e44: call   1e4dd50 <GameCore::Definitions::GetImprovement_MODEDefinitions()@plt>
    0x2d97e49: mov    rbx,rax
    0x2d97e4c: mov    rdi,r15
    0x2d97e4f: call   1f0d300 <GameCore::Definition::Improvement::GetTypeHash() const@plt>
    0x2d97e54: mov    rdi,rbx
    0x2d97e57: mov    esi,eax
    0x2d97e59: call   1f2a930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::Find(unsigned int) const@plt>
    0x2d97e5e: test   rax,rax
    0x2d97e61: je     2d97e6d
    0x2d97e63: mov    rdi,rax
    0x2d97e66: call   1e36f60 <GameCore::Definition::Improvement_MODE::IsIndustry() const@plt>
    0x2d97e6b: jmp    2d97e6f
    0x2d97e6d: xor    eax,eax
    0x2d97e6f: xor    ebp,ebp
    0x2d97e71: test   al,al
    0x2d97e73: jne    2d97e12
    0x2d97e75: cmp    QWORD PTR [rsp],0x0
    0x2d97e7a: je     2d97e12
    0x2d97e7c: lea    rsi,[rip+0x1fd2c1]        # 2f95144 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x2a4>
    0x2d97e83: lea    rbx,[rsp+0x60]
    0x2d97e88: mov    rdi,rbx
    0x2d97e8b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d97e90: mov    esi,0x87150719
    0x2d97e95: mov    rdi,QWORD PTR [rsp]
    0x2d97e99: mov    rdx,rbx
    0x2d97e9c: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d97ea1: jmp    2d97c75
    0x2d97ea6: jmp    2d97ebc
    0x2d97ea8: jmp    2d97ebc
    0x2d97eaa: jmp    2d97ebc
    0x2d97eac: jmp    2d97ebc
    0x2d97eae: jmp    2d97ebc
    0x2d97eb0: jmp    2d97ebc
    0x2d97eb2: jmp    2d97ebc
    0x2d97eb4: jmp    2d97ebc
    0x2d97eb6: jmp    2d97ebc
    0x2d97eb8: jmp    2d97ebc
    0x2d97eba: jmp    2d97ebc
    0x2d97ebc: mov    rbx,rax
    0x2d97ebf: lea    rdi,[rsp+0x60]
    0x2d97ec4: call   1e2f960 <Localization::String::~String()@plt>
    0x2d97ec9: mov    rdi,rbx
    0x2d97ecc: call   1f76d40 <_Unwind_Resume@plt>
    0x2d97ed1: jmp    2d97ee6
    0x2d97ed3: jmp    2d97ee6
    0x2d97ed5: jmp    2d97ee6
    0x2d97ed7: jmp    2d97edb
    0x2d97ed9: jmp    2d97ee6
    0x2d97edb: mov    rbx,rax
    0x2d97ede: jmp    2d97f08
    0x2d97ee0: jmp    2d97ee6
    0x2d97ee2: jmp    2d97ee6
    0x2d97ee4: jmp    2d97ee6
    0x2d97ee6: mov    rbx,rax
    0x2d97ee9: lea    rdi,[rsp+0x60]
    0x2d97eee: call   1e14d90 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2d97ef3: mov    rdi,rbx
    0x2d97ef6: call   1f76d40 <_Unwind_Resume@plt>
    0x2d97efb: mov    rbx,rax
    0x2d97efe: lea    rdi,[rsp+0x60]
    0x2d97f03: call   1e2f960 <Localization::String::~String()@plt>
    0x2d97f08: lea    rdi,[rsp+0x30]
    0x2d97f0d: call   1f6abe0 <std::__1::__list_imp<GameCore::Map::Improvement::Yields::YieldContributions, std::__1::allocator<GameCore::Map::Improvement::Yields::YieldContributions> >::~__list_imp()@plt>
    0x2d97f12: mov    rdi,rbx
    0x2d97f15: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d972f0";
}
// XP2 pending 0x2d980d0
void GameCore::Unit::Operations::BuildImprovement::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    /* XP2 assembly
    0x2d980d0: push   rbp
    0x2d980d1: push   r15
    0x2d980d3: push   r14
    0x2d980d5: push   r13
    0x2d980d7: push   r12
    0x2d980d9: push   rbx
    0x2d980da: sub    rsp,0x68
    0x2d980de: mov    r15,rcx
    0x2d980e1: mov    r14,rdx
    0x2d980e4: mov    rbx,rsi
    0x2d980e7: mov    r13,rdi
    0x2d980ea: mov    rdi,rbx
    0x2d980ed: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d980f2: mov    edi,eax
    0x2d980f4: call   1f31060 <GameCore::Context::Globals::ObserverCanSeePlayer(GameCore::PlayerTypes)@plt>
    0x2d980f9: test   al,al
    0x2d980fb: je     2d9812c
    0x2d980fd: lea    rdi,[rsp+0x58]
    0x2d98102: mov    esi,0xb6b48d9c
    0x2d98107: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d9810c: mov    rdi,rbx
    0x2d9810f: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d98114: mov    ebp,eax
    0x2d98116: mov    rdi,rbx
    0x2d98119: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d9811e: mov    rdi,QWORD PTR [rsp+0x58]
    0x2d98123: mov    esi,ebp
    0x2d98125: mov    edx,eax
    0x2d98127: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2d9812c: mov    rdi,rbx
    0x2d9812f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d98134: mov    edi,eax
    0x2d98136: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d9813b: mov    rbp,rax
    0x2d9813e: mov    rax,QWORD PTR [r14+0x8]
    0x2d98142: mov    edi,DWORD PTR [rax+0xc]
    0x2d98145: call   2d97f20 <GameCore::Unit::Operations::GetImprovementReference(GameCore::ImprovementTypes)>
    0x2d9814a: mov    r14,rax
    0x2d9814d: test   r14,r14
    0x2d98150: je     2d98503
    0x2d98156: mov    QWORD PTR [rsp+0x28],r15
    0x2d9815b: mov    rdi,r14
    0x2d9815e: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x2d98163: mov    r15d,eax
    0x2d98166: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d9816b: mov    rdi,rax
    0x2d9816e: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2d98173: mov    QWORD PTR [rsp+0x10],rbx
    0x2d98178: mov    r12,rax
    0x2d9817b: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d98180: mov    QWORD PTR [rsp+0x20],rbp
    0x2d98185: mov    rbp,rax
    0x2d98188: mov    rax,QWORD PTR [rbp+0x0]
    0x2d9818c: mov    rbx,QWORD PTR [rax+0x70]
    0x2d98190: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d98195: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d9819a: mov    rdi,rbp
    0x2d9819d: mov    rsi,rax
    0x2d981a0: call   rbx
    0x2d981a2: mov    rbp,rax
    0x2d981a5: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d981aa: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d981af: mov    r8d,0xffffffff
    0x2d981b5: xor    r9d,r9d
    0x2d981b8: mov    rdi,r12
    0x2d981bb: mov    r12,QWORD PTR [rsp+0x10]
    0x2d981c0: mov    rsi,rbp
    0x2d981c3: mov    rbp,QWORD PTR [rsp+0x20]
    0x2d981c8: mov    edx,r15d
    0x2d981cb: mov    ecx,eax
    0x2d981cd: call   1eff830 <GameCore::Map::Improvement::Builder::SetImprovementType(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::DirectionTypes, bool)@plt>
    0x2d981d2: mov    rdi,rbp
    0x2d981d5: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2d981da: lea    rdx,[rsp+0xf]
    0x2d981df: mov    rdi,rax
    0x2d981e2: mov    esi,r15d
    0x2d981e5: call   1e07910 <GameCore::Player::Culture::IsCultureBombTrigger(GameCore::ImprovementTypes, bool*) const@plt>
    0x2d981ea: test   al,al
    0x2d981ec: je     2d98223
    0x2d981ee: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2d981f3: mov    rbx,rax
    0x2d981f6: mov    rdi,r12
    0x2d981f9: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d981fe: lea    rbp,[rsp+0x60]
    0x2d98203: mov    rdi,rbp
    0x2d98206: mov    rsi,rax
    0x2d98209: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d9820e: movzx  edx,BYTE PTR [rsp+0xf]
    0x2d98213: mov    rdi,rbx
    0x2d98216: mov    rsi,rbp
    0x2d98219: mov    rbp,QWORD PTR [rsp+0x20]
    0x2d9821e: call   1e412b0 <GameCore::Rules::Economic::Instance::DoCultureBombAt(GameCore::PlotCoord, bool)@plt>
    0x2d98223: mov    rax,QWORD PTR [r13+0x0]
    0x2d98227: mov    rdi,r13
    0x2d9822a: call   QWORD PTR [rax+0x10]
    0x2d9822d: lea    rdi,[rsp+0x50]
    0x2d98232: mov    esi,0x3d4006f2
    0x2d98237: mov    edx,eax
    0x2d98239: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d9823e: lea    rbx,[rsp+0x18]
    0x2d98243: mov    rdi,rbx
    0x2d98246: mov    rsi,r12
    0x2d98249: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d9824e: mov    rdi,QWORD PTR [rsp+0x50]
    0x2d98253: mov    rsi,rbx
    0x2d98256: mov    edx,r15d
    0x2d98259: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2d9825e: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2d98263: mov    rdi,rax
    0x2d98266: mov    rsi,r12
    0x2d98269: call   1e6a4f0 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::Unit::Instance const*) const@plt>
    0x2d9826e: test   al,al
    0x2d98270: je     2d982a3
    0x2d98272: lea    rdi,[rsp+0x48]
    0x2d98277: mov    esi,0x981a9186
    0x2d9827c: mov    edx,0xe74dc69d
    0x2d98281: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d98286: lea    rbx,[rsp+0x18]
    0x2d9828b: mov    rdi,rbx
    0x2d9828e: mov    rsi,r12
    0x2d98291: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d98296: mov    rdi,QWORD PTR [rsp+0x48]
    0x2d9829b: mov    rsi,rbx
    0x2d9829e: call   1eaf290 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&)@plt>
    0x2d982a3: mov    rdi,rbp
    0x2d982a6: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2d982ab: mov    rbx,rax
    0x2d982ae: mov    rdi,r12
    0x2d982b1: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2d982b6: mov    rdi,rax
    0x2d982b9: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d982be: mov    rdi,rbx
    0x2d982c1: mov    esi,eax
    0x2d982c3: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x2d982c8: mov    rdi,r14
    0x2d982cb: call   1f5b240 <GameCore::Definition::Improvement::GetGrantFortification() const@plt>
    0x2d982d0: test   eax,eax
    0x2d982d2: jle    2d98383
    0x2d982d8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d982dd: mov    rbx,rax
    0x2d982e0: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d982e5: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d982ea: mov    rbp,rax
    0x2d982ed: mov    rax,QWORD PTR [rbx]
    0x2d982f0: mov    rdi,rbx
    0x2d982f3: call   QWORD PTR [rax+0xc0]
    0x2d982f9: xor    edx,edx
    0x2d982fb: mov    rdi,rax
    0x2d982fe: mov    rsi,rbp
    0x2d98301: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2d98306: mov    rbp,rax
    0x2d98309: mov    rdi,rbp
    0x2d9830c: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d98311: mov    rbx,rax
    0x2d98314: mov    rdi,rbp
    0x2d98317: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d9831c: cmp    rbx,rax
    0x2d9831f: je     2d98383
    0x2d98321: lea    r13,[rsp+0x40]
    0x2d98326: lea    r15,[rsp+0x18]
    0x2d9832b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d98330: mov    rdi,rbx
    0x2d98333: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d98338: mov    r12,rax
    0x2d9833b: mov    rdi,r14
    0x2d9833e: call   1f5b240 <GameCore::Definition::Improvement::GetGrantFortification() const@plt>
    0x2d98343: mov    rdi,r12
    0x2d98346: mov    esi,eax
    0x2d98348: call   1e93610 <GameCore::Unit::Instance::SetFortifyTurns(int)@plt>
    0x2d9834d: mov    esi,0xf90fc0eb
    0x2d98352: mov    rdi,r13
    0x2d98355: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d9835a: mov    rdi,r15
    0x2d9835d: mov    rsi,r12
    0x2d98360: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d98365: mov    rdi,QWORD PTR [rsp+0x40]
    0x2d9836a: mov    rsi,r15
    0x2d9836d: call   1eaf290 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&)@plt>
    0x2d98372: add    rbx,0x8
    0x2d98376: mov    rdi,rbp
    0x2d98379: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d9837e: cmp    rbx,rax
    0x2d98381: jne    2d98330
    0x2d98383: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d98388: mov    rbx,rax
    0x2d9838b: mov    r12,QWORD PTR [rsp+0x10]
    0x2d98390: mov    rdi,r12
    0x2d98393: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d98398: mov    rcx,QWORD PTR [rbx]
    0x2d9839b: mov    rdi,rbx
    0x2d9839e: mov    rsi,rax
    0x2d983a1: call   QWORD PTR [rcx+0x78]
    0x2d983a4: test   rax,rax
    0x2d983a7: je     2d9840e
    0x2d983a9: mov    rcx,QWORD PTR [rax]
    0x2d983ac: mov    rdi,rax
    0x2d983af: call   QWORD PTR [rcx+0x38]
    0x2d983b2: lea    rbx,[rsp+0x18]
    0x2d983b7: mov    rdi,rbx
    0x2d983ba: mov    rsi,rax
    0x2d983bd: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d983c2: mov    rdi,rbx
    0x2d983c5: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2d983ca: mov    rbx,rax
    0x2d983cd: test   rbx,rbx
    0x2d983d0: je     2d9840e
    0x2d983d2: mov    rdi,rbx
    0x2d983d5: call   1e05240 <GameCore::City::Instance::EditCitizens()@plt>
    0x2d983da: mov    rdi,rax
    0x2d983dd: call   1e0d1a0 <GameCore::City::Citizens::ReallocateCitizens()@plt>
    0x2d983e2: lea    rdi,[rsp+0x38]
    0x2d983e7: mov    esi,0xe808a01e
    0x2d983ec: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d983f1: lea    rbp,[rsp+0x18]
    0x2d983f6: mov    rdi,rbp
    0x2d983f9: mov    rsi,rbx
    0x2d983fc: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2d98401: mov    rdi,QWORD PTR [rsp+0x38]
    0x2d98406: mov    rsi,rbp
    0x2d98409: call   1eaf290 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&)@plt>
    0x2d9840e: mov    rdi,r14
    0x2d98411: call   1e05010 <GameCore::Definition::Improvement::GetValidBuildUnits() const@plt>
    0x2d98416: mov    rbp,rax
    0x2d98419: mov    rdi,rbp
    0x2d9841c: call   1e1d6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::begin() const@plt>
    0x2d98421: mov    rbx,rax
    0x2d98424: mov    rdi,rbp
    0x2d98427: call   1f69780 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::end() const@plt>
    0x2d9842c: mov    r14,rax
    0x2d9842f: cmp    rbx,r14
    0x2d98432: mov    r15,QWORD PTR [rsp+0x28]
    0x2d98437: je     2d9847d
    0x2d98439: nop    DWORD PTR [rax+0x0]
    0x2d98440: mov    rdi,QWORD PTR [rbx]
    0x2d98443: call   1f89870 <GameCore::Definition::Improvement_ValidBuildUnit::GetUnitReference() const@plt>
    0x2d98448: mov    rdi,rax
    0x2d9844b: call   1f1f110 <GameCore::Definition::Unit::GetUnitTypeHash() const@plt>
    0x2d98450: mov    ebp,eax
    0x2d98452: mov    rdi,r12
    0x2d98455: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2d9845a: mov    rdi,rax
    0x2d9845d: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x2d98462: cmp    ebp,eax
    0x2d98464: je     2d98471
    0x2d98466: add    rbx,0x8
    0x2d9846a: cmp    r14,rbx
    0x2d9846d: jne    2d98440
    0x2d9846f: jmp    2d9847d
    0x2d98471: mov    rdi,QWORD PTR [rbx]
    0x2d98474: call   1ee4b80 <GameCore::Definition::Improvement_ValidBuildUnit::IsConsumesCharge() const@plt>
    0x2d98479: test   al,al
    0x2d9847b: je     2d9848a
    0x2d9847d: mov    esi,0xffffffff
    0x2d98482: mov    rdi,r12
    0x2d98485: call   1f2c0f0 <GameCore::Unit::Instance::ChangeBuildCharges(int)@plt>
    0x2d9848a: mov    rdi,r12
    0x2d9848d: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x2d98492: test   eax,eax
    0x2d98494: mov    rbp,QWORD PTR [rsp+0x20]
    0x2d98499: jle    2d984a5
    0x2d9849b: mov    rdi,r12
    0x2d9849e: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2d984a3: jmp    2d984fe
    0x2d984a5: mov    rdi,r12
    0x2d984a8: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x2d984ad: test   al,al
    0x2d984af: jne    2d984bd
    0x2d984b1: mov    rdi,r12
    0x2d984b4: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2d984b9: test   al,al
    0x2d984bb: jne    2d9849b
    0x2d984bd: lea    rdi,[rsp+0x30]
    0x2d984c2: mov    esi,0xc1300ee7
    0x2d984c7: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d984cc: lea    rbx,[rsp+0x18]
    0x2d984d1: mov    rdi,rbx
    0x2d984d4: mov    rsi,r12
    0x2d984d7: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d984dc: mov    rdi,QWORD PTR [rsp+0x30]
    0x2d984e1: xor    edx,edx
    0x2d984e3: mov    rsi,rbx
    0x2d984e6: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2d984eb: mov    rdi,rbp
    0x2d984ee: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d984f3: mov    rdi,rax
    0x2d984f6: mov    rsi,r12
    0x2d984f9: call   1dffee0 <GameCore::Player::Units::DelayedDestroy(GameCore::Unit::Instance*)@plt>
    0x2d984fe: mov    BYTE PTR [r15+0x1],0x1
    0x2d98503: mov    BYTE PTR [r15],0x1
    0x2d98507: add    rsp,0x68
    0x2d9850b: pop    rbx
    0x2d9850c: pop    r12
    0x2d9850e: pop    r13
    0x2d98510: pop    r14
    0x2d98512: pop    r15
    0x2d98514: pop    rbp
    0x2d98515: ret
    */
    throw "TODO: reconstruct 0x2d980d0";
}
// XP2 pending 0x2d98690
GameCore::SharedParameters::InstanceRef GameCore::Unit::Operations::BuildImprovement::MakeParameters() const {
    /* XP2 assembly
    0x2d98690: push   rbp
    0x2d98691: push   r14
    0x2d98693: push   rbx
    0x2d98694: mov    rbx,rdi
    0x2d98697: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d9869c: mov    r14d,eax
    0x2d9869f: lea    rdx,[rip+0x1fc851]        # 2f94ef7 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x57>
    0x2d986a6: mov    edi,0x10
    0x2d986ab: mov    ecx,0x2ae
    0x2d986b0: mov    r8d,0x33
    0x2d986b6: xor    r9d,r9d
    0x2d986b9: mov    esi,r14d
    0x2d986bc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d986c1: mov    rbp,rax
    0x2d986c4: xorps  xmm0,xmm0
    0x2d986c7: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2d986cb: mov    rdi,rbp
    0x2d986ce: call   1f10390 <GameCore::Unit::Operations::BuildImprovement::ClassParameters::ClassParameters()@plt>
    0x2d986d3: xor    edx,edx
    0x2d986d5: mov    rdi,rbx
    0x2d986d8: mov    rsi,rbp
    0x2d986db: call   1f36410 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::Unit::Operations::BuildImprovement::ClassParameters>(GameCore::Unit::Operations::BuildImprovement::ClassParameters*, std::__1::enable_if<is_convertible<GameCore::Unit::Operations::BuildImprovement::ClassParameters*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x2d986e0: mov    rax,rbx
    0x2d986e3: pop    rbx
    0x2d986e4: pop    r14
    0x2d986e6: pop    rbp
    0x2d986e7: ret
    0x2d986e8: mov    rbx,rax
    0x2d986eb: lea    rdx,[rip+0x1fc805]        # 2f94ef7 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0x57>
    0x2d986f2: mov    ecx,0x2ae
    0x2d986f7: mov    r8d,0x33
    0x2d986fd: xor    r9d,r9d
    0x2d98700: mov    rdi,rbp
    0x2d98703: mov    esi,r14d
    0x2d98706: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d9870b: mov    rdi,rbx
    0x2d9870e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d98690";
}
// XP2 pending 0x2d98940
GameCore::Unit::Operations::BuildImprovement::ClassParameters * GameCore::Unit::Operations::BuildImprovement::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x2d98940: mov    rax,rsi
    0x2d98943: ret
    */
    throw "TODO: reconstruct 0x2d98940";
}
// XP2 pending 0x2d98950
const GameCore::Unit::Operations::BuildImprovement::ClassParameters * GameCore::Unit::Operations::BuildImprovement::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x2d98950: mov    rax,rsi
    0x2d98953: ret
    */
    throw "TODO: reconstruct 0x2d98950";
}
// XP2 pending 0x2d985d0
bool GameCore::Unit::Operations::BuildImprovement::MakeRequest(GameCore::ImprovementTypes improvement, GameCore::Unit::Operations::Request * pkRequest) {
    /* XP2 assembly
    0x2d985d0: push   rbp
    0x2d985d1: push   r15
    0x2d985d3: push   r14
    0x2d985d5: push   r12
    0x2d985d7: push   rbx
    0x2d985d8: sub    rsp,0x20
    0x2d985dc: mov    r12,rsi
    0x2d985df: mov    r14d,edi
    0x2d985e2: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d985e7: mov    rbp,rax
    0x2d985ea: mov    rax,QWORD PTR [rbp+0x0]
    0x2d985ee: mov    rbx,QWORD PTR [rax+0x98]
    0x2d985f5: call   1f1c2e0 <GameCore::Unit::Operations::BuildImprovement::GetOperationHash()@plt>
    0x2d985fa: mov    rdi,rbp
    0x2d985fd: mov    esi,eax
    0x2d985ff: call   rbx
    0x2d98601: mov    rbp,rax
    0x2d98604: test   rbp,rbp
    0x2d98607: je     2d9867f
    0x2d98609: mov    rdi,rbp
    0x2d9860c: call   1e4b880 <GameCore::Unit::Operations::BaseHandler::GetType() const@plt>
    0x2d98611: mov    DWORD PTR [r12],eax
    0x2d98615: mov    rax,QWORD PTR [rbp+0x0]
    0x2d98619: mov    r15,rsp
    0x2d9861c: mov    rdi,r15
    0x2d9861f: mov    rsi,rbp
    0x2d98622: call   QWORD PTR [rax+0x80]
    0x2d98628: mov    rax,QWORD PTR [rsp]
    0x2d9862c: mov    rcx,QWORD PTR [rsp+0x8]
    0x2d98631: xorps  xmm0,xmm0
    0x2d98634: movaps XMMWORD PTR [rsp],xmm0
    0x2d98638: mov    rdx,QWORD PTR [r12+0x8]
    0x2d9863d: mov    QWORD PTR [rsp+0x10],rdx
    0x2d98642: mov    QWORD PTR [r12+0x8],rax
    0x2d98647: mov    rax,QWORD PTR [r12+0x10]
    0x2d9864c: mov    QWORD PTR [rsp+0x18],rax
    0x2d98651: mov    QWORD PTR [r12+0x10],rcx
    0x2d98656: lea    rdi,[rsp+0x10]
    0x2d9865b: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d98660: mov    rdi,r15
    0x2d98663: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d98668: mov    rax,QWORD PTR [rbp+0x0]
    0x2d9866c: mov    rdi,rbp
    0x2d9866f: mov    rsi,r12
    0x2d98672: mov    edx,r14d
    0x2d98675: call   QWORD PTR [rax+0xc8]
    0x2d9867b: mov    al,0x1
    0x2d9867d: jmp    2d98681
    0x2d9867f: xor    eax,eax
    0x2d98681: add    rsp,0x20
    0x2d98685: pop    rbx
    0x2d98686: pop    r12
    0x2d98688: pop    r14
    0x2d9868a: pop    r15
    0x2d9868c: pop    rbp
    0x2d9868d: ret
    */
    throw "TODO: reconstruct 0x2d985d0";
}
// XP2 pending 0x2d98520
GameCore::ImprovementTypes GameCore::Unit::Operations::BuildImprovement::GetRequestImprovementType(const GameCore::Unit::Operations::Request & kOperationRequest) {
    /* XP2 assembly
    0x2d98520: mov    rax,QWORD PTR [rdi+0x8]
    0x2d98524: test   rax,rax
    0x2d98527: je     2d9852d
    0x2d98529: mov    eax,DWORD PTR [rax+0xc]
    0x2d9852c: ret
    0x2d9852d: mov    eax,0xffffffff
    0x2d98532: ret
    */
    throw "TODO: reconstruct 0x2d98520";
}
// XP2 pending 0x2d97f80
GameCore::ImprovementTypes GameCore::Unit::Operations::BuildImprovement::GetBestValidImprovement(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d97f80: push   rbp
    0x2d97f81: push   r15
    0x2d97f83: push   r14
    0x2d97f85: push   r13
    0x2d97f87: push   r12
    0x2d97f89: push   rbx
    0x2d97f8a: push   rax
    0x2d97f8b: mov    r14d,edx
    0x2d97f8e: mov    rbp,rsi
    0x2d97f91: mov    r13,rdi
    0x2d97f94: test   r13,r13
    0x2d97f97: je     2d97fbd
    0x2d97f99: mov    rdi,r13
    0x2d97f9c: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2d97fa1: cmp    eax,0xffffffff
    0x2d97fa4: jne    2d97fbd
    0x2d97fa6: mov    rax,QWORD PTR [r13+0x0]
    0x2d97faa: mov    rdi,r13
    0x2d97fad: call   QWORD PTR [rax+0x38]
    0x2d97fb0: mov    rdi,rax
    0x2d97fb3: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2d97fb8: cmp    eax,0xffffffff
    0x2d97fbb: je     2d97fd1
    0x2d97fbd: mov    eax,0xffffffff
    0x2d97fc2: add    rsp,0x8
    0x2d97fc6: pop    rbx
    0x2d97fc7: pop    r12
    0x2d97fc9: pop    r13
    0x2d97fcb: pop    r14
    0x2d97fcd: pop    r15
    0x2d97fcf: pop    rbp
    0x2d97fd0: ret
    0x2d97fd1: mov    rax,QWORD PTR [r13+0x0]
    0x2d97fd5: mov    rdi,r13
    0x2d97fd8: call   QWORD PTR [rax+0x38]
    0x2d97fdb: mov    rbx,rsp
    0x2d97fde: mov    rdi,rbx
    0x2d97fe1: mov    rsi,rax
    0x2d97fe4: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d97fe9: mov    rdi,rbx
    0x2d97fec: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d97ff1: mov    rbx,rax
    0x2d97ff4: test   rbx,rbx
    0x2d97ff7: je     2d97fbd
    0x2d97ff9: mov    rdi,rbx
    0x2d97ffc: call   1e4fe50 <GameCore::City::Instance::HasCityBuildAI() const@plt>
    0x2d98001: test   al,al
    0x2d98003: je     2d98036
    0x2d98005: mov    rdi,rbx
    0x2d98008: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x2d9800d: mov    rbx,rax
    0x2d98010: mov    r15,rsp
    0x2d98013: mov    rdi,r15
    0x2d98016: mov    rsi,r13
    0x2d98019: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d9801e: mov    ecx,0x1
    0x2d98023: mov    rdi,rbx
    0x2d98026: mov    rsi,r15
    0x2d98029: mov    rdx,rbp
    0x2d9802c: call   1f18340 <GameCore::AI::CityBuild::GetBestImprovementFor(GameCore::PlotCoord const&, GameCore::Unit::Instance const*, bool) const@plt>
    0x2d98031: cmp    eax,0xffffffff
    0x2d98034: jne    2d97fc2
    0x2d98036: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d9803b: mov    rdi,rax
    0x2d9803e: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x2d98043: mov    r15,rax
    0x2d98046: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2d9804b: mov    rdi,rax
    0x2d9804e: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x2d98053: mov    r12d,eax
    0x2d98056: test   r12d,r12d
    0x2d98059: jle    2d97fbd
    0x2d9805f: xor    ebp,ebp
    0x2d98061: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d98070: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2d98075: mov    rdi,rax
    0x2d98078: mov    esi,ebp
    0x2d9807a: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x2d9807f: mov    rbx,rax
    0x2d98082: mov    rdi,rbx
    0x2d98085: call   1ed41b0 <GameCore::Definition::Improvement::IsBuildable() const@plt>
    0x2d9808a: test   al,al
    0x2d9808c: je     2d980ad
    0x2d9808e: mov    rdi,rbx
    0x2d98091: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x2d98096: xor    r8d,r8d
    0x2d98099: mov    rdi,r15
    0x2d9809c: mov    rsi,r13
    0x2d9809f: mov    edx,eax
    0x2d980a1: mov    ecx,r14d
    0x2d980a4: call   1e3fb40 <GameCore::Map::Improvement::Builder::CanHaveImprovement(GameCore::Map::Plot::Instance const*, GameCore::ImprovementTypes, GameCore::PlayerTypes, bool) const@plt>
    0x2d980a9: test   al,al
    0x2d980ab: jne    2d980ba
    0x2d980ad: add    ebp,0x1
    0x2d980b0: cmp    ebp,r12d
    0x2d980b3: jl     2d98070
    0x2d980b5: jmp    2d97fbd
    0x2d980ba: mov    rdi,rbx
    0x2d980bd: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x2d980c2: jmp    2d97fc2
    */
    throw "TODO: reconstruct 0x2d97f80";
}
// XP2 pending 0x2d98540
void GameCore::Unit::Operations::BuildImprovement::SetAsRequestImprovementType(GameCore::Unit::Operations::Request * pkOperationRequest, GameCore::ImprovementTypes improvement) const {
    /* XP2 assembly
    0x2d98540: push   rbp
    0x2d98541: push   r15
    0x2d98543: push   r14
    0x2d98545: push   rbx
    0x2d98546: sub    rsp,0x28
    0x2d9854a: mov    r14d,edx
    0x2d9854d: mov    rbp,rsi
    0x2d98550: mov    rbx,rdi
    0x2d98553: test   rbp,rbp
    0x2d98556: je     2d985c1
    0x2d98558: cmp    QWORD PTR [rbp+0x8],0x0
    0x2d9855d: jne    2d985ad
    0x2d9855f: mov    rax,QWORD PTR [rbx]
    0x2d98562: mov    r15,rsp
    0x2d98565: mov    rdi,r15
    0x2d98568: mov    rsi,rbx
    0x2d9856b: call   QWORD PTR [rax+0x80]
    0x2d98571: mov    rax,QWORD PTR [rsp]
    0x2d98575: mov    rcx,QWORD PTR [rsp+0x8]
    0x2d9857a: xorps  xmm0,xmm0
    0x2d9857d: movaps XMMWORD PTR [rsp],xmm0
    0x2d98581: mov    rdx,QWORD PTR [rbp+0x8]
    0x2d98585: mov    QWORD PTR [rsp+0x18],rdx
    0x2d9858a: mov    QWORD PTR [rbp+0x8],rax
    0x2d9858e: mov    rax,QWORD PTR [rbp+0x10]
    0x2d98592: mov    QWORD PTR [rsp+0x20],rax
    0x2d98597: mov    QWORD PTR [rbp+0x10],rcx
    0x2d9859b: lea    rdi,[rsp+0x18]
    0x2d985a0: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d985a5: mov    rdi,r15
    0x2d985a8: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d985ad: mov    rax,QWORD PTR [rbx]
    0x2d985b0: mov    rsi,QWORD PTR [rbp+0x8]
    0x2d985b4: mov    rdi,rbx
    0x2d985b7: call   QWORD PTR [rax+0x88]
    0x2d985bd: mov    DWORD PTR [rax+0xc],r14d
    0x2d985c1: add    rsp,0x28
    0x2d985c5: pop    rbx
    0x2d985c6: pop    r14
    0x2d985c8: pop    r15
    0x2d985ca: pop    rbp
    0x2d985cb: ret
    */
    throw "TODO: reconstruct 0x2d98540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildImprovement::ClassParameters
// XP2 pending 0x2d98870
GameCore::Unit::Operations::BuildImprovement::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x2d98870: push   rbx
    0x2d98871: mov    rbx,rdi
    0x2d98874: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2d98879: mov    rax,QWORD PTR [rip+0xd7a008]        # 3b12888 <vtable for GameCore::Unit::Operations::BuildImprovement::ClassParameters+0x146c8>
    0x2d98880: add    rax,0x10
    0x2d98884: mov    QWORD PTR [rbx],rax
    0x2d98887: pop    rbx
    0x2d98888: ret
    */
    throw "TODO: reconstruct 0x2d98870";
}
// XP2 pending 0x2d98900
GameCore::Unit::Operations::BuildImprovement::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2d98900: push   rbx
    0x2d98901: mov    rbx,rdi
    0x2d98904: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2d98909: mov    rdi,rbx
    0x2d9890c: pop    rbx
    0x2d9890d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d98900";
}
// XP2 pending 0x2d971c0
bool GameCore::Unit::Operations::BuildImprovement::ClassParameters::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2d971c0: push   r14
    0x2d971c2: push   rbx
    0x2d971c3: push   rax
    0x2d971c4: mov    rbx,rsi
    0x2d971c7: mov    r14,rdi
    0x2d971ca: lea    rsi,[rsp+0x4]
    0x2d971cf: mov    rdi,rbx
    0x2d971d2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d971d7: lea    rsi,[r14+0x8]
    0x2d971db: mov    rdi,rbx
    0x2d971de: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2d971e3: lea    rsi,[r14+0xc]
    0x2d971e7: mov    rdi,rbx
    0x2d971ea: call   1e1c2b0 <Serialization::operator>>(Serialization::IStream&, GameCore::ImprovementTypes&)@plt>
    0x2d971ef: mov    al,0x1
    0x2d971f1: add    rsp,0x8
    0x2d971f5: pop    rbx
    0x2d971f6: pop    r14
    0x2d971f8: ret
    */
    throw "TODO: reconstruct 0x2d971c0";
}
// XP2 pending 0x2d97180
bool GameCore::Unit::Operations::BuildImprovement::ClassParameters::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2d97180: push   r14
    0x2d97182: push   rbx
    0x2d97183: push   rax
    0x2d97184: mov    rbx,rsi
    0x2d97187: mov    r14,rdi
    0x2d9718a: lea    rsi,[rip+0x1fdfef]        # 2f95180 <GameCore::Unit::Operations::CurrentVersion>
    0x2d97191: mov    rdi,rbx
    0x2d97194: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d97199: lea    rsi,[r14+0x8]
    0x2d9719d: mov    rdi,rbx
    0x2d971a0: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2d971a5: lea    rsi,[r14+0xc]
    0x2d971a9: mov    rdi,rbx
    0x2d971ac: call   1e04300 <Serialization::operator<<(Serialization::OStream&, GameCore::ImprovementTypes const&)@plt>
    0x2d971b1: mov    al,0x1
    0x2d971b3: add    rsp,0x8
    0x2d971b7: pop    rbx
    0x2d971b8: pop    r14
    0x2d971ba: ret
    */
    throw "TODO: reconstruct 0x2d97180";
}
// XP2 pending 0x2d97200
bool GameCore::Unit::Operations::BuildImprovement::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    /* XP2 assembly
    0x2d97200: push   rbx
    0x2d97201: mov    rax,rsi
    0x2d97204: mov    rbx,rdi
    0x2d97207: mov    rcx,QWORD PTR [rax]
    0x2d9720a: mov    esi,0xcbcb6fb5
    0x2d9720f: mov    rdi,rax
    0x2d97212: call   QWORD PTR [rcx+0x60]
    0x2d97215: test   rax,rax
    0x2d97218: je     2d9722b
    0x2d9721a: mov    rdi,rax
    0x2d9721d: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x2d97222: mov    edi,DWORD PTR [rax]
    0x2d97224: call   1eecf80 <GameCore::Types::GetIndex(GameCore::ImprovementTypes)@plt>
    0x2d97229: jmp    2d97230
    0x2d9722b: mov    eax,0xffffffff
    0x2d97230: mov    DWORD PTR [rbx+0xc],eax
    0x2d97233: mov    al,0x1
    0x2d97235: pop    rbx
    0x2d97236: ret
    */
    throw "TODO: reconstruct 0x2d97200";
}
// XP2 pending 0x2d97240
bool GameCore::Unit::Operations::BuildImprovement::ClassParameters::Write(Data::TypedVariantMap & kParameters) const {
    /* XP2 assembly
    0x2d97240: push   rax
    0x2d97241: mov    rax,rsi
    0x2d97244: mov    rcx,QWORD PTR [rax]
    0x2d97247: mov    edx,DWORD PTR [rdi+0xc]
    0x2d9724a: mov    esi,0xcbcb6fb5
    0x2d9724f: mov    rdi,rax
    0x2d97252: call   QWORD PTR [rcx+0x98]
    0x2d97258: mov    al,0x1
    0x2d9725a: pop    rcx
    0x2d9725b: ret
    */
    throw "TODO: reconstruct 0x2d97240";
}
// XP2 pending 0x2d97260
AutoVariableString GameCore::Unit::Operations::BuildImprovement::ClassParameters::toString() const {
    /* XP2 assembly
    0x2d97260: push   rbp
    0x2d97261: push   r14
    0x2d97263: push   rbx
    0x2d97264: mov    r14,rsi
    0x2d97267: mov    rbx,rdi
    0x2d9726a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2d9726f: mov    esi,0x80
    0x2d97274: mov    rdi,rbx
    0x2d97277: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d9727c: mov    ebp,DWORD PTR [r14+0xc]
    0x2d97280: mov    edi,ebp
    0x2d97282: call   1e90ac0 <GameCore::Types::GetName(GameCore::ImprovementTypes)@plt>
    0x2d97287: mov    rcx,rax
    0x2d9728a: mov    r8d,DWORD PTR [r14+0x8]
    0x2d9728e: lea    rsi,[rip+0x1fdcce]        # 2f94f63 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0xc3>
    0x2d97295: xor    eax,eax
    0x2d97297: mov    rdi,rbx
    0x2d9729a: mov    edx,ebp
    0x2d9729c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d972a1: mov    rax,rbx
    0x2d972a4: pop    rbx
    0x2d972a5: pop    r14
    0x2d972a7: pop    rbp
    0x2d972a8: ret
    0x2d972a9: mov    rbp,rax
    0x2d972ac: mov    rdi,rbx
    0x2d972af: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d972b4: mov    rdi,rbp
    0x2d972b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d97260";
}
#endif // XP2 scaffold
