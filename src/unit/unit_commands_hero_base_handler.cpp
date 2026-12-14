
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroBaseHandler
// XP2 pending 0x2d84150
GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler() {
    /* XP2 assembly
    0x2d84150: push   rbx
    0x2d84151: mov    rbx,rdi
    0x2d84154: call   1f4b4a0 <GameCore::Unit::Commands::BaseHandler::BaseHandler()@plt>
    0x2d84159: mov    rax,QWORD PTR [rip+0xd988f8]        # 3b1ca58 <vtable for GameCore::Unit::Commands::HeroBaseHandler+0x206c8>
    0x2d84160: add    rax,0x10
    0x2d84164: mov    QWORD PTR [rbx],rax
    0x2d84167: movaps xmm0,XMMWORD PTR [rip+0x20e012]        # 2f92180 <typeinfo name for GameCore::Unit::Commands::HeroAreaDamageHeal+0x30>
    0x2d8416e: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2d84172: mov    DWORD PTR [rbx+0x20],0xffffffff
    0x2d84179: pop    rbx
    0x2d8417a: ret
    */
    throw "TODO: reconstruct 0x2d84150";
}
// XP2 pending 0x2d84630
GameCore::Unit::Commands::HeroBaseHandler::~HeroBaseHandler() {
    /* XP2 assembly
    0x2d84630: push   rbx
    0x2d84631: mov    rbx,rdi
    0x2d84634: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d84639: mov    rdi,rbx
    0x2d8463c: pop    rbx
    0x2d8463d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d84630";
}
// XP2 pending 0x2d84180
void GameCore::Unit::Commands::HeroBaseHandler::Initialize() {
    /* XP2 assembly
    0x2d84180: push   r14
    0x2d84182: push   rbx
    0x2d84183: push   rax
    0x2d84184: mov    r14,rdi
    0x2d84187: call   1f66ab0 <GameCore::Definitions::GetUnitCommandDefinitions()@plt>
    0x2d8418c: mov    esi,DWORD PTR [r14+0xc]
    0x2d84190: mov    rdi,rax
    0x2d84193: call   1e16160 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::Find(unsigned int) const@plt>
    0x2d84198: mov    rbx,rax
    0x2d8419b: test   rbx,rbx
    0x2d8419e: je     2d841e6
    0x2d841a0: mov    esi,0x51d5b2dc
    0x2d841a5: mov    rdi,rbx
    0x2d841a8: call   1ed4230 <GameCore::Definition::IProperties::FindProperty(unsigned int) const@plt>
    0x2d841ad: test   rax,rax
    0x2d841b0: je     2d841cd
    0x2d841b2: mov    rdi,rax
    0x2d841b5: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x2d841ba: mov    rdi,rax
    0x2d841bd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d841c2: mov    edi,eax
    0x2d841c4: call   1f779e0 <GameCore::Definition::Utility::NameToCostProgressionModel(int)@plt>
    0x2d841c9: mov    DWORD PTR [r14+0x20],eax
    0x2d841cd: mov    esi,0x6f2cb52c
    0x2d841d2: mov    rdi,rbx
    0x2d841d5: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d841da: mov    rdi,rax
    0x2d841dd: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d841e2: mov    DWORD PTR [r14+0x1c],eax
    0x2d841e6: add    rsp,0x8
    0x2d841ea: pop    rbx
    0x2d841eb: pop    r14
    0x2d841ed: ret
    */
    throw "TODO: reconstruct 0x2d84180";
}
// XP2 pending 0x2d841f0
bool GameCore::Unit::Commands::HeroBaseHandler::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d841f0: push   rbp
    0x2d841f1: push   r15
    0x2d841f3: push   r14
    0x2d841f5: push   r13
    0x2d841f7: push   r12
    0x2d841f9: push   rbx
    0x2d841fa: sub    rsp,0x88
    0x2d84201: mov    r15,r8
    0x2d84204: mov    ebx,ecx
    0x2d84206: mov    r14,rsi
    0x2d84209: mov    rbp,rdi
    0x2d8420c: mov    edi,DWORD PTR [rbp+0xc]
    0x2d8420f: call   1f97e50 <GameCore::Game::HeroesManager::CanStartCommand(unsigned int, GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d84214: test   al,al
    0x2d84216: je     2d842c6
    0x2d8421c: test   r15,r15
    0x2d8421f: je     2d84271
    0x2d84221: mov    r13d,ebx
    0x2d84224: mov    rax,QWORD PTR [rbp+0x0]
    0x2d84228: mov    rbx,QWORD PTR [rax+0x40]
    0x2d8422c: mov    rdi,r14
    0x2d8422f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d84234: lea    r12,[rsp+0x8]
    0x2d84239: mov    rdi,r12
    0x2d8423c: mov    rsi,rbp
    0x2d8423f: mov    edx,eax
    0x2d84241: mov    rcx,r14
    0x2d84244: call   rbx
    0x2d84246: mov    rdi,r12
    0x2d84249: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2d8424e: test   al,al
    0x2d84250: jne    2d84264
    0x2d84252: lea    rdx,[rsp+0x8]
    0x2d84257: mov    esi,0xa3540d8d
    0x2d8425c: mov    rdi,r15
    0x2d8425f: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d84264: lea    rdi,[rsp+0x8]
    0x2d84269: call   1e2f960 <Localization::String::~String()@plt>
    0x2d8426e: mov    ebx,r13d
    0x2d84271: cmp    DWORD PTR [rbp+0x14],0x0
    0x2d84275: jle    2d842cd
    0x2d84277: mov    rdi,r14
    0x2d8427a: call   1f2d4d0 <GameCore::Unit::Instance::GetActionCharges() const@plt>
    0x2d8427f: cmp    eax,DWORD PTR [rbp+0x14]
    0x2d84282: setge  r13b
    0x2d84286: jge    2d842be
    0x2d84288: test   r15,r15
    0x2d8428b: je     2d842be
    0x2d8428d: lea    rsi,[rip+0x20defc]        # 2f92190 <typeinfo name for GameCore::Unit::Commands::HeroAreaDamageHeal+0x40>
    0x2d84294: lea    r12,[rsp+0x8]
    0x2d84299: mov    rdi,r12
    0x2d8429c: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d842a1: mov    esi,0x87150719
    0x2d842a6: mov    rdi,r15
    0x2d842a9: mov    rdx,r12
    0x2d842ac: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d842b1: lea    rdi,[rsp+0x8]
    0x2d842b6: call   1e2f960 <Localization::String::~String()@plt>
    0x2d842bb: xor    r13d,r13d
    0x2d842be: cmp    BYTE PTR [rbp+0x10],0x0
    0x2d842c2: jne    2d842d6
    0x2d842c4: jmp    2d8430d
    0x2d842c6: xor    eax,eax
    0x2d842c8: jmp    2d843f2
    0x2d842cd: mov    r13b,0x1
    0x2d842d0: cmp    BYTE PTR [rbp+0x10],0x0
    0x2d842d4: je     2d8430d
    0x2d842d6: mov    rdi,r14
    0x2d842d9: call   1faff50 <GameCore::Unit::Instance::HasMoved() const@plt>
    0x2d842de: test   al,al
    0x2d842e0: je     2d8430d
    0x2d842e2: test   r15,r15
    0x2d842e5: je     2d8435b
    0x2d842e7: lea    rsi,[rip+0x20ded2]        # 2f921c0 <typeinfo name for GameCore::Unit::Commands::HeroAreaDamageHeal+0x70>
    0x2d842ee: lea    r12,[rsp+0x8]
    0x2d842f3: mov    rdi,r12
    0x2d842f6: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d842fb: mov    esi,0x87150719
    0x2d84300: mov    rdi,r15
    0x2d84303: mov    rdx,r12
    0x2d84306: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d8430b: jmp    2d84351
    0x2d8430d: cmp    BYTE PTR [rbp+0x11],0x0
    0x2d84311: je     2d84369
    0x2d84313: mov    rdi,r14
    0x2d84316: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x2d8431b: mov    r12d,eax
    0x2d8431e: test   r12b,r12b
    0x2d84321: je     2d84326
    0x2d84323: mov    r12d,r13d
    0x2d84326: jne    2d8435e
    0x2d84328: test   r15,r15
    0x2d8432b: je     2d8435e
    0x2d8432d: lea    rsi,[rip+0x20dec0]        # 2f921f4 <typeinfo name for GameCore::Unit::Commands::HeroAreaDamageHeal+0xa4>
    0x2d84334: lea    r12,[rsp+0x8]
    0x2d84339: mov    rdi,r12
    0x2d8433c: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d84341: mov    esi,0x87150719
    0x2d84346: mov    rdi,r15
    0x2d84349: mov    rdx,r12
    0x2d8434c: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d84351: lea    rdi,[rsp+0x8]
    0x2d84356: call   1e2f960 <Localization::String::~String()@plt>
    0x2d8435b: xor    r12d,r12d
    0x2d8435e: cmp    BYTE PTR [rbp+0x13],0x0
    0x2d84362: jne    2d84372
    0x2d84364: jmp    2d843ea
    0x2d84369: mov    r12d,r13d
    0x2d8436c: cmp    BYTE PTR [rbp+0x13],0x0
    0x2d84370: je     2d843ea
    0x2d84372: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d84377: mov    rdi,rax
    0x2d8437a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2d8437f: mov    r13d,eax
    0x2d84382: mov    rdi,r14
    0x2d84385: call   1f16310 <GameCore::Unit::IInstance::GetDynamicProperties() const@plt>
    0x2d8438a: mov    rcx,QWORD PTR [rax]
    0x2d8438d: mov    esi,DWORD PTR [rbp+0xc]
    0x2d84390: mov    rdi,rax
    0x2d84393: call   QWORD PTR [rcx+0x60]
    0x2d84396: test   rax,rax
    0x2d84399: je     2d843ea
    0x2d8439b: mov    rdi,rax
    0x2d8439e: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d843a3: cmp    eax,r13d
    0x2d843a6: jl     2d843ae
    0x2d843a8: mov    r12d,0x0
    0x2d843ae: jl     2d843ea
    0x2d843b0: test   r15,r15
    0x2d843b3: je     2d843ea
    0x2d843b5: mov    ebp,ebx
    0x2d843b7: lea    rsi,[rip+0x20de5c]        # 2f9221a <typeinfo name for GameCore::Unit::Commands::HeroAreaDamageHeal+0xca>
    0x2d843be: lea    rbx,[rsp+0x8]
    0x2d843c3: mov    rdi,rbx
    0x2d843c6: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d843cb: mov    esi,0x87150719
    0x2d843d0: mov    rdi,r15
    0x2d843d3: mov    rdx,rbx
    0x2d843d6: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d843db: lea    rdi,[rsp+0x8]
    0x2d843e0: call   1e2f960 <Localization::String::~String()@plt>
    0x2d843e5: xor    r12d,r12d
    0x2d843e8: mov    ebx,ebp
    0x2d843ea: test   r12b,r12b
    0x2d843ed: setne  al
    0x2d843f0: or     al,bl
    0x2d843f2: add    rsp,0x88
    0x2d843f9: pop    rbx
    0x2d843fa: pop    r12
    0x2d843fc: pop    r13
    0x2d843fe: pop    r14
    0x2d84400: pop    r15
    0x2d84402: pop    rbp
    0x2d84403: ret
    0x2d84404: jmp    2d8440c
    0x2d84406: jmp    2d8440c
    0x2d84408: jmp    2d8440c
    0x2d8440a: jmp    2d8440c
    0x2d8440c: mov    rbx,rax
    0x2d8440f: lea    rdi,[rsp+0x8]
    0x2d84414: call   1e2f960 <Localization::String::~String()@plt>
    0x2d84419: mov    rdi,rbx
    0x2d8441c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d841f0";
}
// XP2 pending 0x2d84430
void GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d84430: push   rbp
    0x2d84431: push   r15
    0x2d84433: push   r14
    0x2d84435: push   r12
    0x2d84437: push   rbx
    0x2d84438: sub    rsp,0x10
    0x2d8443c: mov    r14,rdx
    0x2d8443f: mov    r15,rsi
    0x2d84442: mov    rbx,rdi
    0x2d84445: test   r15,r15
    0x2d84448: je     2d844d2
    0x2d8444e: mov    esi,DWORD PTR [rbx+0x14]
    0x2d84451: test   esi,esi
    0x2d84453: jle    2d8445f
    0x2d84455: neg    esi
    0x2d84457: mov    rdi,r15
    0x2d8445a: call   1fb8dd0 <GameCore::Unit::Instance::ChangeActionCharges(int)@plt>
    0x2d8445f: cmp    BYTE PTR [rbx+0x12],0x0
    0x2d84463: je     2d84475
    0x2d84465: mov    rdi,r15
    0x2d84468: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2d8446d: cmp    BYTE PTR [rbx+0x13],0x0
    0x2d84471: jne    2d8449c
    0x2d84473: jmp    2d844c4
    0x2d84475: mov    esi,DWORD PTR [rbx+0x18]
    0x2d84478: test   esi,esi
    0x2d8447a: jle    2d84496
    0x2d8447c: neg    esi
    0x2d8447e: lea    r12,[rsp+0x8]
    0x2d84483: mov    rdi,r12
    0x2d84486: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d8448b: mov    rdi,r15
    0x2d8448e: mov    rsi,r12
    0x2d84491: call   1fb9000 <GameCore::Unit::Instance::ChangeMovesRemaining(FixedPointT<8u>)@plt>
    0x2d84496: cmp    BYTE PTR [rbx+0x13],0x0
    0x2d8449a: je     2d844c4
    0x2d8449c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d844a1: mov    rdi,rax
    0x2d844a4: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2d844a9: mov    ebp,eax
    0x2d844ab: mov    rdi,r15
    0x2d844ae: call   1ed45b0 <GameCore::Unit::Instance::EditDynamicProperties()@plt>
    0x2d844b3: mov    rcx,QWORD PTR [rax]
    0x2d844b6: mov    esi,DWORD PTR [rbx+0xc]
    0x2d844b9: mov    rdi,rax
    0x2d844bc: mov    edx,ebp
    0x2d844be: call   QWORD PTR [rcx+0x90]
    0x2d844c4: mov    rdi,rbx
    0x2d844c7: mov    rsi,r15
    0x2d844ca: mov    rdx,r14
    0x2d844cd: call   1f34c60 <GameCore::Unit::Commands::BaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d844d2: add    rsp,0x10
    0x2d844d6: pop    rbx
    0x2d844d7: pop    r12
    0x2d844d9: pop    r14
    0x2d844db: pop    r15
    0x2d844dd: pop    rbp
    0x2d844de: ret
    */
    throw "TODO: reconstruct 0x2d84430";
}
// XP2 pending 0x2d844e0
int GameCore::Unit::Commands::HeroBaseHandler::GetCurrentScaledValue(GameCore::PlayerTypes ePlayer, int iBaseValue, bool bScaleBySpeed) const {
    /* XP2 assembly
    0x2d844e0: push   rbp
    0x2d844e1: push   r15
    0x2d844e3: push   r14
    0x2d844e5: push   r13
    0x2d844e7: push   r12
    0x2d844e9: push   rbx
    0x2d844ea: push   rax
    0x2d844eb: mov    r15d,ecx
    0x2d844ee: mov    ebx,edx
    0x2d844f0: mov    rbp,rdi
    0x2d844f3: cmp    esi,0xffffffff
    0x2d844f6: je     2d8461c
    0x2d844fc: test   ebx,ebx
    0x2d844fe: je     2d8461c
    0x2d84504: cmp    DWORD PTR [rbp+0x20],0xffffffff
    0x2d84508: je     2d8461c
    0x2d8450e: mov    edi,esi
    0x2d84510: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2d84515: mov    r14,rax
    0x2d84518: call   1f66ab0 <GameCore::Definitions::GetUnitCommandDefinitions()@plt>
    0x2d8451d: mov    esi,DWORD PTR [rbp+0xc]
    0x2d84520: mov    rdi,rax
    0x2d84523: call   1e16160 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::Find(unsigned int) const@plt>
    0x2d84528: test   rax,rax
    0x2d8452b: je     2d845df
    0x2d84531: mov    esi,0x48b74aed
    0x2d84536: mov    rdi,rax
    0x2d84539: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d8453e: mov    rdi,rax
    0x2d84541: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d84546: mov    r12d,eax
    0x2d84549: mov    eax,DWORD PTR [rbp+0x20]
    0x2d8454c: cmp    eax,0xffffffff
    0x2d8454f: je     2d845df
    0x2d84555: cmp    eax,0x7
    0x2d84558: je     2d8459d
    0x2d8455a: cmp    eax,0x1
    0x2d8455d: jne    2d8461c
    0x2d84563: mov    rdi,r14
    0x2d84566: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2d8456b: mov    rdi,rax
    0x2d8456e: call   1f81050 <GameCore::Player::Techs::GetPercentCompleteAllTechs() const@plt>
    0x2d84573: mov    r13d,eax
    0x2d84576: mov    rdi,r14
    0x2d84579: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2d8457e: mov    rdi,rax
    0x2d84581: call   1e1fb60 <GameCore::Player::Culture::GetPercentCompleteAllCivics() const@plt>
    0x2d84586: mov    rdi,r14
    0x2d84589: cmp    r13d,eax
    0x2d8458c: jle    2d845b2
    0x2d8458e: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2d84593: mov    rdi,rax
    0x2d84596: call   1f81050 <GameCore::Player::Techs::GetPercentCompleteAllTechs() const@plt>
    0x2d8459b: jmp    2d845bf
    0x2d8459d: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2d845a2: mov    esi,DWORD PTR [rbp+0x20]
    0x2d845a5: xor    r8d,r8d
    0x2d845a8: mov    rdi,rax
    0x2d845ab: mov    edx,ebx
    0x2d845ad: mov    ecx,r12d
    0x2d845b0: jmp    2d845d5
    0x2d845b2: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2d845b7: mov    rdi,rax
    0x2d845ba: call   1e1fb60 <GameCore::Player::Culture::GetPercentCompleteAllCivics() const@plt>
    0x2d845bf: mov    r13d,eax
    0x2d845c2: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2d845c7: mov    esi,DWORD PTR [rbp+0x20]
    0x2d845ca: mov    rdi,rax
    0x2d845cd: mov    edx,ebx
    0x2d845cf: mov    ecx,r12d
    0x2d845d2: mov    r8d,r13d
    0x2d845d5: mov    r9,r14
    0x2d845d8: call   1f9ddb0 <GameCore::Rules::Economic::Instance::ComputeCostEscalation(GameCore::CostProgressionModels, int, int, int, GameCore::Player::Instance const*)@plt>
    0x2d845dd: mov    ebx,eax
    0x2d845df: test   r15b,r15b
    0x2d845e2: je     2d845f5
    0x2d845e4: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2d845e9: mov    rdi,rax
    0x2d845ec: mov    esi,ebx
    0x2d845ee: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x2d845f3: mov    ebx,eax
    0x2d845f5: cmp    ebx,0x6
    0x2d845f8: jl     2d8461c
    0x2d845fa: cvtsi2ss xmm0,ebx
    0x2d845fe: divss  xmm0,DWORD PTR [rip+0xaeb66]        # 2e3316c <typeinfo name for GameCore::AI::UnitProduction+0xaec>
    0x2d84606: mov    rbx,rsp
    0x2d84609: mov    rdi,rbx
    0x2d8460c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2d84611: mov    rdi,rbx
    0x2d84614: call   1e6e580 <FixedPointT<8u>::Round() const@plt>
    0x2d84619: lea    ebx,[rax+rax*4]
    0x2d8461c: mov    eax,ebx
    0x2d8461e: add    rsp,0x8
    0x2d84622: pop    rbx
    0x2d84623: pop    r12
    0x2d84625: pop    r13
    0x2d84627: pop    r14
    0x2d84629: pop    r15
    0x2d8462b: pop    rbp
    0x2d8462c: ret
    */
    throw "TODO: reconstruct 0x2d844e0";
}
#endif // XP2 scaffold
