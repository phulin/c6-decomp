
#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::RestRepair
// XP2 pending 0x2dc8530
GameCore::Unit::Operations::XP2::RestRepair::~RestRepair() {
    /* XP2 assembly
    0x2dc8530: push   rbx
    0x2dc8531: mov    rbx,rdi
    0x2dc8534: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc8539: mov    rdi,rbx
    0x2dc853c: pop    rbx
    0x2dc853d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dc8530";
}
// XP2 pending 0x2dc7f00
void GameCore::Unit::Operations::XP2::RestRepair::Register() {
    /* XP2 assembly
    0x2dc7f00: push   r14
    0x2dc7f02: push   rbx
    0x2dc7f03: push   rax
    0x2dc7f04: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2dc7f09: mov    rbx,rax
    0x2dc7f0c: mov    rax,QWORD PTR [rbx]
    0x2dc7f0f: mov    r14,QWORD PTR [rax+0xb8]
    0x2dc7f16: call   1f54e30 <GameCore::Unit::Operations::XP2::RestRepair::Create()@plt>
    0x2dc7f1b: mov    rdi,rbx
    0x2dc7f1e: mov    rsi,rax
    0x2dc7f21: mov    rax,r14
    0x2dc7f24: add    rsp,0x8
    0x2dc7f28: pop    rbx
    0x2dc7f29: pop    r14
    0x2dc7f2b: jmp    rax
    */
    throw "TODO: reconstruct 0x2dc7f00";
}
// XP2 pending 0x2dc7f30
GameCore::Unit::Operations::XP2::RestRepair * GameCore::Unit::Operations::XP2::RestRepair::Create() {
    /* XP2 assembly
    0x2dc7f30: push   rbp
    0x2dc7f31: push   r14
    0x2dc7f33: push   rbx
    0x2dc7f34: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2dc7f39: mov    ebp,eax
    0x2dc7f3b: lea    rdx,[rip+0x1d2ac6]        # 2f9aa08 <typeinfo name for GameCore::Unit::Operations::XP2::Repair+0x28>
    0x2dc7f42: mov    edi,0x10
    0x2dc7f47: mov    ecx,0x26
    0x2dc7f4c: mov    r8d,0x33
    0x2dc7f52: xor    r9d,r9d
    0x2dc7f55: mov    esi,ebp
    0x2dc7f57: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2dc7f5c: mov    rbx,rax
    0x2dc7f5f: mov    rdi,rbx
    0x2dc7f62: call   1faf000 <GameCore::Unit::Operations::XP2::RestRepair::RestRepair()@plt>
    0x2dc7f67: mov    rax,rbx
    0x2dc7f6a: pop    rbx
    0x2dc7f6b: pop    r14
    0x2dc7f6d: pop    rbp
    0x2dc7f6e: ret
    0x2dc7f6f: mov    r14,rax
    0x2dc7f72: lea    rdx,[rip+0x1d2a8f]        # 2f9aa08 <typeinfo name for GameCore::Unit::Operations::XP2::Repair+0x28>
    0x2dc7f79: mov    ecx,0x26
    0x2dc7f7e: mov    r8d,0x33
    0x2dc7f84: xor    r9d,r9d
    0x2dc7f87: mov    rdi,rbx
    0x2dc7f8a: mov    esi,ebp
    0x2dc7f8c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2dc7f91: mov    rdi,r14
    0x2dc7f94: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dc7f30";
}
// XP2 pending 0x2dc8520
GameCore::Unit::Operations::Types::TypeHash GameCore::Unit::Operations::XP2::RestRepair::GetOperationHash() {
    /* XP2 assembly
    0x2dc8520: mov    eax,0x7d63187b
    0x2dc8525: ret
    */
    throw "TODO: reconstruct 0x2dc8520";
}
// XP2 pending 0x2dc7fa0
GameCore::UnitOperationTypes GameCore::Unit::Operations::XP2::RestRepair::GetOperationType() {
    /* XP2 assembly
    0x2dc7fa0: push   r14
    0x2dc7fa2: push   rbx
    0x2dc7fa3: push   rax
    0x2dc7fa4: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dc7fa9: mov    rbx,rax
    0x2dc7fac: mov    rax,QWORD PTR [rbx]
    0x2dc7faf: mov    r14,QWORD PTR [rax+0xa0]
    0x2dc7fb6: call   1e4aff0 <GameCore::Unit::Operations::XP2::RestRepair::GetOperationHash()@plt>
    0x2dc7fbb: mov    rdi,rbx
    0x2dc7fbe: mov    esi,eax
    0x2dc7fc0: mov    rax,r14
    0x2dc7fc3: add    rsp,0x8
    0x2dc7fc7: pop    rbx
    0x2dc7fc8: pop    r14
    0x2dc7fca: jmp    rax
    */
    throw "TODO: reconstruct 0x2dc7fa0";
}
// XP2 pending 0x2dc7fd0
GameCore::Unit::Operations::XP2::RestRepair::RestRepair() {
    /* XP2 assembly
    0x2dc7fd0: push   rbx
    0x2dc7fd1: mov    rbx,rdi
    0x2dc7fd4: call   1fb3df0 <GameCore::Unit::Operations::RestRepair::RestRepair()@plt>
    0x2dc7fd9: mov    rax,QWORD PTR [rip+0xd50be0]        # 3b18bc0 <vtable for GameCore::Unit::Operations::XP2::RestRepair+0x14d70>
    0x2dc7fe0: add    rax,0x10
    0x2dc7fe4: mov    QWORD PTR [rbx],rax
    0x2dc7fe7: call   1e4aff0 <GameCore::Unit::Operations::XP2::RestRepair::GetOperationHash()@plt>
    0x2dc7fec: mov    DWORD PTR [rbx+0xc],eax
    0x2dc7fef: pop    rbx
    0x2dc7ff0: ret
    */
    throw "TODO: reconstruct 0x2dc7fd0";
}
// XP2 pending 0x2dc8000
bool GameCore::Unit::Operations::XP2::RestRepair::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2dc8000: push   rbp
    0x2dc8001: push   r15
    0x2dc8003: push   r14
    0x2dc8005: push   r13
    0x2dc8007: push   r12
    0x2dc8009: push   rbx
    0x2dc800a: sub    rsp,0x98
    0x2dc8011: mov    r13,r9
    0x2dc8014: mov    ebx,r8d
    0x2dc8017: mov    r14,rcx
    0x2dc801a: mov    r12,rsi
    0x2dc801d: mov    rbp,rdi
    0x2dc8020: test   r12,r12
    0x2dc8023: je     2dc8049
    0x2dc8025: mov    rdi,r12
    0x2dc8028: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x2dc802d: test   al,al
    0x2dc802f: jne    2dc8049
    0x2dc8031: mov    rdi,r12
    0x2dc8034: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2dc8039: test   eax,eax
    0x2dc803b: je     2dc8049
    0x2dc803d: mov    rdi,r12
    0x2dc8040: call   1e06f20 <GameCore::Unit::CInstance::IsWaiting() const@plt>
    0x2dc8045: test   al,al
    0x2dc8047: je     2dc805f
    0x2dc8049: xor    ecx,ecx
    0x2dc804b: mov    eax,ecx
    0x2dc804d: add    rsp,0x98
    0x2dc8054: pop    rbx
    0x2dc8055: pop    r12
    0x2dc8057: pop    r13
    0x2dc8059: pop    r14
    0x2dc805b: pop    r15
    0x2dc805d: pop    rbp
    0x2dc805e: ret
    0x2dc805f: mov    rdi,r12
    0x2dc8062: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2dc8067: cmp    eax,0x2
    0x2dc806a: jne    2dc807c
    0x2dc806c: mov    rdi,r12
    0x2dc806f: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x2dc8074: test   al,al
    0x2dc8076: je     2dc8114
    0x2dc807c: mov    cl,0x1
    0x2dc807e: test   bl,bl
    0x2dc8080: jne    2dc804b
    0x2dc8082: mov    rdi,r12
    0x2dc8085: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2dc808a: mov    edi,eax
    0x2dc808c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2dc8091: mov    r15,rax
    0x2dc8094: mov    rdi,r12
    0x2dc8097: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2dc809c: mov    rdi,rax
    0x2dc809f: call   1e2a040 <GameCore::Definition::Unit::GetStrategicResourceReference() const@plt>
    0x2dc80a4: mov    rbx,rax
    0x2dc80a7: test   rbx,rbx
    0x2dc80aa: je     2dc80ce
    0x2dc80ac: mov    rdi,r15
    0x2dc80af: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2dc80b4: mov    rdi,rbx
    0x2dc80b7: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x2dc80bc: mov    rdi,r15
    0x2dc80bf: mov    esi,eax
    0x2dc80c1: call   1e87b80 <GameCore::Map::Resource::Manager::CanAccessResourceForUnitHealing(GameCore::Player::Instance const&, GameCore::ResourceTypes)@plt>
    0x2dc80c6: test   al,al
    0x2dc80c8: je     2dc8227
    0x2dc80ce: mov    rax,QWORD PTR [rbp+0x0]
    0x2dc80d2: mov    rdi,rbp
    0x2dc80d5: mov    rsi,r12
    0x2dc80d8: call   QWORD PTR [rax+0xc8]
    0x2dc80de: test   al,al
    0x2dc80e0: je     2dc812e
    0x2dc80e2: test   r13,r13
    0x2dc80e5: je     2dc8049
    0x2dc80eb: lea    rsi,[rip+0x1ce1ec]        # 2f962de <typeinfo name for GameCore::Unit::Operations::HarvestResource+0x8e>
    0x2dc80f2: lea    rbx,[rsp+0x18]
    0x2dc80f7: mov    rdi,rbx
    0x2dc80fa: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dc80ff: mov    esi,0x87150719
    0x2dc8104: mov    rdi,r13
    0x2dc8107: mov    rdx,rbx
    0x2dc810a: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2dc810f: jmp    2dc8268
    0x2dc8114: xor    esi,esi
    0x2dc8116: mov    rdi,r12
    0x2dc8119: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2dc811e: test   eax,eax
    0x2dc8120: setle  cl
    0x2dc8123: jle    2dc807e
    0x2dc8129: jmp    2dc804b
    0x2dc812e: call   1ed6780 <GameCore::Rules::Movement::Get()@plt>
    0x2dc8133: mov    rbx,rax
    0x2dc8136: mov    rdi,r12
    0x2dc8139: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2dc813e: mov    ebp,eax
    0x2dc8140: mov    rdi,r12
    0x2dc8143: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2dc8148: mov    rdi,rbx
    0x2dc814b: mov    esi,ebp
    0x2dc814d: mov    rdx,rax
    0x2dc8150: call   1e6bfe0 <GameCore::Rules::Movement::Instance::GetDiplomaticTerritory(GameCore::PlayerTypes, GameCore::Map::Plot::Instance const*)@plt>
    0x2dc8155: mov    ebx,eax
    0x2dc8157: mov    rdi,r12
    0x2dc815a: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2dc815f: mov    rdi,rax
    0x2dc8162: call   1fb89d8 <GameCore::Unit::Religion::GetReligiousStrength() const@plt>
    0x2dc8167: test   eax,eax
    0x2dc8169: jle    2dc8277
    0x2dc816f: mov    rdi,r15
    0x2dc8172: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2dc8177: mov    rdi,rax
    0x2dc817a: mov    rsi,r14
    0x2dc817d: call   1f979b0 <GameCore::Player::Districts::GetReligionHealRate(GameCore::Map::Plot::Instance const*) const@plt>
    0x2dc8182: mov    r13d,eax
    0x2dc8185: mov    rdi,r14
    0x2dc8188: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2dc818d: mov    ebp,eax
    0x2dc818f: mov    rdi,r12
    0x2dc8192: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2dc8197: xor    r15d,r15d
    0x2dc819a: cmp    ebp,eax
    0x2dc819c: jne    2dc81f0
    0x2dc819e: mov    rdi,r14
    0x2dc81a1: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2dc81a6: cmp    eax,0xffffffff
    0x2dc81a9: je     2dc81f0
    0x2dc81ab: mov    rdi,r14
    0x2dc81ae: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x2dc81b3: test   al,al
    0x2dc81b5: jne    2dc81f0
    0x2dc81b7: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2dc81bc: mov    rbp,rax
    0x2dc81bf: mov    rdi,r14
    0x2dc81c2: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2dc81c7: mov    rdi,rbp
    0x2dc81ca: mov    esi,eax
    0x2dc81cc: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x2dc81d1: mov    rbp,rax
    0x2dc81d4: test   rbp,rbp
    0x2dc81d7: je     2dc81f0
    0x2dc81d9: mov    rdi,rbp
    0x2dc81dc: call   1f016a0 <GameCore::Definition::Improvement::GetReligiousUnitHealRate() const@plt>
    0x2dc81e1: test   eax,eax
    0x2dc81e3: jle    2dc81f0
    0x2dc81e5: mov    rdi,rbp
    0x2dc81e8: call   1f016a0 <GameCore::Definition::Improvement::GetReligiousUnitHealRate() const@plt>
    0x2dc81ed: mov    r15d,eax
    0x2dc81f0: cmp    r13d,r15d
    0x2dc81f3: cmovge r15d,r13d
    0x2dc81f7: cmp    ebx,0x3
    0x2dc81fa: je     2dc82b9
    0x2dc8200: cmp    ebx,0x2
    0x2dc8203: je     2dc82cb
    0x2dc8209: cmp    ebx,0x1
    0x2dc820c: jne    2dc82de
    0x2dc8212: mov    rdi,r12
    0x2dc8215: call   1f36020 <GameCore::Unit::Instance::GetHealthReligionModifiers() const@plt>
    0x2dc821a: mov    rdi,rax
    0x2dc821d: call   1eacca0 <GameCore::Unit::HealthReligionModifiers::GetExtraFriendlyHealReligion() const@plt>
    0x2dc8222: jmp    2dc82db
    0x2dc8227: test   r13,r13
    0x2dc822a: je     2dc8049
    0x2dc8230: lea    rsi,[rip+0x1cf259]        # 2f97490 <typeinfo name for GameCore::Unit::Operations::RepairRoute+0x90>
    0x2dc8237: lea    rdi,[rsp+0x18]
    0x2dc823c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dc8241: mov    rdi,rbx
    0x2dc8244: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2dc8249: lea    rdi,[rsp+0x18]
    0x2dc824e: mov    rsi,rax
    0x2dc8251: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2dc8256: lea    rdx,[rsp+0x18]
    0x2dc825b: mov    esi,0x87150719
    0x2dc8260: mov    rdi,r13
    0x2dc8263: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2dc8268: lea    rdi,[rsp+0x18]
    0x2dc826d: call   1e2f960 <Localization::String::~String()@plt>
    0x2dc8272: jmp    2dc8049
    0x2dc8277: cmp    ebx,0x3
    0x2dc827a: je     2dc8344
    0x2dc8280: cmp    ebx,0x2
    0x2dc8283: je     2dc8374
    0x2dc8289: xor    r15d,r15d
    0x2dc828c: cmp    ebx,0x1
    0x2dc828f: jne    2dc846c
    0x2dc8295: mov    rdi,r12
    0x2dc8298: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2dc829d: mov    ebx,eax
    0x2dc829f: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dc82a4: mov    rdi,rax
    0x2dc82a7: test   ebx,ebx
    0x2dc82a9: je     2dc83a4
    0x2dc82af: call   1ef1ce0 <GameCore::Game::GlobalParameters::COMBAT_HEAL_LAND_FRIENDLY() const@plt>
    0x2dc82b4: jmp    2dc83a9
    0x2dc82b9: mov    rdi,r12
    0x2dc82bc: call   1f36020 <GameCore::Unit::Instance::GetHealthReligionModifiers() const@plt>
    0x2dc82c1: mov    rdi,rax
    0x2dc82c4: call   1f9cc50 <GameCore::Unit::HealthReligionModifiers::GetExtraEnemyHealReligion() const@plt>
    0x2dc82c9: jmp    2dc82db
    0x2dc82cb: mov    rdi,r12
    0x2dc82ce: call   1f36020 <GameCore::Unit::Instance::GetHealthReligionModifiers() const@plt>
    0x2dc82d3: mov    rdi,rax
    0x2dc82d6: call   1f3e470 <GameCore::Unit::HealthReligionModifiers::GetExtraNeutralHealReligion() const@plt>
    0x2dc82db: add    r15d,eax
    0x2dc82de: mov    rdi,r14
    0x2dc82e1: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2dc82e6: mov    ebx,eax
    0x2dc82e8: mov    rdi,r12
    0x2dc82eb: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2dc82f0: cmp    ebx,eax
    0x2dc82f2: jne    2dc846c
    0x2dc82f8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2dc82fd: mov    rdi,rax
    0x2dc8300: call   1eb30d0 <GameCore::Map::Instance::GetCityPlots() const@plt>
    0x2dc8305: mov    rbx,rax
    0x2dc8308: lea    rbp,[rsp+0x10]
    0x2dc830d: mov    rdi,rbp
    0x2dc8310: mov    rsi,r14
    0x2dc8313: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2dc8318: mov    rdi,rbx
    0x2dc831b: mov    rsi,rbp
    0x2dc831e: call   1f8efa0 <GameCore::Map::CityPlots::GetPurchasedByCity(GameCore::PlotCoord) const@plt>
    0x2dc8323: test   rax,rax
    0x2dc8326: je     2dc846c
    0x2dc832c: mov    rdi,rax
    0x2dc832f: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x2dc8334: mov    rdi,rax
    0x2dc8337: call   1f6bde0 <GameCore::City::Religion::GetExtraReligiousHeal() const@plt>
    0x2dc833c: add    r15d,eax
    0x2dc833f: jmp    2dc846c
    0x2dc8344: mov    rdi,r12
    0x2dc8347: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x2dc834c: xor    r15d,r15d
    0x2dc834f: test   al,al
    0x2dc8351: jne    2dc83e3
    0x2dc8357: mov    rdi,r12
    0x2dc835a: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2dc835f: mov    ebx,eax
    0x2dc8361: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dc8366: mov    rdi,rax
    0x2dc8369: test   ebx,ebx
    0x2dc836b: je     2dc83c6
    0x2dc836d: call   1ecf7c0 <GameCore::Game::GlobalParameters::COMBAT_HEAL_LAND_ENEMY() const@plt>
    0x2dc8372: jmp    2dc83cb
    0x2dc8374: mov    rdi,r12
    0x2dc8377: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x2dc837c: xor    r15d,r15d
    0x2dc837f: test   al,al
    0x2dc8381: jne    2dc8434
    0x2dc8387: mov    rdi,r12
    0x2dc838a: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2dc838f: mov    ebx,eax
    0x2dc8391: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dc8396: mov    rdi,rax
    0x2dc8399: test   ebx,ebx
    0x2dc839b: je     2dc8417
    0x2dc839d: call   1e573c0 <GameCore::Game::GlobalParameters::COMBAT_HEAL_LAND_NEUTRAL() const@plt>
    0x2dc83a2: jmp    2dc841c
    0x2dc83a4: call   1e4b3a0 <GameCore::Game::GlobalParameters::COMBAT_HEAL_NAVAL_FRIENDLY() const@plt>
    0x2dc83a9: mov    ebx,eax
    0x2dc83ab: mov    rdi,r12
    0x2dc83ae: call   1fb50e0 <GameCore::Unit::Instance::GetHealthModifiers() const@plt>
    0x2dc83b3: mov    rdi,rax
    0x2dc83b6: call   1f16230 <GameCore::Unit::HealthModifiers::GetExtraFriendlyHeal() const@plt>
    0x2dc83bb: mov    r15d,eax
    0x2dc83be: add    r15d,ebx
    0x2dc83c1: jmp    2dc846c
    0x2dc83c6: call   1ebde40 <GameCore::Game::GlobalParameters::COMBAT_HEAL_NAVAL_ENEMY() const@plt>
    0x2dc83cb: mov    ebx,eax
    0x2dc83cd: mov    rdi,r12
    0x2dc83d0: call   1fb50e0 <GameCore::Unit::Instance::GetHealthModifiers() const@plt>
    0x2dc83d5: mov    rdi,rax
    0x2dc83d8: call   1e93c70 <GameCore::Unit::HealthModifiers::GetExtraEnemyHeal() const@plt>
    0x2dc83dd: mov    r15d,eax
    0x2dc83e0: add    r15d,ebx
    0x2dc83e3: test   r13,r13
    0x2dc83e6: je     2dc846c
    0x2dc83ec: test   r15d,r15d
    0x2dc83ef: jg     2dc846c
    0x2dc83f1: lea    rsi,[rip+0x1cf0cb]        # 2f974c3 <typeinfo name for GameCore::Unit::Operations::RepairRoute+0xc3>
    0x2dc83f8: lea    rbx,[rsp+0x18]
    0x2dc83fd: mov    rdi,rbx
    0x2dc8400: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dc8405: mov    esi,0x87150719
    0x2dc840a: mov    rdi,r13
    0x2dc840d: mov    rdx,rbx
    0x2dc8410: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2dc8415: jmp    2dc8462
    0x2dc8417: call   1f613d0 <GameCore::Game::GlobalParameters::COMBAT_HEAL_NAVAL_NEUTRAL() const@plt>
    0x2dc841c: mov    ebx,eax
    0x2dc841e: mov    rdi,r12
    0x2dc8421: call   1fb50e0 <GameCore::Unit::Instance::GetHealthModifiers() const@plt>
    0x2dc8426: mov    rdi,rax
    0x2dc8429: call   1f15730 <GameCore::Unit::HealthModifiers::GetExtraNeutralHeal() const@plt>
    0x2dc842e: mov    r15d,eax
    0x2dc8431: add    r15d,ebx
    0x2dc8434: test   r13,r13
    0x2dc8437: je     2dc846c
    0x2dc8439: test   r15d,r15d
    0x2dc843c: jg     2dc846c
    0x2dc843e: lea    rsi,[rip+0x1cf0af]        # 2f974f4 <typeinfo name for GameCore::Unit::Operations::RepairRoute+0xf4>
    0x2dc8445: lea    rbx,[rsp+0x18]
    0x2dc844a: mov    rdi,rbx
    0x2dc844d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dc8452: mov    esi,0x87150719
    0x2dc8457: mov    rdi,r13
    0x2dc845a: mov    rdx,rbx
    0x2dc845d: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2dc8462: lea    rdi,[rsp+0x18]
    0x2dc8467: call   1e2f960 <Localization::String::~String()@plt>
    0x2dc846c: mov    rdi,r14
    0x2dc846f: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2dc8474: mov    ebx,eax
    0x2dc8476: mov    rdi,r12
    0x2dc8479: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2dc847e: cmp    ebx,eax
    0x2dc8480: jne    2dc84f6
    0x2dc8482: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2dc8487: mov    rdi,rax
    0x2dc848a: call   1eb30d0 <GameCore::Map::Instance::GetCityPlots() const@plt>
    0x2dc848f: mov    rbx,rax
    0x2dc8492: lea    rbp,[rsp+0x8]
    0x2dc8497: mov    rdi,rbp
    0x2dc849a: mov    rsi,r14
    0x2dc849d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2dc84a2: mov    rdi,rbx
    0x2dc84a5: mov    rsi,rbp
    0x2dc84a8: call   1f8efa0 <GameCore::Map::CityPlots::GetPurchasedByCity(GameCore::PlotCoord) const@plt>
    0x2dc84ad: mov    rbx,rax
    0x2dc84b0: test   rbx,rbx
    0x2dc84b3: je     2dc84f6
    0x2dc84b5: mov    rdi,rbx
    0x2dc84b8: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2dc84bd: mov    edi,eax
    0x2dc84bf: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2dc84c4: mov    rdi,rax
    0x2dc84c7: call   1fa49c0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const&)@plt>
    0x2dc84cc: mov    rdi,rax
    0x2dc84cf: mov    rsi,rbx
    0x2dc84d2: call   1f9e3c0 <GameCore::Player::Governors::GetAssignedGovernor(GameCore::City::Instance const*) const@plt>
    0x2dc84d7: mov    rbx,rax
    0x2dc84da: test   rbx,rbx
    0x2dc84dd: je     2dc84f6
    0x2dc84df: mov    rdi,rbx
    0x2dc84e2: call   1e0e080 <GameCore::Governor::Instance::IsEstablished() const@plt>
    0x2dc84e7: test   al,al
    0x2dc84e9: je     2dc84f6
    0x2dc84eb: mov    rdi,rbx
    0x2dc84ee: call   1e6b0c0 <GameCore::Governor::Instance::GetExtraHeal() const@plt>
    0x2dc84f3: add    r15d,eax
    0x2dc84f6: test   r15d,r15d
    0x2dc84f9: setg   cl
    0x2dc84fc: jmp    2dc804b
    0x2dc8501: jmp    2dc8507
    0x2dc8503: jmp    2dc8507
    0x2dc8505: jmp    2dc8507
    0x2dc8507: mov    rbx,rax
    0x2dc850a: lea    rdi,[rsp+0x18]
    0x2dc850f: call   1e2f960 <Localization::String::~String()@plt>
    0x2dc8514: mov    rdi,rbx
    0x2dc8517: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dc8000";
}
#endif // XP2 scaffold
