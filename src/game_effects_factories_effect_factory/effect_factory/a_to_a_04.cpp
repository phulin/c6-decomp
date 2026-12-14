
#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>
// XP2 pending 0x258cc60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::EffectFactory() {
    /* XP2 assembly
    0x258cc60: push   r14
    0x258cc62: push   rbx
    0x258cc63: push   rax
    0x258cc64: mov    rbx,rdi
    0x258cc67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258cc6c: mov    rax,QWORD PTR [rip+0x158424d]        # 3b10ec0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>+0x7c018>
    0x258cc73: add    rax,0x10
    0x258cc77: mov    QWORD PTR [rbx],rax
    0x258cc7a: lea    rdi,[rip+0x911c9e]        # 2e9e91f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x91ef>
    0x258cc81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258cc86: mov    DWORD PTR [rbx+0x8],eax
    0x258cc89: add    rsp,0x8
    0x258cc8d: pop    rbx
    0x258cc8e: pop    r14
    0x258cc90: ret
    0x258cc91: mov    r14,rax
    0x258cc94: mov    rdi,rbx
    0x258cc97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258cc9c: mov    rdi,r14
    0x258cc9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258cc60";
}
// XP2 pending 0x258cd80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::~EffectFactory() {
    /* XP2 assembly
    0x258cd80: push   rbx
    0x258cd81: mov    rbx,rdi
    0x258cd84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258cd89: mov    rdi,rbx
    0x258cd8c: pop    rbx
    0x258cd8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258cd80";
}
// XP2 pending 0x258cda0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::GetTypeId() const {
    /* XP2 assembly
    0x258cda0: mov    eax,DWORD PTR [rdi+0x8]
    0x258cda3: ret
    */
    throw "TODO: reconstruct 0x258cda0";
}
// XP2 pending 0x258cdb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::GetTypeName() const {
    /* XP2 assembly
    0x258cdb0: lea    rax,[rip+0x911b68]        # 2e9e91f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x91ef>
    0x258cdb7: ret
    */
    throw "TODO: reconstruct 0x258cdb0";
}
// XP2 pending 0x258cdc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258cdc0: ret
    */
    throw "TODO: reconstruct 0x258cdc0";
}
// XP2 pending 0x258cdd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258cdd0: mov    al,0x1
    0x258cdd2: ret
    */
    throw "TODO: reconstruct 0x258cdd0";
}
// XP2 pending 0x258cde0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258cde0: push   r15
    0x258cde2: push   r14
    0x258cde4: push   rbx
    0x258cde5: sub    rsp,0x20
    0x258cde9: mov    r14,rdx
    0x258cdec: mov    rbx,rdi
    0x258cdef: lea    r15,[rsp+0x8]
    0x258cdf4: mov    rdi,r15
    0x258cdf7: call   1e3da90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::Allocator()@plt>
    0x258cdfc: lea    rdi,[rsp+0x10]
    0x258ce01: mov    rsi,r15
    0x258ce04: call   1f2f860 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted> const&)@plt>
    0x258ce09: mov    rdi,QWORD PTR [rsp+0x10]
    0x258ce0e: test   rdi,rdi
    0x258ce11: je     258ce36
    0x258ce13: mov    rsi,r14
    0x258ce16: call   1eb4a70 <GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258ce1b: mov    rax,QWORD PTR [rsp+0x10]
    0x258ce20: mov    QWORD PTR [rbx],rax
    0x258ce23: mov    rax,QWORD PTR [rsp+0x18]
    0x258ce28: mov    QWORD PTR [rbx+0x8],rax
    0x258ce2c: xorps  xmm0,xmm0
    0x258ce2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258ce34: jmp    258ce3c
    0x258ce36: xorps  xmm0,xmm0
    0x258ce39: movups XMMWORD PTR [rbx],xmm0
    0x258ce3c: lea    rdi,[rsp+0x10]
    0x258ce41: call   1e4e010 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::~shared_ptr()@plt>
    0x258ce46: lea    rdi,[rsp+0x8]
    0x258ce4b: call   1e27960 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::~Allocator()@plt>
    0x258ce50: mov    rax,rbx
    0x258ce53: add    rsp,0x20
    0x258ce57: pop    rbx
    0x258ce58: pop    r14
    0x258ce5a: pop    r15
    0x258ce5c: ret
    0x258ce5d: mov    rbx,rax
    0x258ce60: lea    rdi,[rsp+0x10]
    0x258ce65: call   1e4e010 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::~shared_ptr()@plt>
    0x258ce6a: jmp    258ce6f
    0x258ce6c: mov    rbx,rax
    0x258ce6f: lea    rdi,[rsp+0x8]
    0x258ce74: call   1e27960 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::~Allocator()@plt>
    0x258ce79: mov    rdi,rbx
    0x258ce7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258cde0";
}
// XP2 pending 0x258ce90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258ce90: xor    eax,eax
    0x258ce92: cmp    QWORD PTR [rsi],0x0
    0x258ce96: sete   al
    0x258ce99: lea    eax,[rax+rax*4]
    0x258ce9c: ret
    */
    throw "TODO: reconstruct 0x258ce90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>
// XP2 pending 0x258d1c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::EffectFactory() {
    /* XP2 assembly
    0x258d1c0: push   r14
    0x258d1c2: push   rbx
    0x258d1c3: push   rax
    0x258d1c4: mov    rbx,rdi
    0x258d1c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258d1cc: mov    rax,QWORD PTR [rip+0x158b3fd]        # 3b185d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>+0x83668>
    0x258d1d3: add    rax,0x10
    0x258d1d7: mov    QWORD PTR [rbx],rax
    0x258d1da: lea    rdi,[rip+0x911777]        # 2e9e958 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9228>
    0x258d1e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258d1e6: mov    DWORD PTR [rbx+0x8],eax
    0x258d1e9: add    rsp,0x8
    0x258d1ed: pop    rbx
    0x258d1ee: pop    r14
    0x258d1f0: ret
    0x258d1f1: mov    r14,rax
    0x258d1f4: mov    rdi,rbx
    0x258d1f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258d1fc: mov    rdi,r14
    0x258d1ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258d1c0";
}
// XP2 pending 0x258d2e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::~EffectFactory() {
    /* XP2 assembly
    0x258d2e0: push   rbx
    0x258d2e1: mov    rbx,rdi
    0x258d2e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258d2e9: mov    rdi,rbx
    0x258d2ec: pop    rbx
    0x258d2ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258d2e0";
}
// XP2 pending 0x258d300
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::GetTypeId() const {
    /* XP2 assembly
    0x258d300: mov    eax,DWORD PTR [rdi+0x8]
    0x258d303: ret
    */
    throw "TODO: reconstruct 0x258d300";
}
// XP2 pending 0x258d310
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::GetTypeName() const {
    /* XP2 assembly
    0x258d310: lea    rax,[rip+0x911641]        # 2e9e958 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9228>
    0x258d317: ret
    */
    throw "TODO: reconstruct 0x258d310";
}
// XP2 pending 0x258d320
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258d320: ret
    */
    throw "TODO: reconstruct 0x258d320";
}
// XP2 pending 0x258d330
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258d330: mov    al,0x1
    0x258d332: ret
    */
    throw "TODO: reconstruct 0x258d330";
}
// XP2 pending 0x258d340
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258d340: push   r15
    0x258d342: push   r14
    0x258d344: push   rbx
    0x258d345: sub    rsp,0x20
    0x258d349: mov    r14,rdx
    0x258d34c: mov    rbx,rdi
    0x258d34f: lea    r15,[rsp+0x8]
    0x258d354: mov    rdi,r15
    0x258d357: call   1f37f90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::Allocator()@plt>
    0x258d35c: lea    rdi,[rsp+0x10]
    0x258d361: mov    rsi,r15
    0x258d364: call   1e69e50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned> const&)@plt>
    0x258d369: mov    rdi,QWORD PTR [rsp+0x10]
    0x258d36e: test   rdi,rdi
    0x258d371: je     258d396
    0x258d373: mov    rsi,r14
    0x258d376: call   1f32aa0 <GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258d37b: mov    rax,QWORD PTR [rsp+0x10]
    0x258d380: mov    QWORD PTR [rbx],rax
    0x258d383: mov    rax,QWORD PTR [rsp+0x18]
    0x258d388: mov    QWORD PTR [rbx+0x8],rax
    0x258d38c: xorps  xmm0,xmm0
    0x258d38f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258d394: jmp    258d39c
    0x258d396: xorps  xmm0,xmm0
    0x258d399: movups XMMWORD PTR [rbx],xmm0
    0x258d39c: lea    rdi,[rsp+0x10]
    0x258d3a1: call   1ebf0d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::~shared_ptr()@plt>
    0x258d3a6: lea    rdi,[rsp+0x8]
    0x258d3ab: call   1f82f70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::~Allocator()@plt>
    0x258d3b0: mov    rax,rbx
    0x258d3b3: add    rsp,0x20
    0x258d3b7: pop    rbx
    0x258d3b8: pop    r14
    0x258d3ba: pop    r15
    0x258d3bc: ret
    0x258d3bd: mov    rbx,rax
    0x258d3c0: lea    rdi,[rsp+0x10]
    0x258d3c5: call   1ebf0d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::~shared_ptr()@plt>
    0x258d3ca: jmp    258d3cf
    0x258d3cc: mov    rbx,rax
    0x258d3cf: lea    rdi,[rsp+0x8]
    0x258d3d4: call   1f82f70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::~Allocator()@plt>
    0x258d3d9: mov    rdi,rbx
    0x258d3dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258d340";
}
// XP2 pending 0x258d3f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258d3f0: xor    eax,eax
    0x258d3f2: cmp    QWORD PTR [rsi],0x0
    0x258d3f6: sete   al
    0x258d3f9: lea    eax,[rax+rax*4]
    0x258d3fc: ret
    */
    throw "TODO: reconstruct 0x258d3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>
// XP2 pending 0x25feb80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::EffectFactory() {
    /* XP2 assembly
    0x25feb80: push   r14
    0x25feb82: push   rbx
    0x25feb83: push   rax
    0x25feb84: mov    rbx,rdi
    0x25feb87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25feb8c: mov    rax,QWORD PTR [rip+0x151672d]        # 3b152c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>+0x74048>
    0x25feb93: add    rax,0x10
    0x25feb97: mov    QWORD PTR [rbx],rax
    0x25feb9a: lea    rdi,[rip+0x813dac]        # 2e1294d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe9d>
    0x25feba1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25feba6: mov    DWORD PTR [rbx+0x8],eax
    0x25feba9: add    rsp,0x8
    0x25febad: pop    rbx
    0x25febae: pop    r14
    0x25febb0: ret
    0x25febb1: mov    r14,rax
    0x25febb4: mov    rdi,rbx
    0x25febb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25febbc: mov    rdi,r14
    0x25febbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25feb80";
}
// XP2 pending 0x25feca0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::~EffectFactory() {
    /* XP2 assembly
    0x25feca0: push   rbx
    0x25feca1: mov    rbx,rdi
    0x25feca4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25feca9: mov    rdi,rbx
    0x25fecac: pop    rbx
    0x25fecad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25feca0";
}
// XP2 pending 0x25fecc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::GetTypeId() const {
    /* XP2 assembly
    0x25fecc0: mov    eax,DWORD PTR [rdi+0x8]
    0x25fecc3: ret
    */
    throw "TODO: reconstruct 0x25fecc0";
}
// XP2 pending 0x25fecd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::GetTypeName() const {
    /* XP2 assembly
    0x25fecd0: lea    rax,[rip+0x813c76]        # 2e1294d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe9d>
    0x25fecd7: ret
    */
    throw "TODO: reconstruct 0x25fecd0";
}
// XP2 pending 0x25fece0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fece0: ret
    */
    throw "TODO: reconstruct 0x25fece0";
}
// XP2 pending 0x25fecf0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fecf0: mov    al,0x1
    0x25fecf2: ret
    */
    throw "TODO: reconstruct 0x25fecf0";
}
// XP2 pending 0x25fed00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fed00: push   r15
    0x25fed02: push   r14
    0x25fed04: push   rbx
    0x25fed05: sub    rsp,0x20
    0x25fed09: mov    r14,rdx
    0x25fed0c: mov    rbx,rdi
    0x25fed0f: lea    r15,[rsp+0x8]
    0x25fed14: mov    rdi,r15
    0x25fed17: call   1f52170 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::Allocator()@plt>
    0x25fed1c: lea    rdi,[rsp+0x10]
    0x25fed21: mov    rsi,r15
    0x25fed24: call   1fa3910 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn> const&)@plt>
    0x25fed29: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fed2e: test   rdi,rdi
    0x25fed31: je     25fed56
    0x25fed33: mov    rsi,r14
    0x25fed36: call   1e57c30 <GameEffects::Effects::AdjustPlayerExtraFavorPerTurn::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fed3b: mov    rax,QWORD PTR [rsp+0x10]
    0x25fed40: mov    QWORD PTR [rbx],rax
    0x25fed43: mov    rax,QWORD PTR [rsp+0x18]
    0x25fed48: mov    QWORD PTR [rbx+0x8],rax
    0x25fed4c: xorps  xmm0,xmm0
    0x25fed4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fed54: jmp    25fed5c
    0x25fed56: xorps  xmm0,xmm0
    0x25fed59: movups XMMWORD PTR [rbx],xmm0
    0x25fed5c: lea    rdi,[rsp+0x10]
    0x25fed61: call   1ee0180 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::~shared_ptr()@plt>
    0x25fed66: lea    rdi,[rsp+0x8]
    0x25fed6b: call   1efec70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::~Allocator()@plt>
    0x25fed70: mov    rax,rbx
    0x25fed73: add    rsp,0x20
    0x25fed77: pop    rbx
    0x25fed78: pop    r14
    0x25fed7a: pop    r15
    0x25fed7c: ret
    0x25fed7d: mov    rbx,rax
    0x25fed80: lea    rdi,[rsp+0x10]
    0x25fed85: call   1ee0180 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::~shared_ptr()@plt>
    0x25fed8a: jmp    25fed8f
    0x25fed8c: mov    rbx,rax
    0x25fed8f: lea    rdi,[rsp+0x8]
    0x25fed94: call   1efec70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::~Allocator()@plt>
    0x25fed99: mov    rdi,rbx
    0x25fed9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fed00";
}
// XP2 pending 0x25fedb0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fedb0: xor    eax,eax
    0x25fedb2: cmp    QWORD PTR [rsi],0x0
    0x25fedb6: sete   al
    0x25fedb9: lea    eax,[rax+rax*4]
    0x25fedbc: ret
    */
    throw "TODO: reconstruct 0x25fedb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>
// XP2 pending 0x24947b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::EffectFactory() {
    /* XP2 assembly
    0x24947b0: push   r14
    0x24947b2: push   rbx
    0x24947b3: push   rax
    0x24947b4: mov    rbx,rdi
    0x24947b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24947bc: mov    rax,QWORD PTR [rip+0x168657d]        # 3b1ad40 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>+0xa15d8>
    0x24947c3: add    rax,0x10
    0x24947c7: mov    QWORD PTR [rbx],rax
    0x24947ca: lea    rdi,[rip+0x97e1a6]        # 2e12977 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xec7>
    0x24947d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24947d6: mov    DWORD PTR [rbx+0x8],eax
    0x24947d9: add    rsp,0x8
    0x24947dd: pop    rbx
    0x24947de: pop    r14
    0x24947e0: ret
    0x24947e1: mov    r14,rax
    0x24947e4: mov    rdi,rbx
    0x24947e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24947ec: mov    rdi,r14
    0x24947ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24947b0";
}
// XP2 pending 0x24948d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::~EffectFactory() {
    /* XP2 assembly
    0x24948d0: push   rbx
    0x24948d1: mov    rbx,rdi
    0x24948d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24948d9: mov    rdi,rbx
    0x24948dc: pop    rbx
    0x24948dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24948d0";
}
// XP2 pending 0x24948f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::GetTypeId() const {
    /* XP2 assembly
    0x24948f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24948f3: ret
    */
    throw "TODO: reconstruct 0x24948f0";
}
// XP2 pending 0x2494900
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::GetTypeName() const {
    /* XP2 assembly
    0x2494900: lea    rax,[rip+0x97e070]        # 2e12977 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xec7>
    0x2494907: ret
    */
    throw "TODO: reconstruct 0x2494900";
}
// XP2 pending 0x2494910
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2494910: ret
    */
    throw "TODO: reconstruct 0x2494910";
}
// XP2 pending 0x2494920
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2494920: mov    al,0x1
    0x2494922: ret
    */
    throw "TODO: reconstruct 0x2494920";
}
// XP2 pending 0x2494930
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2494930: push   r15
    0x2494932: push   r14
    0x2494934: push   rbx
    0x2494935: sub    rsp,0x20
    0x2494939: mov    r14,rdx
    0x249493c: mov    rbx,rdi
    0x249493f: lea    r15,[rsp+0x8]
    0x2494944: mov    rdi,r15
    0x2494947: call   1f32670 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::Allocator()@plt>
    0x249494c: lea    rdi,[rsp+0x10]
    0x2494951: mov    rsi,r15
    0x2494954: call   1f2aeb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFaithFromDispersal> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFaithFromDispersal>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFaithFromDispersal> const&)@plt>
    0x2494959: mov    rdi,QWORD PTR [rsp+0x10]
    0x249495e: test   rdi,rdi
    0x2494961: je     2494986
    0x2494963: mov    rsi,r14
    0x2494966: call   1e88e70 <GameEffects::Effects::AdjustPlayerFaithFromDispersal::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249496b: mov    rax,QWORD PTR [rsp+0x10]
    0x2494970: mov    QWORD PTR [rbx],rax
    0x2494973: mov    rax,QWORD PTR [rsp+0x18]
    0x2494978: mov    QWORD PTR [rbx+0x8],rax
    0x249497c: xorps  xmm0,xmm0
    0x249497f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2494984: jmp    249498c
    0x2494986: xorps  xmm0,xmm0
    0x2494989: movups XMMWORD PTR [rbx],xmm0
    0x249498c: lea    rdi,[rsp+0x10]
    0x2494991: call   1e10a40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::~shared_ptr()@plt>
    0x2494996: lea    rdi,[rsp+0x8]
    0x249499b: call   1f9a800 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::~Allocator()@plt>
    0x24949a0: mov    rax,rbx
    0x24949a3: add    rsp,0x20
    0x24949a7: pop    rbx
    0x24949a8: pop    r14
    0x24949aa: pop    r15
    0x24949ac: ret
    0x24949ad: mov    rbx,rax
    0x24949b0: lea    rdi,[rsp+0x10]
    0x24949b5: call   1e10a40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::~shared_ptr()@plt>
    0x24949ba: jmp    24949bf
    0x24949bc: mov    rbx,rax
    0x24949bf: lea    rdi,[rsp+0x8]
    0x24949c4: call   1f9a800 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::~Allocator()@plt>
    0x24949c9: mov    rdi,rbx
    0x24949cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2494930";
}
// XP2 pending 0x24949e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24949e0: xor    eax,eax
    0x24949e2: cmp    QWORD PTR [rsi],0x0
    0x24949e6: sete   al
    0x24949e9: lea    eax,[rax+rax*4]
    0x24949ec: ret
    */
    throw "TODO: reconstruct 0x24949e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>
// XP2 pending 0x25ff0e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::EffectFactory() {
    /* XP2 assembly
    0x25ff0e0: push   r14
    0x25ff0e2: push   rbx
    0x25ff0e3: push   rax
    0x25ff0e4: mov    rbx,rdi
    0x25ff0e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ff0ec: mov    rax,QWORD PTR [rip+0x1522115]        # 3b21208 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>+0x7fed0>
    0x25ff0f3: add    rax,0x10
    0x25ff0f7: mov    QWORD PTR [rbx],rax
    0x25ff0fa: lea    rdi,[rip+0x8a402b]        # 2ea312c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd9fc>
    0x25ff101: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ff106: mov    DWORD PTR [rbx+0x8],eax
    0x25ff109: add    rsp,0x8
    0x25ff10d: pop    rbx
    0x25ff10e: pop    r14
    0x25ff110: ret
    0x25ff111: mov    r14,rax
    0x25ff114: mov    rdi,rbx
    0x25ff117: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ff11c: mov    rdi,r14
    0x25ff11f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ff0e0";
}
// XP2 pending 0x25ff200
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::~EffectFactory() {
    /* XP2 assembly
    0x25ff200: push   rbx
    0x25ff201: mov    rbx,rdi
    0x25ff204: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ff209: mov    rdi,rbx
    0x25ff20c: pop    rbx
    0x25ff20d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ff200";
}
// XP2 pending 0x25ff220
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::GetTypeId() const {
    /* XP2 assembly
    0x25ff220: mov    eax,DWORD PTR [rdi+0x8]
    0x25ff223: ret
    */
    throw "TODO: reconstruct 0x25ff220";
}
// XP2 pending 0x25ff230
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::GetTypeName() const {
    /* XP2 assembly
    0x25ff230: lea    rax,[rip+0x8a3ef5]        # 2ea312c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd9fc>
    0x25ff237: ret
    */
    throw "TODO: reconstruct 0x25ff230";
}
// XP2 pending 0x25ff240
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ff240: ret
    */
    throw "TODO: reconstruct 0x25ff240";
}
// XP2 pending 0x25ff250
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ff250: mov    al,0x1
    0x25ff252: ret
    */
    throw "TODO: reconstruct 0x25ff250";
}
// XP2 pending 0x25ff260
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ff260: push   r15
    0x25ff262: push   r14
    0x25ff264: push   rbx
    0x25ff265: sub    rsp,0x20
    0x25ff269: mov    r14,rdx
    0x25ff26c: mov    rbx,rdi
    0x25ff26f: lea    r15,[rsp+0x8]
    0x25ff274: mov    rdi,r15
    0x25ff277: call   1ee30a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::Allocator()@plt>
    0x25ff27c: lea    rdi,[rsp+0x10]
    0x25ff281: mov    rsi,r15
    0x25ff284: call   1e34380 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution> const&)@plt>
    0x25ff289: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ff28e: test   rdi,rdi
    0x25ff291: je     25ff2b6
    0x25ff293: mov    rsi,r14
    0x25ff296: call   1e62ab0 <GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ff29b: mov    rax,QWORD PTR [rsp+0x10]
    0x25ff2a0: mov    QWORD PTR [rbx],rax
    0x25ff2a3: mov    rax,QWORD PTR [rsp+0x18]
    0x25ff2a8: mov    QWORD PTR [rbx+0x8],rax
    0x25ff2ac: xorps  xmm0,xmm0
    0x25ff2af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ff2b4: jmp    25ff2bc
    0x25ff2b6: xorps  xmm0,xmm0
    0x25ff2b9: movups XMMWORD PTR [rbx],xmm0
    0x25ff2bc: lea    rdi,[rsp+0x10]
    0x25ff2c1: call   1f5f870 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::~shared_ptr()@plt>
    0x25ff2c6: lea    rdi,[rsp+0x8]
    0x25ff2cb: call   1e9fa60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::~Allocator()@plt>
    0x25ff2d0: mov    rax,rbx
    0x25ff2d3: add    rsp,0x20
    0x25ff2d7: pop    rbx
    0x25ff2d8: pop    r14
    0x25ff2da: pop    r15
    0x25ff2dc: ret
    0x25ff2dd: mov    rbx,rax
    0x25ff2e0: lea    rdi,[rsp+0x10]
    0x25ff2e5: call   1f5f870 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::~shared_ptr()@plt>
    0x25ff2ea: jmp    25ff2ef
    0x25ff2ec: mov    rbx,rax
    0x25ff2ef: lea    rdi,[rsp+0x8]
    0x25ff2f4: call   1e9fa60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::~Allocator()@plt>
    0x25ff2f9: mov    rdi,rbx
    0x25ff2fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ff260";
}
// XP2 pending 0x25ff310
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ff310: xor    eax,eax
    0x25ff312: cmp    QWORD PTR [rsi],0x0
    0x25ff316: sete   al
    0x25ff319: lea    eax,[rax+rax*4]
    0x25ff31c: ret
    */
    throw "TODO: reconstruct 0x25ff310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>
// XP2 pending 0x2494d10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::EffectFactory() {
    /* XP2 assembly
    0x2494d10: push   r14
    0x2494d12: push   rbx
    0x2494d13: push   rax
    0x2494d14: mov    rbx,rdi
    0x2494d17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2494d1c: mov    rax,QWORD PTR [rip+0x167d4b5]        # 3b121d8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>+0x989b0>
    0x2494d23: add    rax,0x10
    0x2494d27: mov    QWORD PTR [rbx],rax
    0x2494d2a: lea    rdi,[rip+0xa0322b]        # 2e97f5c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x282c>
    0x2494d31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2494d36: mov    DWORD PTR [rbx+0x8],eax
    0x2494d39: add    rsp,0x8
    0x2494d3d: pop    rbx
    0x2494d3e: pop    r14
    0x2494d40: ret
    0x2494d41: mov    r14,rax
    0x2494d44: mov    rdi,rbx
    0x2494d47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2494d4c: mov    rdi,r14
    0x2494d4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2494d10";
}
// XP2 pending 0x2494e30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::~EffectFactory() {
    /* XP2 assembly
    0x2494e30: push   rbx
    0x2494e31: mov    rbx,rdi
    0x2494e34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2494e39: mov    rdi,rbx
    0x2494e3c: pop    rbx
    0x2494e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2494e30";
}
// XP2 pending 0x2494e50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::GetTypeId() const {
    /* XP2 assembly
    0x2494e50: mov    eax,DWORD PTR [rdi+0x8]
    0x2494e53: ret
    */
    throw "TODO: reconstruct 0x2494e50";
}
// XP2 pending 0x2494e60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::GetTypeName() const {
    /* XP2 assembly
    0x2494e60: lea    rax,[rip+0xa030f5]        # 2e97f5c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x282c>
    0x2494e67: ret
    */
    throw "TODO: reconstruct 0x2494e60";
}
// XP2 pending 0x2494e70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2494e70: mov    rdi,rsi
    0x2494e73: jmp    1e5bd70 <GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x2494e70";
}
// XP2 pending 0x2494e80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2494e80: mov    al,0x1
    0x2494e82: ret
    */
    throw "TODO: reconstruct 0x2494e80";
}
// XP2 pending 0x2494e90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2494e90: push   r15
    0x2494e92: push   r14
    0x2494e94: push   rbx
    0x2494e95: sub    rsp,0x20
    0x2494e99: mov    r14,rdx
    0x2494e9c: mov    rbx,rdi
    0x2494e9f: lea    r15,[rsp+0x8]
    0x2494ea4: mov    rdi,r15
    0x2494ea7: call   1f32170 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::Allocator()@plt>
    0x2494eac: lea    rdi,[rsp+0x10]
    0x2494eb1: mov    rsi,r15
    0x2494eb4: call   1e76750 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints> const&)@plt>
    0x2494eb9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2494ebe: test   rdi,rdi
    0x2494ec1: je     2494ee6
    0x2494ec3: mov    rsi,r14
    0x2494ec6: call   1ea6cd0 <GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2494ecb: mov    rax,QWORD PTR [rsp+0x10]
    0x2494ed0: mov    QWORD PTR [rbx],rax
    0x2494ed3: mov    rax,QWORD PTR [rsp+0x18]
    0x2494ed8: mov    QWORD PTR [rbx+0x8],rax
    0x2494edc: xorps  xmm0,xmm0
    0x2494edf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2494ee4: jmp    2494eec
    0x2494ee6: xorps  xmm0,xmm0
    0x2494ee9: movups XMMWORD PTR [rbx],xmm0
    0x2494eec: lea    rdi,[rsp+0x10]
    0x2494ef1: call   1f60d80 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::~shared_ptr()@plt>
    0x2494ef6: lea    rdi,[rsp+0x8]
    0x2494efb: call   1f7d5e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::~Allocator()@plt>
    0x2494f00: mov    rax,rbx
    0x2494f03: add    rsp,0x20
    0x2494f07: pop    rbx
    0x2494f08: pop    r14
    0x2494f0a: pop    r15
    0x2494f0c: ret
    0x2494f0d: mov    rbx,rax
    0x2494f10: lea    rdi,[rsp+0x10]
    0x2494f15: call   1f60d80 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::~shared_ptr()@plt>
    0x2494f1a: jmp    2494f1f
    0x2494f1c: mov    rbx,rax
    0x2494f1f: lea    rdi,[rsp+0x8]
    0x2494f24: call   1f7d5e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::~Allocator()@plt>
    0x2494f29: mov    rdi,rbx
    0x2494f2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2494e90";
}
// XP2 pending 0x2494f40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2494f40: xor    eax,eax
    0x2494f42: cmp    QWORD PTR [rsi],0x0
    0x2494f46: sete   al
    0x2494f49: lea    eax,[rax+rax*4]
    0x2494f4c: ret
    */
    throw "TODO: reconstruct 0x2494f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>
// XP2 pending 0x2495270
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>::EffectFactory() {
    /* XP2 assembly
    0x2495270: push   r14
    0x2495272: push   rbx
    0x2495273: push   rax
    0x2495274: mov    rbx,rdi
    0x2495277: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249527c: mov    rax,QWORD PTR [rip+0x16836b5]        # 3b18938 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>+0x9f050>
    0x2495283: add    rax,0x10
    0x2495287: mov    QWORD PTR [rbx],rax
    0x249528a: lea    rdi,[rip+0xa02d28]        # 2e97fb9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2889>
    0x2495291: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2495296: mov    DWORD PTR [rbx+0x8],eax
    0x2495299: add    rsp,0x8
    0x249529d: pop    rbx
    0x249529e: pop    r14
    0x24952a0: ret
    0x24952a1: mov    r14,rax
    0x24952a4: mov    rdi,rbx
    0x24952a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24952ac: mov    rdi,r14
    0x24952af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2495270";
}
// XP2 pending 0x2495390
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>::~EffectFactory() {
    /* XP2 assembly
    0x2495390: push   rbx
    0x2495391: mov    rbx,rdi
    0x2495394: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2495399: mov    rdi,rbx
    0x249539c: pop    rbx
    0x249539d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2495390";
}
// XP2 pending 0x24953b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>::GetTypeId() const {
    /* XP2 assembly
    0x24953b0: mov    eax,DWORD PTR [rdi+0x8]
    0x24953b3: ret
    */
    throw "TODO: reconstruct 0x24953b0";
}
// XP2 pending 0x24953c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>::GetTypeName() const {
    /* XP2 assembly
    0x24953c0: lea    rax,[rip+0xa02bf2]        # 2e97fb9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2889>
    0x24953c7: ret
    */
    throw "TODO: reconstruct 0x24953c0";
}
// XP2 pending 0x24953d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24953d0: ret
    */
    throw "TODO: reconstruct 0x24953d0";
}
// XP2 pending 0x24953e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24953e0: mov    al,0x1
    0x24953e2: ret
    */
    throw "TODO: reconstruct 0x24953e0";
}
// XP2 pending 0x24953f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24953f0: push   r15
    0x24953f2: push   r14
    0x24953f4: push   rbx
    0x24953f5: sub    rsp,0x20
    0x24953f9: mov    r14,rdx
    0x24953fc: mov    rbx,rdi
    0x24953ff: lea    r15,[rsp+0x8]
    0x2495404: mov    rdi,r15
    0x2495407: call   1e183a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeResourceImport>::Allocator()@plt>
    0x249540c: lea    rdi,[rsp+0x10]
    0x2495411: mov    rsi,r15
    0x2495414: call   1eb6320 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFreeResourceImport> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFreeResourceImport>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeResourceImport>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeResourceImport> const&)@plt>
    0x2495419: mov    rdi,QWORD PTR [rsp+0x10]
    0x249541e: test   rdi,rdi
    0x2495421: je     2495446
    0x2495423: mov    rsi,r14
    0x2495426: call   1efd3b0 <GameEffects::Effects::AdjustPlayerFreeResourceImport::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249542b: mov    rax,QWORD PTR [rsp+0x10]
    0x2495430: mov    QWORD PTR [rbx],rax
    0x2495433: mov    rax,QWORD PTR [rsp+0x18]
    0x2495438: mov    QWORD PTR [rbx+0x8],rax
    0x249543c: xorps  xmm0,xmm0
    0x249543f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2495444: jmp    249544c
    0x2495446: xorps  xmm0,xmm0
    0x2495449: movups XMMWORD PTR [rbx],xmm0
    0x249544c: lea    rdi,[rsp+0x10]
    0x2495451: call   1fa0d90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFreeResourceImport>::~shared_ptr()@plt>
    0x2495456: lea    rdi,[rsp+0x8]
    0x249545b: call   1e39670 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeResourceImport>::~Allocator()@plt>
    0x2495460: mov    rax,rbx
    0x2495463: add    rsp,0x20
    0x2495467: pop    rbx
    0x2495468: pop    r14
    0x249546a: pop    r15
    0x249546c: ret
    0x249546d: mov    rbx,rax
    0x2495470: lea    rdi,[rsp+0x10]
    0x2495475: call   1fa0d90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFreeResourceImport>::~shared_ptr()@plt>
    0x249547a: jmp    249547f
    0x249547c: mov    rbx,rax
    0x249547f: lea    rdi,[rsp+0x8]
    0x2495484: call   1e39670 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeResourceImport>::~Allocator()@plt>
    0x2495489: mov    rdi,rbx
    0x249548c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24953f0";
}
// XP2 pending 0x24954a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24954a0: xor    eax,eax
    0x24954a2: cmp    QWORD PTR [rsi],0x0
    0x24954a6: sete   al
    0x24954a9: lea    eax,[rax+rax*4]
    0x24954ac: ret
    */
    throw "TODO: reconstruct 0x24954a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>
// XP2 pending 0x25ff640
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::EffectFactory() {
    /* XP2 assembly
    0x25ff640: push   r14
    0x25ff642: push   rbx
    0x25ff643: push   rax
    0x25ff644: mov    rbx,rdi
    0x25ff647: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ff64c: mov    rax,QWORD PTR [rip+0x152050d]        # 3b1fb60 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>+0x7e768>
    0x25ff653: add    rax,0x10
    0x25ff657: mov    QWORD PTR [rbx],rax
    0x25ff65a: lea    rdi,[rip+0x8a3b13]        # 2ea3174 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xda44>
    0x25ff661: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ff666: mov    DWORD PTR [rbx+0x8],eax
    0x25ff669: add    rsp,0x8
    0x25ff66d: pop    rbx
    0x25ff66e: pop    r14
    0x25ff670: ret
    0x25ff671: mov    r14,rax
    0x25ff674: mov    rdi,rbx
    0x25ff677: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ff67c: mov    rdi,r14
    0x25ff67f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ff640";
}
// XP2 pending 0x25ff760
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::~EffectFactory() {
    /* XP2 assembly
    0x25ff760: push   rbx
    0x25ff761: mov    rbx,rdi
    0x25ff764: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ff769: mov    rdi,rbx
    0x25ff76c: pop    rbx
    0x25ff76d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ff760";
}
// XP2 pending 0x25ff780
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::GetTypeId() const {
    /* XP2 assembly
    0x25ff780: mov    eax,DWORD PTR [rdi+0x8]
    0x25ff783: ret
    */
    throw "TODO: reconstruct 0x25ff780";
}
// XP2 pending 0x25ff790
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::GetTypeName() const {
    /* XP2 assembly
    0x25ff790: lea    rax,[rip+0x8a39dd]        # 2ea3174 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xda44>
    0x25ff797: ret
    */
    throw "TODO: reconstruct 0x25ff790";
}
// XP2 pending 0x25ff7a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ff7a0: ret
    */
    throw "TODO: reconstruct 0x25ff7a0";
}
// XP2 pending 0x25ff7b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ff7b0: mov    al,0x1
    0x25ff7b2: ret
    */
    throw "TODO: reconstruct 0x25ff7b0";
}
// XP2 pending 0x25ff7c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ff7c0: push   r15
    0x25ff7c2: push   r14
    0x25ff7c4: push   rbx
    0x25ff7c5: sub    rsp,0x20
    0x25ff7c9: mov    r14,rdx
    0x25ff7cc: mov    rbx,rdi
    0x25ff7cf: lea    r15,[rsp+0x8]
    0x25ff7d4: mov    rdi,r15
    0x25ff7d7: call   1e817c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::Allocator()@plt>
    0x25ff7dc: lea    rdi,[rsp+0x10]
    0x25ff7e1: mov    rsi,r15
    0x25ff7e4: call   1e86390 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction> const&)@plt>
    0x25ff7e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ff7ee: test   rdi,rdi
    0x25ff7f1: je     25ff816
    0x25ff7f3: mov    rsi,r14
    0x25ff7f6: call   1e03460 <GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ff7fb: mov    rax,QWORD PTR [rsp+0x10]
    0x25ff800: mov    QWORD PTR [rbx],rax
    0x25ff803: mov    rax,QWORD PTR [rsp+0x18]
    0x25ff808: mov    QWORD PTR [rbx+0x8],rax
    0x25ff80c: xorps  xmm0,xmm0
    0x25ff80f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ff814: jmp    25ff81c
    0x25ff816: xorps  xmm0,xmm0
    0x25ff819: movups XMMWORD PTR [rbx],xmm0
    0x25ff81c: lea    rdi,[rsp+0x10]
    0x25ff821: call   1f2ac70 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::~shared_ptr()@plt>
    0x25ff826: lea    rdi,[rsp+0x8]
    0x25ff82b: call   1eadb20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::~Allocator()@plt>
    0x25ff830: mov    rax,rbx
    0x25ff833: add    rsp,0x20
    0x25ff837: pop    rbx
    0x25ff838: pop    r14
    0x25ff83a: pop    r15
    0x25ff83c: ret
    0x25ff83d: mov    rbx,rax
    0x25ff840: lea    rdi,[rsp+0x10]
    0x25ff845: call   1f2ac70 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::~shared_ptr()@plt>
    0x25ff84a: jmp    25ff84f
    0x25ff84c: mov    rbx,rax
    0x25ff84f: lea    rdi,[rsp+0x8]
    0x25ff854: call   1eadb20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::~Allocator()@plt>
    0x25ff859: mov    rdi,rbx
    0x25ff85c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ff7c0";
}
// XP2 pending 0x25ff870
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ff870: xor    eax,eax
    0x25ff872: cmp    QWORD PTR [rsi],0x0
    0x25ff876: sete   al
    0x25ff879: lea    eax,[rax+rax*4]
    0x25ff87c: ret
    */
    throw "TODO: reconstruct 0x25ff870";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>
// XP2 pending 0x24957d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::EffectFactory() {
    /* XP2 assembly
    0x24957d0: push   r14
    0x24957d2: push   rbx
    0x24957d3: push   rax
    0x24957d4: mov    rbx,rdi
    0x24957d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24957dc: mov    rax,QWORD PTR [rip+0x1676a15]        # 3b0c1f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>+0x92850>
    0x24957e3: add    rax,0x10
    0x24957e7: mov    QWORD PTR [rbx],rax
    0x24957ea: lea    rdi,[rip+0x97ce67]        # 2e12658 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xba8>
    0x24957f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24957f6: mov    DWORD PTR [rbx+0x8],eax
    0x24957f9: add    rsp,0x8
    0x24957fd: pop    rbx
    0x24957fe: pop    r14
    0x2495800: ret
    0x2495801: mov    r14,rax
    0x2495804: mov    rdi,rbx
    0x2495807: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249580c: mov    rdi,r14
    0x249580f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24957d0";
}
// XP2 pending 0x24958f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::~EffectFactory() {
    /* XP2 assembly
    0x24958f0: push   rbx
    0x24958f1: mov    rbx,rdi
    0x24958f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24958f9: mov    rdi,rbx
    0x24958fc: pop    rbx
    0x24958fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24958f0";
}
// XP2 pending 0x2495910
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::GetTypeId() const {
    /* XP2 assembly
    0x2495910: mov    eax,DWORD PTR [rdi+0x8]
    0x2495913: ret
    */
    throw "TODO: reconstruct 0x2495910";
}
// XP2 pending 0x2495920
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::GetTypeName() const {
    /* XP2 assembly
    0x2495920: lea    rax,[rip+0x97cd31]        # 2e12658 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xba8>
    0x2495927: ret
    */
    throw "TODO: reconstruct 0x2495920";
}
// XP2 pending 0x2495930
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2495930: mov    rdi,rsi
    0x2495933: jmp    1e3d940 <GameEffects::Effects::AdjustPlayerFullAccessOneStrategic::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x2495930";
}
// XP2 pending 0x2495940
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2495940: mov    al,0x1
    0x2495942: ret
    */
    throw "TODO: reconstruct 0x2495940";
}
// XP2 pending 0x2495950
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2495950: push   r15
    0x2495952: push   r14
    0x2495954: push   rbx
    0x2495955: sub    rsp,0x20
    0x2495959: mov    r14,rdx
    0x249595c: mov    rbx,rdi
    0x249595f: lea    r15,[rsp+0x8]
    0x2495964: mov    rdi,r15
    0x2495967: call   1f1a660 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::Allocator()@plt>
    0x249596c: lea    rdi,[rsp+0x10]
    0x2495971: mov    rsi,r15
    0x2495974: call   1e50ec0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic> const&)@plt>
    0x2495979: mov    rdi,QWORD PTR [rsp+0x10]
    0x249597e: test   rdi,rdi
    0x2495981: je     24959a6
    0x2495983: mov    rsi,r14
    0x2495986: call   1f10810 <GameEffects::Effects::AdjustPlayerFullAccessOneStrategic::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249598b: mov    rax,QWORD PTR [rsp+0x10]
    0x2495990: mov    QWORD PTR [rbx],rax
    0x2495993: mov    rax,QWORD PTR [rsp+0x18]
    0x2495998: mov    QWORD PTR [rbx+0x8],rax
    0x249599c: xorps  xmm0,xmm0
    0x249599f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24959a4: jmp    24959ac
    0x24959a6: xorps  xmm0,xmm0
    0x24959a9: movups XMMWORD PTR [rbx],xmm0
    0x24959ac: lea    rdi,[rsp+0x10]
    0x24959b1: call   1e2fb50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::~shared_ptr()@plt>
    0x24959b6: lea    rdi,[rsp+0x8]
    0x24959bb: call   1e3a860 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::~Allocator()@plt>
    0x24959c0: mov    rax,rbx
    0x24959c3: add    rsp,0x20
    0x24959c7: pop    rbx
    0x24959c8: pop    r14
    0x24959ca: pop    r15
    0x24959cc: ret
    0x24959cd: mov    rbx,rax
    0x24959d0: lea    rdi,[rsp+0x10]
    0x24959d5: call   1e2fb50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::~shared_ptr()@plt>
    0x24959da: jmp    24959df
    0x24959dc: mov    rbx,rax
    0x24959df: lea    rdi,[rsp+0x8]
    0x24959e4: call   1e3a860 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::~Allocator()@plt>
    0x24959e9: mov    rdi,rbx
    0x24959ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2495950";
}
// XP2 pending 0x2495a00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2495a00: xor    eax,eax
    0x2495a02: cmp    QWORD PTR [rsi],0x0
    0x2495a06: sete   al
    0x2495a09: lea    eax,[rax+rax*4]
    0x2495a0c: ret
    */
    throw "TODO: reconstruct 0x2495a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>
// XP2 pending 0x258d720
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::EffectFactory() {
    /* XP2 assembly
    0x258d720: push   r14
    0x258d722: push   rbx
    0x258d723: push   rax
    0x258d724: mov    rbx,rdi
    0x258d727: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258d72c: mov    rax,QWORD PTR [rip+0x158f09d]        # 3b1c7d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>+0x877a8>
    0x258d733: add    rax,0x10
    0x258d737: mov    QWORD PTR [rbx],rax
    0x258d73a: lea    rdi,[rip+0x911250]        # 2e9e991 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9261>
    0x258d741: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258d746: mov    DWORD PTR [rbx+0x8],eax
    0x258d749: add    rsp,0x8
    0x258d74d: pop    rbx
    0x258d74e: pop    r14
    0x258d750: ret
    0x258d751: mov    r14,rax
    0x258d754: mov    rdi,rbx
    0x258d757: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258d75c: mov    rdi,r14
    0x258d75f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258d720";
}
// XP2 pending 0x258d840
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::~EffectFactory() {
    /* XP2 assembly
    0x258d840: push   rbx
    0x258d841: mov    rbx,rdi
    0x258d844: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258d849: mov    rdi,rbx
    0x258d84c: pop    rbx
    0x258d84d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258d840";
}
// XP2 pending 0x258d860
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::GetTypeId() const {
    /* XP2 assembly
    0x258d860: mov    eax,DWORD PTR [rdi+0x8]
    0x258d863: ret
    */
    throw "TODO: reconstruct 0x258d860";
}
// XP2 pending 0x258d870
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::GetTypeName() const {
    /* XP2 assembly
    0x258d870: lea    rax,[rip+0x91111a]        # 2e9e991 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9261>
    0x258d877: ret
    */
    throw "TODO: reconstruct 0x258d870";
}
// XP2 pending 0x258d880
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258d880: ret
    */
    throw "TODO: reconstruct 0x258d880";
}
// XP2 pending 0x258d890
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258d890: mov    al,0x1
    0x258d892: ret
    */
    throw "TODO: reconstruct 0x258d890";
}
// XP2 pending 0x258d8a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258d8a0: push   r15
    0x258d8a2: push   r14
    0x258d8a4: push   rbx
    0x258d8a5: sub    rsp,0x20
    0x258d8a9: mov    r14,rdx
    0x258d8ac: mov    rbx,rdi
    0x258d8af: lea    r15,[rsp+0x8]
    0x258d8b4: mov    rdi,r15
    0x258d8b7: call   1ebae70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::Allocator()@plt>
    0x258d8bc: lea    rdi,[rsp+0x10]
    0x258d8c1: mov    rsi,r15
    0x258d8c4: call   1f1e980 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGainTilesEnRoute> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGainTilesEnRoute> const&)@plt>
    0x258d8c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x258d8ce: test   rdi,rdi
    0x258d8d1: je     258d8f6
    0x258d8d3: mov    rsi,r14
    0x258d8d6: call   1e49410 <GameEffects::Effects::AdjustPlayerGainTilesEnRoute::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258d8db: mov    rax,QWORD PTR [rsp+0x10]
    0x258d8e0: mov    QWORD PTR [rbx],rax
    0x258d8e3: mov    rax,QWORD PTR [rsp+0x18]
    0x258d8e8: mov    QWORD PTR [rbx+0x8],rax
    0x258d8ec: xorps  xmm0,xmm0
    0x258d8ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258d8f4: jmp    258d8fc
    0x258d8f6: xorps  xmm0,xmm0
    0x258d8f9: movups XMMWORD PTR [rbx],xmm0
    0x258d8fc: lea    rdi,[rsp+0x10]
    0x258d901: call   1ee6e70 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::~shared_ptr()@plt>
    0x258d906: lea    rdi,[rsp+0x8]
    0x258d90b: call   1f36810 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::~Allocator()@plt>
    0x258d910: mov    rax,rbx
    0x258d913: add    rsp,0x20
    0x258d917: pop    rbx
    0x258d918: pop    r14
    0x258d91a: pop    r15
    0x258d91c: ret
    0x258d91d: mov    rbx,rax
    0x258d920: lea    rdi,[rsp+0x10]
    0x258d925: call   1ee6e70 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::~shared_ptr()@plt>
    0x258d92a: jmp    258d92f
    0x258d92c: mov    rbx,rax
    0x258d92f: lea    rdi,[rsp+0x8]
    0x258d934: call   1f36810 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::~Allocator()@plt>
    0x258d939: mov    rdi,rbx
    0x258d93c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258d8a0";
}
// XP2 pending 0x258d950
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258d950: xor    eax,eax
    0x258d952: cmp    QWORD PTR [rsi],0x0
    0x258d956: sete   al
    0x258d959: lea    eax,[rax+rax*4]
    0x258d95c: ret
    */
    throw "TODO: reconstruct 0x258d950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>
// XP2 pending 0x2495d30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::EffectFactory() {
    /* XP2 assembly
    0x2495d30: push   r14
    0x2495d32: push   rbx
    0x2495d33: push   rax
    0x2495d34: mov    rbx,rdi
    0x2495d37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2495d3c: mov    rax,QWORD PTR [rip+0x1681b35]        # 3b17878 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>+0x9de10>
    0x2495d43: add    rax,0x10
    0x2495d47: mov    QWORD PTR [rbx],rax
    0x2495d4a: lea    rdi,[rip+0xa02297]        # 2e97fe8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b8>
    0x2495d51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2495d56: mov    DWORD PTR [rbx+0x8],eax
    0x2495d59: add    rsp,0x8
    0x2495d5d: pop    rbx
    0x2495d5e: pop    r14
    0x2495d60: ret
    0x2495d61: mov    r14,rax
    0x2495d64: mov    rdi,rbx
    0x2495d67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2495d6c: mov    rdi,r14
    0x2495d6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2495d30";
}
// XP2 pending 0x2495e50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::~EffectFactory() {
    /* XP2 assembly
    0x2495e50: push   rbx
    0x2495e51: mov    rbx,rdi
    0x2495e54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2495e59: mov    rdi,rbx
    0x2495e5c: pop    rbx
    0x2495e5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2495e50";
}
// XP2 pending 0x2495e70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::GetTypeId() const {
    /* XP2 assembly
    0x2495e70: mov    eax,DWORD PTR [rdi+0x8]
    0x2495e73: ret
    */
    throw "TODO: reconstruct 0x2495e70";
}
// XP2 pending 0x2495e80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::GetTypeName() const {
    /* XP2 assembly
    0x2495e80: lea    rax,[rip+0xa02161]        # 2e97fe8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b8>
    0x2495e87: ret
    */
    throw "TODO: reconstruct 0x2495e80";
}
// XP2 pending 0x2495e90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2495e90: ret
    */
    throw "TODO: reconstruct 0x2495e90";
}
// XP2 pending 0x2495ea0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2495ea0: mov    al,0x1
    0x2495ea2: ret
    */
    throw "TODO: reconstruct 0x2495ea0";
}
// XP2 pending 0x2495eb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2495eb0: push   r15
    0x2495eb2: push   r14
    0x2495eb4: push   rbx
    0x2495eb5: sub    rsp,0x20
    0x2495eb9: mov    r14,rdx
    0x2495ebc: mov    rbx,rdi
    0x2495ebf: lea    r15,[rsp+0x8]
    0x2495ec4: mov    rdi,r15
    0x2495ec7: call   1f64e60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::Allocator()@plt>
    0x2495ecc: lea    rdi,[rsp+0x10]
    0x2495ed1: mov    rsi,r15
    0x2495ed4: call   1e250c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGoldInterestPercent> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGoldInterestPercent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGoldInterestPercent> const&)@plt>
    0x2495ed9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2495ede: test   rdi,rdi
    0x2495ee1: je     2495f06
    0x2495ee3: mov    rsi,r14
    0x2495ee6: call   1f97450 <GameEffects::Effects::AdjustPlayerGoldInterestPercent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2495eeb: mov    rax,QWORD PTR [rsp+0x10]
    0x2495ef0: mov    QWORD PTR [rbx],rax
    0x2495ef3: mov    rax,QWORD PTR [rsp+0x18]
    0x2495ef8: mov    QWORD PTR [rbx+0x8],rax
    0x2495efc: xorps  xmm0,xmm0
    0x2495eff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2495f04: jmp    2495f0c
    0x2495f06: xorps  xmm0,xmm0
    0x2495f09: movups XMMWORD PTR [rbx],xmm0
    0x2495f0c: lea    rdi,[rsp+0x10]
    0x2495f11: call   1e58770 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::~shared_ptr()@plt>
    0x2495f16: lea    rdi,[rsp+0x8]
    0x2495f1b: call   1e60400 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::~Allocator()@plt>
    0x2495f20: mov    rax,rbx
    0x2495f23: add    rsp,0x20
    0x2495f27: pop    rbx
    0x2495f28: pop    r14
    0x2495f2a: pop    r15
    0x2495f2c: ret
    0x2495f2d: mov    rbx,rax
    0x2495f30: lea    rdi,[rsp+0x10]
    0x2495f35: call   1e58770 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::~shared_ptr()@plt>
    0x2495f3a: jmp    2495f3f
    0x2495f3c: mov    rbx,rax
    0x2495f3f: lea    rdi,[rsp+0x8]
    0x2495f44: call   1e60400 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::~Allocator()@plt>
    0x2495f49: mov    rdi,rbx
    0x2495f4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2495eb0";
}
// XP2 pending 0x2495f60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2495f60: xor    eax,eax
    0x2495f62: cmp    QWORD PTR [rsi],0x0
    0x2495f66: sete   al
    0x2495f69: lea    eax,[rax+rax*4]
    0x2495f6c: ret
    */
    throw "TODO: reconstruct 0x2495f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints>
// XP2 pending 0x258dc80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints>::EffectFactory() {
    /* XP2 assembly
    0x258dc80: push   r14
    0x258dc82: push   rbx
    0x258dc83: push   rax
    0x258dc84: mov    rbx,rdi
    0x258dc87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258dc8c: mov    rax,QWORD PTR [rip+0x1585cc5]        # 3b13958 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints>+0x7e870>
    0x258dc93: add    rax,0x10
    0x258dc97: mov    QWORD PTR [rbx],rax
    0x258dc9a: lea    rdi,[rip+0x884d2a]        # 2e129cb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf1b>
    0x258dca1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258dca6: mov    DWORD PTR [rbx+0x8],eax
    0x258dca9: add    rsp,0x8
    0x258dcad: pop    rbx
    0x258dcae: pop    r14
    0x258dcb0: ret
    0x258dcb1: mov    r14,rax
    0x258dcb4: mov    rdi,rbx
    0x258dcb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258dcbc: mov    rdi,r14
    0x258dcbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258dc80";
}
// XP2 pending 0x258dda0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints>::~EffectFactory() {
    /* XP2 assembly
    0x258dda0: push   rbx
    0x258dda1: mov    rbx,rdi
    0x258dda4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258dda9: mov    rdi,rbx
    0x258ddac: pop    rbx
    0x258ddad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258dda0";
}
// XP2 pending 0x258ddc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints>::GetTypeId() const {
    /* XP2 assembly
    0x258ddc0: mov    eax,DWORD PTR [rdi+0x8]
    0x258ddc3: ret
    */
    throw "TODO: reconstruct 0x258ddc0";
}
// XP2 pending 0x258ddd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints>::GetTypeName() const {
    /* XP2 assembly
    0x258ddd0: lea    rax,[rip+0x884bf4]        # 2e129cb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf1b>
    0x258ddd7: ret
    */
    throw "TODO: reconstruct 0x258ddd0";
}
// XP2 pending 0x258dde0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258dde0: ret
    */
    throw "TODO: reconstruct 0x258dde0";
}
// XP2 pending 0x258ddf0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258ddf0: mov    al,0x1
    0x258ddf2: ret
    */
    throw "TODO: reconstruct 0x258ddf0";
}
// XP2 pending 0x258de00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258de00: push   r15
    0x258de02: push   r14
    0x258de04: push   rbx
    0x258de05: sub    rsp,0x20
    0x258de09: mov    r14,rdx
    0x258de0c: mov    rbx,rdi
    0x258de0f: lea    r15,[rsp+0x8]
    0x258de14: mov    rdi,r15
    0x258de17: call   1e52540 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGovernorPoints>::Allocator()@plt>
    0x258de1c: lea    rdi,[rsp+0x10]
    0x258de21: mov    rsi,r15
    0x258de24: call   1eba140 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGovernorPoints> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGovernorPoints>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGovernorPoints>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGovernorPoints> const&)@plt>
    0x258de29: mov    rdi,QWORD PTR [rsp+0x10]
    0x258de2e: test   rdi,rdi
    0x258de31: je     258de56
    0x258de33: mov    rsi,r14
    0x258de36: call   1e86800 <GameEffects::Effects::AdjustPlayerGovernorPoints::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258de3b: mov    rax,QWORD PTR [rsp+0x10]
    0x258de40: mov    QWORD PTR [rbx],rax
    0x258de43: mov    rax,QWORD PTR [rsp+0x18]
    0x258de48: mov    QWORD PTR [rbx+0x8],rax
    0x258de4c: xorps  xmm0,xmm0
    0x258de4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258de54: jmp    258de5c
    0x258de56: xorps  xmm0,xmm0
    0x258de59: movups XMMWORD PTR [rbx],xmm0
    0x258de5c: lea    rdi,[rsp+0x10]
    0x258de61: call   1eb9af0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGovernorPoints>::~shared_ptr()@plt>
    0x258de66: lea    rdi,[rsp+0x8]
    0x258de6b: call   1f31d50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGovernorPoints>::~Allocator()@plt>
    0x258de70: mov    rax,rbx
    0x258de73: add    rsp,0x20
    0x258de77: pop    rbx
    0x258de78: pop    r14
    0x258de7a: pop    r15
    0x258de7c: ret
    0x258de7d: mov    rbx,rax
    0x258de80: lea    rdi,[rsp+0x10]
    0x258de85: call   1eb9af0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGovernorPoints>::~shared_ptr()@plt>
    0x258de8a: jmp    258de8f
    0x258de8c: mov    rbx,rax
    0x258de8f: lea    rdi,[rsp+0x8]
    0x258de94: call   1f31d50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGovernorPoints>::~Allocator()@plt>
    0x258de99: mov    rdi,rbx
    0x258de9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258de00";
}
// XP2 pending 0x258deb0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258deb0: xor    eax,eax
    0x258deb2: cmp    QWORD PTR [rsi],0x0
    0x258deb6: sete   al
    0x258deb9: lea    eax,[rax+rax*4]
    0x258debc: ret
    */
    throw "TODO: reconstruct 0x258deb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>
// XP2 pending 0x25ffba0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::EffectFactory() {
    /* XP2 assembly
    0x25ffba0: push   r14
    0x25ffba2: push   rbx
    0x25ffba3: push   rax
    0x25ffba4: mov    rbx,rdi
    0x25ffba7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ffbac: mov    rax,QWORD PTR [rip+0x15085f5]        # 3b081a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>+0x66cf0>
    0x25ffbb3: add    rax,0x10
    0x25ffbb7: mov    QWORD PTR [rbx],rax
    0x25ffbba: lea    rdi,[rip+0x8a35e8]        # 2ea31a9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xda79>
    0x25ffbc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ffbc6: mov    DWORD PTR [rbx+0x8],eax
    0x25ffbc9: add    rsp,0x8
    0x25ffbcd: pop    rbx
    0x25ffbce: pop    r14
    0x25ffbd0: ret
    0x25ffbd1: mov    r14,rax
    0x25ffbd4: mov    rdi,rbx
    0x25ffbd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ffbdc: mov    rdi,r14
    0x25ffbdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ffba0";
}
// XP2 pending 0x25ffcc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25ffcc0: push   rbx
    0x25ffcc1: mov    rbx,rdi
    0x25ffcc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ffcc9: mov    rdi,rbx
    0x25ffccc: pop    rbx
    0x25ffccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ffcc0";
}
// XP2 pending 0x25ffce0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25ffce0: mov    eax,DWORD PTR [rdi+0x8]
    0x25ffce3: ret
    */
    throw "TODO: reconstruct 0x25ffce0";
}
// XP2 pending 0x25ffcf0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25ffcf0: lea    rax,[rip+0x8a34b2]        # 2ea31a9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xda79>
    0x25ffcf7: ret
    */
    throw "TODO: reconstruct 0x25ffcf0";
}
// XP2 pending 0x25ffd00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ffd00: ret
    */
    throw "TODO: reconstruct 0x25ffd00";
}
// XP2 pending 0x25ffd10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ffd10: mov    al,0x1
    0x25ffd12: ret
    */
    throw "TODO: reconstruct 0x25ffd10";
}
// XP2 pending 0x25ffd20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ffd20: push   r15
    0x25ffd22: push   r14
    0x25ffd24: push   rbx
    0x25ffd25: sub    rsp,0x20
    0x25ffd29: mov    r14,rdx
    0x25ffd2c: mov    rbx,rdi
    0x25ffd2f: lea    r15,[rsp+0x8]
    0x25ffd34: mov    rdi,r15
    0x25ffd37: call   1eb6a50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::Allocator()@plt>
    0x25ffd3c: lea    rdi,[rsp+0x10]
    0x25ffd41: mov    rsi,r15
    0x25ffd44: call   1e93c20 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier> const&)@plt>
    0x25ffd49: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ffd4e: test   rdi,rdi
    0x25ffd51: je     25ffd76
    0x25ffd53: mov    rsi,r14
    0x25ffd56: call   1f42d00 <GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ffd5b: mov    rax,QWORD PTR [rsp+0x10]
    0x25ffd60: mov    QWORD PTR [rbx],rax
    0x25ffd63: mov    rax,QWORD PTR [rsp+0x18]
    0x25ffd68: mov    QWORD PTR [rbx+0x8],rax
    0x25ffd6c: xorps  xmm0,xmm0
    0x25ffd6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ffd74: jmp    25ffd7c
    0x25ffd76: xorps  xmm0,xmm0
    0x25ffd79: movups XMMWORD PTR [rbx],xmm0
    0x25ffd7c: lea    rdi,[rsp+0x10]
    0x25ffd81: call   1e0b0f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::~shared_ptr()@plt>
    0x25ffd86: lea    rdi,[rsp+0x8]
    0x25ffd8b: call   1e80a50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::~Allocator()@plt>
    0x25ffd90: mov    rax,rbx
    0x25ffd93: add    rsp,0x20
    0x25ffd97: pop    rbx
    0x25ffd98: pop    r14
    0x25ffd9a: pop    r15
    0x25ffd9c: ret
    0x25ffd9d: mov    rbx,rax
    0x25ffda0: lea    rdi,[rsp+0x10]
    0x25ffda5: call   1e0b0f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::~shared_ptr()@plt>
    0x25ffdaa: jmp    25ffdaf
    0x25ffdac: mov    rbx,rax
    0x25ffdaf: lea    rdi,[rsp+0x8]
    0x25ffdb4: call   1e80a50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::~Allocator()@plt>
    0x25ffdb9: mov    rdi,rbx
    0x25ffdbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ffd20";
}
// XP2 pending 0x25ffdd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ffdd0: xor    eax,eax
    0x25ffdd2: cmp    QWORD PTR [rsi],0x0
    0x25ffdd6: sete   al
    0x25ffdd9: lea    eax,[rax+rax*4]
    0x25ffddc: ret
    */
    throw "TODO: reconstruct 0x25ffdd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>
// XP2 pending 0x2600100
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::EffectFactory() {
    /* XP2 assembly
    0x2600100: push   r14
    0x2600102: push   rbx
    0x2600103: push   rax
    0x2600104: mov    rbx,rdi
    0x2600107: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260010c: mov    rax,QWORD PTR [rip+0x151aa15]        # 3b1ab28 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>+0x795b0>
    0x2600113: add    rax,0x10
    0x2600117: mov    QWORD PTR [rbx],rax
    0x260011a: lea    rdi,[rip+0x812918]        # 2e12a39 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf89>
    0x2600121: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2600126: mov    DWORD PTR [rbx+0x8],eax
    0x2600129: add    rsp,0x8
    0x260012d: pop    rbx
    0x260012e: pop    r14
    0x2600130: ret
    0x2600131: mov    r14,rax
    0x2600134: mov    rdi,rbx
    0x2600137: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260013c: mov    rdi,r14
    0x260013f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2600100";
}
// XP2 pending 0x2600220
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::~EffectFactory() {
    /* XP2 assembly
    0x2600220: push   rbx
    0x2600221: mov    rbx,rdi
    0x2600224: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2600229: mov    rdi,rbx
    0x260022c: pop    rbx
    0x260022d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2600220";
}
// XP2 pending 0x2600240
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::GetTypeId() const {
    /* XP2 assembly
    0x2600240: mov    eax,DWORD PTR [rdi+0x8]
    0x2600243: ret
    */
    throw "TODO: reconstruct 0x2600240";
}
// XP2 pending 0x2600250
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::GetTypeName() const {
    /* XP2 assembly
    0x2600250: lea    rax,[rip+0x8127e2]        # 2e12a39 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf89>
    0x2600257: ret
    */
    throw "TODO: reconstruct 0x2600250";
}
// XP2 pending 0x2600260
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2600260: ret
    */
    throw "TODO: reconstruct 0x2600260";
}
// XP2 pending 0x2600270
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2600270: mov    al,0x1
    0x2600272: ret
    */
    throw "TODO: reconstruct 0x2600270";
}
// XP2 pending 0x2600280
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2600280: push   r15
    0x2600282: push   r14
    0x2600284: push   rbx
    0x2600285: sub    rsp,0x20
    0x2600289: mov    r14,rdx
    0x260028c: mov    rbx,rdi
    0x260028f: lea    r15,[rsp+0x8]
    0x2600294: mov    rdi,r15
    0x2600297: call   1f66be0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::Allocator()@plt>
    0x260029c: lea    rdi,[rsp+0x10]
    0x26002a1: mov    rsi,r15
    0x26002a4: call   1e857c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerHealingFromDispersal> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerHealingFromDispersal>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerHealingFromDispersal> const&)@plt>
    0x26002a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x26002ae: test   rdi,rdi
    0x26002b1: je     26002d6
    0x26002b3: mov    rsi,r14
    0x26002b6: call   1f9c090 <GameEffects::Effects::AdjustPlayerHealingFromDispersal::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26002bb: mov    rax,QWORD PTR [rsp+0x10]
    0x26002c0: mov    QWORD PTR [rbx],rax
    0x26002c3: mov    rax,QWORD PTR [rsp+0x18]
    0x26002c8: mov    QWORD PTR [rbx+0x8],rax
    0x26002cc: xorps  xmm0,xmm0
    0x26002cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26002d4: jmp    26002dc
    0x26002d6: xorps  xmm0,xmm0
    0x26002d9: movups XMMWORD PTR [rbx],xmm0
    0x26002dc: lea    rdi,[rsp+0x10]
    0x26002e1: call   1e7fd00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::~shared_ptr()@plt>
    0x26002e6: lea    rdi,[rsp+0x8]
    0x26002eb: call   1e298d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::~Allocator()@plt>
    0x26002f0: mov    rax,rbx
    0x26002f3: add    rsp,0x20
    0x26002f7: pop    rbx
    0x26002f8: pop    r14
    0x26002fa: pop    r15
    0x26002fc: ret
    0x26002fd: mov    rbx,rax
    0x2600300: lea    rdi,[rsp+0x10]
    0x2600305: call   1e7fd00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::~shared_ptr()@plt>
    0x260030a: jmp    260030f
    0x260030c: mov    rbx,rax
    0x260030f: lea    rdi,[rsp+0x8]
    0x2600314: call   1e298d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::~Allocator()@plt>
    0x2600319: mov    rdi,rbx
    0x260031c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2600280";
}
// XP2 pending 0x2600330
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2600330: xor    eax,eax
    0x2600332: cmp    QWORD PTR [rsi],0x0
    0x2600336: sete   al
    0x2600339: lea    eax,[rax+rax*4]
    0x260033c: ret
    */
    throw "TODO: reconstruct 0x2600330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>
// XP2 pending 0x258e1e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::EffectFactory() {
    /* XP2 assembly
    0x258e1e0: push   r14
    0x258e1e2: push   rbx
    0x258e1e3: push   rax
    0x258e1e4: mov    rbx,rdi
    0x258e1e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258e1ec: mov    rax,QWORD PTR [rip+0x1586edd]        # 3b150d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>+0x7ff28>
    0x258e1f3: add    rax,0x10
    0x258e1f7: mov    QWORD PTR [rbx],rax
    0x258e1fa: lea    rdi,[rip+0x9107ce]        # 2e9e9cf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x929f>
    0x258e201: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258e206: mov    DWORD PTR [rbx+0x8],eax
    0x258e209: add    rsp,0x8
    0x258e20d: pop    rbx
    0x258e20e: pop    r14
    0x258e210: ret
    0x258e211: mov    r14,rax
    0x258e214: mov    rdi,rbx
    0x258e217: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258e21c: mov    rdi,r14
    0x258e21f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258e1e0";
}
// XP2 pending 0x258e300
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::~EffectFactory() {
    /* XP2 assembly
    0x258e300: push   rbx
    0x258e301: mov    rbx,rdi
    0x258e304: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258e309: mov    rdi,rbx
    0x258e30c: pop    rbx
    0x258e30d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258e300";
}
// XP2 pending 0x258e320
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::GetTypeId() const {
    /* XP2 assembly
    0x258e320: mov    eax,DWORD PTR [rdi+0x8]
    0x258e323: ret
    */
    throw "TODO: reconstruct 0x258e320";
}
// XP2 pending 0x258e330
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::GetTypeName() const {
    /* XP2 assembly
    0x258e330: lea    rax,[rip+0x910698]        # 2e9e9cf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x929f>
    0x258e337: ret
    */
    throw "TODO: reconstruct 0x258e330";
}
// XP2 pending 0x258e340
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258e340: ret
    */
    throw "TODO: reconstruct 0x258e340";
}
// XP2 pending 0x258e350
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258e350: mov    al,0x1
    0x258e352: ret
    */
    throw "TODO: reconstruct 0x258e350";
}
// XP2 pending 0x258e360
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258e360: push   r15
    0x258e362: push   r14
    0x258e364: push   rbx
    0x258e365: sub    rsp,0x20
    0x258e369: mov    r14,rdx
    0x258e36c: mov    rbx,rdi
    0x258e36f: lea    r15,[rsp+0x8]
    0x258e374: mov    rdi,r15
    0x258e377: call   1f427b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::Allocator()@plt>
    0x258e37c: lea    rdi,[rsp+0x10]
    0x258e381: mov    rsi,r15
    0x258e384: call   1e2a3b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin> const&)@plt>
    0x258e389: mov    rdi,QWORD PTR [rsp+0x10]
    0x258e38e: test   rdi,rdi
    0x258e391: je     258e3b6
    0x258e393: mov    rsi,r14
    0x258e396: call   1f52420 <GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258e39b: mov    rax,QWORD PTR [rsp+0x10]
    0x258e3a0: mov    QWORD PTR [rbx],rax
    0x258e3a3: mov    rax,QWORD PTR [rsp+0x18]
    0x258e3a8: mov    QWORD PTR [rbx+0x8],rax
    0x258e3ac: xorps  xmm0,xmm0
    0x258e3af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258e3b4: jmp    258e3bc
    0x258e3b6: xorps  xmm0,xmm0
    0x258e3b9: movups XMMWORD PTR [rbx],xmm0
    0x258e3bc: lea    rdi,[rsp+0x10]
    0x258e3c1: call   1e21fa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::~shared_ptr()@plt>
    0x258e3c6: lea    rdi,[rsp+0x8]
    0x258e3cb: call   1f65a50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::~Allocator()@plt>
    0x258e3d0: mov    rax,rbx
    0x258e3d3: add    rsp,0x20
    0x258e3d7: pop    rbx
    0x258e3d8: pop    r14
    0x258e3da: pop    r15
    0x258e3dc: ret
    0x258e3dd: mov    rbx,rax
    0x258e3e0: lea    rdi,[rsp+0x10]
    0x258e3e5: call   1e21fa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::~shared_ptr()@plt>
    0x258e3ea: jmp    258e3ef
    0x258e3ec: mov    rbx,rax
    0x258e3ef: lea    rdi,[rsp+0x8]
    0x258e3f4: call   1f65a50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::~Allocator()@plt>
    0x258e3f9: mov    rdi,rbx
    0x258e3fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258e360";
}
// XP2 pending 0x258e410
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258e410: xor    eax,eax
    0x258e412: cmp    QWORD PTR [rsi],0x0
    0x258e416: sete   al
    0x258e419: lea    eax,[rax+rax*4]
    0x258e41c: ret
    */
    throw "TODO: reconstruct 0x258e410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>
// XP2 pending 0x258e780
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::EffectFactory() {
    /* XP2 assembly
    0x258e780: push   r14
    0x258e782: push   rbx
    0x258e783: push   rax
    0x258e784: mov    rbx,rdi
    0x258e787: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258e78c: mov    rax,QWORD PTR [rip+0x159089d]        # 3b1f030 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>+0x89dc8>
    0x258e793: add    rax,0x10
    0x258e797: mov    QWORD PTR [rbx],rax
    0x258e79a: lea    rdi,[rip+0x910275]        # 2e9ea16 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x92e6>
    0x258e7a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258e7a6: mov    DWORD PTR [rbx+0x8],eax
    0x258e7a9: add    rsp,0x8
    0x258e7ad: pop    rbx
    0x258e7ae: pop    r14
    0x258e7b0: ret
    0x258e7b1: mov    r14,rax
    0x258e7b4: mov    rdi,rbx
    0x258e7b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258e7bc: mov    rdi,r14
    0x258e7bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258e780";
}
// XP2 pending 0x258e8a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::~EffectFactory() {
    /* XP2 assembly
    0x258e8a0: push   rbx
    0x258e8a1: mov    rbx,rdi
    0x258e8a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258e8a9: mov    rdi,rbx
    0x258e8ac: pop    rbx
    0x258e8ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258e8a0";
}
// XP2 pending 0x258e8c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::GetTypeId() const {
    /* XP2 assembly
    0x258e8c0: mov    eax,DWORD PTR [rdi+0x8]
    0x258e8c3: ret
    */
    throw "TODO: reconstruct 0x258e8c0";
}
// XP2 pending 0x258e8d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::GetTypeName() const {
    /* XP2 assembly
    0x258e8d0: lea    rax,[rip+0x91013f]        # 2e9ea16 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x92e6>
    0x258e8d7: ret
    */
    throw "TODO: reconstruct 0x258e8d0";
}
// XP2 pending 0x258e8e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258e8e0: ret
    */
    throw "TODO: reconstruct 0x258e8e0";
}
// XP2 pending 0x258e8f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258e8f0: mov    al,0x1
    0x258e8f2: ret
    */
    throw "TODO: reconstruct 0x258e8f0";
}
// XP2 pending 0x258e900
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258e900: push   r15
    0x258e902: push   r14
    0x258e904: push   rbx
    0x258e905: sub    rsp,0x20
    0x258e909: mov    r14,rdx
    0x258e90c: mov    rbx,rdi
    0x258e90f: lea    r15,[rsp+0x8]
    0x258e914: mov    rdi,r15
    0x258e917: call   1efe1d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::Allocator()@plt>
    0x258e91c: lea    rdi,[rsp+0x10]
    0x258e921: mov    rsi,r15
    0x258e924: call   1f3d240 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerImmediateTradingPost> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerImmediateTradingPost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerImmediateTradingPost> const&)@plt>
    0x258e929: mov    rdi,QWORD PTR [rsp+0x10]
    0x258e92e: test   rdi,rdi
    0x258e931: je     258e956
    0x258e933: mov    rsi,r14
    0x258e936: call   1f21b40 <GameEffects::Effects::AdjustPlayerImmediateTradingPost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258e93b: mov    rax,QWORD PTR [rsp+0x10]
    0x258e940: mov    QWORD PTR [rbx],rax
    0x258e943: mov    rax,QWORD PTR [rsp+0x18]
    0x258e948: mov    QWORD PTR [rbx+0x8],rax
    0x258e94c: xorps  xmm0,xmm0
    0x258e94f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258e954: jmp    258e95c
    0x258e956: xorps  xmm0,xmm0
    0x258e959: movups XMMWORD PTR [rbx],xmm0
    0x258e95c: lea    rdi,[rsp+0x10]
    0x258e961: call   1e1ee50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::~shared_ptr()@plt>
    0x258e966: lea    rdi,[rsp+0x8]
    0x258e96b: call   1faca10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::~Allocator()@plt>
    0x258e970: mov    rax,rbx
    0x258e973: add    rsp,0x20
    0x258e977: pop    rbx
    0x258e978: pop    r14
    0x258e97a: pop    r15
    0x258e97c: ret
    0x258e97d: mov    rbx,rax
    0x258e980: lea    rdi,[rsp+0x10]
    0x258e985: call   1e1ee50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::~shared_ptr()@plt>
    0x258e98a: jmp    258e98f
    0x258e98c: mov    rbx,rax
    0x258e98f: lea    rdi,[rsp+0x8]
    0x258e994: call   1faca10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::~Allocator()@plt>
    0x258e999: mov    rdi,rbx
    0x258e99c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258e900";
}
// XP2 pending 0x258e9b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258e9b0: xor    eax,eax
    0x258e9b2: cmp    QWORD PTR [rsi],0x0
    0x258e9b6: sete   al
    0x258e9b9: lea    eax,[rax+rax*4]
    0x258e9bc: ret
    */
    throw "TODO: reconstruct 0x258e9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>
// XP2 pending 0x24962d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::EffectFactory() {
    /* XP2 assembly
    0x24962d0: push   r14
    0x24962d2: push   rbx
    0x24962d3: push   rax
    0x24962d4: mov    rbx,rdi
    0x24962d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24962dc: mov    rax,QWORD PTR [rip+0x16880ad]        # 3b1e390 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>+0xa4868>
    0x24962e3: add    rax,0x10
    0x24962e7: mov    QWORD PTR [rbx],rax
    0x24962ea: lea    rdi,[rip+0xa01d22]        # 2e98013 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28e3>
    0x24962f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24962f6: mov    DWORD PTR [rbx+0x8],eax
    0x24962f9: add    rsp,0x8
    0x24962fd: pop    rbx
    0x24962fe: pop    r14
    0x2496300: ret
    0x2496301: mov    r14,rax
    0x2496304: mov    rdi,rbx
    0x2496307: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249630c: mov    rdi,r14
    0x249630f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24962d0";
}
// XP2 pending 0x24963f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::~EffectFactory() {
    /* XP2 assembly
    0x24963f0: push   rbx
    0x24963f1: mov    rbx,rdi
    0x24963f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24963f9: mov    rdi,rbx
    0x24963fc: pop    rbx
    0x24963fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24963f0";
}
// XP2 pending 0x2496410
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::GetTypeId() const {
    /* XP2 assembly
    0x2496410: mov    eax,DWORD PTR [rdi+0x8]
    0x2496413: ret
    */
    throw "TODO: reconstruct 0x2496410";
}
// XP2 pending 0x2496420
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::GetTypeName() const {
    /* XP2 assembly
    0x2496420: lea    rax,[rip+0xa01bec]        # 2e98013 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28e3>
    0x2496427: ret
    */
    throw "TODO: reconstruct 0x2496420";
}
// XP2 pending 0x2496430
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2496430: ret
    */
    throw "TODO: reconstruct 0x2496430";
}
// XP2 pending 0x2496440
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2496440: mov    al,0x1
    0x2496442: ret
    */
    throw "TODO: reconstruct 0x2496440";
}
// XP2 pending 0x2496450
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2496450: push   r15
    0x2496452: push   r14
    0x2496454: push   rbx
    0x2496455: sub    rsp,0x20
    0x2496459: mov    r14,rdx
    0x249645c: mov    rbx,rdi
    0x249645f: lea    r15,[rsp+0x8]
    0x2496464: mov    rdi,r15
    0x2496467: call   1fae340 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::Allocator()@plt>
    0x249646c: lea    rdi,[rsp+0x10]
    0x2496471: mov    rsi,r15
    0x2496474: call   1f54830 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerImprovedRouteLevel> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerImprovedRouteLevel> const&)@plt>
    0x2496479: mov    rdi,QWORD PTR [rsp+0x10]
    0x249647e: test   rdi,rdi
    0x2496481: je     24964a6
    0x2496483: mov    rsi,r14
    0x2496486: call   1e6cd20 <GameEffects::Effects::AdjustPlayerImprovedRouteLevel::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249648b: mov    rax,QWORD PTR [rsp+0x10]
    0x2496490: mov    QWORD PTR [rbx],rax
    0x2496493: mov    rax,QWORD PTR [rsp+0x18]
    0x2496498: mov    QWORD PTR [rbx+0x8],rax
    0x249649c: xorps  xmm0,xmm0
    0x249649f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24964a4: jmp    24964ac
    0x24964a6: xorps  xmm0,xmm0
    0x24964a9: movups XMMWORD PTR [rbx],xmm0
    0x24964ac: lea    rdi,[rsp+0x10]
    0x24964b1: call   1e0a2e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::~shared_ptr()@plt>
    0x24964b6: lea    rdi,[rsp+0x8]
    0x24964bb: call   1e3eeb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::~Allocator()@plt>
    0x24964c0: mov    rax,rbx
    0x24964c3: add    rsp,0x20
    0x24964c7: pop    rbx
    0x24964c8: pop    r14
    0x24964ca: pop    r15
    0x24964cc: ret
    0x24964cd: mov    rbx,rax
    0x24964d0: lea    rdi,[rsp+0x10]
    0x24964d5: call   1e0a2e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::~shared_ptr()@plt>
    0x24964da: jmp    24964df
    0x24964dc: mov    rbx,rax
    0x24964df: lea    rdi,[rsp+0x8]
    0x24964e4: call   1e3eeb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::~Allocator()@plt>
    0x24964e9: mov    rdi,rbx
    0x24964ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2496450";
}
// XP2 pending 0x2496500
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2496500: xor    eax,eax
    0x2496502: cmp    QWORD PTR [rsi],0x0
    0x2496506: sete   al
    0x2496509: lea    eax,[rax+rax*4]
    0x249650c: ret
    */
    throw "TODO: reconstruct 0x2496500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>
// XP2 pending 0x2496830
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::EffectFactory() {
    /* XP2 assembly
    0x2496830: push   r14
    0x2496832: push   rbx
    0x2496833: push   rax
    0x2496834: mov    rbx,rdi
    0x2496837: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249683c: mov    rax,QWORD PTR [rip+0x1675c85]        # 3b0c4c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>+0x928e0>
    0x2496843: add    rax,0x10
    0x2496847: mov    QWORD PTR [rbx],rax
    0x249684a: lea    rdi,[rip+0xa017ec]        # 2e9803d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x290d>
    0x2496851: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2496856: mov    DWORD PTR [rbx+0x8],eax
    0x2496859: add    rsp,0x8
    0x249685d: pop    rbx
    0x249685e: pop    r14
    0x2496860: ret
    0x2496861: mov    r14,rax
    0x2496864: mov    rdi,rbx
    0x2496867: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249686c: mov    rdi,r14
    0x249686f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2496830";
}
// XP2 pending 0x2496950
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2496950: push   rbx
    0x2496951: mov    rbx,rdi
    0x2496954: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2496959: mov    rdi,rbx
    0x249695c: pop    rbx
    0x249695d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2496950";
}
// XP2 pending 0x2496970
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2496970: mov    eax,DWORD PTR [rdi+0x8]
    0x2496973: ret
    */
    throw "TODO: reconstruct 0x2496970";
}
// XP2 pending 0x2496980
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2496980: lea    rax,[rip+0xa016b6]        # 2e9803d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x290d>
    0x2496987: ret
    */
    throw "TODO: reconstruct 0x2496980";
}
// XP2 pending 0x2496990
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2496990: ret
    */
    throw "TODO: reconstruct 0x2496990";
}
// XP2 pending 0x24969a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24969a0: mov    al,0x1
    0x24969a2: ret
    */
    throw "TODO: reconstruct 0x24969a0";
}
// XP2 pending 0x24969b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24969b0: push   r15
    0x24969b2: push   r14
    0x24969b4: push   rbx
    0x24969b5: sub    rsp,0x20
    0x24969b9: mov    r14,rdx
    0x24969bc: mov    rbx,rdi
    0x24969bf: lea    r15,[rsp+0x8]
    0x24969c4: mov    rdi,r15
    0x24969c7: call   1ece3f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::Allocator()@plt>
    0x24969cc: lea    rdi,[rsp+0x10]
    0x24969d1: mov    rsi,r15
    0x24969d4: call   1e628b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier> const&)@plt>
    0x24969d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24969de: test   rdi,rdi
    0x24969e1: je     2496a06
    0x24969e3: mov    rsi,r14
    0x24969e6: call   1f8c390 <GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24969eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24969f0: mov    QWORD PTR [rbx],rax
    0x24969f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24969f8: mov    QWORD PTR [rbx+0x8],rax
    0x24969fc: xorps  xmm0,xmm0
    0x24969ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2496a04: jmp    2496a0c
    0x2496a06: xorps  xmm0,xmm0
    0x2496a09: movups XMMWORD PTR [rbx],xmm0
    0x2496a0c: lea    rdi,[rsp+0x10]
    0x2496a11: call   1e4f200 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::~shared_ptr()@plt>
    0x2496a16: lea    rdi,[rsp+0x8]
    0x2496a1b: call   1f28dc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::~Allocator()@plt>
    0x2496a20: mov    rax,rbx
    0x2496a23: add    rsp,0x20
    0x2496a27: pop    rbx
    0x2496a28: pop    r14
    0x2496a2a: pop    r15
    0x2496a2c: ret
    0x2496a2d: mov    rbx,rax
    0x2496a30: lea    rdi,[rsp+0x10]
    0x2496a35: call   1e4f200 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::~shared_ptr()@plt>
    0x2496a3a: jmp    2496a3f
    0x2496a3c: mov    rbx,rax
    0x2496a3f: lea    rdi,[rsp+0x8]
    0x2496a44: call   1f28dc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::~Allocator()@plt>
    0x2496a49: mov    rdi,rbx
    0x2496a4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24969b0";
}
// XP2 pending 0x2496a60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2496a60: xor    eax,eax
    0x2496a62: cmp    QWORD PTR [rsi],0x0
    0x2496a66: sete   al
    0x2496a69: lea    eax,[rax+rax*4]
    0x2496a6c: ret
    */
    throw "TODO: reconstruct 0x2496a60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>
// XP2 pending 0x2496e30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::EffectFactory() {
    /* XP2 assembly
    0x2496e30: push   r14
    0x2496e32: push   rbx
    0x2496e33: push   rax
    0x2496e34: mov    rbx,rdi
    0x2496e37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2496e3c: mov    rax,QWORD PTR [rip+0x167c375]        # 3b131b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>+0x99510>
    0x2496e43: add    rax,0x10
    0x2496e47: mov    QWORD PTR [rbx],rax
    0x2496e4a: lea    rdi,[rip+0xa0122a]        # 2e9807b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x294b>
    0x2496e51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2496e56: mov    DWORD PTR [rbx+0x8],eax
    0x2496e59: add    rsp,0x8
    0x2496e5d: pop    rbx
    0x2496e5e: pop    r14
    0x2496e60: ret
    0x2496e61: mov    r14,rax
    0x2496e64: mov    rdi,rbx
    0x2496e67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2496e6c: mov    rdi,r14
    0x2496e6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2496e30";
}
// XP2 pending 0x2496f50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::~EffectFactory() {
    /* XP2 assembly
    0x2496f50: push   rbx
    0x2496f51: mov    rbx,rdi
    0x2496f54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2496f59: mov    rdi,rbx
    0x2496f5c: pop    rbx
    0x2496f5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2496f50";
}
// XP2 pending 0x2496f70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::GetTypeId() const {
    /* XP2 assembly
    0x2496f70: mov    eax,DWORD PTR [rdi+0x8]
    0x2496f73: ret
    */
    throw "TODO: reconstruct 0x2496f70";
}
// XP2 pending 0x2496f80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::GetTypeName() const {
    /* XP2 assembly
    0x2496f80: lea    rax,[rip+0xa010f4]        # 2e9807b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x294b>
    0x2496f87: ret
    */
    throw "TODO: reconstruct 0x2496f80";
}
// XP2 pending 0x2496f90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2496f90: ret
    */
    throw "TODO: reconstruct 0x2496f90";
}
// XP2 pending 0x2496fa0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2496fa0: mov    al,0x1
    0x2496fa2: ret
    */
    throw "TODO: reconstruct 0x2496fa0";
}
// XP2 pending 0x2496fb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2496fb0: push   r15
    0x2496fb2: push   r14
    0x2496fb4: push   rbx
    0x2496fb5: sub    rsp,0x20
    0x2496fb9: mov    r14,rdx
    0x2496fbc: mov    rbx,rdi
    0x2496fbf: lea    r15,[rsp+0x8]
    0x2496fc4: mov    rdi,r15
    0x2496fc7: call   1f8f090 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::Allocator()@plt>
    0x2496fcc: lea    rdi,[rsp+0x10]
    0x2496fd1: mov    rsi,r15
    0x2496fd4: call   1e56650 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity> const&)@plt>
    0x2496fd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2496fde: test   rdi,rdi
    0x2496fe1: je     2497006
    0x2496fe3: mov    rsi,r14
    0x2496fe6: call   1e8a140 <GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2496feb: mov    rax,QWORD PTR [rsp+0x10]
    0x2496ff0: mov    QWORD PTR [rbx],rax
    0x2496ff3: mov    rax,QWORD PTR [rsp+0x18]
    0x2496ff8: mov    QWORD PTR [rbx+0x8],rax
    0x2496ffc: xorps  xmm0,xmm0
    0x2496fff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2497004: jmp    249700c
    0x2497006: xorps  xmm0,xmm0
    0x2497009: movups XMMWORD PTR [rbx],xmm0
    0x249700c: lea    rdi,[rsp+0x10]
    0x2497011: call   1fa2440 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::~shared_ptr()@plt>
    0x2497016: lea    rdi,[rsp+0x8]
    0x249701b: call   1e17190 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::~Allocator()@plt>
    0x2497020: mov    rax,rbx
    0x2497023: add    rsp,0x20
    0x2497027: pop    rbx
    0x2497028: pop    r14
    0x249702a: pop    r15
    0x249702c: ret
    0x249702d: mov    rbx,rax
    0x2497030: lea    rdi,[rsp+0x10]
    0x2497035: call   1fa2440 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::~shared_ptr()@plt>
    0x249703a: jmp    249703f
    0x249703c: mov    rbx,rax
    0x249703f: lea    rdi,[rsp+0x8]
    0x2497044: call   1e17190 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::~Allocator()@plt>
    0x2497049: mov    rdi,rbx
    0x249704c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2496fb0";
}
// XP2 pending 0x2497060
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2497060: xor    eax,eax
    0x2497062: cmp    QWORD PTR [rsi],0x0
    0x2497066: sete   al
    0x2497069: lea    eax,[rax+rax*4]
    0x249706c: ret
    */
    throw "TODO: reconstruct 0x2497060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>
// XP2 pending 0x2497390
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>::EffectFactory() {
    /* XP2 assembly
    0x2497390: push   r14
    0x2497392: push   rbx
    0x2497393: push   rax
    0x2497394: mov    rbx,rdi
    0x2497397: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249739c: mov    rax,QWORD PTR [rip+0x1678fad]        # 3b10350 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>+0x965e8>
    0x24973a3: add    rax,0x10
    0x24973a7: mov    QWORD PTR [rbx],rax
    0x24973aa: lea    rdi,[rip+0xa00d1e]        # 2e980cf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x299f>
    0x24973b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24973b6: mov    DWORD PTR [rbx+0x8],eax
    0x24973b9: add    rsp,0x8
    0x24973bd: pop    rbx
    0x24973be: pop    r14
    0x24973c0: ret
    0x24973c1: mov    r14,rax
    0x24973c4: mov    rdi,rbx
    0x24973c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24973cc: mov    rdi,r14
    0x24973cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2497390";
}
// XP2 pending 0x24974b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>::~EffectFactory() {
    /* XP2 assembly
    0x24974b0: push   rbx
    0x24974b1: mov    rbx,rdi
    0x24974b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24974b9: mov    rdi,rbx
    0x24974bc: pop    rbx
    0x24974bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24974b0";
}
// XP2 pending 0x24974d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>::GetTypeId() const {
    /* XP2 assembly
    0x24974d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24974d3: ret
    */
    throw "TODO: reconstruct 0x24974d0";
}
// XP2 pending 0x24974e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>::GetTypeName() const {
    /* XP2 assembly
    0x24974e0: lea    rax,[rip+0xa00be8]        # 2e980cf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x299f>
    0x24974e7: ret
    */
    throw "TODO: reconstruct 0x24974e0";
}
// XP2 pending 0x24974f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24974f0: ret
    */
    throw "TODO: reconstruct 0x24974f0";
}
// XP2 pending 0x2497500
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2497500: mov    al,0x1
    0x2497502: ret
    */
    throw "TODO: reconstruct 0x2497500";
}
// XP2 pending 0x2497510
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2497510: push   r15
    0x2497512: push   r14
    0x2497514: push   rbx
    0x2497515: sub    rsp,0x20
    0x2497519: mov    r14,rdx
    0x249751c: mov    rbx,rdi
    0x249751f: lea    r15,[rsp+0x8]
    0x2497524: mov    rdi,r15
    0x2497527: call   1ecf0d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerJointWarExperience>::Allocator()@plt>
    0x249752c: lea    rdi,[rsp+0x10]
    0x2497531: mov    rsi,r15
    0x2497534: call   1f7e2a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerJointWarExperience> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerJointWarExperience>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerJointWarExperience>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerJointWarExperience> const&)@plt>
    0x2497539: mov    rdi,QWORD PTR [rsp+0x10]
    0x249753e: test   rdi,rdi
    0x2497541: je     2497566
    0x2497543: mov    rsi,r14
    0x2497546: call   1f81e70 <GameEffects::Effects::AdjustPlayerJointWarExperience::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249754b: mov    rax,QWORD PTR [rsp+0x10]
    0x2497550: mov    QWORD PTR [rbx],rax
    0x2497553: mov    rax,QWORD PTR [rsp+0x18]
    0x2497558: mov    QWORD PTR [rbx+0x8],rax
    0x249755c: xorps  xmm0,xmm0
    0x249755f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2497564: jmp    249756c
    0x2497566: xorps  xmm0,xmm0
    0x2497569: movups XMMWORD PTR [rbx],xmm0
    0x249756c: lea    rdi,[rsp+0x10]
    0x2497571: call   1eda0a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerJointWarExperience>::~shared_ptr()@plt>
    0x2497576: lea    rdi,[rsp+0x8]
    0x249757b: call   1f70b00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerJointWarExperience>::~Allocator()@plt>
    0x2497580: mov    rax,rbx
    0x2497583: add    rsp,0x20
    0x2497587: pop    rbx
    0x2497588: pop    r14
    0x249758a: pop    r15
    0x249758c: ret
    0x249758d: mov    rbx,rax
    0x2497590: lea    rdi,[rsp+0x10]
    0x2497595: call   1eda0a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerJointWarExperience>::~shared_ptr()@plt>
    0x249759a: jmp    249759f
    0x249759c: mov    rbx,rax
    0x249759f: lea    rdi,[rsp+0x8]
    0x24975a4: call   1f70b00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerJointWarExperience>::~Allocator()@plt>
    0x24975a9: mov    rdi,rbx
    0x24975ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2497510";
}
// XP2 pending 0x24975c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24975c0: xor    eax,eax
    0x24975c2: cmp    QWORD PTR [rsi],0x0
    0x24975c6: sete   al
    0x24975c9: lea    eax,[rax+rax*4]
    0x24975cc: ret
    */
    throw "TODO: reconstruct 0x24975c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>
// XP2 pending 0x24978f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>::EffectFactory() {
    /* XP2 assembly
    0x24978f0: push   r14
    0x24978f2: push   rbx
    0x24978f3: push   rax
    0x24978f4: mov    rbx,rdi
    0x24978f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24978fc: mov    rax,QWORD PTR [rip+0x168344d]        # 3b1ad50 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>+0xa0f28>
    0x2497903: add    rax,0x10
    0x2497907: mov    QWORD PTR [rbx],rax
    0x249790a: lea    rdi,[rip+0xa007e7]        # 2e980f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x29c8>
    0x2497911: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2497916: mov    DWORD PTR [rbx+0x8],eax
    0x2497919: add    rsp,0x8
    0x249791d: pop    rbx
    0x249791e: pop    r14
    0x2497920: ret
    0x2497921: mov    r14,rax
    0x2497924: mov    rdi,rbx
    0x2497927: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249792c: mov    rdi,r14
    0x249792f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24978f0";
}
// XP2 pending 0x2497a10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>::~EffectFactory() {
    /* XP2 assembly
    0x2497a10: push   rbx
    0x2497a11: mov    rbx,rdi
    0x2497a14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2497a19: mov    rdi,rbx
    0x2497a1c: pop    rbx
    0x2497a1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2497a10";
}
// XP2 pending 0x2497a30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>::GetTypeId() const {
    /* XP2 assembly
    0x2497a30: mov    eax,DWORD PTR [rdi+0x8]
    0x2497a33: ret
    */
    throw "TODO: reconstruct 0x2497a30";
}
// XP2 pending 0x2497a40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>::GetTypeName() const {
    /* XP2 assembly
    0x2497a40: lea    rax,[rip+0xa006b1]        # 2e980f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x29c8>
    0x2497a47: ret
    */
    throw "TODO: reconstruct 0x2497a40";
}
// XP2 pending 0x2497a50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2497a50: ret
    */
    throw "TODO: reconstruct 0x2497a50";
}
// XP2 pending 0x2497a60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2497a60: mov    al,0x1
    0x2497a62: ret
    */
    throw "TODO: reconstruct 0x2497a60";
}
// XP2 pending 0x2497a70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2497a70: push   r15
    0x2497a72: push   r14
    0x2497a74: push   rbx
    0x2497a75: sub    rsp,0x20
    0x2497a79: mov    r14,rdx
    0x2497a7c: mov    rbx,rdi
    0x2497a7f: lea    r15,[rsp+0x8]
    0x2497a84: mov    rdi,r15
    0x2497a87: call   1efcaf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerJointWarPlunder>::Allocator()@plt>
    0x2497a8c: lea    rdi,[rsp+0x10]
    0x2497a91: mov    rsi,r15
    0x2497a94: call   1f07c50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerJointWarPlunder> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerJointWarPlunder>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerJointWarPlunder>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerJointWarPlunder> const&)@plt>
    0x2497a99: mov    rdi,QWORD PTR [rsp+0x10]
    0x2497a9e: test   rdi,rdi
    0x2497aa1: je     2497ac6
    0x2497aa3: mov    rsi,r14
    0x2497aa6: call   1e7e090 <GameEffects::Effects::AdjustPlayerJointWarPlunder::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2497aab: mov    rax,QWORD PTR [rsp+0x10]
    0x2497ab0: mov    QWORD PTR [rbx],rax
    0x2497ab3: mov    rax,QWORD PTR [rsp+0x18]
    0x2497ab8: mov    QWORD PTR [rbx+0x8],rax
    0x2497abc: xorps  xmm0,xmm0
    0x2497abf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2497ac4: jmp    2497acc
    0x2497ac6: xorps  xmm0,xmm0
    0x2497ac9: movups XMMWORD PTR [rbx],xmm0
    0x2497acc: lea    rdi,[rsp+0x10]
    0x2497ad1: call   1eac450 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerJointWarPlunder>::~shared_ptr()@plt>
    0x2497ad6: lea    rdi,[rsp+0x8]
    0x2497adb: call   1ed0b80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerJointWarPlunder>::~Allocator()@plt>
    0x2497ae0: mov    rax,rbx
    0x2497ae3: add    rsp,0x20
    0x2497ae7: pop    rbx
    0x2497ae8: pop    r14
    0x2497aea: pop    r15
    0x2497aec: ret
    0x2497aed: mov    rbx,rax
    0x2497af0: lea    rdi,[rsp+0x10]
    0x2497af5: call   1eac450 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerJointWarPlunder>::~shared_ptr()@plt>
    0x2497afa: jmp    2497aff
    0x2497afc: mov    rbx,rax
    0x2497aff: lea    rdi,[rsp+0x8]
    0x2497b04: call   1ed0b80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerJointWarPlunder>::~Allocator()@plt>
    0x2497b09: mov    rdi,rbx
    0x2497b0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2497a70";
}
// XP2 pending 0x2497b20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2497b20: xor    eax,eax
    0x2497b22: cmp    QWORD PTR [rsi],0x0
    0x2497b26: sete   al
    0x2497b29: lea    eax,[rax+rax*4]
    0x2497b2c: ret
    */
    throw "TODO: reconstruct 0x2497b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>
// XP2 pending 0x2600660
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::EffectFactory() {
    /* XP2 assembly
    0x2600660: push   r14
    0x2600662: push   rbx
    0x2600663: push   rax
    0x2600664: mov    rbx,rdi
    0x2600667: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260066c: mov    rax,QWORD PTR [rip+0x1516cc5]        # 3b17338 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>+0x75d00>
    0x2600673: add    rax,0x10
    0x2600677: mov    QWORD PTR [rbx],rax
    0x260067a: lea    rdi,[rip+0x8a2b58]        # 2ea31d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdaa9>
    0x2600681: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2600686: mov    DWORD PTR [rbx+0x8],eax
    0x2600689: add    rsp,0x8
    0x260068d: pop    rbx
    0x260068e: pop    r14
    0x2600690: ret
    0x2600691: mov    r14,rax
    0x2600694: mov    rdi,rbx
    0x2600697: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260069c: mov    rdi,r14
    0x260069f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2600660";
}
// XP2 pending 0x2600780
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::~EffectFactory() {
    /* XP2 assembly
    0x2600780: push   rbx
    0x2600781: mov    rbx,rdi
    0x2600784: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2600789: mov    rdi,rbx
    0x260078c: pop    rbx
    0x260078d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2600780";
}
// XP2 pending 0x26007a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::GetTypeId() const {
    /* XP2 assembly
    0x26007a0: mov    eax,DWORD PTR [rdi+0x8]
    0x26007a3: ret
    */
    throw "TODO: reconstruct 0x26007a0";
}
// XP2 pending 0x26007b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::GetTypeName() const {
    /* XP2 assembly
    0x26007b0: lea    rax,[rip+0x8a2a22]        # 2ea31d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdaa9>
    0x26007b7: ret
    */
    throw "TODO: reconstruct 0x26007b0";
}
// XP2 pending 0x26007c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x26007c0: ret
    */
    throw "TODO: reconstruct 0x26007c0";
}
// XP2 pending 0x26007d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26007d0: mov    al,0x1
    0x26007d2: ret
    */
    throw "TODO: reconstruct 0x26007d0";
}
// XP2 pending 0x26007e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x26007e0: push   r15
    0x26007e2: push   r14
    0x26007e4: push   rbx
    0x26007e5: sub    rsp,0x20
    0x26007e9: mov    r14,rdx
    0x26007ec: mov    rbx,rdi
    0x26007ef: lea    r15,[rsp+0x8]
    0x26007f4: mov    rdi,r15
    0x26007f7: call   1e3c590 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::Allocator()@plt>
    0x26007fc: lea    rdi,[rsp+0x10]
    0x2600801: mov    rsi,r15
    0x2600804: call   1ea9160 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent> const&)@plt>
    0x2600809: mov    rdi,QWORD PTR [rsp+0x10]
    0x260080e: test   rdi,rdi
    0x2600811: je     2600836
    0x2600813: mov    rsi,r14
    0x2600816: call   1f2c210 <GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260081b: mov    rax,QWORD PTR [rsp+0x10]
    0x2600820: mov    QWORD PTR [rbx],rax
    0x2600823: mov    rax,QWORD PTR [rsp+0x18]
    0x2600828: mov    QWORD PTR [rbx+0x8],rax
    0x260082c: xorps  xmm0,xmm0
    0x260082f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2600834: jmp    260083c
    0x2600836: xorps  xmm0,xmm0
    0x2600839: movups XMMWORD PTR [rbx],xmm0
    0x260083c: lea    rdi,[rsp+0x10]
    0x2600841: call   1ea3a60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::~shared_ptr()@plt>
    0x2600846: lea    rdi,[rsp+0x8]
    0x260084b: call   1e87bf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::~Allocator()@plt>
    0x2600850: mov    rax,rbx
    0x2600853: add    rsp,0x20
    0x2600857: pop    rbx
    0x2600858: pop    r14
    0x260085a: pop    r15
    0x260085c: ret
    0x260085d: mov    rbx,rax
    0x2600860: lea    rdi,[rsp+0x10]
    0x2600865: call   1ea3a60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::~shared_ptr()@plt>
    0x260086a: jmp    260086f
    0x260086c: mov    rbx,rax
    0x260086f: lea    rdi,[rsp+0x8]
    0x2600874: call   1e87bf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::~Allocator()@plt>
    0x2600879: mov    rdi,rbx
    0x260087c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26007e0";
}
// XP2 pending 0x2600890
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2600890: xor    eax,eax
    0x2600892: cmp    QWORD PTR [rsi],0x0
    0x2600896: sete   al
    0x2600899: lea    eax,[rax+rax*4]
    0x260089c: ret
    */
    throw "TODO: reconstruct 0x2600890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>
// XP2 pending 0x2497e50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>::EffectFactory() {
    /* XP2 assembly
    0x2497e50: push   r14
    0x2497e52: push   rbx
    0x2497e53: push   rax
    0x2497e54: mov    rbx,rdi
    0x2497e57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2497e5c: mov    rax,QWORD PTR [rip+0x16896c5]        # 3b21528 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>+0xa7640>
    0x2497e63: add    rax,0x10
    0x2497e67: mov    QWORD PTR [rbx],rax
    0x2497e6a: lea    rdi,[rip+0xa002ad]        # 2e9811e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x29ee>
    0x2497e71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2497e76: mov    DWORD PTR [rbx+0x8],eax
    0x2497e79: add    rsp,0x8
    0x2497e7d: pop    rbx
    0x2497e7e: pop    r14
    0x2497e80: ret
    0x2497e81: mov    r14,rax
    0x2497e84: mov    rdi,rbx
    0x2497e87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2497e8c: mov    rdi,r14
    0x2497e8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2497e50";
}
// XP2 pending 0x2497f70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>::~EffectFactory() {
    /* XP2 assembly
    0x2497f70: push   rbx
    0x2497f71: mov    rbx,rdi
    0x2497f74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2497f79: mov    rdi,rbx
    0x2497f7c: pop    rbx
    0x2497f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2497f70";
}
// XP2 pending 0x2497f90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>::GetTypeId() const {
    /* XP2 assembly
    0x2497f90: mov    eax,DWORD PTR [rdi+0x8]
    0x2497f93: ret
    */
    throw "TODO: reconstruct 0x2497f90";
}
// XP2 pending 0x2497fa0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>::GetTypeName() const {
    /* XP2 assembly
    0x2497fa0: lea    rax,[rip+0xa00177]        # 2e9811e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x29ee>
    0x2497fa7: ret
    */
    throw "TODO: reconstruct 0x2497fa0";
}
// XP2 pending 0x2497fb0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2497fb0: ret
    */
    throw "TODO: reconstruct 0x2497fb0";
}
// XP2 pending 0x2497fc0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2497fc0: mov    al,0x1
    0x2497fc2: ret
    */
    throw "TODO: reconstruct 0x2497fc0";
}
// XP2 pending 0x2497fd0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2497fd0: push   r15
    0x2497fd2: push   r14
    0x2497fd4: push   rbx
    0x2497fd5: sub    rsp,0x20
    0x2497fd9: mov    r14,rdx
    0x2497fdc: mov    rbx,rdi
    0x2497fdf: lea    r15,[rsp+0x8]
    0x2497fe4: mov    rdi,r15
    0x2497fe7: call   1e0c900 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLevyDiscount>::Allocator()@plt>
    0x2497fec: lea    rdi,[rsp+0x10]
    0x2497ff1: mov    rsi,r15
    0x2497ff4: call   1e12640 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerLevyDiscount> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerLevyDiscount>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLevyDiscount>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLevyDiscount> const&)@plt>
    0x2497ff9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2497ffe: test   rdi,rdi
    0x2498001: je     2498026
    0x2498003: mov    rsi,r14
    0x2498006: call   1e6f420 <GameEffects::Effects::AdjustPlayerLevyDiscount::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249800b: mov    rax,QWORD PTR [rsp+0x10]
    0x2498010: mov    QWORD PTR [rbx],rax
    0x2498013: mov    rax,QWORD PTR [rsp+0x18]
    0x2498018: mov    QWORD PTR [rbx+0x8],rax
    0x249801c: xorps  xmm0,xmm0
    0x249801f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2498024: jmp    249802c
    0x2498026: xorps  xmm0,xmm0
    0x2498029: movups XMMWORD PTR [rbx],xmm0
    0x249802c: lea    rdi,[rsp+0x10]
    0x2498031: call   1ebb2a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerLevyDiscount>::~shared_ptr()@plt>
    0x2498036: lea    rdi,[rsp+0x8]
    0x249803b: call   1f433c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLevyDiscount>::~Allocator()@plt>
    0x2498040: mov    rax,rbx
    0x2498043: add    rsp,0x20
    0x2498047: pop    rbx
    0x2498048: pop    r14
    0x249804a: pop    r15
    0x249804c: ret
    0x249804d: mov    rbx,rax
    0x2498050: lea    rdi,[rsp+0x10]
    0x2498055: call   1ebb2a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerLevyDiscount>::~shared_ptr()@plt>
    0x249805a: jmp    249805f
    0x249805c: mov    rbx,rax
    0x249805f: lea    rdi,[rsp+0x8]
    0x2498064: call   1f433c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLevyDiscount>::~Allocator()@plt>
    0x2498069: mov    rdi,rbx
    0x249806c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2497fd0";
}
// XP2 pending 0x2498080
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2498080: xor    eax,eax
    0x2498082: cmp    QWORD PTR [rsi],0x0
    0x2498086: sete   al
    0x2498089: lea    eax,[rax+rax*4]
    0x249808c: ret
    */
    throw "TODO: reconstruct 0x2498080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>
// XP2 pending 0x258ece0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::EffectFactory() {
    /* XP2 assembly
    0x258ece0: push   r14
    0x258ece2: push   rbx
    0x258ece3: push   rax
    0x258ece4: mov    rbx,rdi
    0x258ece7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258ecec: mov    rax,QWORD PTR [rip+0x1581515]        # 3b10208 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>+0x7aee0>
    0x258ecf3: add    rax,0x10
    0x258ecf7: mov    QWORD PTR [rbx],rax
    0x258ecfa: lea    rdi,[rip+0x90fd56]        # 2e9ea57 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9327>
    0x258ed01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258ed06: mov    DWORD PTR [rbx+0x8],eax
    0x258ed09: add    rsp,0x8
    0x258ed0d: pop    rbx
    0x258ed0e: pop    r14
    0x258ed10: ret
    0x258ed11: mov    r14,rax
    0x258ed14: mov    rdi,rbx
    0x258ed17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258ed1c: mov    rdi,r14
    0x258ed1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258ece0";
}
// XP2 pending 0x258ee00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::~EffectFactory() {
    /* XP2 assembly
    0x258ee00: push   rbx
    0x258ee01: mov    rbx,rdi
    0x258ee04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258ee09: mov    rdi,rbx
    0x258ee0c: pop    rbx
    0x258ee0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258ee00";
}
// XP2 pending 0x258ee20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::GetTypeId() const {
    /* XP2 assembly
    0x258ee20: mov    eax,DWORD PTR [rdi+0x8]
    0x258ee23: ret
    */
    throw "TODO: reconstruct 0x258ee20";
}
// XP2 pending 0x258ee30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::GetTypeName() const {
    /* XP2 assembly
    0x258ee30: lea    rax,[rip+0x90fc20]        # 2e9ea57 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9327>
    0x258ee37: ret
    */
    throw "TODO: reconstruct 0x258ee30";
}
// XP2 pending 0x258ee40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258ee40: ret
    */
    throw "TODO: reconstruct 0x258ee40";
}
// XP2 pending 0x258ee50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258ee50: mov    al,0x1
    0x258ee52: ret
    */
    throw "TODO: reconstruct 0x258ee50";
}
// XP2 pending 0x258ee60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258ee60: push   r15
    0x258ee62: push   r14
    0x258ee64: push   rbx
    0x258ee65: sub    rsp,0x20
    0x258ee69: mov    r14,rdx
    0x258ee6c: mov    rbx,rdi
    0x258ee6f: lea    r15,[rsp+0x8]
    0x258ee74: mov    rdi,r15
    0x258ee77: call   1f4e0a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::Allocator()@plt>
    0x258ee7c: lea    rdi,[rsp+0x10]
    0x258ee81: mov    rsi,r15
    0x258ee84: call   1f23790 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier> const&)@plt>
    0x258ee89: mov    rdi,QWORD PTR [rsp+0x10]
    0x258ee8e: test   rdi,rdi
    0x258ee91: je     258eeb6
    0x258ee93: mov    rsi,r14
    0x258ee96: call   1ed8a90 <GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258ee9b: mov    rax,QWORD PTR [rsp+0x10]
    0x258eea0: mov    QWORD PTR [rbx],rax
    0x258eea3: mov    rax,QWORD PTR [rsp+0x18]
    0x258eea8: mov    QWORD PTR [rbx+0x8],rax
    0x258eeac: xorps  xmm0,xmm0
    0x258eeaf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258eeb4: jmp    258eebc
    0x258eeb6: xorps  xmm0,xmm0
    0x258eeb9: movups XMMWORD PTR [rbx],xmm0
    0x258eebc: lea    rdi,[rsp+0x10]
    0x258eec1: call   1ecc710 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::~shared_ptr()@plt>
    0x258eec6: lea    rdi,[rsp+0x8]
    0x258eecb: call   1e96210 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::~Allocator()@plt>
    0x258eed0: mov    rax,rbx
    0x258eed3: add    rsp,0x20
    0x258eed7: pop    rbx
    0x258eed8: pop    r14
    0x258eeda: pop    r15
    0x258eedc: ret
    0x258eedd: mov    rbx,rax
    0x258eee0: lea    rdi,[rsp+0x10]
    0x258eee5: call   1ecc710 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::~shared_ptr()@plt>
    0x258eeea: jmp    258eeef
    0x258eeec: mov    rbx,rax
    0x258eeef: lea    rdi,[rsp+0x8]
    0x258eef4: call   1e96210 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::~Allocator()@plt>
    0x258eef9: mov    rdi,rbx
    0x258eefc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258ee60";
}
// XP2 pending 0x258ef10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258ef10: xor    eax,eax
    0x258ef12: cmp    QWORD PTR [rsi],0x0
    0x258ef16: sete   al
    0x258ef19: lea    eax,[rax+rax*4]
    0x258ef1c: ret
    */
    throw "TODO: reconstruct 0x258ef10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>
// XP2 pending 0x24983b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::EffectFactory() {
    /* XP2 assembly
    0x24983b0: push   r14
    0x24983b2: push   rbx
    0x24983b3: push   rax
    0x24983b4: mov    rbx,rdi
    0x24983b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24983bc: mov    rax,QWORD PTR [rip+0x1672775]        # 3b0ab38 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>+0x90b90>
    0x24983c3: add    rax,0x10
    0x24983c7: mov    QWORD PTR [rbx],rax
    0x24983ca: lea    rdi,[rip+0x9ffd78]        # 2e98149 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2a19>
    0x24983d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24983d6: mov    DWORD PTR [rbx+0x8],eax
    0x24983d9: add    rsp,0x8
    0x24983dd: pop    rbx
    0x24983de: pop    r14
    0x24983e0: ret
    0x24983e1: mov    r14,rax
    0x24983e4: mov    rdi,rbx
    0x24983e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24983ec: mov    rdi,r14
    0x24983ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24983b0";
}
// XP2 pending 0x24984d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::~EffectFactory() {
    /* XP2 assembly
    0x24984d0: push   rbx
    0x24984d1: mov    rbx,rdi
    0x24984d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24984d9: mov    rdi,rbx
    0x24984dc: pop    rbx
    0x24984dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24984d0";
}
// XP2 pending 0x24984f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::GetTypeId() const {
    /* XP2 assembly
    0x24984f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24984f3: ret
    */
    throw "TODO: reconstruct 0x24984f0";
}
// XP2 pending 0x2498500
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::GetTypeName() const {
    /* XP2 assembly
    0x2498500: lea    rax,[rip+0x9ffc42]        # 2e98149 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2a19>
    0x2498507: ret
    */
    throw "TODO: reconstruct 0x2498500";
}
// XP2 pending 0x2498510
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2498510: ret
    */
    throw "TODO: reconstruct 0x2498510";
}
// XP2 pending 0x2498520
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2498520: mov    al,0x1
    0x2498522: ret
    */
    throw "TODO: reconstruct 0x2498520";
}
// XP2 pending 0x2498530
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2498530: push   r15
    0x2498532: push   r14
    0x2498534: push   rbx
    0x2498535: sub    rsp,0x20
    0x2498539: mov    r14,rdx
    0x249853c: mov    rbx,rdi
    0x249853f: lea    r15,[rsp+0x8]
    0x2498544: mov    rdi,r15
    0x2498547: call   1e4ec40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::Allocator()@plt>
    0x249854c: lea    rdi,[rsp+0x10]
    0x2498551: mov    rsi,r15
    0x2498554: call   1f1a8a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent> const&)@plt>
    0x2498559: mov    rdi,QWORD PTR [rsp+0x10]
    0x249855e: test   rdi,rdi
    0x2498561: je     2498586
    0x2498563: mov    rsi,r14
    0x2498566: call   1edb5a0 <GameEffects::Effects::AdjustPlayerMaxWarmongerPercent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249856b: mov    rax,QWORD PTR [rsp+0x10]
    0x2498570: mov    QWORD PTR [rbx],rax
    0x2498573: mov    rax,QWORD PTR [rsp+0x18]
    0x2498578: mov    QWORD PTR [rbx+0x8],rax
    0x249857c: xorps  xmm0,xmm0
    0x249857f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2498584: jmp    249858c
    0x2498586: xorps  xmm0,xmm0
    0x2498589: movups XMMWORD PTR [rbx],xmm0
    0x249858c: lea    rdi,[rsp+0x10]
    0x2498591: call   1f98d80 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::~shared_ptr()@plt>
    0x2498596: lea    rdi,[rsp+0x8]
    0x249859b: call   1efec60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::~Allocator()@plt>
    0x24985a0: mov    rax,rbx
    0x24985a3: add    rsp,0x20
    0x24985a7: pop    rbx
    0x24985a8: pop    r14
    0x24985aa: pop    r15
    0x24985ac: ret
    0x24985ad: mov    rbx,rax
    0x24985b0: lea    rdi,[rsp+0x10]
    0x24985b5: call   1f98d80 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::~shared_ptr()@plt>
    0x24985ba: jmp    24985bf
    0x24985bc: mov    rbx,rax
    0x24985bf: lea    rdi,[rsp+0x8]
    0x24985c4: call   1efec60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::~Allocator()@plt>
    0x24985c9: mov    rdi,rbx
    0x24985cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2498530";
}
// XP2 pending 0x24985e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24985e0: xor    eax,eax
    0x24985e2: cmp    QWORD PTR [rsi],0x0
    0x24985e6: sete   al
    0x24985e9: lea    eax,[rax+rax*4]
    0x24985ec: ret
    */
    throw "TODO: reconstruct 0x24985e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>
// XP2 pending 0x2600bc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>::EffectFactory() {
    /* XP2 assembly
    0x2600bc0: push   r14
    0x2600bc2: push   rbx
    0x2600bc3: push   rax
    0x2600bc4: mov    rbx,rdi
    0x2600bc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2600bcc: mov    rax,QWORD PTR [rip+0x1519bdd]        # 3b1a7b0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>+0x790b8>
    0x2600bd3: add    rax,0x10
    0x2600bd7: mov    QWORD PTR [rbx],rax
    0x2600bda: lea    rdi,[rip+0x811e84]        # 2e12a65 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfb5>
    0x2600be1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2600be6: mov    DWORD PTR [rbx+0x8],eax
    0x2600be9: add    rsp,0x8
    0x2600bed: pop    rbx
    0x2600bee: pop    r14
    0x2600bf0: ret
    0x2600bf1: mov    r14,rax
    0x2600bf4: mov    rdi,rbx
    0x2600bf7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2600bfc: mov    rdi,r14
    0x2600bff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2600bc0";
}
// XP2 pending 0x2600ce0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>::~EffectFactory() {
    /* XP2 assembly
    0x2600ce0: push   rbx
    0x2600ce1: mov    rbx,rdi
    0x2600ce4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2600ce9: mov    rdi,rbx
    0x2600cec: pop    rbx
    0x2600ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2600ce0";
}
// XP2 pending 0x2600d00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>::GetTypeId() const {
    /* XP2 assembly
    0x2600d00: mov    eax,DWORD PTR [rdi+0x8]
    0x2600d03: ret
    */
    throw "TODO: reconstruct 0x2600d00";
}
// XP2 pending 0x2600d10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>::GetTypeName() const {
    /* XP2 assembly
    0x2600d10: lea    rax,[rip+0x811d4e]        # 2e12a65 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfb5>
    0x2600d17: ret
    */
    throw "TODO: reconstruct 0x2600d10";
}
// XP2 pending 0x2600d20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2600d20: ret
    */
    throw "TODO: reconstruct 0x2600d20";
}
// XP2 pending 0x2600d30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2600d30: mov    al,0x1
    0x2600d32: ret
    */
    throw "TODO: reconstruct 0x2600d30";
}
// XP2 pending 0x2600d40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2600d40: push   r15
    0x2600d42: push   r14
    0x2600d44: push   rbx
    0x2600d45: sub    rsp,0x20
    0x2600d49: mov    r14,rdx
    0x2600d4c: mov    rbx,rdi
    0x2600d4f: lea    r15,[rsp+0x8]
    0x2600d54: mov    rdi,r15
    0x2600d57: call   1e8e810 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerNoCapResource>::Allocator()@plt>
    0x2600d5c: lea    rdi,[rsp+0x10]
    0x2600d61: mov    rsi,r15
    0x2600d64: call   1f19b70 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerNoCapResource> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerNoCapResource>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerNoCapResource>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerNoCapResource> const&)@plt>
    0x2600d69: mov    rdi,QWORD PTR [rsp+0x10]
    0x2600d6e: test   rdi,rdi
    0x2600d71: je     2600d96
    0x2600d73: mov    rsi,r14
    0x2600d76: call   1e639f0 <GameEffects::Effects::AdjustPlayerNoCapResource::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2600d7b: mov    rax,QWORD PTR [rsp+0x10]
    0x2600d80: mov    QWORD PTR [rbx],rax
    0x2600d83: mov    rax,QWORD PTR [rsp+0x18]
    0x2600d88: mov    QWORD PTR [rbx+0x8],rax
    0x2600d8c: xorps  xmm0,xmm0
    0x2600d8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2600d94: jmp    2600d9c
    0x2600d96: xorps  xmm0,xmm0
    0x2600d99: movups XMMWORD PTR [rbx],xmm0
    0x2600d9c: lea    rdi,[rsp+0x10]
    0x2600da1: call   1f21aa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerNoCapResource>::~shared_ptr()@plt>
    0x2600da6: lea    rdi,[rsp+0x8]
    0x2600dab: call   1f58870 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerNoCapResource>::~Allocator()@plt>
    0x2600db0: mov    rax,rbx
    0x2600db3: add    rsp,0x20
    0x2600db7: pop    rbx
    0x2600db8: pop    r14
    0x2600dba: pop    r15
    0x2600dbc: ret
    0x2600dbd: mov    rbx,rax
    0x2600dc0: lea    rdi,[rsp+0x10]
    0x2600dc5: call   1f21aa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerNoCapResource>::~shared_ptr()@plt>
    0x2600dca: jmp    2600dcf
    0x2600dcc: mov    rbx,rax
    0x2600dcf: lea    rdi,[rsp+0x8]
    0x2600dd4: call   1f58870 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerNoCapResource>::~Allocator()@plt>
    0x2600dd9: mov    rdi,rbx
    0x2600ddc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2600d40";
}
// XP2 pending 0x2600df0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2600df0: xor    eax,eax
    0x2600df2: cmp    QWORD PTR [rsi],0x0
    0x2600df6: sete   al
    0x2600df9: lea    eax,[rax+rax*4]
    0x2600dfc: ret
    */
    throw "TODO: reconstruct 0x2600df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>
// XP2 pending 0x2498910
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::EffectFactory() {
    /* XP2 assembly
    0x2498910: push   r14
    0x2498912: push   rbx
    0x2498913: push   rax
    0x2498914: mov    rbx,rdi
    0x2498917: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249891c: mov    rax,QWORD PTR [rip+0x168707d]        # 3b1f9a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>+0xa5938>
    0x2498923: add    rax,0x10
    0x2498927: mov    QWORD PTR [rbx],rax
    0x249892a: lea    rdi,[rip+0x9ff84e]        # 2e9817f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2a4f>
    0x2498931: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2498936: mov    DWORD PTR [rbx+0x8],eax
    0x2498939: add    rsp,0x8
    0x249893d: pop    rbx
    0x249893e: pop    r14
    0x2498940: ret
    0x2498941: mov    r14,rax
    0x2498944: mov    rdi,rbx
    0x2498947: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249894c: mov    rdi,r14
    0x249894f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2498910";
}
// XP2 pending 0x2498a30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::~EffectFactory() {
    /* XP2 assembly
    0x2498a30: push   rbx
    0x2498a31: mov    rbx,rdi
    0x2498a34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2498a39: mov    rdi,rbx
    0x2498a3c: pop    rbx
    0x2498a3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2498a30";
}
// XP2 pending 0x2498a50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::GetTypeId() const {
    /* XP2 assembly
    0x2498a50: mov    eax,DWORD PTR [rdi+0x8]
    0x2498a53: ret
    */
    throw "TODO: reconstruct 0x2498a50";
}
// XP2 pending 0x2498a60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::GetTypeName() const {
    /* XP2 assembly
    0x2498a60: lea    rax,[rip+0x9ff718]        # 2e9817f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2a4f>
    0x2498a67: ret
    */
    throw "TODO: reconstruct 0x2498a60";
}
// XP2 pending 0x2498a70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2498a70: ret
    */
    throw "TODO: reconstruct 0x2498a70";
}
// XP2 pending 0x2498a80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2498a80: mov    al,0x1
    0x2498a82: ret
    */
    throw "TODO: reconstruct 0x2498a80";
}
// XP2 pending 0x2498a90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2498a90: push   r15
    0x2498a92: push   r14
    0x2498a94: push   rbx
    0x2498a95: sub    rsp,0x20
    0x2498a99: mov    r14,rdx
    0x2498a9c: mov    rbx,rdi
    0x2498a9f: lea    r15,[rsp+0x8]
    0x2498aa4: mov    rdi,r15
    0x2498aa7: call   1e61820 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::Allocator()@plt>
    0x2498aac: lea    rdi,[rsp+0x10]
    0x2498ab1: mov    rsi,r15
    0x2498ab4: call   1e2ca00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerNoOccupationPenalties> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerNoOccupationPenalties> const&)@plt>
    0x2498ab9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2498abe: test   rdi,rdi
    0x2498ac1: je     2498ae6
    0x2498ac3: mov    rsi,r14
    0x2498ac6: call   1e07470 <GameEffects::Effects::AdjustPlayerNoOccupationPenalties::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2498acb: mov    rax,QWORD PTR [rsp+0x10]
    0x2498ad0: mov    QWORD PTR [rbx],rax
    0x2498ad3: mov    rax,QWORD PTR [rsp+0x18]
    0x2498ad8: mov    QWORD PTR [rbx+0x8],rax
    0x2498adc: xorps  xmm0,xmm0
    0x2498adf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2498ae4: jmp    2498aec
    0x2498ae6: xorps  xmm0,xmm0
    0x2498ae9: movups XMMWORD PTR [rbx],xmm0
    0x2498aec: lea    rdi,[rsp+0x10]
    0x2498af1: call   1f562e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::~shared_ptr()@plt>
    0x2498af6: lea    rdi,[rsp+0x8]
    0x2498afb: call   1f52850 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::~Allocator()@plt>
    0x2498b00: mov    rax,rbx
    0x2498b03: add    rsp,0x20
    0x2498b07: pop    rbx
    0x2498b08: pop    r14
    0x2498b0a: pop    r15
    0x2498b0c: ret
    0x2498b0d: mov    rbx,rax
    0x2498b10: lea    rdi,[rsp+0x10]
    0x2498b15: call   1f562e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::~shared_ptr()@plt>
    0x2498b1a: jmp    2498b1f
    0x2498b1c: mov    rbx,rax
    0x2498b1f: lea    rdi,[rsp+0x8]
    0x2498b24: call   1f52850 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::~Allocator()@plt>
    0x2498b29: mov    rdi,rbx
    0x2498b2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2498a90";
}
// XP2 pending 0x2498b40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2498b40: xor    eax,eax
    0x2498b42: cmp    QWORD PTR [rsi],0x0
    0x2498b46: sete   al
    0x2498b49: lea    eax,[rax+rax*4]
    0x2498b4c: ret
    */
    throw "TODO: reconstruct 0x2498b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>
// XP2 pending 0x2498e70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::EffectFactory() {
    /* XP2 assembly
    0x2498e70: push   r14
    0x2498e72: push   rbx
    0x2498e73: push   rax
    0x2498e74: mov    rbx,rdi
    0x2498e77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2498e7c: mov    rax,QWORD PTR [rip+0x16722a5]        # 3b0b128 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>+0x91000>
    0x2498e83: add    rax,0x10
    0x2498e87: mov    QWORD PTR [rbx],rax
    0x2498e8a: lea    rdi,[rip+0x979bf9]        # 2e12a8a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfda>
    0x2498e91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2498e96: mov    DWORD PTR [rbx+0x8],eax
    0x2498e99: add    rsp,0x8
    0x2498e9d: pop    rbx
    0x2498e9e: pop    r14
    0x2498ea0: ret
    0x2498ea1: mov    r14,rax
    0x2498ea4: mov    rdi,rbx
    0x2498ea7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2498eac: mov    rdi,r14
    0x2498eaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2498e70";
}
// XP2 pending 0x2498f90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::~EffectFactory() {
    /* XP2 assembly
    0x2498f90: push   rbx
    0x2498f91: mov    rbx,rdi
    0x2498f94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2498f99: mov    rdi,rbx
    0x2498f9c: pop    rbx
    0x2498f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2498f90";
}
// XP2 pending 0x2498fb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::GetTypeId() const {
    /* XP2 assembly
    0x2498fb0: mov    eax,DWORD PTR [rdi+0x8]
    0x2498fb3: ret
    */
    throw "TODO: reconstruct 0x2498fb0";
}
// XP2 pending 0x2498fc0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::GetTypeName() const {
    /* XP2 assembly
    0x2498fc0: lea    rax,[rip+0x979ac3]        # 2e12a8a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfda>
    0x2498fc7: ret
    */
    throw "TODO: reconstruct 0x2498fc0";
}
// XP2 pending 0x2498fd0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2498fd0: ret
    */
    throw "TODO: reconstruct 0x2498fd0";
}
// XP2 pending 0x2498fe0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2498fe0: mov    al,0x1
    0x2498fe2: ret
    */
    throw "TODO: reconstruct 0x2498fe0";
}
// XP2 pending 0x2498ff0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2498ff0: push   r15
    0x2498ff2: push   r14
    0x2498ff4: push   rbx
    0x2498ff5: sub    rsp,0x20
    0x2498ff9: mov    r14,rdx
    0x2498ffc: mov    r15,rdi
    0x2498fff: lea    rbx,[rsp+0x8]
    0x2499004: mov    rdi,rbx
    0x2499007: call   1fb4970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::Allocator()@plt>
    0x249900c: lea    rdi,[rsp+0x10]
    0x2499011: mov    rsi,rbx
    0x2499014: call   1f34a80 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence> const&)@plt>
    0x2499019: mov    rdi,QWORD PTR [rsp+0x10]
    0x249901e: test   rdi,rdi
    0x2499021: je     249904a
    0x2499023: mov    rsi,r14
    0x2499026: call   1e5f010 <GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249902b: test   al,al
    0x249902d: je     249904a
    0x249902f: mov    rax,QWORD PTR [rsp+0x10]
    0x2499034: mov    QWORD PTR [r15],rax
    0x2499037: mov    rax,QWORD PTR [rsp+0x18]
    0x249903c: mov    QWORD PTR [r15+0x8],rax
    0x2499040: xorps  xmm0,xmm0
    0x2499043: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2499048: jmp    2499051
    0x249904a: xorps  xmm0,xmm0
    0x249904d: movups XMMWORD PTR [r15],xmm0
    0x2499051: lea    rdi,[rsp+0x10]
    0x2499056: call   1ed10b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::~shared_ptr()@plt>
    0x249905b: lea    rdi,[rsp+0x8]
    0x2499060: call   1e52920 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::~Allocator()@plt>
    0x2499065: mov    rax,r15
    0x2499068: add    rsp,0x20
    0x249906c: pop    rbx
    0x249906d: pop    r14
    0x249906f: pop    r15
    0x2499071: ret
    0x2499072: mov    rbx,rax
    0x2499075: lea    rdi,[rsp+0x10]
    0x249907a: call   1ed10b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::~shared_ptr()@plt>
    0x249907f: jmp    2499084
    0x2499081: mov    rbx,rax
    0x2499084: lea    rdi,[rsp+0x8]
    0x2499089: call   1e52920 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::~Allocator()@plt>
    0x249908e: mov    rdi,rbx
    0x2499091: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2498ff0";
}
// XP2 pending 0x24990a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24990a0: xor    eax,eax
    0x24990a2: cmp    QWORD PTR [rsi],0x0
    0x24990a6: sete   al
    0x24990a9: lea    eax,[rax+rax*4]
    0x24990ac: ret
    */
    throw "TODO: reconstruct 0x24990a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>
// XP2 pending 0x24993d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::EffectFactory() {
    /* XP2 assembly
    0x24993d0: push   r14
    0x24993d2: push   rbx
    0x24993d3: push   rax
    0x24993d4: mov    rbx,rdi
    0x24993d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24993dc: mov    rax,QWORD PTR [rip+0x167fcd5]        # 3b190b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>+0x9eed0>
    0x24993e3: add    rax,0x10
    0x24993e7: mov    QWORD PTR [rbx],rax
    0x24993ea: lea    rdi,[rip+0x9fedc7]        # 2e981b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2a88>
    0x24993f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24993f6: mov    DWORD PTR [rbx+0x8],eax
    0x24993f9: add    rsp,0x8
    0x24993fd: pop    rbx
    0x24993fe: pop    r14
    0x2499400: ret
    0x2499401: mov    r14,rax
    0x2499404: mov    rdi,rbx
    0x2499407: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249940c: mov    rdi,r14
    0x249940f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24993d0";
}
// XP2 pending 0x24994f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::~EffectFactory() {
    /* XP2 assembly
    0x24994f0: push   rbx
    0x24994f1: mov    rbx,rdi
    0x24994f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24994f9: mov    rdi,rbx
    0x24994fc: pop    rbx
    0x24994fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24994f0";
}
// XP2 pending 0x2499510
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::GetTypeId() const {
    /* XP2 assembly
    0x2499510: mov    eax,DWORD PTR [rdi+0x8]
    0x2499513: ret
    */
    throw "TODO: reconstruct 0x2499510";
}
// XP2 pending 0x2499520
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::GetTypeName() const {
    /* XP2 assembly
    0x2499520: lea    rax,[rip+0x9fec91]        # 2e981b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2a88>
    0x2499527: ret
    */
    throw "TODO: reconstruct 0x2499520";
}
// XP2 pending 0x2499530
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2499530: ret
    */
    throw "TODO: reconstruct 0x2499530";
}
// XP2 pending 0x2499540
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2499540: mov    al,0x1
    0x2499542: ret
    */
    throw "TODO: reconstruct 0x2499540";
}
// XP2 pending 0x2499550
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2499550: push   r15
    0x2499552: push   r14
    0x2499554: push   rbx
    0x2499555: sub    rsp,0x20
    0x2499559: mov    r14,rdx
    0x249955c: mov    rbx,rdi
    0x249955f: lea    r15,[rsp+0x8]
    0x2499564: mov    rdi,r15
    0x2499567: call   1ef2cb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::Allocator()@plt>
    0x249956c: lea    rdi,[rsp+0x10]
    0x2499571: mov    rsi,r15
    0x2499574: call   1ef9480 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance> const&)@plt>
    0x2499579: mov    rdi,QWORD PTR [rsp+0x10]
    0x249957e: test   rdi,rdi
    0x2499581: je     24995a6
    0x2499583: mov    rsi,r14
    0x2499586: call   1f72b40 <GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249958b: mov    rax,QWORD PTR [rsp+0x10]
    0x2499590: mov    QWORD PTR [rbx],rax
    0x2499593: mov    rax,QWORD PTR [rsp+0x18]
    0x2499598: mov    QWORD PTR [rbx+0x8],rax
    0x249959c: xorps  xmm0,xmm0
    0x249959f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24995a4: jmp    24995ac
    0x24995a6: xorps  xmm0,xmm0
    0x24995a9: movups XMMWORD PTR [rbx],xmm0
    0x24995ac: lea    rdi,[rsp+0x10]
    0x24995b1: call   1edd000 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::~shared_ptr()@plt>
    0x24995b6: lea    rdi,[rsp+0x8]
    0x24995bb: call   1e62b50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::~Allocator()@plt>
    0x24995c0: mov    rax,rbx
    0x24995c3: add    rsp,0x20
    0x24995c7: pop    rbx
    0x24995c8: pop    r14
    0x24995ca: pop    r15
    0x24995cc: ret
    0x24995cd: mov    rbx,rax
    0x24995d0: lea    rdi,[rsp+0x10]
    0x24995d5: call   1edd000 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::~shared_ptr()@plt>
    0x24995da: jmp    24995df
    0x24995dc: mov    rbx,rax
    0x24995df: lea    rdi,[rsp+0x8]
    0x24995e4: call   1e62b50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::~Allocator()@plt>
    0x24995e9: mov    rdi,rbx
    0x24995ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2499550";
}
// XP2 pending 0x2499600
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2499600: xor    eax,eax
    0x2499602: cmp    QWORD PTR [rsi],0x0
    0x2499606: sete   al
    0x2499609: lea    eax,[rax+rax*4]
    0x249960c: ret
    */
    throw "TODO: reconstruct 0x2499600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction>
// XP2 pending 0x2601120
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::EffectFactory() {
    /* XP2 assembly
    0x2601120: push   r14
    0x2601122: push   rbx
    0x2601123: push   rax
    0x2601124: mov    rbx,rdi
    0x2601127: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260112c: mov    rax,QWORD PTR [rip+0x150e555]        # 3b0f688 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction>+0x6ded0>
    0x2601133: add    rax,0x10
    0x2601137: mov    QWORD PTR [rbx],rax
    0x260113a: lea    rdi,[rip+0x8a20d2]        # 2ea3213 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdae3>
    0x2601141: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2601146: mov    DWORD PTR [rbx+0x8],eax
    0x2601149: add    rsp,0x8
    0x260114d: pop    rbx
    0x260114e: pop    r14
    0x2601150: ret
    0x2601151: mov    r14,rax
    0x2601154: mov    rdi,rbx
    0x2601157: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260115c: mov    rdi,r14
    0x260115f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2601120";
}
// XP2 pending 0x2601240
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::~EffectFactory() {
    /* XP2 assembly
    0x2601240: push   rbx
    0x2601241: mov    rbx,rdi
    0x2601244: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2601249: mov    rdi,rbx
    0x260124c: pop    rbx
    0x260124d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2601240";
}
// XP2 pending 0x2601260
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::GetTypeId() const {
    /* XP2 assembly
    0x2601260: mov    eax,DWORD PTR [rdi+0x8]
    0x2601263: ret
    */
    throw "TODO: reconstruct 0x2601260";
}
// XP2 pending 0x2601270
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::GetTypeName() const {
    /* XP2 assembly
    0x2601270: lea    rax,[rip+0x8a1f9c]        # 2ea3213 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdae3>
    0x2601277: ret
    */
    throw "TODO: reconstruct 0x2601270";
}
// XP2 pending 0x2601280
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2601280: ret
    */
    throw "TODO: reconstruct 0x2601280";
}
// XP2 pending 0x2601290
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2601290: mov    al,0x1
    0x2601292: ret
    */
    throw "TODO: reconstruct 0x2601290";
}
// XP2 pending 0x26012a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x26012a0: push   r15
    0x26012a2: push   r14
    0x26012a4: push   rbx
    0x26012a5: sub    rsp,0x20
    0x26012a9: mov    r14,rdx
    0x26012ac: mov    rbx,rdi
    0x26012af: lea    r15,[rsp+0x8]
    0x26012b4: mov    rdi,r15
    0x26012b7: call   1f3e220 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::Allocator()@plt>
    0x26012bc: lea    rdi,[rsp+0x10]
    0x26012c1: mov    rsi,r15
    0x26012c4: call   1f5fef0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOverallTourismReduction> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOverallTourismReduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOverallTourismReduction> const&)@plt>
    0x26012c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x26012ce: test   rdi,rdi
    0x26012d1: je     26012f6
    0x26012d3: mov    rsi,r14
    0x26012d6: call   1eb3dd0 <GameEffects::Effects::AdjustPlayerOverallTourismReduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26012db: mov    rax,QWORD PTR [rsp+0x10]
    0x26012e0: mov    QWORD PTR [rbx],rax
    0x26012e3: mov    rax,QWORD PTR [rsp+0x18]
    0x26012e8: mov    QWORD PTR [rbx+0x8],rax
    0x26012ec: xorps  xmm0,xmm0
    0x26012ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26012f4: jmp    26012fc
    0x26012f6: xorps  xmm0,xmm0
    0x26012f9: movups XMMWORD PTR [rbx],xmm0
    0x26012fc: lea    rdi,[rsp+0x10]
    0x2601301: call   1f0b480 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::~shared_ptr()@plt>
    0x2601306: lea    rdi,[rsp+0x8]
    0x260130b: call   1e6ea90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::~Allocator()@plt>
    0x2601310: mov    rax,rbx
    0x2601313: add    rsp,0x20
    0x2601317: pop    rbx
    0x2601318: pop    r14
    0x260131a: pop    r15
    0x260131c: ret
    0x260131d: mov    rbx,rax
    0x2601320: lea    rdi,[rsp+0x10]
    0x2601325: call   1f0b480 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::~shared_ptr()@plt>
    0x260132a: jmp    260132f
    0x260132c: mov    rbx,rax
    0x260132f: lea    rdi,[rsp+0x8]
    0x2601334: call   1e6ea90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::~Allocator()@plt>
    0x2601339: mov    rdi,rbx
    0x260133c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26012a0";
}
// XP2 pending 0x2601350
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2601350: xor    eax,eax
    0x2601352: cmp    QWORD PTR [rsi],0x0
    0x2601356: sete   al
    0x2601359: lea    eax,[rax+rax*4]
    0x260135c: ret
    */
    throw "TODO: reconstruct 0x2601350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>
// XP2 pending 0x2499930
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::EffectFactory() {
    /* XP2 assembly
    0x2499930: push   r14
    0x2499932: push   rbx
    0x2499933: push   rax
    0x2499934: mov    rbx,rdi
    0x2499937: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249993c: mov    rax,QWORD PTR [rip+0x166e1ed]        # 3b07b30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>+0x8d888>
    0x2499943: add    rax,0x10
    0x2499947: mov    QWORD PTR [rbx],rax
    0x249994a: lea    rdi,[rip+0x9fe8b5]        # 2e98206 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2ad6>
    0x2499951: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2499956: mov    DWORD PTR [rbx+0x8],eax
    0x2499959: add    rsp,0x8
    0x249995d: pop    rbx
    0x249995e: pop    r14
    0x2499960: ret
    0x2499961: mov    r14,rax
    0x2499964: mov    rdi,rbx
    0x2499967: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249996c: mov    rdi,r14
    0x249996f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2499930";
}
// XP2 pending 0x2499a50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::~EffectFactory() {
    /* XP2 assembly
    0x2499a50: push   rbx
    0x2499a51: mov    rbx,rdi
    0x2499a54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2499a59: mov    rdi,rbx
    0x2499a5c: pop    rbx
    0x2499a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2499a50";
}
// XP2 pending 0x2499a70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::GetTypeId() const {
    /* XP2 assembly
    0x2499a70: mov    eax,DWORD PTR [rdi+0x8]
    0x2499a73: ret
    */
    throw "TODO: reconstruct 0x2499a70";
}
// XP2 pending 0x2499a80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::GetTypeName() const {
    /* XP2 assembly
    0x2499a80: lea    rax,[rip+0x9fe77f]        # 2e98206 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2ad6>
    0x2499a87: ret
    */
    throw "TODO: reconstruct 0x2499a80";
}
// XP2 pending 0x2499a90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2499a90: ret
    */
    throw "TODO: reconstruct 0x2499a90";
}
// XP2 pending 0x2499aa0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2499aa0: mov    al,0x1
    0x2499aa2: ret
    */
    throw "TODO: reconstruct 0x2499aa0";
}
// XP2 pending 0x2499ab0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2499ab0: push   r15
    0x2499ab2: push   r14
    0x2499ab4: push   rbx
    0x2499ab5: sub    rsp,0x20
    0x2499ab9: mov    r14,rdx
    0x2499abc: mov    rbx,rdi
    0x2499abf: lea    r15,[rsp+0x8]
    0x2499ac4: mov    rdi,r15
    0x2499ac7: call   1e7d080 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::Allocator()@plt>
    0x2499acc: lea    rdi,[rsp+0x10]
    0x2499ad1: mov    rsi,r15
    0x2499ad4: call   1e1ced0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities> const&)@plt>
    0x2499ad9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2499ade: test   rdi,rdi
    0x2499ae1: je     2499b06
    0x2499ae3: mov    rsi,r14
    0x2499ae6: call   1e1f8e0 <GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2499aeb: mov    rax,QWORD PTR [rsp+0x10]
    0x2499af0: mov    QWORD PTR [rbx],rax
    0x2499af3: mov    rax,QWORD PTR [rsp+0x18]
    0x2499af8: mov    QWORD PTR [rbx+0x8],rax
    0x2499afc: xorps  xmm0,xmm0
    0x2499aff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2499b04: jmp    2499b0c
    0x2499b06: xorps  xmm0,xmm0
    0x2499b09: movups XMMWORD PTR [rbx],xmm0
    0x2499b0c: lea    rdi,[rsp+0x10]
    0x2499b11: call   1f12820 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::~shared_ptr()@plt>
    0x2499b16: lea    rdi,[rsp+0x8]
    0x2499b1b: call   1e218d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::~Allocator()@plt>
    0x2499b20: mov    rax,rbx
    0x2499b23: add    rsp,0x20
    0x2499b27: pop    rbx
    0x2499b28: pop    r14
    0x2499b2a: pop    r15
    0x2499b2c: ret
    0x2499b2d: mov    rbx,rax
    0x2499b30: lea    rdi,[rsp+0x10]
    0x2499b35: call   1f12820 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::~shared_ptr()@plt>
    0x2499b3a: jmp    2499b3f
    0x2499b3c: mov    rbx,rax
    0x2499b3f: lea    rdi,[rsp+0x8]
    0x2499b44: call   1e218d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::~Allocator()@plt>
    0x2499b49: mov    rdi,rbx
    0x2499b4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2499ab0";
}
// XP2 pending 0x2499b60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2499b60: xor    eax,eax
    0x2499b62: cmp    QWORD PTR [rsi],0x0
    0x2499b66: sete   al
    0x2499b69: lea    eax,[rax+rax*4]
    0x2499b6c: ret
    */
    throw "TODO: reconstruct 0x2499b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>
// XP2 pending 0x2499e90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::EffectFactory() {
    /* XP2 assembly
    0x2499e90: push   r14
    0x2499e92: push   rbx
    0x2499e93: push   rax
    0x2499e94: mov    rbx,rdi
    0x2499e97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2499e9c: mov    rax,QWORD PTR [rip+0x1687d0d]        # 3b21bb0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>+0xa7848>
    0x2499ea3: add    rax,0x10
    0x2499ea7: mov    QWORD PTR [rbx],rax
    0x2499eaa: lea    rdi,[rip+0x9fe388]        # 2e98239 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2b09>
    0x2499eb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2499eb6: mov    DWORD PTR [rbx+0x8],eax
    0x2499eb9: add    rsp,0x8
    0x2499ebd: pop    rbx
    0x2499ebe: pop    r14
    0x2499ec0: ret
    0x2499ec1: mov    r14,rax
    0x2499ec4: mov    rdi,rbx
    0x2499ec7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2499ecc: mov    rdi,r14
    0x2499ecf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2499e90";
}
// XP2 pending 0x2499fb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::~EffectFactory() {
    /* XP2 assembly
    0x2499fb0: push   rbx
    0x2499fb1: mov    rbx,rdi
    0x2499fb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2499fb9: mov    rdi,rbx
    0x2499fbc: pop    rbx
    0x2499fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2499fb0";
}
// XP2 pending 0x2499fd0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::GetTypeId() const {
    /* XP2 assembly
    0x2499fd0: mov    eax,DWORD PTR [rdi+0x8]
    0x2499fd3: ret
    */
    throw "TODO: reconstruct 0x2499fd0";
}
// XP2 pending 0x2499fe0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::GetTypeName() const {
    /* XP2 assembly
    0x2499fe0: lea    rax,[rip+0x9fe252]        # 2e98239 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2b09>
    0x2499fe7: ret
    */
    throw "TODO: reconstruct 0x2499fe0";
}
// XP2 pending 0x2499ff0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2499ff0: ret
    */
    throw "TODO: reconstruct 0x2499ff0";
}
// XP2 pending 0x249a000
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249a000: mov    al,0x1
    0x249a002: ret
    */
    throw "TODO: reconstruct 0x249a000";
}
// XP2 pending 0x249a010
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249a010: push   r15
    0x249a012: push   r14
    0x249a014: push   rbx
    0x249a015: sub    rsp,0x20
    0x249a019: mov    r14,rdx
    0x249a01c: mov    rbx,rdi
    0x249a01f: lea    r15,[rsp+0x8]
    0x249a024: mov    rdi,r15
    0x249a027: call   1e8e5d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::Allocator()@plt>
    0x249a02c: lea    rdi,[rsp+0x10]
    0x249a031: mov    rsi,r15
    0x249a034: call   1e5b2c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities> const&)@plt>
    0x249a039: mov    rdi,QWORD PTR [rsp+0x10]
    0x249a03e: test   rdi,rdi
    0x249a041: je     249a066
    0x249a043: mov    rsi,r14
    0x249a046: call   1ef4b40 <GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249a04b: mov    rax,QWORD PTR [rsp+0x10]
    0x249a050: mov    QWORD PTR [rbx],rax
    0x249a053: mov    rax,QWORD PTR [rsp+0x18]
    0x249a058: mov    QWORD PTR [rbx+0x8],rax
    0x249a05c: xorps  xmm0,xmm0
    0x249a05f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249a064: jmp    249a06c
    0x249a066: xorps  xmm0,xmm0
    0x249a069: movups XMMWORD PTR [rbx],xmm0
    0x249a06c: lea    rdi,[rsp+0x10]
    0x249a071: call   1e2f880 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::~shared_ptr()@plt>
    0x249a076: lea    rdi,[rsp+0x8]
    0x249a07b: call   1eaff70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::~Allocator()@plt>
    0x249a080: mov    rax,rbx
    0x249a083: add    rsp,0x20
    0x249a087: pop    rbx
    0x249a088: pop    r14
    0x249a08a: pop    r15
    0x249a08c: ret
    0x249a08d: mov    rbx,rax
    0x249a090: lea    rdi,[rsp+0x10]
    0x249a095: call   1e2f880 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::~shared_ptr()@plt>
    0x249a09a: jmp    249a09f
    0x249a09c: mov    rbx,rax
    0x249a09f: lea    rdi,[rsp+0x8]
    0x249a0a4: call   1eaff70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::~Allocator()@plt>
    0x249a0a9: mov    rdi,rbx
    0x249a0ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249a010";
}
// XP2 pending 0x249a0c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249a0c0: xor    eax,eax
    0x249a0c2: cmp    QWORD PTR [rsi],0x0
    0x249a0c6: sete   al
    0x249a0c9: lea    eax,[rax+rax*4]
    0x249a0cc: ret
    */
    throw "TODO: reconstruct 0x249a0c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>
// XP2 pending 0x2601680
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>::EffectFactory() {
    /* XP2 assembly
    0x2601680: push   r14
    0x2601682: push   rbx
    0x2601683: push   rax
    0x2601684: mov    rbx,rdi
    0x2601687: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260168c: mov    rax,QWORD PTR [rip+0x1508595]        # 3b09c28 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>+0x683b0>
    0x2601693: add    rax,0x10
    0x2601697: mov    QWORD PTR [rbx],rax
    0x260169a: lea    rdi,[rip+0x8a1ba1]        # 2ea3242 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb12>
    0x26016a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26016a6: mov    DWORD PTR [rbx+0x8],eax
    0x26016a9: add    rsp,0x8
    0x26016ad: pop    rbx
    0x26016ae: pop    r14
    0x26016b0: ret
    0x26016b1: mov    r14,rax
    0x26016b4: mov    rdi,rbx
    0x26016b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26016bc: mov    rdi,r14
    0x26016bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2601680";
}
// XP2 pending 0x26017a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>::~EffectFactory() {
    /* XP2 assembly
    0x26017a0: push   rbx
    0x26017a1: mov    rbx,rdi
    0x26017a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26017a9: mov    rdi,rbx
    0x26017ac: pop    rbx
    0x26017ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26017a0";
}
// XP2 pending 0x26017c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>::GetTypeId() const {
    /* XP2 assembly
    0x26017c0: mov    eax,DWORD PTR [rdi+0x8]
    0x26017c3: ret
    */
    throw "TODO: reconstruct 0x26017c0";
}
// XP2 pending 0x26017d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>::GetTypeName() const {
    /* XP2 assembly
    0x26017d0: lea    rax,[rip+0x8a1a6b]        # 2ea3242 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb12>
    0x26017d7: ret
    */
    throw "TODO: reconstruct 0x26017d0";
}
// XP2 pending 0x26017e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x26017e0: ret
    */
    throw "TODO: reconstruct 0x26017e0";
}
// XP2 pending 0x26017f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26017f0: mov    al,0x1
    0x26017f2: ret
    */
    throw "TODO: reconstruct 0x26017f0";
}
// XP2 pending 0x2601800
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2601800: push   r15
    0x2601802: push   r14
    0x2601804: push   rbx
    0x2601805: sub    rsp,0x20
    0x2601809: mov    r14,rdx
    0x260180c: mov    rbx,rdi
    0x260180f: lea    r15,[rsp+0x8]
    0x2601814: mov    rdi,r15
    0x2601817: call   1e0b160 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPolicyFavor>::Allocator()@plt>
    0x260181c: lea    rdi,[rsp+0x10]
    0x2601821: mov    rsi,r15
    0x2601824: call   1eb7700 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPolicyFavor> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPolicyFavor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPolicyFavor>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPolicyFavor> const&)@plt>
    0x2601829: mov    rdi,QWORD PTR [rsp+0x10]
    0x260182e: test   rdi,rdi
    0x2601831: je     2601856
    0x2601833: mov    rsi,r14
    0x2601836: call   1fac000 <GameEffects::Effects::AdjustPlayerPolicyFavor::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260183b: mov    rax,QWORD PTR [rsp+0x10]
    0x2601840: mov    QWORD PTR [rbx],rax
    0x2601843: mov    rax,QWORD PTR [rsp+0x18]
    0x2601848: mov    QWORD PTR [rbx+0x8],rax
    0x260184c: xorps  xmm0,xmm0
    0x260184f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2601854: jmp    260185c
    0x2601856: xorps  xmm0,xmm0
    0x2601859: movups XMMWORD PTR [rbx],xmm0
    0x260185c: lea    rdi,[rsp+0x10]
    0x2601861: call   1f12c00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPolicyFavor>::~shared_ptr()@plt>
    0x2601866: lea    rdi,[rsp+0x8]
    0x260186b: call   1f81360 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPolicyFavor>::~Allocator()@plt>
    0x2601870: mov    rax,rbx
    0x2601873: add    rsp,0x20
    0x2601877: pop    rbx
    0x2601878: pop    r14
    0x260187a: pop    r15
    0x260187c: ret
    0x260187d: mov    rbx,rax
    0x2601880: lea    rdi,[rsp+0x10]
    0x2601885: call   1f12c00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPolicyFavor>::~shared_ptr()@plt>
    0x260188a: jmp    260188f
    0x260188c: mov    rbx,rax
    0x260188f: lea    rdi,[rsp+0x8]
    0x2601894: call   1f81360 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPolicyFavor>::~Allocator()@plt>
    0x2601899: mov    rdi,rbx
    0x260189c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2601800";
}
// XP2 pending 0x26018b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26018b0: xor    eax,eax
    0x26018b2: cmp    QWORD PTR [rsi],0x0
    0x26018b6: sete   al
    0x26018b9: lea    eax,[rax+rax*4]
    0x26018bc: ret
    */
    throw "TODO: reconstruct 0x26018b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>
// XP2 pending 0x258f240
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::EffectFactory() {
    /* XP2 assembly
    0x258f240: push   r14
    0x258f242: push   rbx
    0x258f243: push   rax
    0x258f244: mov    rbx,rdi
    0x258f247: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258f24c: mov    rax,QWORD PTR [rip+0x157f775]        # 3b0e9c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>+0x795e0>
    0x258f253: add    rax,0x10
    0x258f257: mov    QWORD PTR [rbx],rax
    0x258f25a: lea    rdi,[rip+0x90f828]        # 2e9ea89 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9359>
    0x258f261: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258f266: mov    DWORD PTR [rbx+0x8],eax
    0x258f269: add    rsp,0x8
    0x258f26d: pop    rbx
    0x258f26e: pop    r14
    0x258f270: ret
    0x258f271: mov    r14,rax
    0x258f274: mov    rdi,rbx
    0x258f277: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258f27c: mov    rdi,r14
    0x258f27f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258f240";
}
// XP2 pending 0x258f360
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::~EffectFactory() {
    /* XP2 assembly
    0x258f360: push   rbx
    0x258f361: mov    rbx,rdi
    0x258f364: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258f369: mov    rdi,rbx
    0x258f36c: pop    rbx
    0x258f36d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258f360";
}
// XP2 pending 0x258f380
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::GetTypeId() const {
    /* XP2 assembly
    0x258f380: mov    eax,DWORD PTR [rdi+0x8]
    0x258f383: ret
    */
    throw "TODO: reconstruct 0x258f380";
}
// XP2 pending 0x258f390
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::GetTypeName() const {
    /* XP2 assembly
    0x258f390: lea    rax,[rip+0x90f6f2]        # 2e9ea89 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9359>
    0x258f397: ret
    */
    throw "TODO: reconstruct 0x258f390";
}
// XP2 pending 0x258f3a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258f3a0: mov    rdi,rsi
    0x258f3a3: jmp    1eab370 <GameEffects::Effects::AdjustPlayerPostCombatLoyalty::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x258f3a0";
}
// XP2 pending 0x258f3b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258f3b0: mov    al,0x1
    0x258f3b2: ret
    */
    throw "TODO: reconstruct 0x258f3b0";
}
// XP2 pending 0x258f3c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258f3c0: push   r15
    0x258f3c2: push   r14
    0x258f3c4: push   rbx
    0x258f3c5: sub    rsp,0x20
    0x258f3c9: mov    r14,rdx
    0x258f3cc: mov    rbx,rdi
    0x258f3cf: lea    r15,[rsp+0x8]
    0x258f3d4: mov    rdi,r15
    0x258f3d7: call   1eb5520 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::Allocator()@plt>
    0x258f3dc: lea    rdi,[rsp+0x10]
    0x258f3e1: mov    rsi,r15
    0x258f3e4: call   1f9e840 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPostCombatLoyalty> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPostCombatLoyalty> const&)@plt>
    0x258f3e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x258f3ee: test   rdi,rdi
    0x258f3f1: je     258f416
    0x258f3f3: mov    rsi,r14
    0x258f3f6: call   1eaaf10 <GameEffects::Effects::AdjustPlayerPostCombatLoyalty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258f3fb: mov    rax,QWORD PTR [rsp+0x10]
    0x258f400: mov    QWORD PTR [rbx],rax
    0x258f403: mov    rax,QWORD PTR [rsp+0x18]
    0x258f408: mov    QWORD PTR [rbx+0x8],rax
    0x258f40c: xorps  xmm0,xmm0
    0x258f40f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258f414: jmp    258f41c
    0x258f416: xorps  xmm0,xmm0
    0x258f419: movups XMMWORD PTR [rbx],xmm0
    0x258f41c: lea    rdi,[rsp+0x10]
    0x258f421: call   1f0bad0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::~shared_ptr()@plt>
    0x258f426: lea    rdi,[rsp+0x8]
    0x258f42b: call   1e9e7c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::~Allocator()@plt>
    0x258f430: mov    rax,rbx
    0x258f433: add    rsp,0x20
    0x258f437: pop    rbx
    0x258f438: pop    r14
    0x258f43a: pop    r15
    0x258f43c: ret
    0x258f43d: mov    rbx,rax
    0x258f440: lea    rdi,[rsp+0x10]
    0x258f445: call   1f0bad0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::~shared_ptr()@plt>
    0x258f44a: jmp    258f44f
    0x258f44c: mov    rbx,rax
    0x258f44f: lea    rdi,[rsp+0x8]
    0x258f454: call   1e9e7c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::~Allocator()@plt>
    0x258f459: mov    rdi,rbx
    0x258f45c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258f3c0";
}
// XP2 pending 0x258f470
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258f470: xor    eax,eax
    0x258f472: cmp    QWORD PTR [rsi],0x0
    0x258f476: sete   al
    0x258f479: lea    eax,[rax+rax*4]
    0x258f47c: ret
    */
    throw "TODO: reconstruct 0x258f470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>
// XP2 pending 0x258f7a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::EffectFactory() {
    /* XP2 assembly
    0x258f7a0: push   r14
    0x258f7a2: push   rbx
    0x258f7a3: push   rax
    0x258f7a4: mov    rbx,rdi
    0x258f7a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258f7ac: mov    rax,QWORD PTR [rip+0x158bc0d]        # 3b1b3c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>+0x85f18>
    0x258f7b3: add    rax,0x10
    0x258f7b7: mov    QWORD PTR [rbx],rax
    0x258f7ba: lea    rdi,[rip+0x90f436]        # 2e9ebf7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x94c7>
    0x258f7c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258f7c6: mov    DWORD PTR [rbx+0x8],eax
    0x258f7c9: add    rsp,0x8
    0x258f7cd: pop    rbx
    0x258f7ce: pop    r14
    0x258f7d0: ret
    0x258f7d1: mov    r14,rax
    0x258f7d4: mov    rdi,rbx
    0x258f7d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258f7dc: mov    rdi,r14
    0x258f7df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258f7a0";
}
// XP2 pending 0x258f8c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::~EffectFactory() {
    /* XP2 assembly
    0x258f8c0: push   rbx
    0x258f8c1: mov    rbx,rdi
    0x258f8c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258f8c9: mov    rdi,rbx
    0x258f8cc: pop    rbx
    0x258f8cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258f8c0";
}
// XP2 pending 0x258f8e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::GetTypeId() const {
    /* XP2 assembly
    0x258f8e0: mov    eax,DWORD PTR [rdi+0x8]
    0x258f8e3: ret
    */
    throw "TODO: reconstruct 0x258f8e0";
}
// XP2 pending 0x258f8f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::GetTypeName() const {
    /* XP2 assembly
    0x258f8f0: lea    rax,[rip+0x90f300]        # 2e9ebf7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x94c7>
    0x258f8f7: ret
    */
    throw "TODO: reconstruct 0x258f8f0";
}
// XP2 pending 0x258f900
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258f900: mov    rdi,rsi
    0x258f903: jmp    1f7b4a0 <GameEffects::Effects::AdjustPlayerPostPillageLoyalty::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x258f900";
}
// XP2 pending 0x258f910
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258f910: mov    al,0x1
    0x258f912: ret
    */
    throw "TODO: reconstruct 0x258f910";
}
// XP2 pending 0x258f920
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258f920: push   r15
    0x258f922: push   r14
    0x258f924: push   rbx
    0x258f925: sub    rsp,0x20
    0x258f929: mov    r14,rdx
    0x258f92c: mov    rbx,rdi
    0x258f92f: lea    r15,[rsp+0x8]
    0x258f934: mov    rdi,r15
    0x258f937: call   1f73a80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::Allocator()@plt>
    0x258f93c: lea    rdi,[rsp+0x10]
    0x258f941: mov    rsi,r15
    0x258f944: call   1ed8110 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPostPillageLoyalty> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPostPillageLoyalty> const&)@plt>
    0x258f949: mov    rdi,QWORD PTR [rsp+0x10]
    0x258f94e: test   rdi,rdi
    0x258f951: je     258f976
    0x258f953: mov    rsi,r14
    0x258f956: call   1e5c1f0 <GameEffects::Effects::AdjustPlayerPostPillageLoyalty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258f95b: mov    rax,QWORD PTR [rsp+0x10]
    0x258f960: mov    QWORD PTR [rbx],rax
    0x258f963: mov    rax,QWORD PTR [rsp+0x18]
    0x258f968: mov    QWORD PTR [rbx+0x8],rax
    0x258f96c: xorps  xmm0,xmm0
    0x258f96f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258f974: jmp    258f97c
    0x258f976: xorps  xmm0,xmm0
    0x258f979: movups XMMWORD PTR [rbx],xmm0
    0x258f97c: lea    rdi,[rsp+0x10]
    0x258f981: call   1f85c90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::~shared_ptr()@plt>
    0x258f986: lea    rdi,[rsp+0x8]
    0x258f98b: call   1fb2ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::~Allocator()@plt>
    0x258f990: mov    rax,rbx
    0x258f993: add    rsp,0x20
    0x258f997: pop    rbx
    0x258f998: pop    r14
    0x258f99a: pop    r15
    0x258f99c: ret
    0x258f99d: mov    rbx,rax
    0x258f9a0: lea    rdi,[rsp+0x10]
    0x258f9a5: call   1f85c90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::~shared_ptr()@plt>
    0x258f9aa: jmp    258f9af
    0x258f9ac: mov    rbx,rax
    0x258f9af: lea    rdi,[rsp+0x8]
    0x258f9b4: call   1fb2ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::~Allocator()@plt>
    0x258f9b9: mov    rdi,rbx
    0x258f9bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258f920";
}
// XP2 pending 0x258f9d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258f9d0: xor    eax,eax
    0x258f9d2: cmp    QWORD PTR [rsi],0x0
    0x258f9d6: sete   al
    0x258f9d9: lea    eax,[rax+rax*4]
    0x258f9dc: ret
    */
    throw "TODO: reconstruct 0x258f9d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource>
// XP2 pending 0x2601be0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::EffectFactory() {
    /* XP2 assembly
    0x2601be0: push   r14
    0x2601be2: push   rbx
    0x2601be3: push   rax
    0x2601be4: mov    rbx,rdi
    0x2601be7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2601bec: mov    rax,QWORD PTR [rip+0x1504395]        # 3b05f88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource>+0x64650>
    0x2601bf3: add    rax,0x10
    0x2601bf7: mov    QWORD PTR [rbx],rax
    0x2601bfa: lea    rdi,[rip+0x8a1663]        # 2ea3264 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb34>
    0x2601c01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2601c06: mov    DWORD PTR [rbx+0x8],eax
    0x2601c09: add    rsp,0x8
    0x2601c0d: pop    rbx
    0x2601c0e: pop    r14
    0x2601c10: ret
    0x2601c11: mov    r14,rax
    0x2601c14: mov    rdi,rbx
    0x2601c17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2601c1c: mov    rdi,r14
    0x2601c1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2601be0";
}
// XP2 pending 0x2601d00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::~EffectFactory() {
    /* XP2 assembly
    0x2601d00: push   rbx
    0x2601d01: mov    rbx,rdi
    0x2601d04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2601d09: mov    rdi,rbx
    0x2601d0c: pop    rbx
    0x2601d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2601d00";
}
// XP2 pending 0x2601d20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::GetTypeId() const {
    /* XP2 assembly
    0x2601d20: mov    eax,DWORD PTR [rdi+0x8]
    0x2601d23: ret
    */
    throw "TODO: reconstruct 0x2601d20";
}
// XP2 pending 0x2601d30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::GetTypeName() const {
    /* XP2 assembly
    0x2601d30: lea    rax,[rip+0x8a152d]        # 2ea3264 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb34>
    0x2601d37: ret
    */
    throw "TODO: reconstruct 0x2601d30";
}
// XP2 pending 0x2601d40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2601d40: ret
    */
    throw "TODO: reconstruct 0x2601d40";
}
// XP2 pending 0x2601d50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2601d50: mov    al,0x1
    0x2601d52: ret
    */
    throw "TODO: reconstruct 0x2601d50";
}
// XP2 pending 0x2601d60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2601d60: push   r15
    0x2601d62: push   r14
    0x2601d64: push   rbx
    0x2601d65: sub    rsp,0x20
    0x2601d69: mov    r14,rdx
    0x2601d6c: mov    rbx,rdi
    0x2601d6f: lea    r15,[rsp+0x8]
    0x2601d74: mov    rdi,r15
    0x2601d77: call   1f3d510 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::Allocator()@plt>
    0x2601d7c: lea    rdi,[rsp+0x10]
    0x2601d81: mov    rsi,r15
    0x2601d84: call   1ed0cb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPreventHarvestResource> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPreventHarvestResource>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPreventHarvestResource> const&)@plt>
    0x2601d89: mov    rdi,QWORD PTR [rsp+0x10]
    0x2601d8e: test   rdi,rdi
    0x2601d91: je     2601db6
    0x2601d93: mov    rsi,r14
    0x2601d96: call   1ecf810 <GameEffects::Effects::AdjustPlayerPreventHarvestResource::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2601d9b: mov    rax,QWORD PTR [rsp+0x10]
    0x2601da0: mov    QWORD PTR [rbx],rax
    0x2601da3: mov    rax,QWORD PTR [rsp+0x18]
    0x2601da8: mov    QWORD PTR [rbx+0x8],rax
    0x2601dac: xorps  xmm0,xmm0
    0x2601daf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2601db4: jmp    2601dbc
    0x2601db6: xorps  xmm0,xmm0
    0x2601db9: movups XMMWORD PTR [rbx],xmm0
    0x2601dbc: lea    rdi,[rsp+0x10]
    0x2601dc1: call   1f26a00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::~shared_ptr()@plt>
    0x2601dc6: lea    rdi,[rsp+0x8]
    0x2601dcb: call   1f7cba0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::~Allocator()@plt>
    0x2601dd0: mov    rax,rbx
    0x2601dd3: add    rsp,0x20
    0x2601dd7: pop    rbx
    0x2601dd8: pop    r14
    0x2601dda: pop    r15
    0x2601ddc: ret
    0x2601ddd: mov    rbx,rax
    0x2601de0: lea    rdi,[rsp+0x10]
    0x2601de5: call   1f26a00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::~shared_ptr()@plt>
    0x2601dea: jmp    2601def
    0x2601dec: mov    rbx,rax
    0x2601def: lea    rdi,[rsp+0x8]
    0x2601df4: call   1f7cba0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::~Allocator()@plt>
    0x2601df9: mov    rdi,rbx
    0x2601dfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2601d60";
}
// XP2 pending 0x2601e10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2601e10: xor    eax,eax
    0x2601e12: cmp    QWORD PTR [rsi],0x0
    0x2601e16: sete   al
    0x2601e19: lea    eax,[rax+rax*4]
    0x2601e1c: ret
    */
    throw "TODO: reconstruct 0x2601e10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>
// XP2 pending 0x249a3f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::EffectFactory() {
    /* XP2 assembly
    0x249a3f0: push   r14
    0x249a3f2: push   rbx
    0x249a3f3: push   rax
    0x249a3f4: mov    rbx,rdi
    0x249a3f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249a3fc: mov    rax,QWORD PTR [rip+0x167ee1d]        # 3b19220 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>+0x9edf8>
    0x249a403: add    rax,0x10
    0x249a407: mov    QWORD PTR [rbx],rax
    0x249a40a: lea    rdi,[rip+0x9fde53]        # 2e98264 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2b34>
    0x249a411: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249a416: mov    DWORD PTR [rbx+0x8],eax
    0x249a419: add    rsp,0x8
    0x249a41d: pop    rbx
    0x249a41e: pop    r14
    0x249a420: ret
    0x249a421: mov    r14,rax
    0x249a424: mov    rdi,rbx
    0x249a427: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249a42c: mov    rdi,r14
    0x249a42f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249a3f0";
}
// XP2 pending 0x249a510
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::~EffectFactory() {
    /* XP2 assembly
    0x249a510: push   rbx
    0x249a511: mov    rbx,rdi
    0x249a514: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249a519: mov    rdi,rbx
    0x249a51c: pop    rbx
    0x249a51d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249a510";
}
// XP2 pending 0x249a530
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::GetTypeId() const {
    /* XP2 assembly
    0x249a530: mov    eax,DWORD PTR [rdi+0x8]
    0x249a533: ret
    */
    throw "TODO: reconstruct 0x249a530";
}
// XP2 pending 0x249a540
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::GetTypeName() const {
    /* XP2 assembly
    0x249a540: lea    rax,[rip+0x9fdd1d]        # 2e98264 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2b34>
    0x249a547: ret
    */
    throw "TODO: reconstruct 0x249a540";
}
// XP2 pending 0x249a550
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249a550: ret
    */
    throw "TODO: reconstruct 0x249a550";
}
// XP2 pending 0x249a560
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249a560: mov    al,0x1
    0x249a562: ret
    */
    throw "TODO: reconstruct 0x249a560";
}
// XP2 pending 0x249a570
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249a570: push   r15
    0x249a572: push   r14
    0x249a574: push   rbx
    0x249a575: sub    rsp,0x20
    0x249a579: mov    r14,rdx
    0x249a57c: mov    rbx,rdi
    0x249a57f: lea    r15,[rsp+0x8]
    0x249a584: mov    rdi,r15
    0x249a587: call   1e249e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::Allocator()@plt>
    0x249a58c: lea    rdi,[rsp+0x10]
    0x249a591: mov    rsi,r15
    0x249a594: call   1e26950 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus> const&)@plt>
    0x249a599: mov    rdi,QWORD PTR [rsp+0x10]
    0x249a59e: test   rdi,rdi
    0x249a5a1: je     249a5c6
    0x249a5a3: mov    rsi,r14
    0x249a5a6: call   1f70070 <GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249a5ab: mov    rax,QWORD PTR [rsp+0x10]
    0x249a5b0: mov    QWORD PTR [rbx],rax
    0x249a5b3: mov    rax,QWORD PTR [rsp+0x18]
    0x249a5b8: mov    QWORD PTR [rbx+0x8],rax
    0x249a5bc: xorps  xmm0,xmm0
    0x249a5bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249a5c4: jmp    249a5cc
    0x249a5c6: xorps  xmm0,xmm0
    0x249a5c9: movups XMMWORD PTR [rbx],xmm0
    0x249a5cc: lea    rdi,[rsp+0x10]
    0x249a5d1: call   1f61720 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::~shared_ptr()@plt>
    0x249a5d6: lea    rdi,[rsp+0x8]
    0x249a5db: call   1f18590 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::~Allocator()@plt>
    0x249a5e0: mov    rax,rbx
    0x249a5e3: add    rsp,0x20
    0x249a5e7: pop    rbx
    0x249a5e8: pop    r14
    0x249a5ea: pop    r15
    0x249a5ec: ret
    0x249a5ed: mov    rbx,rax
    0x249a5f0: lea    rdi,[rsp+0x10]
    0x249a5f5: call   1f61720 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::~shared_ptr()@plt>
    0x249a5fa: jmp    249a5ff
    0x249a5fc: mov    rbx,rax
    0x249a5ff: lea    rdi,[rsp+0x8]
    0x249a604: call   1f18590 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::~Allocator()@plt>
    0x249a609: mov    rdi,rbx
    0x249a60c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249a570";
}
// XP2 pending 0x249a620
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249a620: xor    eax,eax
    0x249a622: cmp    QWORD PTR [rsi],0x0
    0x249a626: sete   al
    0x249a629: lea    eax,[rax+rax*4]
    0x249a62c: ret
    */
    throw "TODO: reconstruct 0x249a620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>
// XP2 pending 0x249a950
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>::EffectFactory() {
    /* XP2 assembly
    0x249a950: push   r14
    0x249a952: push   rbx
    0x249a953: push   rax
    0x249a954: mov    rbx,rdi
    0x249a957: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249a95c: mov    rax,QWORD PTR [rip+0x167e39d]        # 3b18d00 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>+0x9e818>
    0x249a963: add    rax,0x10
    0x249a967: mov    QWORD PTR [rbx],rax
    0x249a96a: lea    rdi,[rip+0x97814a]        # 2e12abb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x100b>
    0x249a971: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249a976: mov    DWORD PTR [rbx+0x8],eax
    0x249a979: add    rsp,0x8
    0x249a97d: pop    rbx
    0x249a97e: pop    r14
    0x249a980: ret
    0x249a981: mov    r14,rax
    0x249a984: mov    rdi,rbx
    0x249a987: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249a98c: mov    rdi,r14
    0x249a98f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249a950";
}
// XP2 pending 0x249aa70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>::~EffectFactory() {
    /* XP2 assembly
    0x249aa70: push   rbx
    0x249aa71: mov    rbx,rdi
    0x249aa74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249aa79: mov    rdi,rbx
    0x249aa7c: pop    rbx
    0x249aa7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249aa70";
}
// XP2 pending 0x249aa90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>::GetTypeId() const {
    /* XP2 assembly
    0x249aa90: mov    eax,DWORD PTR [rdi+0x8]
    0x249aa93: ret
    */
    throw "TODO: reconstruct 0x249aa90";
}
// XP2 pending 0x249aaa0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>::GetTypeName() const {
    /* XP2 assembly
    0x249aaa0: lea    rax,[rip+0x978014]        # 2e12abb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x100b>
    0x249aaa7: ret
    */
    throw "TODO: reconstruct 0x249aaa0";
}
// XP2 pending 0x249aab0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249aab0: ret
    */
    throw "TODO: reconstruct 0x249aab0";
}
// XP2 pending 0x249aac0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249aac0: mov    al,0x1
    0x249aac2: ret
    */
    throw "TODO: reconstruct 0x249aac0";
}
// XP2 pending 0x249aad0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249aad0: push   r15
    0x249aad2: push   r14
    0x249aad4: push   rbx
    0x249aad5: sub    rsp,0x20
    0x249aad9: mov    r14,rdx
    0x249aadc: mov    rbx,rdi
    0x249aadf: lea    r15,[rsp+0x8]
    0x249aae4: mov    rdi,r15
    0x249aae7: call   1ec84f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerProperty>::Allocator()@plt>
    0x249aaec: lea    rdi,[rsp+0x10]
    0x249aaf1: mov    rsi,r15
    0x249aaf4: call   1e32b70 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerProperty> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerProperty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerProperty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerProperty> const&)@plt>
    0x249aaf9: mov    rdi,QWORD PTR [rsp+0x10]
    0x249aafe: test   rdi,rdi
    0x249ab01: je     249ab26
    0x249ab03: mov    rsi,r14
    0x249ab06: call   1ee5470 <GameEffects::Effects::AdjustPlayerProperty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249ab0b: mov    rax,QWORD PTR [rsp+0x10]
    0x249ab10: mov    QWORD PTR [rbx],rax
    0x249ab13: mov    rax,QWORD PTR [rsp+0x18]
    0x249ab18: mov    QWORD PTR [rbx+0x8],rax
    0x249ab1c: xorps  xmm0,xmm0
    0x249ab1f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249ab24: jmp    249ab2c
    0x249ab26: xorps  xmm0,xmm0
    0x249ab29: movups XMMWORD PTR [rbx],xmm0
    0x249ab2c: lea    rdi,[rsp+0x10]
    0x249ab31: call   1f059c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerProperty>::~shared_ptr()@plt>
    0x249ab36: lea    rdi,[rsp+0x8]
    0x249ab3b: call   1f82810 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerProperty>::~Allocator()@plt>
    0x249ab40: mov    rax,rbx
    0x249ab43: add    rsp,0x20
    0x249ab47: pop    rbx
    0x249ab48: pop    r14
    0x249ab4a: pop    r15
    0x249ab4c: ret
    0x249ab4d: mov    rbx,rax
    0x249ab50: lea    rdi,[rsp+0x10]
    0x249ab55: call   1f059c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerProperty>::~shared_ptr()@plt>
    0x249ab5a: jmp    249ab5f
    0x249ab5c: mov    rbx,rax
    0x249ab5f: lea    rdi,[rsp+0x8]
    0x249ab64: call   1f82810 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerProperty>::~Allocator()@plt>
    0x249ab69: mov    rdi,rbx
    0x249ab6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249aad0";
}
// XP2 pending 0x249ab80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249ab80: xor    eax,eax
    0x249ab82: cmp    QWORD PTR [rsi],0x0
    0x249ab86: sete   al
    0x249ab89: lea    eax,[rax+rax*4]
    0x249ab8c: ret
    */
    throw "TODO: reconstruct 0x249ab80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>
// XP2 pending 0x249b020
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::EffectFactory() {
    /* XP2 assembly
    0x249b020: push   r14
    0x249b022: push   rbx
    0x249b023: push   rax
    0x249b024: mov    rbx,rdi
    0x249b027: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249b02c: mov    rax,QWORD PTR [rip+0x1685615]        # 3b20648 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>+0xa60a0>
    0x249b033: add    rax,0x10
    0x249b037: mov    QWORD PTR [rbx],rax
    0x249b03a: lea    rdi,[rip+0x9fd265]        # 2e982a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2b76>
    0x249b041: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249b046: mov    DWORD PTR [rbx+0x8],eax
    0x249b049: add    rsp,0x8
    0x249b04d: pop    rbx
    0x249b04e: pop    r14
    0x249b050: ret
    0x249b051: mov    r14,rax
    0x249b054: mov    rdi,rbx
    0x249b057: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249b05c: mov    rdi,r14
    0x249b05f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249b020";
}
// XP2 pending 0x249b140
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::~EffectFactory() {
    /* XP2 assembly
    0x249b140: push   rbx
    0x249b141: mov    rbx,rdi
    0x249b144: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249b149: mov    rdi,rbx
    0x249b14c: pop    rbx
    0x249b14d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249b140";
}
// XP2 pending 0x249b160
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::GetTypeId() const {
    /* XP2 assembly
    0x249b160: mov    eax,DWORD PTR [rdi+0x8]
    0x249b163: ret
    */
    throw "TODO: reconstruct 0x249b160";
}
// XP2 pending 0x249b170
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::GetTypeName() const {
    /* XP2 assembly
    0x249b170: lea    rax,[rip+0x9fd12f]        # 2e982a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2b76>
    0x249b177: ret
    */
    throw "TODO: reconstruct 0x249b170";
}
// XP2 pending 0x249b180
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249b180: ret
    */
    throw "TODO: reconstruct 0x249b180";
}
// XP2 pending 0x249b190
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249b190: mov    al,0x1
    0x249b192: ret
    */
    throw "TODO: reconstruct 0x249b190";
}
// XP2 pending 0x249b1a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249b1a0: push   r15
    0x249b1a2: push   r14
    0x249b1a4: push   rbx
    0x249b1a5: sub    rsp,0x20
    0x249b1a9: mov    r14,rdx
    0x249b1ac: mov    rbx,rdi
    0x249b1af: lea    r15,[rsp+0x8]
    0x249b1b4: mov    rdi,r15
    0x249b1b7: call   1e24dd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::Allocator()@plt>
    0x249b1bc: lea    rdi,[rsp+0x10]
    0x249b1c1: mov    rsi,r15
    0x249b1c4: call   1e39cb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut> const&)@plt>
    0x249b1c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x249b1ce: test   rdi,rdi
    0x249b1d1: je     249b1f6
    0x249b1d3: mov    rsi,r14
    0x249b1d6: call   1f88450 <GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249b1db: mov    rax,QWORD PTR [rsp+0x10]
    0x249b1e0: mov    QWORD PTR [rbx],rax
    0x249b1e3: mov    rax,QWORD PTR [rsp+0x18]
    0x249b1e8: mov    QWORD PTR [rbx+0x8],rax
    0x249b1ec: xorps  xmm0,xmm0
    0x249b1ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249b1f4: jmp    249b1fc
    0x249b1f6: xorps  xmm0,xmm0
    0x249b1f9: movups XMMWORD PTR [rbx],xmm0
    0x249b1fc: lea    rdi,[rsp+0x10]
    0x249b201: call   1ed4fe0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::~shared_ptr()@plt>
    0x249b206: lea    rdi,[rsp+0x8]
    0x249b20b: call   1e719f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::~Allocator()@plt>
    0x249b210: mov    rax,rbx
    0x249b213: add    rsp,0x20
    0x249b217: pop    rbx
    0x249b218: pop    r14
    0x249b21a: pop    r15
    0x249b21c: ret
    0x249b21d: mov    rbx,rax
    0x249b220: lea    rdi,[rsp+0x10]
    0x249b225: call   1ed4fe0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::~shared_ptr()@plt>
    0x249b22a: jmp    249b22f
    0x249b22c: mov    rbx,rax
    0x249b22f: lea    rdi,[rsp+0x8]
    0x249b234: call   1e719f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::~Allocator()@plt>
    0x249b239: mov    rdi,rbx
    0x249b23c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249b1a0";
}
// XP2 pending 0x249b250
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249b250: xor    eax,eax
    0x249b252: cmp    QWORD PTR [rsi],0x0
    0x249b256: sete   al
    0x249b259: lea    eax,[rax+rax*4]
    0x249b25c: ret
    */
    throw "TODO: reconstruct 0x249b250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>
// XP2 pending 0x2602140
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::EffectFactory() {
    /* XP2 assembly
    0x2602140: push   r14
    0x2602142: push   rbx
    0x2602143: push   rax
    0x2602144: mov    rbx,rdi
    0x2602147: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260214c: mov    rax,QWORD PTR [rip+0x15157f5]        # 3b17948 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>+0x75f50>
    0x2602153: add    rax,0x10
    0x2602157: mov    QWORD PTR [rbx],rax
    0x260215a: lea    rdi,[rip+0x8a1131]        # 2ea3292 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb62>
    0x2602161: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2602166: mov    DWORD PTR [rbx+0x8],eax
    0x2602169: add    rsp,0x8
    0x260216d: pop    rbx
    0x260216e: pop    r14
    0x2602170: ret
    0x2602171: mov    r14,rax
    0x2602174: mov    rdi,rbx
    0x2602177: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260217c: mov    rdi,r14
    0x260217f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2602140";
}
// XP2 pending 0x2602260
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::~EffectFactory() {
    /* XP2 assembly
    0x2602260: push   rbx
    0x2602261: mov    rbx,rdi
    0x2602264: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2602269: mov    rdi,rbx
    0x260226c: pop    rbx
    0x260226d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2602260";
}
// XP2 pending 0x2602280
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::GetTypeId() const {
    /* XP2 assembly
    0x2602280: mov    eax,DWORD PTR [rdi+0x8]
    0x2602283: ret
    */
    throw "TODO: reconstruct 0x2602280";
}
// XP2 pending 0x2602290
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::GetTypeName() const {
    /* XP2 assembly
    0x2602290: lea    rax,[rip+0x8a0ffb]        # 2ea3292 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb62>
    0x2602297: ret
    */
    throw "TODO: reconstruct 0x2602290";
}
// XP2 pending 0x26022a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x26022a0: ret
    */
    throw "TODO: reconstruct 0x26022a0";
}
// XP2 pending 0x26022b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26022b0: mov    al,0x1
    0x26022b2: ret
    */
    throw "TODO: reconstruct 0x26022b0";
}
// XP2 pending 0x26022c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x26022c0: push   r15
    0x26022c2: push   r14
    0x26022c4: push   rbx
    0x26022c5: sub    rsp,0x20
    0x26022c9: mov    r14,rdx
    0x26022cc: mov    rbx,rdi
    0x26022cf: lea    r15,[rsp+0x8]
    0x26022d4: mov    rdi,r15
    0x26022d7: call   1f1b1d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::Allocator()@plt>
    0x26022dc: lea    rdi,[rsp+0x10]
    0x26022e1: mov    rsi,r15
    0x26022e4: call   1eee930 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRandomEventsAvoided> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomEventsAvoided> const&)@plt>
    0x26022e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x26022ee: test   rdi,rdi
    0x26022f1: je     2602316
    0x26022f3: mov    rsi,r14
    0x26022f6: call   1e779c0 <GameEffects::Effects::AdjustPlayerRandomEventsAvoided::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26022fb: mov    rax,QWORD PTR [rsp+0x10]
    0x2602300: mov    QWORD PTR [rbx],rax
    0x2602303: mov    rax,QWORD PTR [rsp+0x18]
    0x2602308: mov    QWORD PTR [rbx+0x8],rax
    0x260230c: xorps  xmm0,xmm0
    0x260230f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2602314: jmp    260231c
    0x2602316: xorps  xmm0,xmm0
    0x2602319: movups XMMWORD PTR [rbx],xmm0
    0x260231c: lea    rdi,[rsp+0x10]
    0x2602321: call   1f4a330 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::~shared_ptr()@plt>
    0x2602326: lea    rdi,[rsp+0x8]
    0x260232b: call   1f65b40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::~Allocator()@plt>
    0x2602330: mov    rax,rbx
    0x2602333: add    rsp,0x20
    0x2602337: pop    rbx
    0x2602338: pop    r14
    0x260233a: pop    r15
    0x260233c: ret
    0x260233d: mov    rbx,rax
    0x2602340: lea    rdi,[rsp+0x10]
    0x2602345: call   1f4a330 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::~shared_ptr()@plt>
    0x260234a: jmp    260234f
    0x260234c: mov    rbx,rax
    0x260234f: lea    rdi,[rsp+0x8]
    0x2602354: call   1f65b40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::~Allocator()@plt>
    0x2602359: mov    rdi,rbx
    0x260235c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26022c0";
}
// XP2 pending 0x2602370
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2602370: xor    eax,eax
    0x2602372: cmp    QWORD PTR [rsi],0x0
    0x2602376: sete   al
    0x2602379: lea    eax,[rax+rax*4]
    0x260237c: ret
    */
    throw "TODO: reconstruct 0x2602370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>
// XP2 pending 0x249b580
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::EffectFactory() {
    /* XP2 assembly
    0x249b580: push   r14
    0x249b582: push   rbx
    0x249b583: push   rax
    0x249b584: mov    rbx,rdi
    0x249b587: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249b58c: mov    rax,QWORD PTR [rip+0x1671cf5]        # 3b0d288 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>+0x92c20>
    0x249b593: add    rax,0x10
    0x249b597: mov    QWORD PTR [rbx],rax
    0x249b59a: lea    rdi,[rip+0x9fcd45]        # 2e982e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2bb6>
    0x249b5a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249b5a6: mov    DWORD PTR [rbx+0x8],eax
    0x249b5a9: add    rsp,0x8
    0x249b5ad: pop    rbx
    0x249b5ae: pop    r14
    0x249b5b0: ret
    0x249b5b1: mov    r14,rax
    0x249b5b4: mov    rdi,rbx
    0x249b5b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249b5bc: mov    rdi,r14
    0x249b5bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249b580";
}
// XP2 pending 0x249b6a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::~EffectFactory() {
    /* XP2 assembly
    0x249b6a0: push   rbx
    0x249b6a1: mov    rbx,rdi
    0x249b6a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249b6a9: mov    rdi,rbx
    0x249b6ac: pop    rbx
    0x249b6ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249b6a0";
}
// XP2 pending 0x249b6c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::GetTypeId() const {
    /* XP2 assembly
    0x249b6c0: mov    eax,DWORD PTR [rdi+0x8]
    0x249b6c3: ret
    */
    throw "TODO: reconstruct 0x249b6c0";
}
// XP2 pending 0x249b6d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::GetTypeName() const {
    /* XP2 assembly
    0x249b6d0: lea    rax,[rip+0x9fcc0f]        # 2e982e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2bb6>
    0x249b6d7: ret
    */
    throw "TODO: reconstruct 0x249b6d0";
}
// XP2 pending 0x249b6e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249b6e0: ret
    */
    throw "TODO: reconstruct 0x249b6e0";
}
// XP2 pending 0x249b6f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249b6f0: mov    al,0x1
    0x249b6f2: ret
    */
    throw "TODO: reconstruct 0x249b6f0";
}
// XP2 pending 0x249b700
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249b700: push   r15
    0x249b702: push   r14
    0x249b704: push   rbx
    0x249b705: sub    rsp,0x20
    0x249b709: mov    r14,rdx
    0x249b70c: mov    rbx,rdi
    0x249b70f: lea    r15,[rsp+0x8]
    0x249b714: mov    rdi,r15
    0x249b717: call   1f45e50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::Allocator()@plt>
    0x249b71c: lea    rdi,[rsp+0x10]
    0x249b721: mov    rsi,r15
    0x249b724: call   1e4a640 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut> const&)@plt>
    0x249b729: mov    rdi,QWORD PTR [rsp+0x10]
    0x249b72e: test   rdi,rdi
    0x249b731: je     249b756
    0x249b733: mov    rsi,r14
    0x249b736: call   1f1b510 <GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249b73b: mov    rax,QWORD PTR [rsp+0x10]
    0x249b740: mov    QWORD PTR [rbx],rax
    0x249b743: mov    rax,QWORD PTR [rsp+0x18]
    0x249b748: mov    QWORD PTR [rbx+0x8],rax
    0x249b74c: xorps  xmm0,xmm0
    0x249b74f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249b754: jmp    249b75c
    0x249b756: xorps  xmm0,xmm0
    0x249b759: movups XMMWORD PTR [rbx],xmm0
    0x249b75c: lea    rdi,[rsp+0x10]
    0x249b761: call   1e6c040 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::~shared_ptr()@plt>
    0x249b766: lea    rdi,[rsp+0x8]
    0x249b76b: call   1e8c2d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::~Allocator()@plt>
    0x249b770: mov    rax,rbx
    0x249b773: add    rsp,0x20
    0x249b777: pop    rbx
    0x249b778: pop    r14
    0x249b77a: pop    r15
    0x249b77c: ret
    0x249b77d: mov    rbx,rax
    0x249b780: lea    rdi,[rsp+0x10]
    0x249b785: call   1e6c040 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::~shared_ptr()@plt>
    0x249b78a: jmp    249b78f
    0x249b78c: mov    rbx,rax
    0x249b78f: lea    rdi,[rsp+0x8]
    0x249b794: call   1e8c2d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::~Allocator()@plt>
    0x249b799: mov    rdi,rbx
    0x249b79c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249b700";
}
// XP2 pending 0x249b7b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249b7b0: xor    eax,eax
    0x249b7b2: cmp    QWORD PTR [rsi],0x0
    0x249b7b6: sete   al
    0x249b7b9: lea    eax,[rax+rax*4]
    0x249b7bc: ret
    */
    throw "TODO: reconstruct 0x249b7b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>
// XP2 pending 0x249bae0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::EffectFactory() {
    /* XP2 assembly
    0x249bae0: push   r14
    0x249bae2: push   rbx
    0x249bae3: push   rax
    0x249bae4: mov    rbx,rdi
    0x249bae7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249baec: mov    rax,QWORD PTR [rip+0x166cb8d]        # 3b08680 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>+0x8df58>
    0x249baf3: add    rax,0x10
    0x249baf7: mov    QWORD PTR [rbx],rax
    0x249bafa: lea    rdi,[rip+0x9fc81c]        # 2e9831d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2bed>
    0x249bb01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249bb06: mov    DWORD PTR [rbx+0x8],eax
    0x249bb09: add    rsp,0x8
    0x249bb0d: pop    rbx
    0x249bb0e: pop    r14
    0x249bb10: ret
    0x249bb11: mov    r14,rax
    0x249bb14: mov    rdi,rbx
    0x249bb17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249bb1c: mov    rdi,r14
    0x249bb1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249bae0";
}
// XP2 pending 0x249bc00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::~EffectFactory() {
    /* XP2 assembly
    0x249bc00: push   rbx
    0x249bc01: mov    rbx,rdi
    0x249bc04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249bc09: mov    rdi,rbx
    0x249bc0c: pop    rbx
    0x249bc0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249bc00";
}
// XP2 pending 0x249bc20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::GetTypeId() const {
    /* XP2 assembly
    0x249bc20: mov    eax,DWORD PTR [rdi+0x8]
    0x249bc23: ret
    */
    throw "TODO: reconstruct 0x249bc20";
}
// XP2 pending 0x249bc30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::GetTypeName() const {
    /* XP2 assembly
    0x249bc30: lea    rax,[rip+0x9fc6e6]        # 2e9831d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2bed>
    0x249bc37: ret
    */
    throw "TODO: reconstruct 0x249bc30";
}
// XP2 pending 0x249bc40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249bc40: ret
    */
    throw "TODO: reconstruct 0x249bc40";
}
// XP2 pending 0x249bc50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249bc50: mov    al,0x1
    0x249bc52: ret
    */
    throw "TODO: reconstruct 0x249bc50";
}
// XP2 pending 0x249bc60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249bc60: push   r15
    0x249bc62: push   r14
    0x249bc64: push   rbx
    0x249bc65: sub    rsp,0x20
    0x249bc69: mov    r14,rdx
    0x249bc6c: mov    rbx,rdi
    0x249bc6f: lea    r15,[rsp+0x8]
    0x249bc74: mov    rdi,r15
    0x249bc77: call   1e67a40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::Allocator()@plt>
    0x249bc7c: lea    rdi,[rsp+0x10]
    0x249bc81: mov    rsi,r15
    0x249bc84: call   1f1a180 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerReligiousTourismReduction> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerReligiousTourismReduction> const&)@plt>
    0x249bc89: mov    rdi,QWORD PTR [rsp+0x10]
    0x249bc8e: test   rdi,rdi
    0x249bc91: je     249bcb6
    0x249bc93: mov    rsi,r14
    0x249bc96: call   1f1b1a0 <GameEffects::Effects::AdjustPlayerReligiousTourismReduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249bc9b: mov    rax,QWORD PTR [rsp+0x10]
    0x249bca0: mov    QWORD PTR [rbx],rax
    0x249bca3: mov    rax,QWORD PTR [rsp+0x18]
    0x249bca8: mov    QWORD PTR [rbx+0x8],rax
    0x249bcac: xorps  xmm0,xmm0
    0x249bcaf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249bcb4: jmp    249bcbc
    0x249bcb6: xorps  xmm0,xmm0
    0x249bcb9: movups XMMWORD PTR [rbx],xmm0
    0x249bcbc: lea    rdi,[rsp+0x10]
    0x249bcc1: call   1ee2ed0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::~shared_ptr()@plt>
    0x249bcc6: lea    rdi,[rsp+0x8]
    0x249bccb: call   1e87840 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::~Allocator()@plt>
    0x249bcd0: mov    rax,rbx
    0x249bcd3: add    rsp,0x20
    0x249bcd7: pop    rbx
    0x249bcd8: pop    r14
    0x249bcda: pop    r15
    0x249bcdc: ret
    0x249bcdd: mov    rbx,rax
    0x249bce0: lea    rdi,[rsp+0x10]
    0x249bce5: call   1ee2ed0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::~shared_ptr()@plt>
    0x249bcea: jmp    249bcef
    0x249bcec: mov    rbx,rax
    0x249bcef: lea    rdi,[rsp+0x8]
    0x249bcf4: call   1e87840 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::~Allocator()@plt>
    0x249bcf9: mov    rdi,rbx
    0x249bcfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249bc60";
}
// XP2 pending 0x249bd10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249bd10: xor    eax,eax
    0x249bd12: cmp    QWORD PTR [rsi],0x0
    0x249bd16: sete   al
    0x249bd19: lea    eax,[rax+rax*4]
    0x249bd1c: ret
    */
    throw "TODO: reconstruct 0x249bd10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>
// XP2 pending 0x26026d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::EffectFactory() {
    /* XP2 assembly
    0x26026d0: push   r14
    0x26026d2: push   rbx
    0x26026d3: push   rax
    0x26026d4: mov    rbx,rdi
    0x26026d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26026dc: mov    rax,QWORD PTR [rip+0x150fa5d]        # 3b12140 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>+0x70688>
    0x26026e3: add    rax,0x10
    0x26026e7: mov    QWORD PTR [rbx],rax
    0x26026ea: lea    rdi,[rip+0x8103e8]        # 2e12ad9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1029>
    0x26026f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26026f6: mov    DWORD PTR [rbx+0x8],eax
    0x26026f9: add    rsp,0x8
    0x26026fd: pop    rbx
    0x26026fe: pop    r14
    0x2602700: ret
    0x2602701: mov    r14,rax
    0x2602704: mov    rdi,rbx
    0x2602707: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260270c: mov    rdi,r14
    0x260270f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26026d0";
}
// XP2 pending 0x26027f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::~EffectFactory() {
    /* XP2 assembly
    0x26027f0: push   rbx
    0x26027f1: mov    rbx,rdi
    0x26027f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26027f9: mov    rdi,rbx
    0x26027fc: pop    rbx
    0x26027fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26027f0";
}
// XP2 pending 0x2602810
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2602810: mov    eax,DWORD PTR [rdi+0x8]
    0x2602813: ret
    */
    throw "TODO: reconstruct 0x2602810";
}
// XP2 pending 0x2602820
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2602820: lea    rax,[rip+0x8102b2]        # 2e12ad9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1029>
    0x2602827: ret
    */
    throw "TODO: reconstruct 0x2602820";
}
// XP2 pending 0x2602830
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2602830: mov    rdi,rsi
    0x2602833: jmp    1f3d450 <GameEffects::Effects::AdjustPlayerResourceAccumulationModifier::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x2602830";
}
// XP2 pending 0x2602840
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2602840: mov    al,0x1
    0x2602842: ret
    */
    throw "TODO: reconstruct 0x2602840";
}
// XP2 pending 0x2602850
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2602850: push   r15
    0x2602852: push   r14
    0x2602854: push   rbx
    0x2602855: sub    rsp,0x20
    0x2602859: mov    r14,rdx
    0x260285c: mov    rbx,rdi
    0x260285f: lea    r15,[rsp+0x8]
    0x2602864: mov    rdi,r15
    0x2602867: call   1faee50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::Allocator()@plt>
    0x260286c: lea    rdi,[rsp+0x10]
    0x2602871: mov    rsi,r15
    0x2602874: call   1eadfb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier> const&)@plt>
    0x2602879: mov    rdi,QWORD PTR [rsp+0x10]
    0x260287e: test   rdi,rdi
    0x2602881: je     26028a6
    0x2602883: mov    rsi,r14
    0x2602886: call   1fad1b0 <GameEffects::Effects::AdjustPlayerResourceAccumulationModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260288b: mov    rax,QWORD PTR [rsp+0x10]
    0x2602890: mov    QWORD PTR [rbx],rax
    0x2602893: mov    rax,QWORD PTR [rsp+0x18]
    0x2602898: mov    QWORD PTR [rbx+0x8],rax
    0x260289c: xorps  xmm0,xmm0
    0x260289f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26028a4: jmp    26028ac
    0x26028a6: xorps  xmm0,xmm0
    0x26028a9: movups XMMWORD PTR [rbx],xmm0
    0x26028ac: lea    rdi,[rsp+0x10]
    0x26028b1: call   1e4ea00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::~shared_ptr()@plt>
    0x26028b6: lea    rdi,[rsp+0x8]
    0x26028bb: call   1f9a4a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::~Allocator()@plt>
    0x26028c0: mov    rax,rbx
    0x26028c3: add    rsp,0x20
    0x26028c7: pop    rbx
    0x26028c8: pop    r14
    0x26028ca: pop    r15
    0x26028cc: ret
    0x26028cd: mov    rbx,rax
    0x26028d0: lea    rdi,[rsp+0x10]
    0x26028d5: call   1e4ea00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::~shared_ptr()@plt>
    0x26028da: jmp    26028df
    0x26028dc: mov    rbx,rax
    0x26028df: lea    rdi,[rsp+0x8]
    0x26028e4: call   1f9a4a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::~Allocator()@plt>
    0x26028e9: mov    rdi,rbx
    0x26028ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2602850";
}
// XP2 pending 0x2602900
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2602900: xor    eax,eax
    0x2602902: cmp    QWORD PTR [rsi],0x0
    0x2602906: sete   al
    0x2602909: lea    eax,[rax+rax*4]
    0x260290c: ret
    */
    throw "TODO: reconstruct 0x2602900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>
// XP2 pending 0x2602c30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::EffectFactory() {
    /* XP2 assembly
    0x2602c30: push   r14
    0x2602c32: push   rbx
    0x2602c33: push   rax
    0x2602c34: mov    rbx,rdi
    0x2602c37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2602c3c: mov    rax,QWORD PTR [rip+0x151e39d]        # 3b20fe0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>+0x7f468>
    0x2602c43: add    rax,0x10
    0x2602c47: mov    QWORD PTR [rbx],rax
    0x2602c4a: lea    rdi,[rip+0x80f980]        # 2e125d1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb21>
    0x2602c51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2602c56: mov    DWORD PTR [rbx+0x8],eax
    0x2602c59: add    rsp,0x8
    0x2602c5d: pop    rbx
    0x2602c5e: pop    r14
    0x2602c60: ret
    0x2602c61: mov    r14,rax
    0x2602c64: mov    rdi,rbx
    0x2602c67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2602c6c: mov    rdi,r14
    0x2602c6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2602c30";
}
// XP2 pending 0x2602d50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::~EffectFactory() {
    /* XP2 assembly
    0x2602d50: push   rbx
    0x2602d51: mov    rbx,rdi
    0x2602d54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2602d59: mov    rdi,rbx
    0x2602d5c: pop    rbx
    0x2602d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2602d50";
}
// XP2 pending 0x2602d70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::GetTypeId() const {
    /* XP2 assembly
    0x2602d70: mov    eax,DWORD PTR [rdi+0x8]
    0x2602d73: ret
    */
    throw "TODO: reconstruct 0x2602d70";
}
// XP2 pending 0x2602d80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::GetTypeName() const {
    /* XP2 assembly
    0x2602d80: lea    rax,[rip+0x80f84a]        # 2e125d1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb21>
    0x2602d87: ret
    */
    throw "TODO: reconstruct 0x2602d80";
}
// XP2 pending 0x2602d90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2602d90: ret
    */
    throw "TODO: reconstruct 0x2602d90";
}
// XP2 pending 0x2602da0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2602da0: mov    al,0x1
    0x2602da2: ret
    */
    throw "TODO: reconstruct 0x2602da0";
}
// XP2 pending 0x2602db0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2602db0: push   r15
    0x2602db2: push   r14
    0x2602db4: push   rbx
    0x2602db5: sub    rsp,0x20
    0x2602db9: mov    r14,rdx
    0x2602dbc: mov    rbx,rdi
    0x2602dbf: lea    r15,[rsp+0x8]
    0x2602dc4: mov    rdi,r15
    0x2602dc7: call   1e948a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::Allocator()@plt>
    0x2602dcc: lea    rdi,[rsp+0x10]
    0x2602dd1: mov    rsi,r15
    0x2602dd4: call   1f31820 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerResourceStockpileCap> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerResourceStockpileCap>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerResourceStockpileCap> const&)@plt>
    0x2602dd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2602dde: test   rdi,rdi
    0x2602de1: je     2602e06
    0x2602de3: mov    rsi,r14
    0x2602de6: call   1ef9d30 <GameEffects::Effects::AdjustPlayerResourceStockpileCap::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2602deb: mov    rax,QWORD PTR [rsp+0x10]
    0x2602df0: mov    QWORD PTR [rbx],rax
    0x2602df3: mov    rax,QWORD PTR [rsp+0x18]
    0x2602df8: mov    QWORD PTR [rbx+0x8],rax
    0x2602dfc: xorps  xmm0,xmm0
    0x2602dff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2602e04: jmp    2602e0c
    0x2602e06: xorps  xmm0,xmm0
    0x2602e09: movups XMMWORD PTR [rbx],xmm0
    0x2602e0c: lea    rdi,[rsp+0x10]
    0x2602e11: call   1f95af0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::~shared_ptr()@plt>
    0x2602e16: lea    rdi,[rsp+0x8]
    0x2602e1b: call   1f86170 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::~Allocator()@plt>
    0x2602e20: mov    rax,rbx
    0x2602e23: add    rsp,0x20
    0x2602e27: pop    rbx
    0x2602e28: pop    r14
    0x2602e2a: pop    r15
    0x2602e2c: ret
    0x2602e2d: mov    rbx,rax
    0x2602e30: lea    rdi,[rsp+0x10]
    0x2602e35: call   1f95af0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::~shared_ptr()@plt>
    0x2602e3a: jmp    2602e3f
    0x2602e3c: mov    rbx,rax
    0x2602e3f: lea    rdi,[rsp+0x8]
    0x2602e44: call   1f86170 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::~Allocator()@plt>
    0x2602e49: mov    rdi,rbx
    0x2602e4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2602db0";
}
// XP2 pending 0x2602e60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2602e60: xor    eax,eax
    0x2602e62: cmp    QWORD PTR [rsi],0x0
    0x2602e66: sete   al
    0x2602e69: lea    eax,[rax+rax*4]
    0x2602e6c: ret
    */
    throw "TODO: reconstruct 0x2602e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>
// XP2 pending 0x2603190
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::EffectFactory() {
    /* XP2 assembly
    0x2603190: push   r14
    0x2603192: push   rbx
    0x2603193: push   rax
    0x2603194: mov    rbx,rdi
    0x2603197: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260319c: mov    rax,QWORD PTR [rip+0x1505e05]        # 3b08fa8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>+0x67370>
    0x26031a3: add    rax,0x10
    0x26031a7: mov    QWORD PTR [rbx],rax
    0x26031aa: lea    rdi,[rip+0x8a0226]        # 2ea33d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdca7>
    0x26031b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26031b6: mov    DWORD PTR [rbx+0x8],eax
    0x26031b9: add    rsp,0x8
    0x26031bd: pop    rbx
    0x26031be: pop    r14
    0x26031c0: ret
    0x26031c1: mov    r14,rax
    0x26031c4: mov    rdi,rbx
    0x26031c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26031cc: mov    rdi,r14
    0x26031cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2603190";
}
// XP2 pending 0x26032b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::~EffectFactory() {
    /* XP2 assembly
    0x26032b0: push   rbx
    0x26032b1: mov    rbx,rdi
    0x26032b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26032b9: mov    rdi,rbx
    0x26032bc: pop    rbx
    0x26032bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26032b0";
}
// XP2 pending 0x26032d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::GetTypeId() const {
    /* XP2 assembly
    0x26032d0: mov    eax,DWORD PTR [rdi+0x8]
    0x26032d3: ret
    */
    throw "TODO: reconstruct 0x26032d0";
}
// XP2 pending 0x26032e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::GetTypeName() const {
    /* XP2 assembly
    0x26032e0: lea    rax,[rip+0x8a00f0]        # 2ea33d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdca7>
    0x26032e7: ret
    */
    throw "TODO: reconstruct 0x26032e0";
}
// XP2 pending 0x26032f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x26032f0: mov    rdi,rsi
    0x26032f3: jmp    1e06ec0 <GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x26032f0";
}
// XP2 pending 0x2603300
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2603300: mov    al,0x1
    0x2603302: ret
    */
    throw "TODO: reconstruct 0x2603300";
}
// XP2 pending 0x2603310
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2603310: push   r15
    0x2603312: push   r14
    0x2603314: push   rbx
    0x2603315: sub    rsp,0x20
    0x2603319: mov    r14,rdx
    0x260331c: mov    rbx,rdi
    0x260331f: lea    r15,[rsp+0x8]
    0x2603324: mov    rdi,r15
    0x2603327: call   1eb7fe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::Allocator()@plt>
    0x260332c: lea    rdi,[rsp+0x10]
    0x2603331: mov    rsi,r15
    0x2603334: call   1f7ac00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales> const&)@plt>
    0x2603339: mov    rdi,QWORD PTR [rsp+0x10]
    0x260333e: test   rdi,rdi
    0x2603341: je     2603366
    0x2603343: mov    rsi,r14
    0x2603346: call   1e84500 <GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260334b: mov    rax,QWORD PTR [rsp+0x10]
    0x2603350: mov    QWORD PTR [rbx],rax
    0x2603353: mov    rax,QWORD PTR [rsp+0x18]
    0x2603358: mov    QWORD PTR [rbx+0x8],rax
    0x260335c: xorps  xmm0,xmm0
    0x260335f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2603364: jmp    260336c
    0x2603366: xorps  xmm0,xmm0
    0x2603369: movups XMMWORD PTR [rbx],xmm0
    0x260336c: lea    rdi,[rsp+0x10]
    0x2603371: call   1e1c520 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::~shared_ptr()@plt>
    0x2603376: lea    rdi,[rsp+0x8]
    0x260337b: call   1f38c60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::~Allocator()@plt>
    0x2603380: mov    rax,rbx
    0x2603383: add    rsp,0x20
    0x2603387: pop    rbx
    0x2603388: pop    r14
    0x260338a: pop    r15
    0x260338c: ret
    0x260338d: mov    rbx,rax
    0x2603390: lea    rdi,[rsp+0x10]
    0x2603395: call   1e1c520 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::~shared_ptr()@plt>
    0x260339a: jmp    260339f
    0x260339c: mov    rbx,rax
    0x260339f: lea    rdi,[rsp+0x8]
    0x26033a4: call   1f38c60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::~Allocator()@plt>
    0x26033a9: mov    rdi,rbx
    0x26033ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2603310";
}
// XP2 pending 0x26033c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26033c0: xor    eax,eax
    0x26033c2: cmp    QWORD PTR [rsi],0x0
    0x26033c6: sete   al
    0x26033c9: lea    eax,[rax+rax*4]
    0x26033cc: ret
    */
    throw "TODO: reconstruct 0x26033c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>
// XP2 pending 0x26036f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>::EffectFactory() {
    /* XP2 assembly
    0x26036f0: push   r14
    0x26036f2: push   rbx
    0x26036f3: push   rax
    0x26036f4: mov    rbx,rdi
    0x26036f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26036fc: mov    rax,QWORD PTR [rip+0x1517275]        # 3b1a978 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>+0x78c80>
    0x2603703: add    rax,0x10
    0x2603707: mov    QWORD PTR [rbx],rax
    0x260370a: lea    rdi,[rip+0x89fd14]        # 2ea3425 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdcf5>
    0x2603711: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2603716: mov    DWORD PTR [rbx+0x8],eax
    0x2603719: add    rsp,0x8
    0x260371d: pop    rbx
    0x260371e: pop    r14
    0x2603720: ret
    0x2603721: mov    r14,rax
    0x2603724: mov    rdi,rbx
    0x2603727: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260372c: mov    rdi,r14
    0x260372f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26036f0";
}
// XP2 pending 0x2603810
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>::~EffectFactory() {
    /* XP2 assembly
    0x2603810: push   rbx
    0x2603811: mov    rbx,rdi
    0x2603814: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2603819: mov    rdi,rbx
    0x260381c: pop    rbx
    0x260381d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2603810";
}
// XP2 pending 0x2603830
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>::GetTypeId() const {
    /* XP2 assembly
    0x2603830: mov    eax,DWORD PTR [rdi+0x8]
    0x2603833: ret
    */
    throw "TODO: reconstruct 0x2603830";
}
// XP2 pending 0x2603840
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>::GetTypeName() const {
    /* XP2 assembly
    0x2603840: lea    rax,[rip+0x89fbde]        # 2ea3425 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdcf5>
    0x2603847: ret
    */
    throw "TODO: reconstruct 0x2603840";
}
// XP2 pending 0x2603850
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2603850: ret
    */
    throw "TODO: reconstruct 0x2603850";
}
// XP2 pending 0x2603860
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2603860: mov    al,0x1
    0x2603862: ret
    */
    throw "TODO: reconstruct 0x2603860";
}
// XP2 pending 0x2603870
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2603870: push   r15
    0x2603872: push   r14
    0x2603874: push   rbx
    0x2603875: sub    rsp,0x20
    0x2603879: mov    r14,rdx
    0x260387c: mov    rbx,rdi
    0x260387f: lea    r15,[rsp+0x8]
    0x2603884: mov    rdi,r15
    0x2603887: call   1e06410 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerScienceVP>::Allocator()@plt>
    0x260388c: lea    rdi,[rsp+0x10]
    0x2603891: mov    rsi,r15
    0x2603894: call   1e75430 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerScienceVP> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerScienceVP>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerScienceVP>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerScienceVP> const&)@plt>
    0x2603899: mov    rdi,QWORD PTR [rsp+0x10]
    0x260389e: test   rdi,rdi
    0x26038a1: je     26038c6
    0x26038a3: mov    rsi,r14
    0x26038a6: call   1f645e0 <GameEffects::Effects::AdjustPlayerScienceVP::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26038ab: mov    rax,QWORD PTR [rsp+0x10]
    0x26038b0: mov    QWORD PTR [rbx],rax
    0x26038b3: mov    rax,QWORD PTR [rsp+0x18]
    0x26038b8: mov    QWORD PTR [rbx+0x8],rax
    0x26038bc: xorps  xmm0,xmm0
    0x26038bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26038c4: jmp    26038cc
    0x26038c6: xorps  xmm0,xmm0
    0x26038c9: movups XMMWORD PTR [rbx],xmm0
    0x26038cc: lea    rdi,[rsp+0x10]
    0x26038d1: call   1eb27d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerScienceVP>::~shared_ptr()@plt>
    0x26038d6: lea    rdi,[rsp+0x8]
    0x26038db: call   1f3ce20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerScienceVP>::~Allocator()@plt>
    0x26038e0: mov    rax,rbx
    0x26038e3: add    rsp,0x20
    0x26038e7: pop    rbx
    0x26038e8: pop    r14
    0x26038ea: pop    r15
    0x26038ec: ret
    0x26038ed: mov    rbx,rax
    0x26038f0: lea    rdi,[rsp+0x10]
    0x26038f5: call   1eb27d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerScienceVP>::~shared_ptr()@plt>
    0x26038fa: jmp    26038ff
    0x26038fc: mov    rbx,rax
    0x26038ff: lea    rdi,[rsp+0x8]
    0x2603904: call   1f3ce20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerScienceVP>::~Allocator()@plt>
    0x2603909: mov    rdi,rbx
    0x260390c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2603870";
}
// XP2 pending 0x2603920
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2603920: xor    eax,eax
    0x2603922: cmp    QWORD PTR [rsi],0x0
    0x2603926: sete   al
    0x2603929: lea    eax,[rax+rax*4]
    0x260392c: ret
    */
    throw "TODO: reconstruct 0x2603920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>
// XP2 pending 0x2603c90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::EffectFactory() {
    /* XP2 assembly
    0x2603c90: push   r14
    0x2603c92: push   rbx
    0x2603c93: push   rax
    0x2603c94: mov    rbx,rdi
    0x2603c97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2603c9c: mov    rax,QWORD PTR [rip+0x150aa1d]        # 3b0e6c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>+0x6c908>
    0x2603ca3: add    rax,0x10
    0x2603ca7: mov    QWORD PTR [rbx],rax
    0x2603caa: lea    rdi,[rip+0x80ee5c]        # 2e12b0d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x105d>
    0x2603cb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2603cb6: mov    DWORD PTR [rbx+0x8],eax
    0x2603cb9: add    rsp,0x8
    0x2603cbd: pop    rbx
    0x2603cbe: pop    r14
    0x2603cc0: ret
    0x2603cc1: mov    r14,rax
    0x2603cc4: mov    rdi,rbx
    0x2603cc7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2603ccc: mov    rdi,r14
    0x2603ccf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2603c90";
}
// XP2 pending 0x2603db0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::~EffectFactory() {
    /* XP2 assembly
    0x2603db0: push   rbx
    0x2603db1: mov    rbx,rdi
    0x2603db4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2603db9: mov    rdi,rbx
    0x2603dbc: pop    rbx
    0x2603dbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2603db0";
}
// XP2 pending 0x2603dd0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::GetTypeId() const {
    /* XP2 assembly
    0x2603dd0: mov    eax,DWORD PTR [rdi+0x8]
    0x2603dd3: ret
    */
    throw "TODO: reconstruct 0x2603dd0";
}
// XP2 pending 0x2603de0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::GetTypeName() const {
    /* XP2 assembly
    0x2603de0: lea    rax,[rip+0x80ed26]        # 2e12b0d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x105d>
    0x2603de7: ret
    */
    throw "TODO: reconstruct 0x2603de0";
}
// XP2 pending 0x2603df0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2603df0: ret
    */
    throw "TODO: reconstruct 0x2603df0";
}
// XP2 pending 0x2603e00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2603e00: mov    al,0x1
    0x2603e02: ret
    */
    throw "TODO: reconstruct 0x2603e00";
}
// XP2 pending 0x2603e10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2603e10: push   r15
    0x2603e12: push   r14
    0x2603e14: push   rbx
    0x2603e15: sub    rsp,0x20
    0x2603e19: mov    r14,rdx
    0x2603e1c: mov    rbx,rdi
    0x2603e1f: lea    r15,[rsp+0x8]
    0x2603e24: mov    rdi,r15
    0x2603e27: call   1f4e980 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::Allocator()@plt>
    0x2603e2c: lea    rdi,[rsp+0x10]
    0x2603e31: mov    rsi,r15
    0x2603e34: call   1fa9030 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerScienceVPPerTurn> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerScienceVPPerTurn> const&)@plt>
    0x2603e39: mov    rdi,QWORD PTR [rsp+0x10]
    0x2603e3e: test   rdi,rdi
    0x2603e41: je     2603e66
    0x2603e43: mov    rsi,r14
    0x2603e46: call   1e20d80 <GameEffects::Effects::AdjustPlayerScienceVPPerTurn::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2603e4b: mov    rax,QWORD PTR [rsp+0x10]
    0x2603e50: mov    QWORD PTR [rbx],rax
    0x2603e53: mov    rax,QWORD PTR [rsp+0x18]
    0x2603e58: mov    QWORD PTR [rbx+0x8],rax
    0x2603e5c: xorps  xmm0,xmm0
    0x2603e5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2603e64: jmp    2603e6c
    0x2603e66: xorps  xmm0,xmm0
    0x2603e69: movups XMMWORD PTR [rbx],xmm0
    0x2603e6c: lea    rdi,[rsp+0x10]
    0x2603e71: call   1eedfb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::~shared_ptr()@plt>
    0x2603e76: lea    rdi,[rsp+0x8]
    0x2603e7b: call   1e12740 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::~Allocator()@plt>
    0x2603e80: mov    rax,rbx
    0x2603e83: add    rsp,0x20
    0x2603e87: pop    rbx
    0x2603e88: pop    r14
    0x2603e8a: pop    r15
    0x2603e8c: ret
    0x2603e8d: mov    rbx,rax
    0x2603e90: lea    rdi,[rsp+0x10]
    0x2603e95: call   1eedfb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::~shared_ptr()@plt>
    0x2603e9a: jmp    2603e9f
    0x2603e9c: mov    rbx,rax
    0x2603e9f: lea    rdi,[rsp+0x8]
    0x2603ea4: call   1e12740 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::~Allocator()@plt>
    0x2603ea9: mov    rdi,rbx
    0x2603eac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2603e10";
}
// XP2 pending 0x2603ec0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2603ec0: xor    eax,eax
    0x2603ec2: cmp    QWORD PTR [rsi],0x0
    0x2603ec6: sete   al
    0x2603ec9: lea    eax,[rax+rax*4]
    0x2603ecc: ret
    */
    throw "TODO: reconstruct 0x2603ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>
// XP2 pending 0x2604230
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::EffectFactory() {
    /* XP2 assembly
    0x2604230: push   r14
    0x2604232: push   rbx
    0x2604233: push   rax
    0x2604234: mov    rbx,rdi
    0x2604237: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260423c: mov    rax,QWORD PTR [rip+0x150af75]        # 3b0f1b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>+0x6d340>
    0x2604243: add    rax,0x10
    0x2604247: mov    QWORD PTR [rbx],rax
    0x260424a: lea    rdi,[rip+0x89f200]        # 2ea3451 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdd21>
    0x2604251: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2604256: mov    DWORD PTR [rbx+0x8],eax
    0x2604259: add    rsp,0x8
    0x260425d: pop    rbx
    0x260425e: pop    r14
    0x2604260: ret
    0x2604261: mov    r14,rax
    0x2604264: mov    rdi,rbx
    0x2604267: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260426c: mov    rdi,r14
    0x260426f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2604230";
}
// XP2 pending 0x2604350
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::~EffectFactory() {
    /* XP2 assembly
    0x2604350: push   rbx
    0x2604351: mov    rbx,rdi
    0x2604354: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2604359: mov    rdi,rbx
    0x260435c: pop    rbx
    0x260435d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2604350";
}
// XP2 pending 0x2604370
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::GetTypeId() const {
    /* XP2 assembly
    0x2604370: mov    eax,DWORD PTR [rdi+0x8]
    0x2604373: ret
    */
    throw "TODO: reconstruct 0x2604370";
}
// XP2 pending 0x2604380
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::GetTypeName() const {
    /* XP2 assembly
    0x2604380: lea    rax,[rip+0x89f0ca]        # 2ea3451 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdd21>
    0x2604387: ret
    */
    throw "TODO: reconstruct 0x2604380";
}
// XP2 pending 0x2604390
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2604390: ret
    */
    throw "TODO: reconstruct 0x2604390";
}
// XP2 pending 0x26043a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26043a0: mov    al,0x1
    0x26043a2: ret
    */
    throw "TODO: reconstruct 0x26043a0";
}
// XP2 pending 0x26043b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x26043b0: push   r15
    0x26043b2: push   r14
    0x26043b4: push   rbx
    0x26043b5: sub    rsp,0x20
    0x26043b9: mov    r14,rdx
    0x26043bc: mov    rbx,rdi
    0x26043bf: lea    r15,[rsp+0x8]
    0x26043c4: mov    rdi,r15
    0x26043c7: call   1f78870 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::Allocator()@plt>
    0x26043cc: lea    rdi,[rsp+0x10]
    0x26043d1: mov    rsi,r15
    0x26043d4: call   1f28f60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType> const&)@plt>
    0x26043d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x26043de: test   rdi,rdi
    0x26043e1: je     2604406
    0x26043e3: mov    rsi,r14
    0x26043e6: call   1ee52d0 <GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26043eb: mov    rax,QWORD PTR [rsp+0x10]
    0x26043f0: mov    QWORD PTR [rbx],rax
    0x26043f3: mov    rax,QWORD PTR [rsp+0x18]
    0x26043f8: mov    QWORD PTR [rbx+0x8],rax
    0x26043fc: xorps  xmm0,xmm0
    0x26043ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2604404: jmp    260440c
    0x2604406: xorps  xmm0,xmm0
    0x2604409: movups XMMWORD PTR [rbx],xmm0
    0x260440c: lea    rdi,[rsp+0x10]
    0x2604411: call   1f452b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::~shared_ptr()@plt>
    0x2604416: lea    rdi,[rsp+0x8]
    0x260441b: call   1e08f10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::~Allocator()@plt>
    0x2604420: mov    rax,rbx
    0x2604423: add    rsp,0x20
    0x2604427: pop    rbx
    0x2604428: pop    r14
    0x260442a: pop    r15
    0x260442c: ret
    0x260442d: mov    rbx,rax
    0x2604430: lea    rdi,[rsp+0x10]
    0x2604435: call   1f452b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::~shared_ptr()@plt>
    0x260443a: jmp    260443f
    0x260443c: mov    rbx,rax
    0x260443f: lea    rdi,[rsp+0x8]
    0x2604444: call   1e08f10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::~Allocator()@plt>
    0x2604449: mov    rdi,rbx
    0x260444c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26043b0";
}
// XP2 pending 0x2604460
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2604460: xor    eax,eax
    0x2604462: cmp    QWORD PTR [rsi],0x0
    0x2604466: sete   al
    0x2604469: lea    eax,[rax+rax*4]
    0x260446c: ret
    */
    throw "TODO: reconstruct 0x2604460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>
// XP2 pending 0x26047b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::EffectFactory() {
    /* XP2 assembly
    0x26047b0: push   r14
    0x26047b2: push   rbx
    0x26047b3: push   rax
    0x26047b4: mov    rbx,rdi
    0x26047b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26047bc: mov    rax,QWORD PTR [rip+0x1506395]        # 3b0ab58 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>+0x68c20>
    0x26047c3: add    rax,0x10
    0x26047c7: mov    QWORD PTR [rbx],rax
    0x26047ca: lea    rdi,[rip+0x89ecbe]        # 2ea348f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdd5f>
    0x26047d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26047d6: mov    DWORD PTR [rbx+0x8],eax
    0x26047d9: add    rsp,0x8
    0x26047dd: pop    rbx
    0x26047de: pop    r14
    0x26047e0: ret
    0x26047e1: mov    r14,rax
    0x26047e4: mov    rdi,rbx
    0x26047e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26047ec: mov    rdi,r14
    0x26047ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26047b0";
}
// XP2 pending 0x26048d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::~EffectFactory() {
    /* XP2 assembly
    0x26048d0: push   rbx
    0x26048d1: mov    rbx,rdi
    0x26048d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26048d9: mov    rdi,rbx
    0x26048dc: pop    rbx
    0x26048dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26048d0";
}
// XP2 pending 0x26048f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::GetTypeId() const {
    /* XP2 assembly
    0x26048f0: mov    eax,DWORD PTR [rdi+0x8]
    0x26048f3: ret
    */
    throw "TODO: reconstruct 0x26048f0";
}
// XP2 pending 0x2604900
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::GetTypeName() const {
    /* XP2 assembly
    0x2604900: lea    rax,[rip+0x89eb88]        # 2ea348f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdd5f>
    0x2604907: ret
    */
    throw "TODO: reconstruct 0x2604900";
}
// XP2 pending 0x2604910
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2604910: ret
    */
    throw "TODO: reconstruct 0x2604910";
}
// XP2 pending 0x2604920
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2604920: mov    al,0x1
    0x2604922: ret
    */
    throw "TODO: reconstruct 0x2604920";
}
// XP2 pending 0x2604930
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2604930: push   r15
    0x2604932: push   r14
    0x2604934: push   rbx
    0x2604935: sub    rsp,0x20
    0x2604939: mov    r14,rdx
    0x260493c: mov    rbx,rdi
    0x260493f: lea    r15,[rsp+0x8]
    0x2604944: mov    rdi,r15
    0x2604947: call   1fad7a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::Allocator()@plt>
    0x260494c: lea    rdi,[rsp+0x10]
    0x2604951: mov    rsi,r15
    0x2604954: call   1f37650 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType> const&)@plt>
    0x2604959: mov    rdi,QWORD PTR [rsp+0x10]
    0x260495e: test   rdi,rdi
    0x2604961: je     2604986
    0x2604963: mov    rsi,r14
    0x2604966: call   1f75d60 <GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260496b: mov    rax,QWORD PTR [rsp+0x10]
    0x2604970: mov    QWORD PTR [rbx],rax
    0x2604973: mov    rax,QWORD PTR [rsp+0x18]
    0x2604978: mov    QWORD PTR [rbx+0x8],rax
    0x260497c: xorps  xmm0,xmm0
    0x260497f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2604984: jmp    260498c
    0x2604986: xorps  xmm0,xmm0
    0x2604989: movups XMMWORD PTR [rbx],xmm0
    0x260498c: lea    rdi,[rsp+0x10]
    0x2604991: call   1ef0f20 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::~shared_ptr()@plt>
    0x2604996: lea    rdi,[rsp+0x8]
    0x260499b: call   1f2b3d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::~Allocator()@plt>
    0x26049a0: mov    rax,rbx
    0x26049a3: add    rsp,0x20
    0x26049a7: pop    rbx
    0x26049a8: pop    r14
    0x26049aa: pop    r15
    0x26049ac: ret
    0x26049ad: mov    rbx,rax
    0x26049b0: lea    rdi,[rsp+0x10]
    0x26049b5: call   1ef0f20 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::~shared_ptr()@plt>
    0x26049ba: jmp    26049bf
    0x26049bc: mov    rbx,rax
    0x26049bf: lea    rdi,[rsp+0x8]
    0x26049c4: call   1f2b3d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::~Allocator()@plt>
    0x26049c9: mov    rdi,rbx
    0x26049cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2604930";
}
// XP2 pending 0x26049e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26049e0: xor    eax,eax
    0x26049e2: cmp    QWORD PTR [rsi],0x0
    0x26049e6: sete   al
    0x26049e9: lea    eax,[rax+rax*4]
    0x26049ec: ret
    */
    throw "TODO: reconstruct 0x26049e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>
// XP2 pending 0x2604d10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::EffectFactory() {
    /* XP2 assembly
    0x2604d10: push   r14
    0x2604d12: push   rbx
    0x2604d13: push   rax
    0x2604d14: mov    rbx,rdi
    0x2604d17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2604d1c: mov    rax,QWORD PTR [rip+0x150731d]        # 3b0c040 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>+0x6a048>
    0x2604d23: add    rax,0x10
    0x2604d27: mov    QWORD PTR [rbx],rax
    0x2604d2a: lea    rdi,[rip+0x89e798]        # 2ea34c9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdd99>
    0x2604d31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2604d36: mov    DWORD PTR [rbx+0x8],eax
    0x2604d39: add    rsp,0x8
    0x2604d3d: pop    rbx
    0x2604d3e: pop    r14
    0x2604d40: ret
    0x2604d41: mov    r14,rax
    0x2604d44: mov    rdi,rbx
    0x2604d47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2604d4c: mov    rdi,r14
    0x2604d4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2604d10";
}
// XP2 pending 0x2604e30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2604e30: push   rbx
    0x2604e31: mov    rbx,rdi
    0x2604e34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2604e39: mov    rdi,rbx
    0x2604e3c: pop    rbx
    0x2604e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2604e30";
}
// XP2 pending 0x2604e50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2604e50: mov    eax,DWORD PTR [rdi+0x8]
    0x2604e53: ret
    */
    throw "TODO: reconstruct 0x2604e50";
}
// XP2 pending 0x2604e60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2604e60: lea    rax,[rip+0x89e662]        # 2ea34c9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdd99>
    0x2604e67: ret
    */
    throw "TODO: reconstruct 0x2604e60";
}
// XP2 pending 0x2604e70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2604e70: ret
    */
    throw "TODO: reconstruct 0x2604e70";
}
// XP2 pending 0x2604e80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2604e80: mov    al,0x1
    0x2604e82: ret
    */
    throw "TODO: reconstruct 0x2604e80";
}
// XP2 pending 0x2604e90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2604e90: push   r15
    0x2604e92: push   r14
    0x2604e94: push   rbx
    0x2604e95: sub    rsp,0x20
    0x2604e99: mov    r14,rdx
    0x2604e9c: mov    rbx,rdi
    0x2604e9f: lea    r15,[rsp+0x8]
    0x2604ea4: mov    rdi,r15
    0x2604ea7: call   1eab0a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::Allocator()@plt>
    0x2604eac: lea    rdi,[rsp+0x10]
    0x2604eb1: mov    rsi,r15
    0x2604eb4: call   1e8b760 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier> const&)@plt>
    0x2604eb9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2604ebe: test   rdi,rdi
    0x2604ec1: je     2604ee6
    0x2604ec3: mov    rsi,r14
    0x2604ec6: call   1e04d40 <GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2604ecb: mov    rax,QWORD PTR [rsp+0x10]
    0x2604ed0: mov    QWORD PTR [rbx],rax
    0x2604ed3: mov    rax,QWORD PTR [rsp+0x18]
    0x2604ed8: mov    QWORD PTR [rbx+0x8],rax
    0x2604edc: xorps  xmm0,xmm0
    0x2604edf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2604ee4: jmp    2604eec
    0x2604ee6: xorps  xmm0,xmm0
    0x2604ee9: movups XMMWORD PTR [rbx],xmm0
    0x2604eec: lea    rdi,[rsp+0x10]
    0x2604ef1: call   1e96ce0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::~shared_ptr()@plt>
    0x2604ef6: lea    rdi,[rsp+0x8]
    0x2604efb: call   1ef66a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::~Allocator()@plt>
    0x2604f00: mov    rax,rbx
    0x2604f03: add    rsp,0x20
    0x2604f07: pop    rbx
    0x2604f08: pop    r14
    0x2604f0a: pop    r15
    0x2604f0c: ret
    0x2604f0d: mov    rbx,rax
    0x2604f10: lea    rdi,[rsp+0x10]
    0x2604f15: call   1e96ce0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::~shared_ptr()@plt>
    0x2604f1a: jmp    2604f1f
    0x2604f1c: mov    rbx,rax
    0x2604f1f: lea    rdi,[rsp+0x8]
    0x2604f24: call   1ef66a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::~Allocator()@plt>
    0x2604f29: mov    rdi,rbx
    0x2604f2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2604e90";
}
// XP2 pending 0x2604f40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2604f40: xor    eax,eax
    0x2604f42: cmp    QWORD PTR [rsi],0x0
    0x2604f46: sete   al
    0x2604f49: lea    eax,[rax+rax*4]
    0x2604f4c: ret
    */
    throw "TODO: reconstruct 0x2604f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>
// XP2 pending 0x249c040
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>::EffectFactory() {
    /* XP2 assembly
    0x249c040: push   r14
    0x249c042: push   rbx
    0x249c043: push   rax
    0x249c044: mov    rbx,rdi
    0x249c047: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249c04c: mov    rax,QWORD PTR [rip+0x1684f9d]        # 3b20ff0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>+0xa6808>
    0x249c053: add    rax,0x10
    0x249c057: mov    QWORD PTR [rbx],rax
    0x249c05a: lea    rdi,[rip+0x976ae1]        # 2e12b42 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1092>
    0x249c061: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249c066: mov    DWORD PTR [rbx+0x8],eax
    0x249c069: add    rsp,0x8
    0x249c06d: pop    rbx
    0x249c06e: pop    r14
    0x249c070: ret
    0x249c071: mov    r14,rax
    0x249c074: mov    rdi,rbx
    0x249c077: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249c07c: mov    rdi,r14
    0x249c07f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249c040";
}
// XP2 pending 0x249c160
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>::~EffectFactory() {
    /* XP2 assembly
    0x249c160: push   rbx
    0x249c161: mov    rbx,rdi
    0x249c164: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249c169: mov    rdi,rbx
    0x249c16c: pop    rbx
    0x249c16d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249c160";
}
// XP2 pending 0x249c180
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>::GetTypeId() const {
    /* XP2 assembly
    0x249c180: mov    eax,DWORD PTR [rdi+0x8]
    0x249c183: ret
    */
    throw "TODO: reconstruct 0x249c180";
}
// XP2 pending 0x249c190
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>::GetTypeName() const {
    /* XP2 assembly
    0x249c190: lea    rax,[rip+0x9769ab]        # 2e12b42 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1092>
    0x249c197: ret
    */
    throw "TODO: reconstruct 0x249c190";
}
// XP2 pending 0x249c1a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249c1a0: ret
    */
    throw "TODO: reconstruct 0x249c1a0";
}
// XP2 pending 0x249c1b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249c1b0: mov    al,0x1
    0x249c1b2: ret
    */
    throw "TODO: reconstruct 0x249c1b0";
}
// XP2 pending 0x249c1c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249c1c0: push   r15
    0x249c1c2: push   r14
    0x249c1c4: push   rbx
    0x249c1c5: sub    rsp,0x20
    0x249c1c9: mov    r14,rdx
    0x249c1cc: mov    rbx,rdi
    0x249c1cf: lea    r15,[rsp+0x8]
    0x249c1d4: mov    rdi,r15
    0x249c1d7: call   1f35930 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSpyBonus>::Allocator()@plt>
    0x249c1dc: lea    rdi,[rsp+0x10]
    0x249c1e1: mov    rsi,r15
    0x249c1e4: call   1e58b50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSpyBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSpyBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSpyBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSpyBonus> const&)@plt>
    0x249c1e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x249c1ee: test   rdi,rdi
    0x249c1f1: je     249c216
    0x249c1f3: mov    rsi,r14
    0x249c1f6: call   1e14ec0 <GameEffects::Effects::AdjustPlayerSpyBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249c1fb: mov    rax,QWORD PTR [rsp+0x10]
    0x249c200: mov    QWORD PTR [rbx],rax
    0x249c203: mov    rax,QWORD PTR [rsp+0x18]
    0x249c208: mov    QWORD PTR [rbx+0x8],rax
    0x249c20c: xorps  xmm0,xmm0
    0x249c20f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249c214: jmp    249c21c
    0x249c216: xorps  xmm0,xmm0
    0x249c219: movups XMMWORD PTR [rbx],xmm0
    0x249c21c: lea    rdi,[rsp+0x10]
    0x249c221: call   1f709f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSpyBonus>::~shared_ptr()@plt>
    0x249c226: lea    rdi,[rsp+0x8]
    0x249c22b: call   1e0d7a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSpyBonus>::~Allocator()@plt>
    0x249c230: mov    rax,rbx
    0x249c233: add    rsp,0x20
    0x249c237: pop    rbx
    0x249c238: pop    r14
    0x249c23a: pop    r15
    0x249c23c: ret
    0x249c23d: mov    rbx,rax
    0x249c240: lea    rdi,[rsp+0x10]
    0x249c245: call   1f709f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSpyBonus>::~shared_ptr()@plt>
    0x249c24a: jmp    249c24f
    0x249c24c: mov    rbx,rax
    0x249c24f: lea    rdi,[rsp+0x8]
    0x249c254: call   1e0d7a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSpyBonus>::~Allocator()@plt>
    0x249c259: mov    rdi,rbx
    0x249c25c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249c1c0";
}
// XP2 pending 0x249c270
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249c270: xor    eax,eax
    0x249c272: cmp    QWORD PTR [rsi],0x0
    0x249c276: sete   al
    0x249c279: lea    eax,[rax+rax*4]
    0x249c27c: ret
    */
    throw "TODO: reconstruct 0x249c270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>
// XP2 pending 0x249c5a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>::EffectFactory() {
    /* XP2 assembly
    0x249c5a0: push   r14
    0x249c5a2: push   rbx
    0x249c5a3: push   rax
    0x249c5a4: mov    rbx,rdi
    0x249c5a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249c5ac: mov    rax,QWORD PTR [rip+0x166e42d]        # 3b0a9e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>+0x90138>
    0x249c5b3: add    rax,0x10
    0x249c5b7: mov    QWORD PTR [rbx],rax
    0x249c5ba: lea    rdi,[rip+0x9765a0]        # 2e12b61 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10b1>
    0x249c5c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249c5c6: mov    DWORD PTR [rbx+0x8],eax
    0x249c5c9: add    rsp,0x8
    0x249c5cd: pop    rbx
    0x249c5ce: pop    r14
    0x249c5d0: ret
    0x249c5d1: mov    r14,rax
    0x249c5d4: mov    rdi,rbx
    0x249c5d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249c5dc: mov    rdi,r14
    0x249c5df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249c5a0";
}
// XP2 pending 0x249c6c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>::~EffectFactory() {
    /* XP2 assembly
    0x249c6c0: push   rbx
    0x249c6c1: mov    rbx,rdi
    0x249c6c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249c6c9: mov    rdi,rbx
    0x249c6cc: pop    rbx
    0x249c6cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249c6c0";
}
// XP2 pending 0x249c6e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>::GetTypeId() const {
    /* XP2 assembly
    0x249c6e0: mov    eax,DWORD PTR [rdi+0x8]
    0x249c6e3: ret
    */
    throw "TODO: reconstruct 0x249c6e0";
}
// XP2 pending 0x249c6f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>::GetTypeName() const {
    /* XP2 assembly
    0x249c6f0: lea    rax,[rip+0x97646a]        # 2e12b61 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10b1>
    0x249c6f7: ret
    */
    throw "TODO: reconstruct 0x249c6f0";
}
// XP2 pending 0x249c700
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249c700: ret
    */
    throw "TODO: reconstruct 0x249c700";
}
// XP2 pending 0x249c710
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249c710: mov    al,0x1
    0x249c712: ret
    */
    throw "TODO: reconstruct 0x249c710";
}
// XP2 pending 0x249c720
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249c720: push   r15
    0x249c722: push   r14
    0x249c724: push   rbx
    0x249c725: sub    rsp,0x20
    0x249c729: mov    r14,rdx
    0x249c72c: mov    rbx,rdi
    0x249c72f: lea    r15,[rsp+0x8]
    0x249c734: mov    rdi,r15
    0x249c737: call   1ea1d30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerStealTechBoosts>::Allocator()@plt>
    0x249c73c: lea    rdi,[rsp+0x10]
    0x249c741: mov    rsi,r15
    0x249c744: call   1e88350 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerStealTechBoosts> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerStealTechBoosts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerStealTechBoosts>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerStealTechBoosts> const&)@plt>
    0x249c749: mov    rdi,QWORD PTR [rsp+0x10]
    0x249c74e: test   rdi,rdi
    0x249c751: je     249c776
    0x249c753: mov    rsi,r14
    0x249c756: call   1e8a300 <GameEffects::Effects::AdjustPlayerStealTechBoosts::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249c75b: mov    rax,QWORD PTR [rsp+0x10]
    0x249c760: mov    QWORD PTR [rbx],rax
    0x249c763: mov    rax,QWORD PTR [rsp+0x18]
    0x249c768: mov    QWORD PTR [rbx+0x8],rax
    0x249c76c: xorps  xmm0,xmm0
    0x249c76f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249c774: jmp    249c77c
    0x249c776: xorps  xmm0,xmm0
    0x249c779: movups XMMWORD PTR [rbx],xmm0
    0x249c77c: lea    rdi,[rsp+0x10]
    0x249c781: call   1f8ca70 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerStealTechBoosts>::~shared_ptr()@plt>
    0x249c786: lea    rdi,[rsp+0x8]
    0x249c78b: call   1f94c40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerStealTechBoosts>::~Allocator()@plt>
    0x249c790: mov    rax,rbx
    0x249c793: add    rsp,0x20
    0x249c797: pop    rbx
    0x249c798: pop    r14
    0x249c79a: pop    r15
    0x249c79c: ret
    0x249c79d: mov    rbx,rax
    0x249c7a0: lea    rdi,[rsp+0x10]
    0x249c7a5: call   1f8ca70 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerStealTechBoosts>::~shared_ptr()@plt>
    0x249c7aa: jmp    249c7af
    0x249c7ac: mov    rbx,rax
    0x249c7af: lea    rdi,[rsp+0x8]
    0x249c7b4: call   1f94c40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerStealTechBoosts>::~Allocator()@plt>
    0x249c7b9: mov    rdi,rbx
    0x249c7bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249c720";
}
// XP2 pending 0x249c7d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249c7d0: xor    eax,eax
    0x249c7d2: cmp    QWORD PTR [rsi],0x0
    0x249c7d6: sete   al
    0x249c7d9: lea    eax,[rax+rax*4]
    0x249c7dc: ret
    */
    throw "TODO: reconstruct 0x249c7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>
// XP2 pending 0x249cb00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>::EffectFactory() {
    /* XP2 assembly
    0x249cb00: push   r14
    0x249cb02: push   rbx
    0x249cb03: push   rax
    0x249cb04: mov    rbx,rdi
    0x249cb07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249cb0c: mov    rax,QWORD PTR [rip+0x166a62d]        # 3b07140 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>+0x8c7d8>
    0x249cb13: add    rax,0x10
    0x249cb17: mov    QWORD PTR [rbx],rax
    0x249cb1a: lea    rdi,[rip+0x976067]        # 2e12b88 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10d8>
    0x249cb21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249cb26: mov    DWORD PTR [rbx+0x8],eax
    0x249cb29: add    rsp,0x8
    0x249cb2d: pop    rbx
    0x249cb2e: pop    r14
    0x249cb30: ret
    0x249cb31: mov    r14,rax
    0x249cb34: mov    rdi,rbx
    0x249cb37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249cb3c: mov    rdi,r14
    0x249cb3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249cb00";
}
// XP2 pending 0x249cc20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>::~EffectFactory() {
    /* XP2 assembly
    0x249cc20: push   rbx
    0x249cc21: mov    rbx,rdi
    0x249cc24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249cc29: mov    rdi,rbx
    0x249cc2c: pop    rbx
    0x249cc2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249cc20";
}
// XP2 pending 0x249cc40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>::GetTypeId() const {
    /* XP2 assembly
    0x249cc40: mov    eax,DWORD PTR [rdi+0x8]
    0x249cc43: ret
    */
    throw "TODO: reconstruct 0x249cc40";
}
// XP2 pending 0x249cc50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>::GetTypeName() const {
    /* XP2 assembly
    0x249cc50: lea    rax,[rip+0x975f31]        # 2e12b88 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10d8>
    0x249cc57: ret
    */
    throw "TODO: reconstruct 0x249cc50";
}
// XP2 pending 0x249cc60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249cc60: ret
    */
    throw "TODO: reconstruct 0x249cc60";
}
// XP2 pending 0x249cc70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249cc70: mov    al,0x1
    0x249cc72: ret
    */
    throw "TODO: reconstruct 0x249cc70";
}
// XP2 pending 0x249cc80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249cc80: push   r15
    0x249cc82: push   r14
    0x249cc84: push   rbx
    0x249cc85: sub    rsp,0x20
    0x249cc89: mov    r14,rdx
    0x249cc8c: mov    rbx,rdi
    0x249cc8f: lea    r15,[rsp+0x8]
    0x249cc94: mov    rdi,r15
    0x249cc97: call   1e5ab40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerStrengthModifier>::Allocator()@plt>
    0x249cc9c: lea    rdi,[rsp+0x10]
    0x249cca1: mov    rsi,r15
    0x249cca4: call   1ecb3b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerStrengthModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerStrengthModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerStrengthModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerStrengthModifier> const&)@plt>
    0x249cca9: mov    rdi,QWORD PTR [rsp+0x10]
    0x249ccae: test   rdi,rdi
    0x249ccb1: je     249ccd6
    0x249ccb3: mov    rsi,r14
    0x249ccb6: call   1fb7950 <GameEffects::Effects::AdjustPlayerStrengthModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249ccbb: mov    rax,QWORD PTR [rsp+0x10]
    0x249ccc0: mov    QWORD PTR [rbx],rax
    0x249ccc3: mov    rax,QWORD PTR [rsp+0x18]
    0x249ccc8: mov    QWORD PTR [rbx+0x8],rax
    0x249cccc: xorps  xmm0,xmm0
    0x249cccf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249ccd4: jmp    249ccdc
    0x249ccd6: xorps  xmm0,xmm0
    0x249ccd9: movups XMMWORD PTR [rbx],xmm0
    0x249ccdc: lea    rdi,[rsp+0x10]
    0x249cce1: call   1e12d60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerStrengthModifier>::~shared_ptr()@plt>
    0x249cce6: lea    rdi,[rsp+0x8]
    0x249cceb: call   1fa1200 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerStrengthModifier>::~Allocator()@plt>
    0x249ccf0: mov    rax,rbx
    0x249ccf3: add    rsp,0x20
    0x249ccf7: pop    rbx
    0x249ccf8: pop    r14
    0x249ccfa: pop    r15
    0x249ccfc: ret
    0x249ccfd: mov    rbx,rax
    0x249cd00: lea    rdi,[rsp+0x10]
    0x249cd05: call   1e12d60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerStrengthModifier>::~shared_ptr()@plt>
    0x249cd0a: jmp    249cd0f
    0x249cd0c: mov    rbx,rax
    0x249cd0f: lea    rdi,[rsp+0x8]
    0x249cd14: call   1fa1200 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerStrengthModifier>::~Allocator()@plt>
    0x249cd19: mov    rdi,rbx
    0x249cd1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249cc80";
}
// XP2 pending 0x249cd30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249cd30: xor    eax,eax
    0x249cd32: cmp    QWORD PTR [rsi],0x0
    0x249cd36: sete   al
    0x249cd39: lea    eax,[rax+rax*4]
    0x249cd3c: ret
    */
    throw "TODO: reconstruct 0x249cd30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>
// XP2 pending 0x2605270
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::EffectFactory() {
    /* XP2 assembly
    0x2605270: push   r14
    0x2605272: push   rbx
    0x2605273: push   rax
    0x2605274: mov    rbx,rdi
    0x2605277: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260527c: mov    rax,QWORD PTR [rip+0x15124fd]        # 3b17780 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>+0x756c8>
    0x2605283: add    rax,0x10
    0x2605287: mov    QWORD PTR [rbx],rax
    0x260528a: lea    rdi,[rip+0x89e266]        # 2ea34f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xddc7>
    0x2605291: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2605296: mov    DWORD PTR [rbx+0x8],eax
    0x2605299: add    rsp,0x8
    0x260529d: pop    rbx
    0x260529e: pop    r14
    0x26052a0: ret
    0x26052a1: mov    r14,rax
    0x26052a4: mov    rdi,rbx
    0x26052a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26052ac: mov    rdi,r14
    0x26052af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2605270";
}
// XP2 pending 0x2605390
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::~EffectFactory() {
    /* XP2 assembly
    0x2605390: push   rbx
    0x2605391: mov    rbx,rdi
    0x2605394: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2605399: mov    rdi,rbx
    0x260539c: pop    rbx
    0x260539d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2605390";
}
// XP2 pending 0x26053b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::GetTypeId() const {
    /* XP2 assembly
    0x26053b0: mov    eax,DWORD PTR [rdi+0x8]
    0x26053b3: ret
    */
    throw "TODO: reconstruct 0x26053b0";
}
// XP2 pending 0x26053c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::GetTypeName() const {
    /* XP2 assembly
    0x26053c0: lea    rax,[rip+0x89e130]        # 2ea34f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xddc7>
    0x26053c7: ret
    */
    throw "TODO: reconstruct 0x26053c0";
}
// XP2 pending 0x26053d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x26053d0: ret
    */
    throw "TODO: reconstruct 0x26053d0";
}
// XP2 pending 0x26053e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26053e0: mov    al,0x1
    0x26053e2: ret
    */
    throw "TODO: reconstruct 0x26053e0";
}
// XP2 pending 0x26053f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x26053f0: push   r14
    0x26053f2: push   rbx
    0x26053f3: sub    rsp,0x28
    0x26053f7: mov    rbx,rdi
    0x26053fa: lea    r14,[rsp+0x8]
    0x26053ff: mov    rdi,r14
    0x2605402: call   1f0ae10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::Allocator()@plt>
    0x2605407: lea    rdi,[rsp+0x10]
    0x260540c: mov    rsi,r14
    0x260540f: call   1ec9c40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled> const&)@plt>
    0x2605414: cmp    QWORD PTR [rsp+0x10],0x0
    0x260541a: je     2605437
    0x260541c: mov    rax,QWORD PTR [rsp+0x10]
    0x2605421: mov    QWORD PTR [rbx],rax
    0x2605424: mov    rax,QWORD PTR [rsp+0x18]
    0x2605429: mov    QWORD PTR [rbx+0x8],rax
    0x260542d: xorps  xmm0,xmm0
    0x2605430: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2605435: jmp    260543d
    0x2605437: xorps  xmm0,xmm0
    0x260543a: movups XMMWORD PTR [rbx],xmm0
    0x260543d: lea    rdi,[rsp+0x10]
    0x2605442: call   1e1c4c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::~shared_ptr()@plt>
    0x2605447: lea    rdi,[rsp+0x8]
    0x260544c: call   1f9b5b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::~Allocator()@plt>
    0x2605451: mov    rax,rbx
    0x2605454: add    rsp,0x28
    0x2605458: pop    rbx
    0x2605459: pop    r14
    0x260545b: ret
    0x260545c: mov    rbx,rax
    0x260545f: lea    rdi,[rsp+0x8]
    0x2605464: call   1f9b5b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::~Allocator()@plt>
    0x2605469: mov    rdi,rbx
    0x260546c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26053f0";
}
// XP2 pending 0x2605480
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2605480: xor    eax,eax
    0x2605482: cmp    QWORD PTR [rsi],0x0
    0x2605486: sete   al
    0x2605489: lea    eax,[rax+rax*4]
    0x260548c: ret
    */
    throw "TODO: reconstruct 0x2605480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>
// XP2 pending 0x26057b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::EffectFactory() {
    /* XP2 assembly
    0x26057b0: push   r14
    0x26057b2: push   rbx
    0x26057b3: push   rax
    0x26057b4: mov    rbx,rdi
    0x26057b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26057bc: mov    rax,QWORD PTR [rip+0x151c59d]        # 3b21d60 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>+0x7fbe8>
    0x26057c3: add    rax,0x10
    0x26057c7: mov    QWORD PTR [rbx],rax
    0x26057ca: lea    rdi,[rip+0x89dd53]        # 2ea3524 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xddf4>
    0x26057d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26057d6: mov    DWORD PTR [rbx+0x8],eax
    0x26057d9: add    rsp,0x8
    0x26057dd: pop    rbx
    0x26057de: pop    r14
    0x26057e0: ret
    0x26057e1: mov    r14,rax
    0x26057e4: mov    rdi,rbx
    0x26057e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26057ec: mov    rdi,r14
    0x26057ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26057b0";
}
// XP2 pending 0x26058d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::~EffectFactory() {
    /* XP2 assembly
    0x26058d0: push   rbx
    0x26058d1: mov    rbx,rdi
    0x26058d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26058d9: mov    rdi,rbx
    0x26058dc: pop    rbx
    0x26058dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26058d0";
}
// XP2 pending 0x26058f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::GetTypeId() const {
    /* XP2 assembly
    0x26058f0: mov    eax,DWORD PTR [rdi+0x8]
    0x26058f3: ret
    */
    throw "TODO: reconstruct 0x26058f0";
}
// XP2 pending 0x2605900
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::GetTypeName() const {
    /* XP2 assembly
    0x2605900: lea    rax,[rip+0x89dc1d]        # 2ea3524 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xddf4>
    0x2605907: ret
    */
    throw "TODO: reconstruct 0x2605900";
}
// XP2 pending 0x2605910
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2605910: ret
    */
    throw "TODO: reconstruct 0x2605910";
}
// XP2 pending 0x2605920
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2605920: mov    al,0x1
    0x2605922: ret
    */
    throw "TODO: reconstruct 0x2605920";
}
// XP2 pending 0x2605930
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2605930: push   r15
    0x2605932: push   r14
    0x2605934: push   rbx
    0x2605935: sub    rsp,0x20
    0x2605939: mov    r14,rdx
    0x260593c: mov    rbx,rdi
    0x260593f: lea    r15,[rsp+0x8]
    0x2605944: mov    rdi,r15
    0x2605947: call   1e37520 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::Allocator()@plt>
    0x260594c: lea    rdi,[rsp+0x10]
    0x2605951: mov    rsi,r15
    0x2605954: call   1e4dd20 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType> const&)@plt>
    0x2605959: mov    rdi,QWORD PTR [rsp+0x10]
    0x260595e: test   rdi,rdi
    0x2605961: je     2605986
    0x2605963: mov    rsi,r14
    0x2605966: call   1f3acc0 <GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260596b: mov    rax,QWORD PTR [rsp+0x10]
    0x2605970: mov    QWORD PTR [rbx],rax
    0x2605973: mov    rax,QWORD PTR [rsp+0x18]
    0x2605978: mov    QWORD PTR [rbx+0x8],rax
    0x260597c: xorps  xmm0,xmm0
    0x260597f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2605984: jmp    260598c
    0x2605986: xorps  xmm0,xmm0
    0x2605989: movups XMMWORD PTR [rbx],xmm0
    0x260598c: lea    rdi,[rsp+0x10]
    0x2605991: call   1e96720 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::~shared_ptr()@plt>
    0x2605996: lea    rdi,[rsp+0x8]
    0x260599b: call   1f37cc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::~Allocator()@plt>
    0x26059a0: mov    rax,rbx
    0x26059a3: add    rsp,0x20
    0x26059a7: pop    rbx
    0x26059a8: pop    r14
    0x26059aa: pop    r15
    0x26059ac: ret
    0x26059ad: mov    rbx,rax
    0x26059b0: lea    rdi,[rsp+0x10]
    0x26059b5: call   1e96720 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::~shared_ptr()@plt>
    0x26059ba: jmp    26059bf
    0x26059bc: mov    rbx,rax
    0x26059bf: lea    rdi,[rsp+0x8]
    0x26059c4: call   1f37cc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::~Allocator()@plt>
    0x26059c9: mov    rdi,rbx
    0x26059cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2605930";
}
// XP2 pending 0x26059e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26059e0: xor    eax,eax
    0x26059e2: cmp    QWORD PTR [rsi],0x0
    0x26059e6: sete   al
    0x26059e9: lea    eax,[rax+rax*4]
    0x26059ec: ret
    */
    throw "TODO: reconstruct 0x26059e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>
// XP2 pending 0x2605d10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::EffectFactory() {
    /* XP2 assembly
    0x2605d10: push   r14
    0x2605d12: push   rbx
    0x2605d13: push   rax
    0x2605d14: mov    rbx,rdi
    0x2605d17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2605d1c: mov    rax,QWORD PTR [rip+0x1503855]        # 3b09578 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>+0x67340>
    0x2605d23: add    rax,0x10
    0x2605d27: mov    QWORD PTR [rbx],rax
    0x2605d2a: lea    rdi,[rip+0x80ceb1]        # 2e12be2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1132>
    0x2605d31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2605d36: mov    DWORD PTR [rbx+0x8],eax
    0x2605d39: add    rsp,0x8
    0x2605d3d: pop    rbx
    0x2605d3e: pop    r14
    0x2605d40: ret
    0x2605d41: mov    r14,rax
    0x2605d44: mov    rdi,rbx
    0x2605d47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2605d4c: mov    rdi,r14
    0x2605d4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2605d10";
}
// XP2 pending 0x2605e30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::~EffectFactory() {
    /* XP2 assembly
    0x2605e30: push   rbx
    0x2605e31: mov    rbx,rdi
    0x2605e34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2605e39: mov    rdi,rbx
    0x2605e3c: pop    rbx
    0x2605e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2605e30";
}
// XP2 pending 0x2605e50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::GetTypeId() const {
    /* XP2 assembly
    0x2605e50: mov    eax,DWORD PTR [rdi+0x8]
    0x2605e53: ret
    */
    throw "TODO: reconstruct 0x2605e50";
}
// XP2 pending 0x2605e60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::GetTypeName() const {
    /* XP2 assembly
    0x2605e60: lea    rax,[rip+0x80cd7b]        # 2e12be2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1132>
    0x2605e67: ret
    */
    throw "TODO: reconstruct 0x2605e60";
}
// XP2 pending 0x2605e70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2605e70: ret
    */
    throw "TODO: reconstruct 0x2605e70";
}
// XP2 pending 0x2605e80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2605e80: mov    al,0x1
    0x2605e82: ret
    */
    throw "TODO: reconstruct 0x2605e80";
}
// XP2 pending 0x2605e90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2605e90: push   r15
    0x2605e92: push   r14
    0x2605e94: push   rbx
    0x2605e95: sub    rsp,0x20
    0x2605e99: mov    r14,rdx
    0x2605e9c: mov    rbx,rdi
    0x2605e9f: lea    r15,[rsp+0x8]
    0x2605ea4: mov    rdi,r15
    0x2605ea7: call   1e5a8b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::Allocator()@plt>
    0x2605eac: lea    rdi,[rsp+0x10]
    0x2605eb1: mov    rsi,r15
    0x2605eb4: call   1f01690 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier> const&)@plt>
    0x2605eb9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2605ebe: test   rdi,rdi
    0x2605ec1: je     2605ee6
    0x2605ec3: mov    rsi,r14
    0x2605ec6: call   1f77170 <GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2605ecb: mov    rax,QWORD PTR [rsp+0x10]
    0x2605ed0: mov    QWORD PTR [rbx],rax
    0x2605ed3: mov    rax,QWORD PTR [rsp+0x18]
    0x2605ed8: mov    QWORD PTR [rbx+0x8],rax
    0x2605edc: xorps  xmm0,xmm0
    0x2605edf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2605ee4: jmp    2605eec
    0x2605ee6: xorps  xmm0,xmm0
    0x2605ee9: movups XMMWORD PTR [rbx],xmm0
    0x2605eec: lea    rdi,[rsp+0x10]
    0x2605ef1: call   1ed6a90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::~shared_ptr()@plt>
    0x2605ef6: lea    rdi,[rsp+0x8]
    0x2605efb: call   1f32070 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::~Allocator()@plt>
    0x2605f00: mov    rax,rbx
    0x2605f03: add    rsp,0x20
    0x2605f07: pop    rbx
    0x2605f08: pop    r14
    0x2605f0a: pop    r15
    0x2605f0c: ret
    0x2605f0d: mov    rbx,rax
    0x2605f10: lea    rdi,[rsp+0x10]
    0x2605f15: call   1ed6a90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::~shared_ptr()@plt>
    0x2605f1a: jmp    2605f1f
    0x2605f1c: mov    rbx,rax
    0x2605f1f: lea    rdi,[rsp+0x8]
    0x2605f24: call   1f32070 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::~Allocator()@plt>
    0x2605f29: mov    rdi,rbx
    0x2605f2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2605e90";
}
// XP2 pending 0x2605f40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2605f40: xor    eax,eax
    0x2605f42: cmp    QWORD PTR [rsi],0x0
    0x2605f46: sete   al
    0x2605f49: lea    eax,[rax+rax*4]
    0x2605f4c: ret
    */
    throw "TODO: reconstruct 0x2605f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>
// XP2 pending 0x249d0d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::EffectFactory() {
    /* XP2 assembly
    0x249d0d0: push   r14
    0x249d0d2: push   rbx
    0x249d0d3: push   rax
    0x249d0d4: mov    rbx,rdi
    0x249d0d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249d0dc: mov    rax,QWORD PTR [rip+0x167364d]        # 3b10730 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>+0x95d08>
    0x249d0e3: add    rax,0x10
    0x249d0e7: mov    QWORD PTR [rbx],rax
    0x249d0ea: lea    rdi,[rip+0x975abe]        # 2e12baf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10ff>
    0x249d0f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249d0f6: mov    DWORD PTR [rbx+0x8],eax
    0x249d0f9: add    rsp,0x8
    0x249d0fd: pop    rbx
    0x249d0fe: pop    r14
    0x249d100: ret
    0x249d101: mov    r14,rax
    0x249d104: mov    rdi,rbx
    0x249d107: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249d10c: mov    rdi,r14
    0x249d10f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249d0d0";
}
// XP2 pending 0x249d1f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::~EffectFactory() {
    /* XP2 assembly
    0x249d1f0: push   rbx
    0x249d1f1: mov    rbx,rdi
    0x249d1f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249d1f9: mov    rdi,rbx
    0x249d1fc: pop    rbx
    0x249d1fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249d1f0";
}
// XP2 pending 0x249d210
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::GetTypeId() const {
    /* XP2 assembly
    0x249d210: mov    eax,DWORD PTR [rdi+0x8]
    0x249d213: ret
    */
    throw "TODO: reconstruct 0x249d210";
}
// XP2 pending 0x249d220
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::GetTypeName() const {
    /* XP2 assembly
    0x249d220: lea    rax,[rip+0x975988]        # 2e12baf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10ff>
    0x249d227: ret
    */
    throw "TODO: reconstruct 0x249d220";
}
// XP2 pending 0x249d230
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249d230: ret
    */
    throw "TODO: reconstruct 0x249d230";
}
// XP2 pending 0x249d240
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249d240: mov    al,0x1
    0x249d242: ret
    */
    throw "TODO: reconstruct 0x249d240";
}
// XP2 pending 0x249d250
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249d250: push   r15
    0x249d252: push   r14
    0x249d254: push   rbx
    0x249d255: sub    rsp,0x20
    0x249d259: mov    r14,rdx
    0x249d25c: mov    rbx,rdi
    0x249d25f: lea    r15,[rsp+0x8]
    0x249d264: mov    rdi,r15
    0x249d267: call   1f64c40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::Allocator()@plt>
    0x249d26c: lea    rdi,[rsp+0x10]
    0x249d271: mov    rsi,r15
    0x249d274: call   1e0bd00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent> const&)@plt>
    0x249d279: mov    rdi,QWORD PTR [rsp+0x10]
    0x249d27e: test   rdi,rdi
    0x249d281: je     249d2a6
    0x249d283: mov    rsi,r14
    0x249d286: call   1e8f7c0 <GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249d28b: mov    rax,QWORD PTR [rsp+0x10]
    0x249d290: mov    QWORD PTR [rbx],rax
    0x249d293: mov    rax,QWORD PTR [rsp+0x18]
    0x249d298: mov    QWORD PTR [rbx+0x8],rax
    0x249d29c: xorps  xmm0,xmm0
    0x249d29f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249d2a4: jmp    249d2ac
    0x249d2a6: xorps  xmm0,xmm0
    0x249d2a9: movups XMMWORD PTR [rbx],xmm0
    0x249d2ac: lea    rdi,[rsp+0x10]
    0x249d2b1: call   1e65a30 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::~shared_ptr()@plt>
    0x249d2b6: lea    rdi,[rsp+0x8]
    0x249d2bb: call   1eb8380 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::~Allocator()@plt>
    0x249d2c0: mov    rax,rbx
    0x249d2c3: add    rsp,0x20
    0x249d2c7: pop    rbx
    0x249d2c8: pop    r14
    0x249d2ca: pop    r15
    0x249d2cc: ret
    0x249d2cd: mov    rbx,rax
    0x249d2d0: lea    rdi,[rsp+0x10]
    0x249d2d5: call   1e65a30 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::~shared_ptr()@plt>
    0x249d2da: jmp    249d2df
    0x249d2dc: mov    rbx,rax
    0x249d2df: lea    rdi,[rsp+0x8]
    0x249d2e4: call   1eb8380 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::~Allocator()@plt>
    0x249d2e9: mov    rdi,rbx
    0x249d2ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249d250";
}
// XP2 pending 0x249d300
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249d300: xor    eax,eax
    0x249d302: cmp    QWORD PTR [rsi],0x0
    0x249d306: sete   al
    0x249d309: lea    eax,[rax+rax*4]
    0x249d30c: ret
    */
    throw "TODO: reconstruct 0x249d300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>
// XP2 pending 0x2606270
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::EffectFactory() {
    /* XP2 assembly
    0x2606270: push   r14
    0x2606272: push   rbx
    0x2606273: push   rax
    0x2606274: mov    rbx,rdi
    0x2606277: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260627c: mov    rax,QWORD PTR [rip+0x1501a4d]        # 3b07cd0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>+0x659d8>
    0x2606283: add    rax,0x10
    0x2606287: mov    QWORD PTR [rbx],rax
    0x260628a: lea    rdi,[rip+0x89d2c5]        # 2ea3556 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xde26>
    0x2606291: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2606296: mov    DWORD PTR [rbx+0x8],eax
    0x2606299: add    rsp,0x8
    0x260629d: pop    rbx
    0x260629e: pop    r14
    0x26062a0: ret
    0x26062a1: mov    r14,rax
    0x26062a4: mov    rdi,rbx
    0x26062a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26062ac: mov    rdi,r14
    0x26062af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2606270";
}
// XP2 pending 0x2606390
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2606390: push   rbx
    0x2606391: mov    rbx,rdi
    0x2606394: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2606399: mov    rdi,rbx
    0x260639c: pop    rbx
    0x260639d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2606390";
}
// XP2 pending 0x26063b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::GetTypeId() const {
    /* XP2 assembly
    0x26063b0: mov    eax,DWORD PTR [rdi+0x8]
    0x26063b3: ret
    */
    throw "TODO: reconstruct 0x26063b0";
}
// XP2 pending 0x26063c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::GetTypeName() const {
    /* XP2 assembly
    0x26063c0: lea    rax,[rip+0x89d18f]        # 2ea3556 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xde26>
    0x26063c7: ret
    */
    throw "TODO: reconstruct 0x26063c0";
}
// XP2 pending 0x26063d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x26063d0: ret
    */
    throw "TODO: reconstruct 0x26063d0";
}
// XP2 pending 0x26063e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26063e0: mov    al,0x1
    0x26063e2: ret
    */
    throw "TODO: reconstruct 0x26063e0";
}
// XP2 pending 0x26063f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x26063f0: push   r15
    0x26063f2: push   r14
    0x26063f4: push   rbx
    0x26063f5: sub    rsp,0x20
    0x26063f9: mov    r14,rdx
    0x26063fc: mov    rbx,rdi
    0x26063ff: lea    r15,[rsp+0x8]
    0x2606404: mov    rdi,r15
    0x2606407: call   1e42e00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::Allocator()@plt>
    0x260640c: lea    rdi,[rsp+0x10]
    0x2606411: mov    rsi,r15
    0x2606414: call   1ec53e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier> const&)@plt>
    0x2606419: mov    rdi,QWORD PTR [rsp+0x10]
    0x260641e: test   rdi,rdi
    0x2606421: je     2606446
    0x2606423: mov    rsi,r14
    0x2606426: call   1e59950 <GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260642b: mov    rax,QWORD PTR [rsp+0x10]
    0x2606430: mov    QWORD PTR [rbx],rax
    0x2606433: mov    rax,QWORD PTR [rsp+0x18]
    0x2606438: mov    QWORD PTR [rbx+0x8],rax
    0x260643c: xorps  xmm0,xmm0
    0x260643f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2606444: jmp    260644c
    0x2606446: xorps  xmm0,xmm0
    0x2606449: movups XMMWORD PTR [rbx],xmm0
    0x260644c: lea    rdi,[rsp+0x10]
    0x2606451: call   1fa2a40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::~shared_ptr()@plt>
    0x2606456: lea    rdi,[rsp+0x8]
    0x260645b: call   1ea3b90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::~Allocator()@plt>
    0x2606460: mov    rax,rbx
    0x2606463: add    rsp,0x20
    0x2606467: pop    rbx
    0x2606468: pop    r14
    0x260646a: pop    r15
    0x260646c: ret
    0x260646d: mov    rbx,rax
    0x2606470: lea    rdi,[rsp+0x10]
    0x2606475: call   1fa2a40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::~shared_ptr()@plt>
    0x260647a: jmp    260647f
    0x260647c: mov    rbx,rax
    0x260647f: lea    rdi,[rsp+0x8]
    0x2606484: call   1ea3b90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::~Allocator()@plt>
    0x2606489: mov    rdi,rbx
    0x260648c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26063f0";
}
// XP2 pending 0x26064a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26064a0: xor    eax,eax
    0x26064a2: cmp    QWORD PTR [rsi],0x0
    0x26064a6: sete   al
    0x26064a9: lea    eax,[rax+rax*4]
    0x26064ac: ret
    */
    throw "TODO: reconstruct 0x26064a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>
// XP2 pending 0x249d630
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::EffectFactory() {
    /* XP2 assembly
    0x249d630: push   r14
    0x249d632: push   rbx
    0x249d633: push   rax
    0x249d634: mov    rbx,rdi
    0x249d637: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249d63c: mov    rax,QWORD PTR [rip+0x166b15d]        # 3b087a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>+0x8dcb8>
    0x249d643: add    rax,0x10
    0x249d647: mov    QWORD PTR [rbx],rax
    0x249d64a: lea    rdi,[rip+0x9fad42]        # 2e98393 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2c63>
    0x249d651: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249d656: mov    DWORD PTR [rbx+0x8],eax
    0x249d659: add    rsp,0x8
    0x249d65d: pop    rbx
    0x249d65e: pop    r14
    0x249d660: ret
    0x249d661: mov    r14,rax
    0x249d664: mov    rdi,rbx
    0x249d667: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249d66c: mov    rdi,r14
    0x249d66f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249d630";
}
// XP2 pending 0x249d750
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::~EffectFactory() {
    /* XP2 assembly
    0x249d750: push   rbx
    0x249d751: mov    rbx,rdi
    0x249d754: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249d759: mov    rdi,rbx
    0x249d75c: pop    rbx
    0x249d75d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249d750";
}
// XP2 pending 0x249d770
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::GetTypeId() const {
    /* XP2 assembly
    0x249d770: mov    eax,DWORD PTR [rdi+0x8]
    0x249d773: ret
    */
    throw "TODO: reconstruct 0x249d770";
}
// XP2 pending 0x249d780
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::GetTypeName() const {
    /* XP2 assembly
    0x249d780: lea    rax,[rip+0x9fac0c]        # 2e98393 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2c63>
    0x249d787: ret
    */
    throw "TODO: reconstruct 0x249d780";
}
// XP2 pending 0x249d790
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249d790: ret
    */
    throw "TODO: reconstruct 0x249d790";
}
// XP2 pending 0x249d7a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249d7a0: mov    al,0x1
    0x249d7a2: ret
    */
    throw "TODO: reconstruct 0x249d7a0";
}
// XP2 pending 0x249d7b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249d7b0: push   r15
    0x249d7b2: push   r14
    0x249d7b4: push   rbx
    0x249d7b5: sub    rsp,0x20
    0x249d7b9: mov    r14,rdx
    0x249d7bc: mov    rbx,rdi
    0x249d7bf: lea    r15,[rsp+0x8]
    0x249d7c4: mov    rdi,r15
    0x249d7c7: call   1e16d40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::Allocator()@plt>
    0x249d7cc: lea    rdi,[rsp+0x10]
    0x249d7d1: mov    rsi,r15
    0x249d7d4: call   1e0b400 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting> const&)@plt>
    0x249d7d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x249d7de: test   rdi,rdi
    0x249d7e1: je     249d806
    0x249d7e3: mov    rsi,r14
    0x249d7e6: call   1f44130 <GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249d7eb: mov    rax,QWORD PTR [rsp+0x10]
    0x249d7f0: mov    QWORD PTR [rbx],rax
    0x249d7f3: mov    rax,QWORD PTR [rsp+0x18]
    0x249d7f8: mov    QWORD PTR [rbx+0x8],rax
    0x249d7fc: xorps  xmm0,xmm0
    0x249d7ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249d804: jmp    249d80c
    0x249d806: xorps  xmm0,xmm0
    0x249d809: movups XMMWORD PTR [rbx],xmm0
    0x249d80c: lea    rdi,[rsp+0x10]
    0x249d811: call   1edc740 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::~shared_ptr()@plt>
    0x249d816: lea    rdi,[rsp+0x8]
    0x249d81b: call   1ed8db0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::~Allocator()@plt>
    0x249d820: mov    rax,rbx
    0x249d823: add    rsp,0x20
    0x249d827: pop    rbx
    0x249d828: pop    r14
    0x249d82a: pop    r15
    0x249d82c: ret
    0x249d82d: mov    rbx,rax
    0x249d830: lea    rdi,[rsp+0x10]
    0x249d835: call   1edc740 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::~shared_ptr()@plt>
    0x249d83a: jmp    249d83f
    0x249d83c: mov    rbx,rax
    0x249d83f: lea    rdi,[rsp+0x8]
    0x249d844: call   1ed8db0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::~Allocator()@plt>
    0x249d849: mov    rdi,rbx
    0x249d84c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249d7b0";
}
// XP2 pending 0x249d860
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249d860: xor    eax,eax
    0x249d862: cmp    QWORD PTR [rsi],0x0
    0x249d866: sete   al
    0x249d869: lea    eax,[rax+rax*4]
    0x249d86c: ret
    */
    throw "TODO: reconstruct 0x249d860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>
// XP2 pending 0x249db90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::EffectFactory() {
    /* XP2 assembly
    0x249db90: push   r14
    0x249db92: push   rbx
    0x249db93: push   rax
    0x249db94: mov    rbx,rdi
    0x249db97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249db9c: mov    rax,QWORD PTR [rip+0x1676ae5]        # 3b14688 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>+0x99ae0>
    0x249dba3: add    rax,0x10
    0x249dba7: mov    QWORD PTR [rbx],rax
    0x249dbaa: lea    rdi,[rip+0x975060]        # 2e12c11 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1161>
    0x249dbb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249dbb6: mov    DWORD PTR [rbx+0x8],eax
    0x249dbb9: add    rsp,0x8
    0x249dbbd: pop    rbx
    0x249dbbe: pop    r14
    0x249dbc0: ret
    0x249dbc1: mov    r14,rax
    0x249dbc4: mov    rdi,rbx
    0x249dbc7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249dbcc: mov    rdi,r14
    0x249dbcf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249db90";
}
// XP2 pending 0x249dcb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::~EffectFactory() {
    /* XP2 assembly
    0x249dcb0: push   rbx
    0x249dcb1: mov    rbx,rdi
    0x249dcb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249dcb9: mov    rdi,rbx
    0x249dcbc: pop    rbx
    0x249dcbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249dcb0";
}
// XP2 pending 0x249dcd0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::GetTypeId() const {
    /* XP2 assembly
    0x249dcd0: mov    eax,DWORD PTR [rdi+0x8]
    0x249dcd3: ret
    */
    throw "TODO: reconstruct 0x249dcd0";
}
// XP2 pending 0x249dce0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::GetTypeName() const {
    /* XP2 assembly
    0x249dce0: lea    rax,[rip+0x974f2a]        # 2e12c11 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1161>
    0x249dce7: ret
    */
    throw "TODO: reconstruct 0x249dce0";
}
// XP2 pending 0x249dcf0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249dcf0: ret
    */
    throw "TODO: reconstruct 0x249dcf0";
}
// XP2 pending 0x249dd00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249dd00: mov    al,0x1
    0x249dd02: ret
    */
    throw "TODO: reconstruct 0x249dd00";
}
// XP2 pending 0x249dd10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249dd10: push   r15
    0x249dd12: push   r14
    0x249dd14: push   rbx
    0x249dd15: sub    rsp,0x20
    0x249dd19: mov    r14,rdx
    0x249dd1c: mov    rbx,rdi
    0x249dd1f: lea    r15,[rsp+0x8]
    0x249dd24: mov    rdi,r15
    0x249dd27: call   1f1ce20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::Allocator()@plt>
    0x249dd2c: lea    rdi,[rsp+0x10]
    0x249dd31: mov    rsi,r15
    0x249dd34: call   1ec4bb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted> const&)@plt>
    0x249dd39: mov    rdi,QWORD PTR [rsp+0x10]
    0x249dd3e: test   rdi,rdi
    0x249dd41: je     249dd66
    0x249dd43: mov    rsi,r14
    0x249dd46: call   1f47080 <GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249dd4b: mov    rax,QWORD PTR [rsp+0x10]
    0x249dd50: mov    QWORD PTR [rbx],rax
    0x249dd53: mov    rax,QWORD PTR [rsp+0x18]
    0x249dd58: mov    QWORD PTR [rbx+0x8],rax
    0x249dd5c: xorps  xmm0,xmm0
    0x249dd5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249dd64: jmp    249dd6c
    0x249dd66: xorps  xmm0,xmm0
    0x249dd69: movups XMMWORD PTR [rbx],xmm0
    0x249dd6c: lea    rdi,[rsp+0x10]
    0x249dd71: call   1ef34a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::~shared_ptr()@plt>
    0x249dd76: lea    rdi,[rsp+0x8]
    0x249dd7b: call   1ef51e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::~Allocator()@plt>
    0x249dd80: mov    rax,rbx
    0x249dd83: add    rsp,0x20
    0x249dd87: pop    rbx
    0x249dd88: pop    r14
    0x249dd8a: pop    r15
    0x249dd8c: ret
    0x249dd8d: mov    rbx,rax
    0x249dd90: lea    rdi,[rsp+0x10]
    0x249dd95: call   1ef34a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::~shared_ptr()@plt>
    0x249dd9a: jmp    249dd9f
    0x249dd9c: mov    rbx,rax
    0x249dd9f: lea    rdi,[rsp+0x8]
    0x249dda4: call   1ef51e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::~Allocator()@plt>
    0x249dda9: mov    rdi,rbx
    0x249ddac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249dd10";
}
// XP2 pending 0x249ddc0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249ddc0: xor    eax,eax
    0x249ddc2: cmp    QWORD PTR [rsi],0x0
    0x249ddc6: sete   al
    0x249ddc9: lea    eax,[rax+rax*4]
    0x249ddcc: ret
    */
    throw "TODO: reconstruct 0x249ddc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism>
// XP2 pending 0x249e0f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism>::EffectFactory() {
    /* XP2 assembly
    0x249e0f0: push   r14
    0x249e0f2: push   rbx
    0x249e0f3: push   rax
    0x249e0f4: mov    rbx,rdi
    0x249e0f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249e0fc: mov    rax,QWORD PTR [rip+0x166b9c5]        # 3b09ac8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism>+0x8ee60>
    0x249e103: add    rax,0x10
    0x249e107: mov    QWORD PTR [rbx],rax
    0x249e10a: lea    rdi,[rip+0x974be3]        # 2e12cf4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1244>
    0x249e111: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249e116: mov    DWORD PTR [rbx+0x8],eax
    0x249e119: add    rsp,0x8
    0x249e11d: pop    rbx
    0x249e11e: pop    r14
    0x249e120: ret
    0x249e121: mov    r14,rax
    0x249e124: mov    rdi,rbx
    0x249e127: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249e12c: mov    rdi,r14
    0x249e12f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249e0f0";
}
// XP2 pending 0x249e210
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism>::~EffectFactory() {
    /* XP2 assembly
    0x249e210: push   rbx
    0x249e211: mov    rbx,rdi
    0x249e214: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249e219: mov    rdi,rbx
    0x249e21c: pop    rbx
    0x249e21d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249e210";
}
// XP2 pending 0x249e230
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism>::GetTypeId() const {
    /* XP2 assembly
    0x249e230: mov    eax,DWORD PTR [rdi+0x8]
    0x249e233: ret
    */
    throw "TODO: reconstruct 0x249e230";
}
// XP2 pending 0x249e240
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism>::GetTypeName() const {
    /* XP2 assembly
    0x249e240: lea    rax,[rip+0x974aad]        # 2e12cf4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1244>
    0x249e247: ret
    */
    throw "TODO: reconstruct 0x249e240";
}
// XP2 pending 0x249e250
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249e250: mov    rdi,rsi
    0x249e253: jmp    1dff820 <GameEffects::Effects::AdjustPlayerTourism::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x249e250";
}
// XP2 pending 0x249e260
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249e260: mov    al,0x1
    0x249e262: ret
    */
    throw "TODO: reconstruct 0x249e260";
}
// XP2 pending 0x249e270
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249e270: push   r15
    0x249e272: push   r14
    0x249e274: push   rbx
    0x249e275: sub    rsp,0x20
    0x249e279: mov    r14,rdx
    0x249e27c: mov    rbx,rdi
    0x249e27f: lea    r15,[rsp+0x8]
    0x249e284: mov    rdi,r15
    0x249e287: call   1f45980 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourism>::Allocator()@plt>
    0x249e28c: lea    rdi,[rsp+0x10]
    0x249e291: mov    rsi,r15
    0x249e294: call   1e7ecc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTourism> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTourism>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourism>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourism> const&)@plt>
    0x249e299: mov    rdi,QWORD PTR [rsp+0x10]
    0x249e29e: test   rdi,rdi
    0x249e2a1: je     249e2c6
    0x249e2a3: mov    rsi,r14
    0x249e2a6: call   1f25cd0 <GameEffects::Effects::AdjustPlayerTourism::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249e2ab: mov    rax,QWORD PTR [rsp+0x10]
    0x249e2b0: mov    QWORD PTR [rbx],rax
    0x249e2b3: mov    rax,QWORD PTR [rsp+0x18]
    0x249e2b8: mov    QWORD PTR [rbx+0x8],rax
    0x249e2bc: xorps  xmm0,xmm0
    0x249e2bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249e2c4: jmp    249e2cc
    0x249e2c6: xorps  xmm0,xmm0
    0x249e2c9: movups XMMWORD PTR [rbx],xmm0
    0x249e2cc: lea    rdi,[rsp+0x10]
    0x249e2d1: call   1e17640 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTourism>::~shared_ptr()@plt>
    0x249e2d6: lea    rdi,[rsp+0x8]
    0x249e2db: call   1f2c6a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourism>::~Allocator()@plt>
    0x249e2e0: mov    rax,rbx
    0x249e2e3: add    rsp,0x20
    0x249e2e7: pop    rbx
    0x249e2e8: pop    r14
    0x249e2ea: pop    r15
    0x249e2ec: ret
    0x249e2ed: mov    rbx,rax
    0x249e2f0: lea    rdi,[rsp+0x10]
    0x249e2f5: call   1e17640 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTourism>::~shared_ptr()@plt>
    0x249e2fa: jmp    249e2ff
    0x249e2fc: mov    rbx,rax
    0x249e2ff: lea    rdi,[rsp+0x8]
    0x249e304: call   1f2c6a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourism>::~Allocator()@plt>
    0x249e309: mov    rdi,rbx
    0x249e30c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249e270";
}
// XP2 pending 0x249e320
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249e320: xor    eax,eax
    0x249e322: cmp    QWORD PTR [rsi],0x0
    0x249e326: sete   al
    0x249e329: lea    eax,[rax+rax*4]
    0x249e32c: ret
    */
    throw "TODO: reconstruct 0x249e320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>
// XP2 pending 0x26067d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>::EffectFactory() {
    /* XP2 assembly
    0x26067d0: push   r14
    0x26067d2: push   rbx
    0x26067d3: push   rax
    0x26067d4: mov    rbx,rdi
    0x26067d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26067dc: mov    rax,QWORD PTR [rip+0x1503115]        # 3b098f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>+0x67540>
    0x26067e3: add    rax,0x10
    0x26067e7: mov    QWORD PTR [rbx],rax
    0x26067ea: lea    rdi,[rip+0x89cd9b]        # 2ea358c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xde5c>
    0x26067f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26067f6: mov    DWORD PTR [rbx+0x8],eax
    0x26067f9: add    rsp,0x8
    0x26067fd: pop    rbx
    0x26067fe: pop    r14
    0x2606800: ret
    0x2606801: mov    r14,rax
    0x2606804: mov    rdi,rbx
    0x2606807: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260680c: mov    rdi,r14
    0x260680f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26067d0";
}
// XP2 pending 0x26068f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>::~EffectFactory() {
    /* XP2 assembly
    0x26068f0: push   rbx
    0x26068f1: mov    rbx,rdi
    0x26068f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26068f9: mov    rdi,rbx
    0x26068fc: pop    rbx
    0x26068fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26068f0";
}
// XP2 pending 0x2606910
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>::GetTypeId() const {
    /* XP2 assembly
    0x2606910: mov    eax,DWORD PTR [rdi+0x8]
    0x2606913: ret
    */
    throw "TODO: reconstruct 0x2606910";
}
// XP2 pending 0x2606920
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>::GetTypeName() const {
    /* XP2 assembly
    0x2606920: lea    rax,[rip+0x89cc65]        # 2ea358c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xde5c>
    0x2606927: ret
    */
    throw "TODO: reconstruct 0x2606920";
}
// XP2 pending 0x2606930
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2606930: ret
    */
    throw "TODO: reconstruct 0x2606930";
}
// XP2 pending 0x2606940
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2606940: mov    al,0x1
    0x2606942: ret
    */
    throw "TODO: reconstruct 0x2606940";
}
// XP2 pending 0x2606950
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2606950: push   r15
    0x2606952: push   r14
    0x2606954: push   rbx
    0x2606955: sub    rsp,0x20
    0x2606959: mov    r14,rdx
    0x260695c: mov    rbx,rdi
    0x260695f: lea    r15,[rsp+0x8]
    0x2606964: mov    rdi,r15
    0x2606967: call   1ed49a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourismFavor>::Allocator()@plt>
    0x260696c: lea    rdi,[rsp+0x10]
    0x2606971: mov    rsi,r15
    0x2606974: call   1e21f80 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTourismFavor> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTourismFavor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourismFavor>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourismFavor> const&)@plt>
    0x2606979: mov    rdi,QWORD PTR [rsp+0x10]
    0x260697e: test   rdi,rdi
    0x2606981: je     26069a6
    0x2606983: mov    rsi,r14
    0x2606986: call   1ee3cc0 <GameEffects::Effects::AdjustPlayerTourismFavor::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260698b: mov    rax,QWORD PTR [rsp+0x10]
    0x2606990: mov    QWORD PTR [rbx],rax
    0x2606993: mov    rax,QWORD PTR [rsp+0x18]
    0x2606998: mov    QWORD PTR [rbx+0x8],rax
    0x260699c: xorps  xmm0,xmm0
    0x260699f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26069a4: jmp    26069ac
    0x26069a6: xorps  xmm0,xmm0
    0x26069a9: movups XMMWORD PTR [rbx],xmm0
    0x26069ac: lea    rdi,[rsp+0x10]
    0x26069b1: call   1fa86b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTourismFavor>::~shared_ptr()@plt>
    0x26069b6: lea    rdi,[rsp+0x8]
    0x26069bb: call   1f850e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourismFavor>::~Allocator()@plt>
    0x26069c0: mov    rax,rbx
    0x26069c3: add    rsp,0x20
    0x26069c7: pop    rbx
    0x26069c8: pop    r14
    0x26069ca: pop    r15
    0x26069cc: ret
    0x26069cd: mov    rbx,rax
    0x26069d0: lea    rdi,[rsp+0x10]
    0x26069d5: call   1fa86b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTourismFavor>::~shared_ptr()@plt>
    0x26069da: jmp    26069df
    0x26069dc: mov    rbx,rax
    0x26069df: lea    rdi,[rsp+0x8]
    0x26069e4: call   1f850e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourismFavor>::~Allocator()@plt>
    0x26069e9: mov    rdi,rbx
    0x26069ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2606950";
}
// XP2 pending 0x2606a00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2606a00: xor    eax,eax
    0x2606a02: cmp    QWORD PTR [rsi],0x0
    0x2606a06: sete   al
    0x2606a09: lea    eax,[rax+rax*4]
    0x2606a0c: ret
    */
    throw "TODO: reconstruct 0x2606a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>
// XP2 pending 0x258fd00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::EffectFactory() {
    /* XP2 assembly
    0x258fd00: push   r14
    0x258fd02: push   rbx
    0x258fd03: push   rax
    0x258fd04: mov    rbx,rdi
    0x258fd07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258fd0c: mov    rax,QWORD PTR [rip+0x1590d7d]        # 3b20a90 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>+0x8b528>
    0x258fd13: add    rax,0x10
    0x258fd17: mov    QWORD PTR [rbx],rax
    0x258fd1a: lea    rdi,[rip+0x90ef57]        # 2e9ec78 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9548>
    0x258fd21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258fd26: mov    DWORD PTR [rbx+0x8],eax
    0x258fd29: add    rsp,0x8
    0x258fd2d: pop    rbx
    0x258fd2e: pop    r14
    0x258fd30: ret
    0x258fd31: mov    r14,rax
    0x258fd34: mov    rdi,rbx
    0x258fd37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258fd3c: mov    rdi,r14
    0x258fd3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258fd00";
}
// XP2 pending 0x258fe20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::~EffectFactory() {
    /* XP2 assembly
    0x258fe20: push   rbx
    0x258fe21: mov    rbx,rdi
    0x258fe24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258fe29: mov    rdi,rbx
    0x258fe2c: pop    rbx
    0x258fe2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258fe20";
}
// XP2 pending 0x258fe40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::GetTypeId() const {
    /* XP2 assembly
    0x258fe40: mov    eax,DWORD PTR [rdi+0x8]
    0x258fe43: ret
    */
    throw "TODO: reconstruct 0x258fe40";
}
// XP2 pending 0x258fe50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::GetTypeName() const {
    /* XP2 assembly
    0x258fe50: lea    rax,[rip+0x90ee21]        # 2e9ec78 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9548>
    0x258fe57: ret
    */
    throw "TODO: reconstruct 0x258fe50";
}
// XP2 pending 0x258fe60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258fe60: mov    rdi,rsi
    0x258fe63: jmp    1efe170 <GameEffects::Effects::AdjustPlayerTourismFromNationalParks::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x258fe60";
}
// XP2 pending 0x258fe70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258fe70: mov    al,0x1
    0x258fe72: ret
    */
    throw "TODO: reconstruct 0x258fe70";
}
// XP2 pending 0x258fe80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258fe80: push   r15
    0x258fe82: push   r14
    0x258fe84: push   rbx
    0x258fe85: sub    rsp,0x20
    0x258fe89: mov    r14,rdx
    0x258fe8c: mov    rbx,rdi
    0x258fe8f: lea    r15,[rsp+0x8]
    0x258fe94: mov    rdi,r15
    0x258fe97: call   1f72c10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::Allocator()@plt>
    0x258fe9c: lea    rdi,[rsp+0x10]
    0x258fea1: mov    rsi,r15
    0x258fea4: call   1fa4260 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTourismFromNationalParks> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourismFromNationalParks> const&)@plt>
    0x258fea9: mov    rdi,QWORD PTR [rsp+0x10]
    0x258feae: test   rdi,rdi
    0x258feb1: je     258fed6
    0x258feb3: mov    rsi,r14
    0x258feb6: call   1e36380 <GameEffects::Effects::AdjustPlayerTourismFromNationalParks::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258febb: mov    rax,QWORD PTR [rsp+0x10]
    0x258fec0: mov    QWORD PTR [rbx],rax
    0x258fec3: mov    rax,QWORD PTR [rsp+0x18]
    0x258fec8: mov    QWORD PTR [rbx+0x8],rax
    0x258fecc: xorps  xmm0,xmm0
    0x258fecf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258fed4: jmp    258fedc
    0x258fed6: xorps  xmm0,xmm0
    0x258fed9: movups XMMWORD PTR [rbx],xmm0
    0x258fedc: lea    rdi,[rsp+0x10]
    0x258fee1: call   1ef7a10 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::~shared_ptr()@plt>
    0x258fee6: lea    rdi,[rsp+0x8]
    0x258feeb: call   1eeed50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::~Allocator()@plt>
    0x258fef0: mov    rax,rbx
    0x258fef3: add    rsp,0x20
    0x258fef7: pop    rbx
    0x258fef8: pop    r14
    0x258fefa: pop    r15
    0x258fefc: ret
    0x258fefd: mov    rbx,rax
    0x258ff00: lea    rdi,[rsp+0x10]
    0x258ff05: call   1ef7a10 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::~shared_ptr()@plt>
    0x258ff0a: jmp    258ff0f
    0x258ff0c: mov    rbx,rax
    0x258ff0f: lea    rdi,[rsp+0x8]
    0x258ff14: call   1eeed50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::~Allocator()@plt>
    0x258ff19: mov    rdi,rbx
    0x258ff1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258fe80";
}
// XP2 pending 0x258ff30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258ff30: xor    eax,eax
    0x258ff32: cmp    QWORD PTR [rsi],0x0
    0x258ff36: sete   al
    0x258ff39: lea    eax,[rax+rax*4]
    0x258ff3c: ret
    */
    throw "TODO: reconstruct 0x258ff30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>
// XP2 pending 0x2606d30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::EffectFactory() {
    /* XP2 assembly
    0x2606d30: push   r14
    0x2606d32: push   rbx
    0x2606d33: push   rax
    0x2606d34: mov    rbx,rdi
    0x2606d37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2606d3c: mov    rax,QWORD PTR [rip+0x150ea6d]        # 3b157b0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>+0x73338>
    0x2606d43: add    rax,0x10
    0x2606d47: mov    QWORD PTR [rbx],rax
    0x2606d4a: lea    rdi,[rip+0x89c85e]        # 2ea35af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xde7f>
    0x2606d51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2606d56: mov    DWORD PTR [rbx+0x8],eax
    0x2606d59: add    rsp,0x8
    0x2606d5d: pop    rbx
    0x2606d5e: pop    r14
    0x2606d60: ret
    0x2606d61: mov    r14,rax
    0x2606d64: mov    rdi,rbx
    0x2606d67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2606d6c: mov    rdi,r14
    0x2606d6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2606d30";
}
// XP2 pending 0x2606e50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2606e50: push   rbx
    0x2606e51: mov    rbx,rdi
    0x2606e54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2606e59: mov    rdi,rbx
    0x2606e5c: pop    rbx
    0x2606e5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2606e50";
}
// XP2 pending 0x2606e70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2606e70: mov    eax,DWORD PTR [rdi+0x8]
    0x2606e73: ret
    */
    throw "TODO: reconstruct 0x2606e70";
}
// XP2 pending 0x2606e80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2606e80: lea    rax,[rip+0x89c728]        # 2ea35af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xde7f>
    0x2606e87: ret
    */
    throw "TODO: reconstruct 0x2606e80";
}
// XP2 pending 0x2606e90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2606e90: ret
    */
    throw "TODO: reconstruct 0x2606e90";
}
// XP2 pending 0x2606ea0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2606ea0: mov    al,0x1
    0x2606ea2: ret
    */
    throw "TODO: reconstruct 0x2606ea0";
}
// XP2 pending 0x2606eb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2606eb0: push   r15
    0x2606eb2: push   r14
    0x2606eb4: push   rbx
    0x2606eb5: sub    rsp,0x20
    0x2606eb9: mov    r14,rdx
    0x2606ebc: mov    rbx,rdi
    0x2606ebf: lea    r15,[rsp+0x8]
    0x2606ec4: mov    rdi,r15
    0x2606ec7: call   1f8e680 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::Allocator()@plt>
    0x2606ecc: lea    rdi,[rsp+0x10]
    0x2606ed1: mov    rsi,r15
    0x2606ed4: call   1f430e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier> const&)@plt>
    0x2606ed9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2606ede: test   rdi,rdi
    0x2606ee1: je     2606f06
    0x2606ee3: mov    rsi,r14
    0x2606ee6: call   1e6db40 <GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2606eeb: mov    rax,QWORD PTR [rsp+0x10]
    0x2606ef0: mov    QWORD PTR [rbx],rax
    0x2606ef3: mov    rax,QWORD PTR [rsp+0x18]
    0x2606ef8: mov    QWORD PTR [rbx+0x8],rax
    0x2606efc: xorps  xmm0,xmm0
    0x2606eff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2606f04: jmp    2606f0c
    0x2606f06: xorps  xmm0,xmm0
    0x2606f09: movups XMMWORD PTR [rbx],xmm0
    0x2606f0c: lea    rdi,[rsp+0x10]
    0x2606f11: call   1f25280 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::~shared_ptr()@plt>
    0x2606f16: lea    rdi,[rsp+0x8]
    0x2606f1b: call   1f68cc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::~Allocator()@plt>
    0x2606f20: mov    rax,rbx
    0x2606f23: add    rsp,0x20
    0x2606f27: pop    rbx
    0x2606f28: pop    r14
    0x2606f2a: pop    r15
    0x2606f2c: ret
    0x2606f2d: mov    rbx,rax
    0x2606f30: lea    rdi,[rsp+0x10]
    0x2606f35: call   1f25280 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::~shared_ptr()@plt>
    0x2606f3a: jmp    2606f3f
    0x2606f3c: mov    rbx,rax
    0x2606f3f: lea    rdi,[rsp+0x8]
    0x2606f44: call   1f68cc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::~Allocator()@plt>
    0x2606f49: mov    rdi,rbx
    0x2606f4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2606eb0";
}
// XP2 pending 0x2606f60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2606f60: xor    eax,eax
    0x2606f62: cmp    QWORD PTR [rsi],0x0
    0x2606f66: sete   al
    0x2606f69: lea    eax,[rax+rax*4]
    0x2606f6c: ret
    */
    throw "TODO: reconstruct 0x2606f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>
// XP2 pending 0x249e650
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::EffectFactory() {
    /* XP2 assembly
    0x249e650: push   r14
    0x249e652: push   rbx
    0x249e653: push   rax
    0x249e654: mov    rbx,rdi
    0x249e657: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249e65c: mov    rax,QWORD PTR [rip+0x1670b2d]        # 3b0f190 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>+0x94468>
    0x249e663: add    rax,0x10
    0x249e667: mov    QWORD PTR [rbx],rax
    0x249e66a: lea    rdi,[rip+0x974604]        # 2e12c75 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x11c5>
    0x249e671: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249e676: mov    DWORD PTR [rbx+0x8],eax
    0x249e679: add    rsp,0x8
    0x249e67d: pop    rbx
    0x249e67e: pop    r14
    0x249e680: ret
    0x249e681: mov    r14,rax
    0x249e684: mov    rdi,rbx
    0x249e687: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249e68c: mov    rdi,r14
    0x249e68f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249e650";
}
// XP2 pending 0x249e770
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::~EffectFactory() {
    /* XP2 assembly
    0x249e770: push   rbx
    0x249e771: mov    rbx,rdi
    0x249e774: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249e779: mov    rdi,rbx
    0x249e77c: pop    rbx
    0x249e77d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249e770";
}
// XP2 pending 0x249e790
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::GetTypeId() const {
    /* XP2 assembly
    0x249e790: mov    eax,DWORD PTR [rdi+0x8]
    0x249e793: ret
    */
    throw "TODO: reconstruct 0x249e790";
}
// XP2 pending 0x249e7a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::GetTypeName() const {
    /* XP2 assembly
    0x249e7a0: lea    rax,[rip+0x9744ce]        # 2e12c75 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x11c5>
    0x249e7a7: ret
    */
    throw "TODO: reconstruct 0x249e7a0";
}
// XP2 pending 0x249e7b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249e7b0: ret
    */
    throw "TODO: reconstruct 0x249e7b0";
}
// XP2 pending 0x249e7c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249e7c0: mov    al,0x1
    0x249e7c2: ret
    */
    throw "TODO: reconstruct 0x249e7c0";
}
// XP2 pending 0x249e7d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249e7d0: push   r15
    0x249e7d2: push   r14
    0x249e7d4: push   rbx
    0x249e7d5: sub    rsp,0x20
    0x249e7d9: mov    r14,rdx
    0x249e7dc: mov    rbx,rdi
    0x249e7df: lea    r15,[rsp+0x8]
    0x249e7e4: mov    rdi,r15
    0x249e7e7: call   1f7eb50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::Allocator()@plt>
    0x249e7ec: lea    rdi,[rsp+0x10]
    0x249e7f1: mov    rsi,r15
    0x249e7f4: call   1edc890 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute> const&)@plt>
    0x249e7f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x249e7fe: test   rdi,rdi
    0x249e801: je     249e826
    0x249e803: mov    rsi,r14
    0x249e806: call   1e2f0d0 <GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249e80b: mov    rax,QWORD PTR [rsp+0x10]
    0x249e810: mov    QWORD PTR [rbx],rax
    0x249e813: mov    rax,QWORD PTR [rsp+0x18]
    0x249e818: mov    QWORD PTR [rbx+0x8],rax
    0x249e81c: xorps  xmm0,xmm0
    0x249e81f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249e824: jmp    249e82c
    0x249e826: xorps  xmm0,xmm0
    0x249e829: movups XMMWORD PTR [rbx],xmm0
    0x249e82c: lea    rdi,[rsp+0x10]
    0x249e831: call   1f89850 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::~shared_ptr()@plt>
    0x249e836: lea    rdi,[rsp+0x8]
    0x249e83b: call   1f68400 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::~Allocator()@plt>
    0x249e840: mov    rax,rbx
    0x249e843: add    rsp,0x20
    0x249e847: pop    rbx
    0x249e848: pop    r14
    0x249e84a: pop    r15
    0x249e84c: ret
    0x249e84d: mov    rbx,rax
    0x249e850: lea    rdi,[rsp+0x10]
    0x249e855: call   1f89850 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::~shared_ptr()@plt>
    0x249e85a: jmp    249e85f
    0x249e85c: mov    rbx,rax
    0x249e85f: lea    rdi,[rsp+0x8]
    0x249e864: call   1f68400 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::~Allocator()@plt>
    0x249e869: mov    rdi,rbx
    0x249e86c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249e7d0";
}
// XP2 pending 0x249e880
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249e880: xor    eax,eax
    0x249e882: cmp    QWORD PTR [rsi],0x0
    0x249e886: sete   al
    0x249e889: lea    eax,[rax+rax*4]
    0x249e88c: ret
    */
    throw "TODO: reconstruct 0x249e880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>
// XP2 pending 0x249ebf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::EffectFactory() {
    /* XP2 assembly
    0x249ebf0: push   r14
    0x249ebf2: push   rbx
    0x249ebf3: push   rax
    0x249ebf4: mov    rbx,rdi
    0x249ebf7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249ebfc: mov    rax,QWORD PTR [rip+0x167986d]        # 3b18470 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>+0x9d688>
    0x249ec03: add    rax,0x10
    0x249ec07: mov    QWORD PTR [rbx],rax
    0x249ec0a: lea    rdi,[rip+0x9f97ae]        # 2e983bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2c8f>
    0x249ec11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249ec16: mov    DWORD PTR [rbx+0x8],eax
    0x249ec19: add    rsp,0x8
    0x249ec1d: pop    rbx
    0x249ec1e: pop    r14
    0x249ec20: ret
    0x249ec21: mov    r14,rax
    0x249ec24: mov    rdi,rbx
    0x249ec27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249ec2c: mov    rdi,r14
    0x249ec2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249ebf0";
}
// XP2 pending 0x249ed10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::~EffectFactory() {
    /* XP2 assembly
    0x249ed10: push   rbx
    0x249ed11: mov    rbx,rdi
    0x249ed14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249ed19: mov    rdi,rbx
    0x249ed1c: pop    rbx
    0x249ed1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249ed10";
}
// XP2 pending 0x249ed30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::GetTypeId() const {
    /* XP2 assembly
    0x249ed30: mov    eax,DWORD PTR [rdi+0x8]
    0x249ed33: ret
    */
    throw "TODO: reconstruct 0x249ed30";
}
// XP2 pending 0x249ed40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::GetTypeName() const {
    /* XP2 assembly
    0x249ed40: lea    rax,[rip+0x9f9678]        # 2e983bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2c8f>
    0x249ed47: ret
    */
    throw "TODO: reconstruct 0x249ed40";
}
// XP2 pending 0x249ed50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249ed50: ret
    */
    throw "TODO: reconstruct 0x249ed50";
}
// XP2 pending 0x249ed60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249ed60: mov    al,0x1
    0x249ed62: ret
    */
    throw "TODO: reconstruct 0x249ed60";
}
// XP2 pending 0x249ed70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249ed70: push   r15
    0x249ed72: push   r14
    0x249ed74: push   rbx
    0x249ed75: sub    rsp,0x20
    0x249ed79: mov    r14,rdx
    0x249ed7c: mov    rbx,rdi
    0x249ed7f: lea    r15,[rsp+0x8]
    0x249ed84: mov    rdi,r15
    0x249ed87: call   1ec60a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::Allocator()@plt>
    0x249ed8c: lea    rdi,[rsp+0x10]
    0x249ed91: mov    rsi,r15
    0x249ed94: call   1f02450 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute> const&)@plt>
    0x249ed99: mov    rdi,QWORD PTR [rsp+0x10]
    0x249ed9e: test   rdi,rdi
    0x249eda1: je     249edc6
    0x249eda3: mov    rsi,r14
    0x249eda6: call   1e3e350 <GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249edab: mov    rax,QWORD PTR [rsp+0x10]
    0x249edb0: mov    QWORD PTR [rbx],rax
    0x249edb3: mov    rax,QWORD PTR [rsp+0x18]
    0x249edb8: mov    QWORD PTR [rbx+0x8],rax
    0x249edbc: xorps  xmm0,xmm0
    0x249edbf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249edc4: jmp    249edcc
    0x249edc6: xorps  xmm0,xmm0
    0x249edc9: movups XMMWORD PTR [rbx],xmm0
    0x249edcc: lea    rdi,[rsp+0x10]
    0x249edd1: call   1fa3a90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::~shared_ptr()@plt>
    0x249edd6: lea    rdi,[rsp+0x8]
    0x249eddb: call   1e84100 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::~Allocator()@plt>
    0x249ede0: mov    rax,rbx
    0x249ede3: add    rsp,0x20
    0x249ede7: pop    rbx
    0x249ede8: pop    r14
    0x249edea: pop    r15
    0x249edec: ret
    0x249eded: mov    rbx,rax
    0x249edf0: lea    rdi,[rsp+0x10]
    0x249edf5: call   1fa3a90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::~shared_ptr()@plt>
    0x249edfa: jmp    249edff
    0x249edfc: mov    rbx,rax
    0x249edff: lea    rdi,[rsp+0x8]
    0x249ee04: call   1e84100 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::~Allocator()@plt>
    0x249ee09: mov    rdi,rbx
    0x249ee0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249ed70";
}
// XP2 pending 0x249ee20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249ee20: xor    eax,eax
    0x249ee22: cmp    QWORD PTR [rsi],0x0
    0x249ee26: sete   al
    0x249ee29: lea    eax,[rax+rax*4]
    0x249ee2c: ret
    */
    throw "TODO: reconstruct 0x249ee20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>
// XP2 pending 0x249f190
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::EffectFactory() {
    /* XP2 assembly
    0x249f190: push   r14
    0x249f192: push   rbx
    0x249f193: push   rax
    0x249f194: mov    rbx,rdi
    0x249f197: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249f19c: mov    rax,QWORD PTR [rip+0x1679625]        # 3b187c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>+0x9d920>
    0x249f1a3: add    rax,0x10
    0x249f1a7: mov    QWORD PTR [rbx],rax
    0x249f1aa: lea    rdi,[rip+0x973b06]        # 2e12cb7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1207>
    0x249f1b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249f1b6: mov    DWORD PTR [rbx+0x8],eax
    0x249f1b9: add    rsp,0x8
    0x249f1bd: pop    rbx
    0x249f1be: pop    r14
    0x249f1c0: ret
    0x249f1c1: mov    r14,rax
    0x249f1c4: mov    rdi,rbx
    0x249f1c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249f1cc: mov    rdi,r14
    0x249f1cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249f190";
}
// XP2 pending 0x249f2b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::~EffectFactory() {
    /* XP2 assembly
    0x249f2b0: push   rbx
    0x249f2b1: mov    rbx,rdi
    0x249f2b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249f2b9: mov    rdi,rbx
    0x249f2bc: pop    rbx
    0x249f2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249f2b0";
}
// XP2 pending 0x249f2d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::GetTypeId() const {
    /* XP2 assembly
    0x249f2d0: mov    eax,DWORD PTR [rdi+0x8]
    0x249f2d3: ret
    */
    throw "TODO: reconstruct 0x249f2d0";
}
// XP2 pending 0x249f2e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::GetTypeName() const {
    /* XP2 assembly
    0x249f2e0: lea    rax,[rip+0x9739d0]        # 2e12cb7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1207>
    0x249f2e7: ret
    */
    throw "TODO: reconstruct 0x249f2e0";
}
// XP2 pending 0x249f2f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249f2f0: ret
    */
    throw "TODO: reconstruct 0x249f2f0";
}
// XP2 pending 0x249f300
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249f300: mov    al,0x1
    0x249f302: ret
    */
    throw "TODO: reconstruct 0x249f300";
}
// XP2 pending 0x249f310
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249f310: push   r15
    0x249f312: push   r14
    0x249f314: push   rbx
    0x249f315: sub    rsp,0x20
    0x249f319: mov    r14,rdx
    0x249f31c: mov    rbx,rdi
    0x249f31f: lea    r15,[rsp+0x8]
    0x249f324: mov    rdi,r15
    0x249f327: call   1f660a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::Allocator()@plt>
    0x249f32c: lea    rdi,[rsp+0x10]
    0x249f331: mov    rsi,r15
    0x249f334: call   1ecbb20 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute> const&)@plt>
    0x249f339: mov    rdi,QWORD PTR [rsp+0x10]
    0x249f33e: test   rdi,rdi
    0x249f341: je     249f366
    0x249f343: mov    rsi,r14
    0x249f346: call   1f4e8d0 <GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249f34b: mov    rax,QWORD PTR [rsp+0x10]
    0x249f350: mov    QWORD PTR [rbx],rax
    0x249f353: mov    rax,QWORD PTR [rsp+0x18]
    0x249f358: mov    QWORD PTR [rbx+0x8],rax
    0x249f35c: xorps  xmm0,xmm0
    0x249f35f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249f364: jmp    249f36c
    0x249f366: xorps  xmm0,xmm0
    0x249f369: movups XMMWORD PTR [rbx],xmm0
    0x249f36c: lea    rdi,[rsp+0x10]
    0x249f371: call   1e97420 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::~shared_ptr()@plt>
    0x249f376: lea    rdi,[rsp+0x8]
    0x249f37b: call   1f26720 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::~Allocator()@plt>
    0x249f380: mov    rax,rbx
    0x249f383: add    rsp,0x20
    0x249f387: pop    rbx
    0x249f388: pop    r14
    0x249f38a: pop    r15
    0x249f38c: ret
    0x249f38d: mov    rbx,rax
    0x249f390: lea    rdi,[rsp+0x10]
    0x249f395: call   1e97420 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::~shared_ptr()@plt>
    0x249f39a: jmp    249f39f
    0x249f39c: mov    rbx,rax
    0x249f39f: lea    rdi,[rsp+0x8]
    0x249f3a4: call   1f26720 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::~Allocator()@plt>
    0x249f3a9: mov    rdi,rbx
    0x249f3ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249f310";
}
// XP2 pending 0x249f3c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249f3c0: xor    eax,eax
    0x249f3c2: cmp    QWORD PTR [rsi],0x0
    0x249f3c6: sete   al
    0x249f3c9: lea    eax,[rax+rax*4]
    0x249f3cc: ret
    */
    throw "TODO: reconstruct 0x249f3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>
// XP2 pending 0x249f730
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::EffectFactory() {
    /* XP2 assembly
    0x249f730: push   r14
    0x249f732: push   rbx
    0x249f733: push   rax
    0x249f734: mov    rbx,rdi
    0x249f737: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249f73c: mov    rax,QWORD PTR [rip+0x1668add]        # 3b08220 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>+0x8d2b8>
    0x249f743: add    rax,0x10
    0x249f747: mov    QWORD PTR [rbx],rax
    0x249f74a: lea    rdi,[rip+0x9f8cb4]        # 2e98405 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2cd5>
    0x249f751: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249f756: mov    DWORD PTR [rbx+0x8],eax
    0x249f759: add    rsp,0x8
    0x249f75d: pop    rbx
    0x249f75e: pop    r14
    0x249f760: ret
    0x249f761: mov    r14,rax
    0x249f764: mov    rdi,rbx
    0x249f767: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249f76c: mov    rdi,r14
    0x249f76f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249f730";
}
// XP2 pending 0x249f850
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::~EffectFactory() {
    /* XP2 assembly
    0x249f850: push   rbx
    0x249f851: mov    rbx,rdi
    0x249f854: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249f859: mov    rdi,rbx
    0x249f85c: pop    rbx
    0x249f85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249f850";
}
// XP2 pending 0x249f870
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::GetTypeId() const {
    /* XP2 assembly
    0x249f870: mov    eax,DWORD PTR [rdi+0x8]
    0x249f873: ret
    */
    throw "TODO: reconstruct 0x249f870";
}
// XP2 pending 0x249f880
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::GetTypeName() const {
    /* XP2 assembly
    0x249f880: lea    rax,[rip+0x9f8b7e]        # 2e98405 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2cd5>
    0x249f887: ret
    */
    throw "TODO: reconstruct 0x249f880";
}
// XP2 pending 0x249f890
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249f890: ret
    */
    throw "TODO: reconstruct 0x249f890";
}
// XP2 pending 0x249f8a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249f8a0: mov    al,0x1
    0x249f8a2: ret
    */
    throw "TODO: reconstruct 0x249f8a0";
}
// XP2 pending 0x249f8b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249f8b0: push   r15
    0x249f8b2: push   r14
    0x249f8b4: push   rbx
    0x249f8b5: sub    rsp,0x20
    0x249f8b9: mov    r14,rdx
    0x249f8bc: mov    rbx,rdi
    0x249f8bf: lea    r15,[rsp+0x8]
    0x249f8c4: mov    rdi,r15
    0x249f8c7: call   1eb8290 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::Allocator()@plt>
    0x249f8cc: lea    rdi,[rsp+0x10]
    0x249f8d1: mov    rsi,r15
    0x249f8d4: call   1f94f80 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute> const&)@plt>
    0x249f8d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x249f8de: test   rdi,rdi
    0x249f8e1: je     249f906
    0x249f8e3: mov    rsi,r14
    0x249f8e6: call   1e63ea0 <GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249f8eb: mov    rax,QWORD PTR [rsp+0x10]
    0x249f8f0: mov    QWORD PTR [rbx],rax
    0x249f8f3: mov    rax,QWORD PTR [rsp+0x18]
    0x249f8f8: mov    QWORD PTR [rbx+0x8],rax
    0x249f8fc: xorps  xmm0,xmm0
    0x249f8ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249f904: jmp    249f90c
    0x249f906: xorps  xmm0,xmm0
    0x249f909: movups XMMWORD PTR [rbx],xmm0
    0x249f90c: lea    rdi,[rsp+0x10]
    0x249f911: call   1eb0e70 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::~shared_ptr()@plt>
    0x249f916: lea    rdi,[rsp+0x8]
    0x249f91b: call   1e04a50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::~Allocator()@plt>
    0x249f920: mov    rax,rbx
    0x249f923: add    rsp,0x20
    0x249f927: pop    rbx
    0x249f928: pop    r14
    0x249f92a: pop    r15
    0x249f92c: ret
    0x249f92d: mov    rbx,rax
    0x249f930: lea    rdi,[rsp+0x10]
    0x249f935: call   1eb0e70 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::~shared_ptr()@plt>
    0x249f93a: jmp    249f93f
    0x249f93c: mov    rbx,rax
    0x249f93f: lea    rdi,[rsp+0x8]
    0x249f944: call   1e04a50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::~Allocator()@plt>
    0x249f949: mov    rdi,rbx
    0x249f94c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249f8b0";
}
// XP2 pending 0x249f960
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249f960: xor    eax,eax
    0x249f962: cmp    QWORD PTR [rsi],0x0
    0x249f966: sete   al
    0x249f969: lea    eax,[rax+rax*4]
    0x249f96c: ret
    */
    throw "TODO: reconstruct 0x249f960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>
// XP2 pending 0x2607290
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::EffectFactory() {
    /* XP2 assembly
    0x2607290: push   r14
    0x2607292: push   rbx
    0x2607293: push   rax
    0x2607294: mov    rbx,rdi
    0x2607297: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260729c: mov    rax,QWORD PTR [rip+0x15038e5]        # 3b0ab88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>+0x68650>
    0x26072a3: add    rax,0x10
    0x26072a7: mov    QWORD PTR [rbx],rax
    0x26072aa: lea    rdi,[rip+0x89c341]        # 2ea35f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdec2>
    0x26072b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26072b6: mov    DWORD PTR [rbx+0x8],eax
    0x26072b9: add    rsp,0x8
    0x26072bd: pop    rbx
    0x26072be: pop    r14
    0x26072c0: ret
    0x26072c1: mov    r14,rax
    0x26072c4: mov    rdi,rbx
    0x26072c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26072cc: mov    rdi,r14
    0x26072cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2607290";
}
// XP2 pending 0x26073b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::~EffectFactory() {
    /* XP2 assembly
    0x26073b0: push   rbx
    0x26073b1: mov    rbx,rdi
    0x26073b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26073b9: mov    rdi,rbx
    0x26073bc: pop    rbx
    0x26073bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26073b0";
}
// XP2 pending 0x26073d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::GetTypeId() const {
    /* XP2 assembly
    0x26073d0: mov    eax,DWORD PTR [rdi+0x8]
    0x26073d3: ret
    */
    throw "TODO: reconstruct 0x26073d0";
}
// XP2 pending 0x26073e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::GetTypeName() const {
    /* XP2 assembly
    0x26073e0: lea    rax,[rip+0x89c20b]        # 2ea35f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdec2>
    0x26073e7: ret
    */
    throw "TODO: reconstruct 0x26073e0";
}
// XP2 pending 0x26073f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x26073f0: ret
    */
    throw "TODO: reconstruct 0x26073f0";
}
// XP2 pending 0x2607400
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2607400: mov    al,0x1
    0x2607402: ret
    */
    throw "TODO: reconstruct 0x2607400";
}
// XP2 pending 0x2607410
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2607410: push   r15
    0x2607412: push   r14
    0x2607414: push   rbx
    0x2607415: sub    rsp,0x20
    0x2607419: mov    r14,rdx
    0x260741c: mov    rbx,rdi
    0x260741f: lea    r15,[rsp+0x8]
    0x2607424: mov    rdi,r15
    0x2607427: call   1f06310 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::Allocator()@plt>
    0x260742c: lea    rdi,[rsp+0x10]
    0x2607431: mov    rsi,r15
    0x2607434: call   1f0f9b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure> const&)@plt>
    0x2607439: mov    rdi,QWORD PTR [rsp+0x10]
    0x260743e: test   rdi,rdi
    0x2607441: je     2607466
    0x2607443: mov    rsi,r14
    0x2607446: call   1e3d3a0 <GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260744b: mov    rax,QWORD PTR [rsp+0x10]
    0x2607450: mov    QWORD PTR [rbx],rax
    0x2607453: mov    rax,QWORD PTR [rsp+0x18]
    0x2607458: mov    QWORD PTR [rbx+0x8],rax
    0x260745c: xorps  xmm0,xmm0
    0x260745f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2607464: jmp    260746c
    0x2607466: xorps  xmm0,xmm0
    0x2607469: movups XMMWORD PTR [rbx],xmm0
    0x260746c: lea    rdi,[rsp+0x10]
    0x2607471: call   1ec9dd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::~shared_ptr()@plt>
    0x2607476: lea    rdi,[rsp+0x8]
    0x260747b: call   1e4c8e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::~Allocator()@plt>
    0x2607480: mov    rax,rbx
    0x2607483: add    rsp,0x20
    0x2607487: pop    rbx
    0x2607488: pop    r14
    0x260748a: pop    r15
    0x260748c: ret
    0x260748d: mov    rbx,rax
    0x2607490: lea    rdi,[rsp+0x10]
    0x2607495: call   1ec9dd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::~shared_ptr()@plt>
    0x260749a: jmp    260749f
    0x260749c: mov    rbx,rax
    0x260749f: lea    rdi,[rsp+0x8]
    0x26074a4: call   1e4c8e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::~Allocator()@plt>
    0x26074a9: mov    rdi,rbx
    0x26074ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2607410";
}
// XP2 pending 0x26074c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26074c0: xor    eax,eax
    0x26074c2: cmp    QWORD PTR [rsi],0x0
    0x26074c6: sete   al
    0x26074c9: lea    eax,[rax+rax*4]
    0x26074cc: ret
    */
    throw "TODO: reconstruct 0x26074c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>
// XP2 pending 0x249fcd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::EffectFactory() {
    /* XP2 assembly
    0x249fcd0: push   r14
    0x249fcd2: push   rbx
    0x249fcd3: push   rax
    0x249fcd4: mov    rbx,rdi
    0x249fcd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249fcdc: mov    rax,QWORD PTR [rip+0x167b5ad]        # 3b1b290 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>+0xa0268>
    0x249fce3: add    rax,0x10
    0x249fce7: mov    QWORD PTR [rbx],rax
    0x249fcea: lea    rdi,[rip+0x972f52]        # 2e12c43 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1193>
    0x249fcf1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x249fcf6: mov    DWORD PTR [rbx+0x8],eax
    0x249fcf9: add    rsp,0x8
    0x249fcfd: pop    rbx
    0x249fcfe: pop    r14
    0x249fd00: ret
    0x249fd01: mov    r14,rax
    0x249fd04: mov    rdi,rbx
    0x249fd07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249fd0c: mov    rdi,r14
    0x249fd0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249fcd0";
}
// XP2 pending 0x249fdf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::~EffectFactory() {
    /* XP2 assembly
    0x249fdf0: push   rbx
    0x249fdf1: mov    rbx,rdi
    0x249fdf4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249fdf9: mov    rdi,rbx
    0x249fdfc: pop    rbx
    0x249fdfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x249fdf0";
}
// XP2 pending 0x249fe10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::GetTypeId() const {
    /* XP2 assembly
    0x249fe10: mov    eax,DWORD PTR [rdi+0x8]
    0x249fe13: ret
    */
    throw "TODO: reconstruct 0x249fe10";
}
// XP2 pending 0x249fe20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::GetTypeName() const {
    /* XP2 assembly
    0x249fe20: lea    rax,[rip+0x972e1c]        # 2e12c43 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1193>
    0x249fe27: ret
    */
    throw "TODO: reconstruct 0x249fe20";
}
// XP2 pending 0x249fe30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x249fe30: ret
    */
    throw "TODO: reconstruct 0x249fe30";
}
// XP2 pending 0x249fe40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x249fe40: mov    al,0x1
    0x249fe42: ret
    */
    throw "TODO: reconstruct 0x249fe40";
}
// XP2 pending 0x249fe50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x249fe50: push   r15
    0x249fe52: push   r14
    0x249fe54: push   rbx
    0x249fe55: sub    rsp,0x20
    0x249fe59: mov    r14,rdx
    0x249fe5c: mov    rbx,rdi
    0x249fe5f: lea    r15,[rsp+0x8]
    0x249fe64: mov    rdi,r15
    0x249fe67: call   1e0b0b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::Allocator()@plt>
    0x249fe6c: lea    rdi,[rsp+0x10]
    0x249fe71: mov    rsi,r15
    0x249fe74: call   1ec1fa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier> const&)@plt>
    0x249fe79: mov    rdi,QWORD PTR [rsp+0x10]
    0x249fe7e: test   rdi,rdi
    0x249fe81: je     249fea6
    0x249fe83: mov    rsi,r14
    0x249fe86: call   1e6c940 <GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249fe8b: mov    rax,QWORD PTR [rsp+0x10]
    0x249fe90: mov    QWORD PTR [rbx],rax
    0x249fe93: mov    rax,QWORD PTR [rsp+0x18]
    0x249fe98: mov    QWORD PTR [rbx+0x8],rax
    0x249fe9c: xorps  xmm0,xmm0
    0x249fe9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x249fea4: jmp    249feac
    0x249fea6: xorps  xmm0,xmm0
    0x249fea9: movups XMMWORD PTR [rbx],xmm0
    0x249feac: lea    rdi,[rsp+0x10]
    0x249feb1: call   1e04ae0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::~shared_ptr()@plt>
    0x249feb6: lea    rdi,[rsp+0x8]
    0x249febb: call   1e9fad0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::~Allocator()@plt>
    0x249fec0: mov    rax,rbx
    0x249fec3: add    rsp,0x20
    0x249fec7: pop    rbx
    0x249fec8: pop    r14
    0x249feca: pop    r15
    0x249fecc: ret
    0x249fecd: mov    rbx,rax
    0x249fed0: lea    rdi,[rsp+0x10]
    0x249fed5: call   1e04ae0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::~shared_ptr()@plt>
    0x249feda: jmp    249fedf
    0x249fedc: mov    rbx,rax
    0x249fedf: lea    rdi,[rsp+0x8]
    0x249fee4: call   1e9fad0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::~Allocator()@plt>
    0x249fee9: mov    rdi,rbx
    0x249feec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x249fe50";
}
// XP2 pending 0x249ff00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x249ff00: xor    eax,eax
    0x249ff02: cmp    QWORD PTR [rsi],0x0
    0x249ff06: sete   al
    0x249ff09: lea    eax,[rax+rax*4]
    0x249ff0c: ret
    */
    throw "TODO: reconstruct 0x249ff00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>
// XP2 pending 0x2590260
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::EffectFactory() {
    /* XP2 assembly
    0x2590260: push   r14
    0x2590262: push   rbx
    0x2590263: push   rax
    0x2590264: mov    rbx,rdi
    0x2590267: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259026c: mov    rax,QWORD PTR [rip+0x159125d]        # 3b214d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>+0x8bea8>
    0x2590273: add    rax,0x10
    0x2590277: mov    QWORD PTR [rbx],rax
    0x259027a: lea    rdi,[rip+0x90ea28]        # 2e9eca9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9579>
    0x2590281: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2590286: mov    DWORD PTR [rbx+0x8],eax
    0x2590289: add    rsp,0x8
    0x259028d: pop    rbx
    0x259028e: pop    r14
    0x2590290: ret
    0x2590291: mov    r14,rax
    0x2590294: mov    rdi,rbx
    0x2590297: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259029c: mov    rdi,r14
    0x259029f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2590260";
}
// XP2 pending 0x2590380
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2590380: push   rbx
    0x2590381: mov    rbx,rdi
    0x2590384: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2590389: mov    rdi,rbx
    0x259038c: pop    rbx
    0x259038d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2590380";
}
// XP2 pending 0x25903a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25903a0: mov    eax,DWORD PTR [rdi+0x8]
    0x25903a3: ret
    */
    throw "TODO: reconstruct 0x25903a0";
}
// XP2 pending 0x25903b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25903b0: lea    rax,[rip+0x90e8f2]        # 2e9eca9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9579>
    0x25903b7: ret
    */
    throw "TODO: reconstruct 0x25903b0";
}
// XP2 pending 0x25903c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25903c0: ret
    */
    throw "TODO: reconstruct 0x25903c0";
}
// XP2 pending 0x25903d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25903d0: mov    al,0x1
    0x25903d2: ret
    */
    throw "TODO: reconstruct 0x25903d0";
}
// XP2 pending 0x25903e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25903e0: push   r15
    0x25903e2: push   r14
    0x25903e4: push   rbx
    0x25903e5: sub    rsp,0x20
    0x25903e9: mov    r14,rdx
    0x25903ec: mov    rbx,rdi
    0x25903ef: lea    r15,[rsp+0x8]
    0x25903f4: mov    rdi,r15
    0x25903f7: call   1e2aea0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::Allocator()@plt>
    0x25903fc: lea    rdi,[rsp+0x10]
    0x2590401: mov    rsi,r15
    0x2590404: call   1ea4730 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier> const&)@plt>
    0x2590409: mov    rdi,QWORD PTR [rsp+0x10]
    0x259040e: test   rdi,rdi
    0x2590411: je     2590436
    0x2590413: mov    rsi,r14
    0x2590416: call   1fa47a0 <GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259041b: mov    rax,QWORD PTR [rsp+0x10]
    0x2590420: mov    QWORD PTR [rbx],rax
    0x2590423: mov    rax,QWORD PTR [rsp+0x18]
    0x2590428: mov    QWORD PTR [rbx+0x8],rax
    0x259042c: xorps  xmm0,xmm0
    0x259042f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2590434: jmp    259043c
    0x2590436: xorps  xmm0,xmm0
    0x2590439: movups XMMWORD PTR [rbx],xmm0
    0x259043c: lea    rdi,[rsp+0x10]
    0x2590441: call   1dfe870 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::~shared_ptr()@plt>
    0x2590446: lea    rdi,[rsp+0x8]
    0x259044b: call   1e75ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::~Allocator()@plt>
    0x2590450: mov    rax,rbx
    0x2590453: add    rsp,0x20
    0x2590457: pop    rbx
    0x2590458: pop    r14
    0x259045a: pop    r15
    0x259045c: ret
    0x259045d: mov    rbx,rax
    0x2590460: lea    rdi,[rsp+0x10]
    0x2590465: call   1dfe870 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::~shared_ptr()@plt>
    0x259046a: jmp    259046f
    0x259046c: mov    rbx,rax
    0x259046f: lea    rdi,[rsp+0x8]
    0x2590474: call   1e75ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::~Allocator()@plt>
    0x2590479: mov    rdi,rbx
    0x259047c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25903e0";
}
// XP2 pending 0x2590490
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2590490: xor    eax,eax
    0x2590492: cmp    QWORD PTR [rsi],0x0
    0x2590496: sete   al
    0x2590499: lea    eax,[rax+rax*4]
    0x259049c: ret
    */
    throw "TODO: reconstruct 0x2590490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>
// XP2 pending 0x24a0230
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::EffectFactory() {
    /* XP2 assembly
    0x24a0230: push   r14
    0x24a0232: push   rbx
    0x24a0233: push   rax
    0x24a0234: mov    rbx,rdi
    0x24a0237: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a023c: mov    rax,QWORD PTR [rip+0x1676ded]        # 3b17030 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>+0x9bf48>
    0x24a0243: add    rax,0x10
    0x24a0247: mov    QWORD PTR [rbx],rax
    0x24a024a: lea    rdi,[rip+0x9f81f5]        # 2e98446 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2d16>
    0x24a0251: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a0256: mov    DWORD PTR [rbx+0x8],eax
    0x24a0259: add    rsp,0x8
    0x24a025d: pop    rbx
    0x24a025e: pop    r14
    0x24a0260: ret
    0x24a0261: mov    r14,rax
    0x24a0264: mov    rdi,rbx
    0x24a0267: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a026c: mov    rdi,r14
    0x24a026f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a0230";
}
// XP2 pending 0x24a0350
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::~EffectFactory() {
    /* XP2 assembly
    0x24a0350: push   rbx
    0x24a0351: mov    rbx,rdi
    0x24a0354: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a0359: mov    rdi,rbx
    0x24a035c: pop    rbx
    0x24a035d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a0350";
}
// XP2 pending 0x24a0370
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::GetTypeId() const {
    /* XP2 assembly
    0x24a0370: mov    eax,DWORD PTR [rdi+0x8]
    0x24a0373: ret
    */
    throw "TODO: reconstruct 0x24a0370";
}
// XP2 pending 0x24a0380
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::GetTypeName() const {
    /* XP2 assembly
    0x24a0380: lea    rax,[rip+0x9f80bf]        # 2e98446 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2d16>
    0x24a0387: ret
    */
    throw "TODO: reconstruct 0x24a0380";
}
// XP2 pending 0x24a0390
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a0390: ret
    */
    throw "TODO: reconstruct 0x24a0390";
}
// XP2 pending 0x24a03a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a03a0: mov    al,0x1
    0x24a03a2: ret
    */
    throw "TODO: reconstruct 0x24a03a0";
}
// XP2 pending 0x24a03b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a03b0: push   r15
    0x24a03b2: push   r14
    0x24a03b4: push   rbx
    0x24a03b5: sub    rsp,0x20
    0x24a03b9: mov    r14,rdx
    0x24a03bc: mov    rbx,rdi
    0x24a03bf: lea    r15,[rsp+0x8]
    0x24a03c4: mov    rdi,r15
    0x24a03c7: call   1f33c20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::Allocator()@plt>
    0x24a03cc: lea    rdi,[rsp+0x10]
    0x24a03d1: mov    rsi,r15
    0x24a03d4: call   1f36c10 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower> const&)@plt>
    0x24a03d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a03de: test   rdi,rdi
    0x24a03e1: je     24a0406
    0x24a03e3: mov    rsi,r14
    0x24a03e6: call   1fa0a10 <GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a03eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24a03f0: mov    QWORD PTR [rbx],rax
    0x24a03f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24a03f8: mov    QWORD PTR [rbx+0x8],rax
    0x24a03fc: xorps  xmm0,xmm0
    0x24a03ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a0404: jmp    24a040c
    0x24a0406: xorps  xmm0,xmm0
    0x24a0409: movups XMMWORD PTR [rbx],xmm0
    0x24a040c: lea    rdi,[rsp+0x10]
    0x24a0411: call   1f220e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::~shared_ptr()@plt>
    0x24a0416: lea    rdi,[rsp+0x8]
    0x24a041b: call   1e78c90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::~Allocator()@plt>
    0x24a0420: mov    rax,rbx
    0x24a0423: add    rsp,0x20
    0x24a0427: pop    rbx
    0x24a0428: pop    r14
    0x24a042a: pop    r15
    0x24a042c: ret
    0x24a042d: mov    rbx,rax
    0x24a0430: lea    rdi,[rsp+0x10]
    0x24a0435: call   1f220e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::~shared_ptr()@plt>
    0x24a043a: jmp    24a043f
    0x24a043c: mov    rbx,rax
    0x24a043f: lea    rdi,[rsp+0x8]
    0x24a0444: call   1e78c90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::~Allocator()@plt>
    0x24a0449: mov    rdi,rbx
    0x24a044c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a03b0";
}
// XP2 pending 0x24a0460
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a0460: xor    eax,eax
    0x24a0462: cmp    QWORD PTR [rsi],0x0
    0x24a0466: sete   al
    0x24a0469: lea    eax,[rax+rax*4]
    0x24a046c: ret
    */
    throw "TODO: reconstruct 0x24a0460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>
// XP2 pending 0x24a07d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::EffectFactory() {
    /* XP2 assembly
    0x24a07d0: push   r14
    0x24a07d2: push   rbx
    0x24a07d3: push   rax
    0x24a07d4: mov    rbx,rdi
    0x24a07d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a07dc: mov    rax,QWORD PTR [rip+0x167ed15]        # 3b1f4f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>+0xa4350>
    0x24a07e3: add    rax,0x10
    0x24a07e7: mov    QWORD PTR [rbx],rax
    0x24a07ea: lea    rdi,[rip+0x9f7c89]        # 2e9847a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2d4a>
    0x24a07f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a07f6: mov    DWORD PTR [rbx+0x8],eax
    0x24a07f9: add    rsp,0x8
    0x24a07fd: pop    rbx
    0x24a07fe: pop    r14
    0x24a0800: ret
    0x24a0801: mov    r14,rax
    0x24a0804: mov    rdi,rbx
    0x24a0807: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a080c: mov    rdi,r14
    0x24a080f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a07d0";
}
// XP2 pending 0x24a08f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::~EffectFactory() {
    /* XP2 assembly
    0x24a08f0: push   rbx
    0x24a08f1: mov    rbx,rdi
    0x24a08f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a08f9: mov    rdi,rbx
    0x24a08fc: pop    rbx
    0x24a08fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a08f0";
}
// XP2 pending 0x24a0910
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::GetTypeId() const {
    /* XP2 assembly
    0x24a0910: mov    eax,DWORD PTR [rdi+0x8]
    0x24a0913: ret
    */
    throw "TODO: reconstruct 0x24a0910";
}
// XP2 pending 0x24a0920
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::GetTypeName() const {
    /* XP2 assembly
    0x24a0920: lea    rax,[rip+0x9f7b53]        # 2e9847a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2d4a>
    0x24a0927: ret
    */
    throw "TODO: reconstruct 0x24a0920";
}
// XP2 pending 0x24a0930
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a0930: ret
    */
    throw "TODO: reconstruct 0x24a0930";
}
// XP2 pending 0x24a0940
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a0940: mov    al,0x1
    0x24a0942: ret
    */
    throw "TODO: reconstruct 0x24a0940";
}
// XP2 pending 0x24a0950
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a0950: push   r15
    0x24a0952: push   r14
    0x24a0954: push   rbx
    0x24a0955: sub    rsp,0x20
    0x24a0959: mov    r14,rdx
    0x24a095c: mov    rbx,rdi
    0x24a095f: lea    r15,[rsp+0x8]
    0x24a0964: mov    rdi,r15
    0x24a0967: call   1ed7540 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::Allocator()@plt>
    0x24a096c: lea    rdi,[rsp+0x10]
    0x24a0971: mov    rsi,r15
    0x24a0974: call   1e7f140 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity> const&)@plt>
    0x24a0979: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a097e: test   rdi,rdi
    0x24a0981: je     24a09a6
    0x24a0983: mov    rsi,r14
    0x24a0986: call   1e1e160 <GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a098b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a0990: mov    QWORD PTR [rbx],rax
    0x24a0993: mov    rax,QWORD PTR [rsp+0x18]
    0x24a0998: mov    QWORD PTR [rbx+0x8],rax
    0x24a099c: xorps  xmm0,xmm0
    0x24a099f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a09a4: jmp    24a09ac
    0x24a09a6: xorps  xmm0,xmm0
    0x24a09a9: movups XMMWORD PTR [rbx],xmm0
    0x24a09ac: lea    rdi,[rsp+0x10]
    0x24a09b1: call   1e1c9b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::~shared_ptr()@plt>
    0x24a09b6: lea    rdi,[rsp+0x8]
    0x24a09bb: call   1f79140 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::~Allocator()@plt>
    0x24a09c0: mov    rax,rbx
    0x24a09c3: add    rsp,0x20
    0x24a09c7: pop    rbx
    0x24a09c8: pop    r14
    0x24a09ca: pop    r15
    0x24a09cc: ret
    0x24a09cd: mov    rbx,rax
    0x24a09d0: lea    rdi,[rsp+0x10]
    0x24a09d5: call   1e1c9b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::~shared_ptr()@plt>
    0x24a09da: jmp    24a09df
    0x24a09dc: mov    rbx,rax
    0x24a09df: lea    rdi,[rsp+0x8]
    0x24a09e4: call   1f79140 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::~Allocator()@plt>
    0x24a09e9: mov    rdi,rbx
    0x24a09ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a0950";
}
// XP2 pending 0x24a0a00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a0a00: xor    eax,eax
    0x24a0a02: cmp    QWORD PTR [rsi],0x0
    0x24a0a06: sete   al
    0x24a0a09: lea    eax,[rax+rax*4]
    0x24a0a0c: ret
    */
    throw "TODO: reconstruct 0x24a0a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>
// XP2 pending 0x24a0d30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::EffectFactory() {
    /* XP2 assembly
    0x24a0d30: push   r14
    0x24a0d32: push   rbx
    0x24a0d33: push   rax
    0x24a0d34: mov    rbx,rdi
    0x24a0d37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a0d3c: mov    rax,QWORD PTR [rip+0x1668c1d]        # 3b09960 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>+0x8e6f8>
    0x24a0d43: add    rax,0x10
    0x24a0d47: mov    QWORD PTR [rbx],rax
    0x24a0d4a: lea    rdi,[rip+0x9f776f]        # 2e984c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2d90>
    0x24a0d51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a0d56: mov    DWORD PTR [rbx+0x8],eax
    0x24a0d59: add    rsp,0x8
    0x24a0d5d: pop    rbx
    0x24a0d5e: pop    r14
    0x24a0d60: ret
    0x24a0d61: mov    r14,rax
    0x24a0d64: mov    rdi,rbx
    0x24a0d67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a0d6c: mov    rdi,r14
    0x24a0d6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a0d30";
}
// XP2 pending 0x24a0e50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::~EffectFactory() {
    /* XP2 assembly
    0x24a0e50: push   rbx
    0x24a0e51: mov    rbx,rdi
    0x24a0e54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a0e59: mov    rdi,rbx
    0x24a0e5c: pop    rbx
    0x24a0e5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a0e50";
}
// XP2 pending 0x24a0e70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::GetTypeId() const {
    /* XP2 assembly
    0x24a0e70: mov    eax,DWORD PTR [rdi+0x8]
    0x24a0e73: ret
    */
    throw "TODO: reconstruct 0x24a0e70";
}
// XP2 pending 0x24a0e80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::GetTypeName() const {
    /* XP2 assembly
    0x24a0e80: lea    rax,[rip+0x9f7639]        # 2e984c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2d90>
    0x24a0e87: ret
    */
    throw "TODO: reconstruct 0x24a0e80";
}
// XP2 pending 0x24a0e90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a0e90: ret
    */
    throw "TODO: reconstruct 0x24a0e90";
}
// XP2 pending 0x24a0ea0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a0ea0: mov    al,0x1
    0x24a0ea2: ret
    */
    throw "TODO: reconstruct 0x24a0ea0";
}
// XP2 pending 0x24a0eb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a0eb0: push   r15
    0x24a0eb2: push   r14
    0x24a0eb4: push   rbx
    0x24a0eb5: sub    rsp,0x20
    0x24a0eb9: mov    r14,rdx
    0x24a0ebc: mov    rbx,rdi
    0x24a0ebf: lea    r15,[rsp+0x8]
    0x24a0ec4: mov    rdi,r15
    0x24a0ec7: call   1efbb20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::Allocator()@plt>
    0x24a0ecc: lea    rdi,[rsp+0x10]
    0x24a0ed1: mov    rsi,r15
    0x24a0ed4: call   1f74eb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile> const&)@plt>
    0x24a0ed9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a0ede: test   rdi,rdi
    0x24a0ee1: je     24a0f06
    0x24a0ee3: mov    rsi,r14
    0x24a0ee6: call   1e3ca20 <GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a0eeb: mov    rax,QWORD PTR [rsp+0x10]
    0x24a0ef0: mov    QWORD PTR [rbx],rax
    0x24a0ef3: mov    rax,QWORD PTR [rsp+0x18]
    0x24a0ef8: mov    QWORD PTR [rbx+0x8],rax
    0x24a0efc: xorps  xmm0,xmm0
    0x24a0eff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a0f04: jmp    24a0f0c
    0x24a0f06: xorps  xmm0,xmm0
    0x24a0f09: movups XMMWORD PTR [rbx],xmm0
    0x24a0f0c: lea    rdi,[rsp+0x10]
    0x24a0f11: call   1e215a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::~shared_ptr()@plt>
    0x24a0f16: lea    rdi,[rsp+0x8]
    0x24a0f1b: call   1e49b30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::~Allocator()@plt>
    0x24a0f20: mov    rax,rbx
    0x24a0f23: add    rsp,0x20
    0x24a0f27: pop    rbx
    0x24a0f28: pop    r14
    0x24a0f2a: pop    r15
    0x24a0f2c: ret
    0x24a0f2d: mov    rbx,rax
    0x24a0f30: lea    rdi,[rsp+0x10]
    0x24a0f35: call   1e215a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::~shared_ptr()@plt>
    0x24a0f3a: jmp    24a0f3f
    0x24a0f3c: mov    rbx,rax
    0x24a0f3f: lea    rdi,[rsp+0x8]
    0x24a0f44: call   1e49b30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::~Allocator()@plt>
    0x24a0f49: mov    rdi,rbx
    0x24a0f4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a0eb0";
}
// XP2 pending 0x24a0f60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a0f60: xor    eax,eax
    0x24a0f62: cmp    QWORD PTR [rsi],0x0
    0x24a0f66: sete   al
    0x24a0f69: lea    eax,[rax+rax*4]
    0x24a0f6c: ret
    */
    throw "TODO: reconstruct 0x24a0f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>
// XP2 pending 0x24a12d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::EffectFactory() {
    /* XP2 assembly
    0x24a12d0: push   r14
    0x24a12d2: push   rbx
    0x24a12d3: push   rax
    0x24a12d4: mov    rbx,rdi
    0x24a12d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a12dc: mov    rax,QWORD PTR [rip+0x168086d]        # 3b21b50 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>+0xa6828>
    0x24a12e3: add    rax,0x10
    0x24a12e7: mov    QWORD PTR [rbx],rax
    0x24a12ea: lea    rdi,[rip+0x9f7204]        # 2e984f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2dc5>
    0x24a12f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a12f6: mov    DWORD PTR [rbx+0x8],eax
    0x24a12f9: add    rsp,0x8
    0x24a12fd: pop    rbx
    0x24a12fe: pop    r14
    0x24a1300: ret
    0x24a1301: mov    r14,rax
    0x24a1304: mov    rdi,rbx
    0x24a1307: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a130c: mov    rdi,r14
    0x24a130f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a12d0";
}
// XP2 pending 0x24a13f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::~EffectFactory() {
    /* XP2 assembly
    0x24a13f0: push   rbx
    0x24a13f1: mov    rbx,rdi
    0x24a13f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a13f9: mov    rdi,rbx
    0x24a13fc: pop    rbx
    0x24a13fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a13f0";
}
// XP2 pending 0x24a1410
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::GetTypeId() const {
    /* XP2 assembly
    0x24a1410: mov    eax,DWORD PTR [rdi+0x8]
    0x24a1413: ret
    */
    throw "TODO: reconstruct 0x24a1410";
}
// XP2 pending 0x24a1420
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::GetTypeName() const {
    /* XP2 assembly
    0x24a1420: lea    rax,[rip+0x9f70ce]        # 2e984f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2dc5>
    0x24a1427: ret
    */
    throw "TODO: reconstruct 0x24a1420";
}
// XP2 pending 0x24a1430
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a1430: ret
    */
    throw "TODO: reconstruct 0x24a1430";
}
// XP2 pending 0x24a1440
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a1440: mov    al,0x1
    0x24a1442: ret
    */
    throw "TODO: reconstruct 0x24a1440";
}
// XP2 pending 0x24a1450
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a1450: push   r15
    0x24a1452: push   r14
    0x24a1454: push   rbx
    0x24a1455: sub    rsp,0x20
    0x24a1459: mov    r14,rdx
    0x24a145c: mov    rbx,rdi
    0x24a145f: lea    r15,[rsp+0x8]
    0x24a1464: mov    rdi,r15
    0x24a1467: call   1ebc3d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::Allocator()@plt>
    0x24a146c: lea    rdi,[rsp+0x10]
    0x24a1471: mov    rsi,r15
    0x24a1474: call   1e57ad0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity> const&)@plt>
    0x24a1479: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a147e: test   rdi,rdi
    0x24a1481: je     24a14a6
    0x24a1483: mov    rsi,r14
    0x24a1486: call   1f73b00 <GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a148b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a1490: mov    QWORD PTR [rbx],rax
    0x24a1493: mov    rax,QWORD PTR [rsp+0x18]
    0x24a1498: mov    QWORD PTR [rbx+0x8],rax
    0x24a149c: xorps  xmm0,xmm0
    0x24a149f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a14a4: jmp    24a14ac
    0x24a14a6: xorps  xmm0,xmm0
    0x24a14a9: movups XMMWORD PTR [rbx],xmm0
    0x24a14ac: lea    rdi,[rsp+0x10]
    0x24a14b1: call   1ee83a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::~shared_ptr()@plt>
    0x24a14b6: lea    rdi,[rsp+0x8]
    0x24a14bb: call   1eeca00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::~Allocator()@plt>
    0x24a14c0: mov    rax,rbx
    0x24a14c3: add    rsp,0x20
    0x24a14c7: pop    rbx
    0x24a14c8: pop    r14
    0x24a14ca: pop    r15
    0x24a14cc: ret
    0x24a14cd: mov    rbx,rax
    0x24a14d0: lea    rdi,[rsp+0x10]
    0x24a14d5: call   1ee83a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::~shared_ptr()@plt>
    0x24a14da: jmp    24a14df
    0x24a14dc: mov    rbx,rax
    0x24a14df: lea    rdi,[rsp+0x8]
    0x24a14e4: call   1eeca00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::~Allocator()@plt>
    0x24a14e9: mov    rdi,rbx
    0x24a14ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a1450";
}
// XP2 pending 0x24a1500
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a1500: xor    eax,eax
    0x24a1502: cmp    QWORD PTR [rsi],0x0
    0x24a1506: sete   al
    0x24a1509: lea    eax,[rax+rax*4]
    0x24a150c: ret
    */
    throw "TODO: reconstruct 0x24a1500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>
// XP2 pending 0x24a1830
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::EffectFactory() {
    /* XP2 assembly
    0x24a1830: push   r14
    0x24a1832: push   rbx
    0x24a1833: push   rax
    0x24a1834: mov    rbx,rdi
    0x24a1837: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a183c: mov    rax,QWORD PTR [rip+0x167d465]        # 3b1eca8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>+0xa38c0>
    0x24a1843: add    rax,0x10
    0x24a1847: mov    QWORD PTR [rbx],rax
    0x24a184a: lea    rdi,[rip+0x9f6ce4]        # 2e98535 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2e05>
    0x24a1851: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a1856: mov    DWORD PTR [rbx+0x8],eax
    0x24a1859: add    rsp,0x8
    0x24a185d: pop    rbx
    0x24a185e: pop    r14
    0x24a1860: ret
    0x24a1861: mov    r14,rax
    0x24a1864: mov    rdi,rbx
    0x24a1867: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a186c: mov    rdi,r14
    0x24a186f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a1830";
}
// XP2 pending 0x24a1950
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::~EffectFactory() {
    /* XP2 assembly
    0x24a1950: push   rbx
    0x24a1951: mov    rbx,rdi
    0x24a1954: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a1959: mov    rdi,rbx
    0x24a195c: pop    rbx
    0x24a195d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a1950";
}
// XP2 pending 0x24a1970
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::GetTypeId() const {
    /* XP2 assembly
    0x24a1970: mov    eax,DWORD PTR [rdi+0x8]
    0x24a1973: ret
    */
    throw "TODO: reconstruct 0x24a1970";
}
// XP2 pending 0x24a1980
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::GetTypeName() const {
    /* XP2 assembly
    0x24a1980: lea    rax,[rip+0x9f6bae]        # 2e98535 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2e05>
    0x24a1987: ret
    */
    throw "TODO: reconstruct 0x24a1980";
}
// XP2 pending 0x24a1990
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a1990: ret
    */
    throw "TODO: reconstruct 0x24a1990";
}
// XP2 pending 0x24a19a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a19a0: mov    al,0x1
    0x24a19a2: ret
    */
    throw "TODO: reconstruct 0x24a19a0";
}
// XP2 pending 0x24a19b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a19b0: push   r15
    0x24a19b2: push   r14
    0x24a19b4: push   rbx
    0x24a19b5: sub    rsp,0x20
    0x24a19b9: mov    r14,rdx
    0x24a19bc: mov    rbx,rdi
    0x24a19bf: lea    r15,[rsp+0x8]
    0x24a19c4: mov    rdi,r15
    0x24a19c7: call   1edf860 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::Allocator()@plt>
    0x24a19cc: lea    rdi,[rsp+0x10]
    0x24a19d1: mov    rsi,r15
    0x24a19d4: call   1fadaf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity> const&)@plt>
    0x24a19d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a19de: test   rdi,rdi
    0x24a19e1: je     24a1a06
    0x24a19e3: mov    rsi,r14
    0x24a19e6: call   1e21090 <GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a19eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24a19f0: mov    QWORD PTR [rbx],rax
    0x24a19f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24a19f8: mov    QWORD PTR [rbx+0x8],rax
    0x24a19fc: xorps  xmm0,xmm0
    0x24a19ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a1a04: jmp    24a1a0c
    0x24a1a06: xorps  xmm0,xmm0
    0x24a1a09: movups XMMWORD PTR [rbx],xmm0
    0x24a1a0c: lea    rdi,[rsp+0x10]
    0x24a1a11: call   1e5fc60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::~shared_ptr()@plt>
    0x24a1a16: lea    rdi,[rsp+0x8]
    0x24a1a1b: call   1e41690 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::~Allocator()@plt>
    0x24a1a20: mov    rax,rbx
    0x24a1a23: add    rsp,0x20
    0x24a1a27: pop    rbx
    0x24a1a28: pop    r14
    0x24a1a2a: pop    r15
    0x24a1a2c: ret
    0x24a1a2d: mov    rbx,rax
    0x24a1a30: lea    rdi,[rsp+0x10]
    0x24a1a35: call   1e5fc60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::~shared_ptr()@plt>
    0x24a1a3a: jmp    24a1a3f
    0x24a1a3c: mov    rbx,rax
    0x24a1a3f: lea    rdi,[rsp+0x8]
    0x24a1a44: call   1e41690 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::~Allocator()@plt>
    0x24a1a49: mov    rdi,rbx
    0x24a1a4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a19b0";
}
// XP2 pending 0x24a1a60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a1a60: xor    eax,eax
    0x24a1a62: cmp    QWORD PTR [rsi],0x0
    0x24a1a66: sete   al
    0x24a1a69: lea    eax,[rax+rax*4]
    0x24a1a6c: ret
    */
    throw "TODO: reconstruct 0x24a1a60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>
// XP2 pending 0x26077f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::EffectFactory() {
    /* XP2 assembly
    0x26077f0: push   r14
    0x26077f2: push   rbx
    0x26077f3: push   rax
    0x26077f4: mov    rbx,rdi
    0x26077f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26077fc: mov    rax,QWORD PTR [rip+0x1512a4d]        # 3b1a250 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>+0x77c58>
    0x2607803: add    rax,0x10
    0x2607807: mov    QWORD PTR [rbx],rax
    0x260780a: lea    rdi,[rip+0x89be15]        # 2ea3626 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdef6>
    0x2607811: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2607816: mov    DWORD PTR [rbx+0x8],eax
    0x2607819: add    rsp,0x8
    0x260781d: pop    rbx
    0x260781e: pop    r14
    0x2607820: ret
    0x2607821: mov    r14,rax
    0x2607824: mov    rdi,rbx
    0x2607827: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260782c: mov    rdi,r14
    0x260782f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26077f0";
}
// XP2 pending 0x2607910
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::~EffectFactory() {
    /* XP2 assembly
    0x2607910: push   rbx
    0x2607911: mov    rbx,rdi
    0x2607914: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2607919: mov    rdi,rbx
    0x260791c: pop    rbx
    0x260791d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2607910";
}
// XP2 pending 0x2607930
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::GetTypeId() const {
    /* XP2 assembly
    0x2607930: mov    eax,DWORD PTR [rdi+0x8]
    0x2607933: ret
    */
    throw "TODO: reconstruct 0x2607930";
}
// XP2 pending 0x2607940
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::GetTypeName() const {
    /* XP2 assembly
    0x2607940: lea    rax,[rip+0x89bcdf]        # 2ea3626 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdef6>
    0x2607947: ret
    */
    throw "TODO: reconstruct 0x2607940";
}
// XP2 pending 0x2607950
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2607950: ret
    */
    throw "TODO: reconstruct 0x2607950";
}
// XP2 pending 0x2607960
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2607960: mov    al,0x1
    0x2607962: ret
    */
    throw "TODO: reconstruct 0x2607960";
}
// XP2 pending 0x2607970
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2607970: push   r15
    0x2607972: push   r14
    0x2607974: push   rbx
    0x2607975: sub    rsp,0x20
    0x2607979: mov    r14,rdx
    0x260797c: mov    rbx,rdi
    0x260797f: lea    r15,[rsp+0x8]
    0x2607984: mov    rdi,r15
    0x2607987: call   1ea5ae0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::Allocator()@plt>
    0x260798c: lea    rdi,[rsp+0x10]
    0x2607991: mov    rsi,r15
    0x2607994: call   1e6c260 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic> const&)@plt>
    0x2607999: mov    rdi,QWORD PTR [rsp+0x10]
    0x260799e: test   rdi,rdi
    0x26079a1: je     26079c6
    0x26079a3: mov    rsi,r14
    0x26079a6: call   1e22a50 <GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26079ab: mov    rax,QWORD PTR [rsp+0x10]
    0x26079b0: mov    QWORD PTR [rbx],rax
    0x26079b3: mov    rax,QWORD PTR [rsp+0x18]
    0x26079b8: mov    QWORD PTR [rbx+0x8],rax
    0x26079bc: xorps  xmm0,xmm0
    0x26079bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26079c4: jmp    26079cc
    0x26079c6: xorps  xmm0,xmm0
    0x26079c9: movups XMMWORD PTR [rbx],xmm0
    0x26079cc: lea    rdi,[rsp+0x10]
    0x26079d1: call   1ed7110 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::~shared_ptr()@plt>
    0x26079d6: lea    rdi,[rsp+0x8]
    0x26079db: call   1f16520 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::~Allocator()@plt>
    0x26079e0: mov    rax,rbx
    0x26079e3: add    rsp,0x20
    0x26079e7: pop    rbx
    0x26079e8: pop    r14
    0x26079ea: pop    r15
    0x26079ec: ret
    0x26079ed: mov    rbx,rax
    0x26079f0: lea    rdi,[rsp+0x10]
    0x26079f5: call   1ed7110 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::~shared_ptr()@plt>
    0x26079fa: jmp    26079ff
    0x26079fc: mov    rbx,rax
    0x26079ff: lea    rdi,[rsp+0x8]
    0x2607a04: call   1f16520 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::~Allocator()@plt>
    0x2607a09: mov    rdi,rbx
    0x2607a0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2607970";
}
// XP2 pending 0x2607a20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2607a20: xor    eax,eax
    0x2607a22: cmp    QWORD PTR [rsi],0x0
    0x2607a26: sete   al
    0x2607a29: lea    eax,[rax+rax*4]
    0x2607a2c: ret
    */
    throw "TODO: reconstruct 0x2607a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>
// XP2 pending 0x2607d50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::EffectFactory() {
    /* XP2 assembly
    0x2607d50: push   r14
    0x2607d52: push   rbx
    0x2607d53: push   rax
    0x2607d54: mov    rbx,rdi
    0x2607d57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2607d5c: mov    rax,QWORD PTR [rip+0x15184dd]        # 3b20240 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>+0x7db88>
    0x2607d63: add    rax,0x10
    0x2607d67: mov    QWORD PTR [rbx],rax
    0x2607d6a: lea    rdi,[rip+0x89b8f5]        # 2ea3666 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdf36>
    0x2607d71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2607d76: mov    DWORD PTR [rbx+0x8],eax
    0x2607d79: add    rsp,0x8
    0x2607d7d: pop    rbx
    0x2607d7e: pop    r14
    0x2607d80: ret
    0x2607d81: mov    r14,rax
    0x2607d84: mov    rdi,rbx
    0x2607d87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2607d8c: mov    rdi,r14
    0x2607d8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2607d50";
}
// XP2 pending 0x2607e70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::~EffectFactory() {
    /* XP2 assembly
    0x2607e70: push   rbx
    0x2607e71: mov    rbx,rdi
    0x2607e74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2607e79: mov    rdi,rbx
    0x2607e7c: pop    rbx
    0x2607e7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2607e70";
}
// XP2 pending 0x2607e90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::GetTypeId() const {
    /* XP2 assembly
    0x2607e90: mov    eax,DWORD PTR [rdi+0x8]
    0x2607e93: ret
    */
    throw "TODO: reconstruct 0x2607e90";
}
// XP2 pending 0x2607ea0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::GetTypeName() const {
    /* XP2 assembly
    0x2607ea0: lea    rax,[rip+0x89b7bf]        # 2ea3666 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdf36>
    0x2607ea7: ret
    */
    throw "TODO: reconstruct 0x2607ea0";
}
// XP2 pending 0x2607eb0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2607eb0: ret
    */
    throw "TODO: reconstruct 0x2607eb0";
}
// XP2 pending 0x2607ec0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2607ec0: mov    al,0x1
    0x2607ec2: ret
    */
    throw "TODO: reconstruct 0x2607ec0";
}
// XP2 pending 0x2607ed0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2607ed0: push   r15
    0x2607ed2: push   r14
    0x2607ed4: push   rbx
    0x2607ed5: sub    rsp,0x20
    0x2607ed9: mov    r14,rdx
    0x2607edc: mov    rbx,rdi
    0x2607edf: lea    r15,[rsp+0x8]
    0x2607ee4: mov    rdi,r15
    0x2607ee7: call   1eab010 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::Allocator()@plt>
    0x2607eec: lea    rdi,[rsp+0x10]
    0x2607ef1: mov    rsi,r15
    0x2607ef4: call   1e40e00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational> const&)@plt>
    0x2607ef9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2607efe: test   rdi,rdi
    0x2607f01: je     2607f26
    0x2607f03: mov    rsi,r14
    0x2607f06: call   1e65610 <GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2607f0b: mov    rax,QWORD PTR [rsp+0x10]
    0x2607f10: mov    QWORD PTR [rbx],rax
    0x2607f13: mov    rax,QWORD PTR [rsp+0x18]
    0x2607f18: mov    QWORD PTR [rbx+0x8],rax
    0x2607f1c: xorps  xmm0,xmm0
    0x2607f1f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2607f24: jmp    2607f2c
    0x2607f26: xorps  xmm0,xmm0
    0x2607f29: movups XMMWORD PTR [rbx],xmm0
    0x2607f2c: lea    rdi,[rsp+0x10]
    0x2607f31: call   1ead960 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::~shared_ptr()@plt>
    0x2607f36: lea    rdi,[rsp+0x8]
    0x2607f3b: call   1e87900 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::~Allocator()@plt>
    0x2607f40: mov    rax,rbx
    0x2607f43: add    rsp,0x20
    0x2607f47: pop    rbx
    0x2607f48: pop    r14
    0x2607f4a: pop    r15
    0x2607f4c: ret
    0x2607f4d: mov    rbx,rax
    0x2607f50: lea    rdi,[rsp+0x10]
    0x2607f55: call   1ead960 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::~shared_ptr()@plt>
    0x2607f5a: jmp    2607f5f
    0x2607f5c: mov    rbx,rax
    0x2607f5f: lea    rdi,[rsp+0x8]
    0x2607f64: call   1e87900 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::~Allocator()@plt>
    0x2607f69: mov    rdi,rbx
    0x2607f6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2607ed0";
}
// XP2 pending 0x2607f80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2607f80: xor    eax,eax
    0x2607f82: cmp    QWORD PTR [rsi],0x0
    0x2607f86: sete   al
    0x2607f89: lea    eax,[rax+rax*4]
    0x2607f8c: ret
    */
    throw "TODO: reconstruct 0x2607f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>
// XP2 pending 0x24a1d90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::EffectFactory() {
    /* XP2 assembly
    0x24a1d90: push   r14
    0x24a1d92: push   rbx
    0x24a1d93: push   rax
    0x24a1d94: mov    rbx,rdi
    0x24a1d97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a1d9c: mov    rax,QWORD PTR [rip+0x166e775]        # 3b10518 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>+0x95070>
    0x24a1da3: add    rax,0x10
    0x24a1da7: mov    QWORD PTR [rbx],rax
    0x24a1daa: lea    rdi,[rip+0x9f67c0]        # 2e98571 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2e41>
    0x24a1db1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a1db6: mov    DWORD PTR [rbx+0x8],eax
    0x24a1db9: add    rsp,0x8
    0x24a1dbd: pop    rbx
    0x24a1dbe: pop    r14
    0x24a1dc0: ret
    0x24a1dc1: mov    r14,rax
    0x24a1dc4: mov    rdi,rbx
    0x24a1dc7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a1dcc: mov    rdi,r14
    0x24a1dcf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a1d90";
}
// XP2 pending 0x24a1eb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::~EffectFactory() {
    /* XP2 assembly
    0x24a1eb0: push   rbx
    0x24a1eb1: mov    rbx,rdi
    0x24a1eb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a1eb9: mov    rdi,rbx
    0x24a1ebc: pop    rbx
    0x24a1ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a1eb0";
}
// XP2 pending 0x24a1ed0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::GetTypeId() const {
    /* XP2 assembly
    0x24a1ed0: mov    eax,DWORD PTR [rdi+0x8]
    0x24a1ed3: ret
    */
    throw "TODO: reconstruct 0x24a1ed0";
}
// XP2 pending 0x24a1ee0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::GetTypeName() const {
    /* XP2 assembly
    0x24a1ee0: lea    rax,[rip+0x9f668a]        # 2e98571 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2e41>
    0x24a1ee7: ret
    */
    throw "TODO: reconstruct 0x24a1ee0";
}
// XP2 pending 0x24a1ef0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a1ef0: ret
    */
    throw "TODO: reconstruct 0x24a1ef0";
}
// XP2 pending 0x24a1f00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a1f00: mov    al,0x1
    0x24a1f02: ret
    */
    throw "TODO: reconstruct 0x24a1f00";
}
// XP2 pending 0x24a1f10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a1f10: push   r15
    0x24a1f12: push   r14
    0x24a1f14: push   rbx
    0x24a1f15: sub    rsp,0x20
    0x24a1f19: mov    r14,rdx
    0x24a1f1c: mov    rbx,rdi
    0x24a1f1f: lea    r15,[rsp+0x8]
    0x24a1f24: mov    rdi,r15
    0x24a1f27: call   1f82e70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::Allocator()@plt>
    0x24a1f2c: lea    rdi,[rsp+0x10]
    0x24a1f31: mov    rsi,r15
    0x24a1f34: call   1e41cd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitDistrictPercent> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitDistrictPercent> const&)@plt>
    0x24a1f39: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a1f3e: test   rdi,rdi
    0x24a1f41: je     24a1f66
    0x24a1f43: mov    rsi,r14
    0x24a1f46: call   1e1d2a0 <GameEffects::Effects::AdjustPlayerUnitDistrictPercent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a1f4b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a1f50: mov    QWORD PTR [rbx],rax
    0x24a1f53: mov    rax,QWORD PTR [rsp+0x18]
    0x24a1f58: mov    QWORD PTR [rbx+0x8],rax
    0x24a1f5c: xorps  xmm0,xmm0
    0x24a1f5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a1f64: jmp    24a1f6c
    0x24a1f66: xorps  xmm0,xmm0
    0x24a1f69: movups XMMWORD PTR [rbx],xmm0
    0x24a1f6c: lea    rdi,[rsp+0x10]
    0x24a1f71: call   1e8d590 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::~shared_ptr()@plt>
    0x24a1f76: lea    rdi,[rsp+0x8]
    0x24a1f7b: call   1e83a30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::~Allocator()@plt>
    0x24a1f80: mov    rax,rbx
    0x24a1f83: add    rsp,0x20
    0x24a1f87: pop    rbx
    0x24a1f88: pop    r14
    0x24a1f8a: pop    r15
    0x24a1f8c: ret
    0x24a1f8d: mov    rbx,rax
    0x24a1f90: lea    rdi,[rsp+0x10]
    0x24a1f95: call   1e8d590 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::~shared_ptr()@plt>
    0x24a1f9a: jmp    24a1f9f
    0x24a1f9c: mov    rbx,rax
    0x24a1f9f: lea    rdi,[rsp+0x8]
    0x24a1fa4: call   1e83a30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::~Allocator()@plt>
    0x24a1fa9: mov    rdi,rbx
    0x24a1fac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a1f10";
}
// XP2 pending 0x24a1fc0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a1fc0: xor    eax,eax
    0x24a1fc2: cmp    QWORD PTR [rsi],0x0
    0x24a1fc6: sete   al
    0x24a1fc9: lea    eax,[rax+rax*4]
    0x24a1fcc: ret
    */
    throw "TODO: reconstruct 0x24a1fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent>
// XP2 pending 0x25907c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::EffectFactory() {
    /* XP2 assembly
    0x25907c0: push   r14
    0x25907c2: push   rbx
    0x25907c3: push   rax
    0x25907c4: mov    rbx,rdi
    0x25907c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25907cc: mov    rax,QWORD PTR [rip+0x158b48d]        # 3b1bc60 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent>+0x86578>
    0x25907d3: add    rax,0x10
    0x25907d7: mov    QWORD PTR [rbx],rax
    0x25907da: lea    rdi,[rip+0x90e4f8]        # 2e9ecd9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x95a9>
    0x25907e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25907e6: mov    DWORD PTR [rbx+0x8],eax
    0x25907e9: add    rsp,0x8
    0x25907ed: pop    rbx
    0x25907ee: pop    r14
    0x25907f0: ret
    0x25907f1: mov    r14,rax
    0x25907f4: mov    rdi,rbx
    0x25907f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25907fc: mov    rdi,r14
    0x25907ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25907c0";
}
// XP2 pending 0x25908e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::~EffectFactory() {
    /* XP2 assembly
    0x25908e0: push   rbx
    0x25908e1: mov    rbx,rdi
    0x25908e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25908e9: mov    rdi,rbx
    0x25908ec: pop    rbx
    0x25908ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25908e0";
}
// XP2 pending 0x2590900
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::GetTypeId() const {
    /* XP2 assembly
    0x2590900: mov    eax,DWORD PTR [rdi+0x8]
    0x2590903: ret
    */
    throw "TODO: reconstruct 0x2590900";
}
// XP2 pending 0x2590910
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::GetTypeName() const {
    /* XP2 assembly
    0x2590910: lea    rax,[rip+0x90e3c2]        # 2e9ecd9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x95a9>
    0x2590917: ret
    */
    throw "TODO: reconstruct 0x2590910";
}
// XP2 pending 0x2590920
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2590920: ret
    */
    throw "TODO: reconstruct 0x2590920";
}
// XP2 pending 0x2590930
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2590930: mov    al,0x1
    0x2590932: ret
    */
    throw "TODO: reconstruct 0x2590930";
}
// XP2 pending 0x2590940
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2590940: push   r15
    0x2590942: push   r14
    0x2590944: push   rbx
    0x2590945: sub    rsp,0x20
    0x2590949: mov    r14,rdx
    0x259094c: mov    rbx,rdi
    0x259094f: lea    r15,[rsp+0x8]
    0x2590954: mov    rdi,r15
    0x2590957: call   1eaff40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::Allocator()@plt>
    0x259095c: lea    rdi,[rsp+0x10]
    0x2590961: mov    rsi,r15
    0x2590964: call   1eb6560 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitProjectPercent> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitProjectPercent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitProjectPercent> const&)@plt>
    0x2590969: mov    rdi,QWORD PTR [rsp+0x10]
    0x259096e: test   rdi,rdi
    0x2590971: je     2590996
    0x2590973: mov    rsi,r14
    0x2590976: call   1f70390 <GameEffects::Effects::AdjustPlayerUnitProjectPercent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259097b: mov    rax,QWORD PTR [rsp+0x10]
    0x2590980: mov    QWORD PTR [rbx],rax
    0x2590983: mov    rax,QWORD PTR [rsp+0x18]
    0x2590988: mov    QWORD PTR [rbx+0x8],rax
    0x259098c: xorps  xmm0,xmm0
    0x259098f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2590994: jmp    259099c
    0x2590996: xorps  xmm0,xmm0
    0x2590999: movups XMMWORD PTR [rbx],xmm0
    0x259099c: lea    rdi,[rsp+0x10]
    0x25909a1: call   1ebc860 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::~shared_ptr()@plt>
    0x25909a6: lea    rdi,[rsp+0x8]
    0x25909ab: call   1f76f10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::~Allocator()@plt>
    0x25909b0: mov    rax,rbx
    0x25909b3: add    rsp,0x20
    0x25909b7: pop    rbx
    0x25909b8: pop    r14
    0x25909ba: pop    r15
    0x25909bc: ret
    0x25909bd: mov    rbx,rax
    0x25909c0: lea    rdi,[rsp+0x10]
    0x25909c5: call   1ebc860 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::~shared_ptr()@plt>
    0x25909ca: jmp    25909cf
    0x25909cc: mov    rbx,rax
    0x25909cf: lea    rdi,[rsp+0x8]
    0x25909d4: call   1f76f10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::~Allocator()@plt>
    0x25909d9: mov    rdi,rbx
    0x25909dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2590940";
}
// XP2 pending 0x25909f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25909f0: xor    eax,eax
    0x25909f2: cmp    QWORD PTR [rsi],0x0
    0x25909f6: sete   al
    0x25909f9: lea    eax,[rax+rax*4]
    0x25909fc: ret
    */
    throw "TODO: reconstruct 0x25909f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>
// XP2 pending 0x24a22f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::EffectFactory() {
    /* XP2 assembly
    0x24a22f0: push   r14
    0x24a22f2: push   rbx
    0x24a22f3: push   rax
    0x24a22f4: mov    rbx,rdi
    0x24a22f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a22fc: mov    rax,QWORD PTR [rip+0x166b9dd]        # 3b0dce0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>+0x92778>
    0x24a2303: add    rax,0x10
    0x24a2307: mov    QWORD PTR [rbx],rax
    0x24a230a: lea    rdi,[rip+0x970fc1]        # 2e132d2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1822>
    0x24a2311: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a2316: mov    DWORD PTR [rbx+0x8],eax
    0x24a2319: add    rsp,0x8
    0x24a231d: pop    rbx
    0x24a231e: pop    r14
    0x24a2320: ret
    0x24a2321: mov    r14,rax
    0x24a2324: mov    rdi,rbx
    0x24a2327: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a232c: mov    rdi,r14
    0x24a232f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a22f0";
}
// XP2 pending 0x24a2410
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::~EffectFactory() {
    /* XP2 assembly
    0x24a2410: push   rbx
    0x24a2411: mov    rbx,rdi
    0x24a2414: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a2419: mov    rdi,rbx
    0x24a241c: pop    rbx
    0x24a241d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a2410";
}
// XP2 pending 0x24a2430
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::GetTypeId() const {
    /* XP2 assembly
    0x24a2430: mov    eax,DWORD PTR [rdi+0x8]
    0x24a2433: ret
    */
    throw "TODO: reconstruct 0x24a2430";
}
// XP2 pending 0x24a2440
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::GetTypeName() const {
    /* XP2 assembly
    0x24a2440: lea    rax,[rip+0x970e8b]        # 2e132d2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1822>
    0x24a2447: ret
    */
    throw "TODO: reconstruct 0x24a2440";
}
// XP2 pending 0x24a2450
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a2450: ret
    */
    throw "TODO: reconstruct 0x24a2450";
}
// XP2 pending 0x24a2460
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a2460: mov    al,0x1
    0x24a2462: ret
    */
    throw "TODO: reconstruct 0x24a2460";
}
// XP2 pending 0x24a2470
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a2470: push   r15
    0x24a2472: push   r14
    0x24a2474: push   rbx
    0x24a2475: sub    rsp,0x20
    0x24a2479: mov    r14,rdx
    0x24a247c: mov    rbx,rdi
    0x24a247f: lea    r15,[rsp+0x8]
    0x24a2484: mov    rdi,r15
    0x24a2487: call   1e09940 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::Allocator()@plt>
    0x24a248c: lea    rdi,[rsp+0x10]
    0x24a2491: mov    rsi,r15
    0x24a2494: call   1f491e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent> const&)@plt>
    0x24a2499: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a249e: test   rdi,rdi
    0x24a24a1: je     24a24c6
    0x24a24a3: mov    rsi,r14
    0x24a24a6: call   1eaf3f0 <GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a24ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24a24b0: mov    QWORD PTR [rbx],rax
    0x24a24b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24a24b8: mov    QWORD PTR [rbx+0x8],rax
    0x24a24bc: xorps  xmm0,xmm0
    0x24a24bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a24c4: jmp    24a24cc
    0x24a24c6: xorps  xmm0,xmm0
    0x24a24c9: movups XMMWORD PTR [rbx],xmm0
    0x24a24cc: lea    rdi,[rsp+0x10]
    0x24a24d1: call   1e97b90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::~shared_ptr()@plt>
    0x24a24d6: lea    rdi,[rsp+0x8]
    0x24a24db: call   1e1e6c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::~Allocator()@plt>
    0x24a24e0: mov    rax,rbx
    0x24a24e3: add    rsp,0x20
    0x24a24e7: pop    rbx
    0x24a24e8: pop    r14
    0x24a24ea: pop    r15
    0x24a24ec: ret
    0x24a24ed: mov    rbx,rax
    0x24a24f0: lea    rdi,[rsp+0x10]
    0x24a24f5: call   1e97b90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::~shared_ptr()@plt>
    0x24a24fa: jmp    24a24ff
    0x24a24fc: mov    rbx,rax
    0x24a24ff: lea    rdi,[rsp+0x8]
    0x24a2504: call   1e1e6c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::~Allocator()@plt>
    0x24a2509: mov    rdi,rbx
    0x24a250c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a2470";
}
// XP2 pending 0x24a2520
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a2520: xor    eax,eax
    0x24a2522: cmp    QWORD PTR [rsi],0x0
    0x24a2526: sete   al
    0x24a2529: lea    eax,[rax+rax*4]
    0x24a252c: ret
    */
    throw "TODO: reconstruct 0x24a2520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>
// XP2 pending 0x26082b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::EffectFactory() {
    /* XP2 assembly
    0x26082b0: push   r14
    0x26082b2: push   rbx
    0x26082b3: push   rax
    0x26082b4: mov    rbx,rdi
    0x26082b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26082bc: mov    rax,QWORD PTR [rip+0x1512f0d]        # 3b1b1d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>+0x78a58>
    0x26082c3: add    rax,0x10
    0x26082c7: mov    QWORD PTR [rbx],rax
    0x26082ca: lea    rdi,[rip+0x89b3da]        # 2ea36ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdf7b>
    0x26082d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26082d6: mov    DWORD PTR [rbx+0x8],eax
    0x26082d9: add    rsp,0x8
    0x26082dd: pop    rbx
    0x26082de: pop    r14
    0x26082e0: ret
    0x26082e1: mov    r14,rax
    0x26082e4: mov    rdi,rbx
    0x26082e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26082ec: mov    rdi,r14
    0x26082ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26082b0";
}
// XP2 pending 0x26083d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::~EffectFactory() {
    /* XP2 assembly
    0x26083d0: push   rbx
    0x26083d1: mov    rbx,rdi
    0x26083d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26083d9: mov    rdi,rbx
    0x26083dc: pop    rbx
    0x26083dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26083d0";
}
// XP2 pending 0x26083f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::GetTypeId() const {
    /* XP2 assembly
    0x26083f0: mov    eax,DWORD PTR [rdi+0x8]
    0x26083f3: ret
    */
    throw "TODO: reconstruct 0x26083f0";
}
// XP2 pending 0x2608400
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::GetTypeName() const {
    /* XP2 assembly
    0x2608400: lea    rax,[rip+0x89b2a4]        # 2ea36ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdf7b>
    0x2608407: ret
    */
    throw "TODO: reconstruct 0x2608400";
}
// XP2 pending 0x2608410
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2608410: mov    rdi,rsi
    0x2608413: jmp    1e4f860 <GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x2608410";
}
// XP2 pending 0x2608420
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2608420: mov    al,0x1
    0x2608422: ret
    */
    throw "TODO: reconstruct 0x2608420";
}
// XP2 pending 0x2608430
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2608430: push   r15
    0x2608432: push   r14
    0x2608434: push   rbx
    0x2608435: sub    rsp,0x20
    0x2608439: mov    r14,rdx
    0x260843c: mov    rbx,rdi
    0x260843f: lea    r15,[rsp+0x8]
    0x2608444: mov    rdi,r15
    0x2608447: call   1e72290 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::Allocator()@plt>
    0x260844c: lea    rdi,[rsp+0x10]
    0x2608451: mov    rsi,r15
    0x2608454: call   1fa5040 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount> const&)@plt>
    0x2608459: mov    rdi,QWORD PTR [rsp+0x10]
    0x260845e: test   rdi,rdi
    0x2608461: je     2608486
    0x2608463: mov    rsi,r14
    0x2608466: call   1ec1130 <GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260846b: mov    rax,QWORD PTR [rsp+0x10]
    0x2608470: mov    QWORD PTR [rbx],rax
    0x2608473: mov    rax,QWORD PTR [rsp+0x18]
    0x2608478: mov    QWORD PTR [rbx+0x8],rax
    0x260847c: xorps  xmm0,xmm0
    0x260847f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2608484: jmp    260848c
    0x2608486: xorps  xmm0,xmm0
    0x2608489: movups XMMWORD PTR [rbx],xmm0
    0x260848c: lea    rdi,[rsp+0x10]
    0x2608491: call   1ed2810 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::~shared_ptr()@plt>
    0x2608496: lea    rdi,[rsp+0x8]
    0x260849b: call   1e864f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::~Allocator()@plt>
    0x26084a0: mov    rax,rbx
    0x26084a3: add    rsp,0x20
    0x26084a7: pop    rbx
    0x26084a8: pop    r14
    0x26084aa: pop    r15
    0x26084ac: ret
    0x26084ad: mov    rbx,rax
    0x26084b0: lea    rdi,[rsp+0x10]
    0x26084b5: call   1ed2810 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::~shared_ptr()@plt>
    0x26084ba: jmp    26084bf
    0x26084bc: mov    rbx,rax
    0x26084bf: lea    rdi,[rsp+0x8]
    0x26084c4: call   1e864f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::~Allocator()@plt>
    0x26084c9: mov    rdi,rbx
    0x26084cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2608430";
}
// XP2 pending 0x26084e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26084e0: xor    eax,eax
    0x26084e2: cmp    QWORD PTR [rsi],0x0
    0x26084e6: sete   al
    0x26084e9: lea    eax,[rax+rax*4]
    0x26084ec: ret
    */
    throw "TODO: reconstruct 0x26084e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent>
// XP2 pending 0x24a2850
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::EffectFactory() {
    /* XP2 assembly
    0x24a2850: push   r14
    0x24a2852: push   rbx
    0x24a2853: push   rax
    0x24a2854: mov    rbx,rdi
    0x24a2857: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a285c: mov    rax,QWORD PTR [rip+0x167bfed]        # 3b1e850 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent>+0xa3228>
    0x24a2863: add    rax,0x10
    0x24a2867: mov    QWORD PTR [rbx],rax
    0x24a286a: lea    rdi,[rip+0x9f5d2b]        # 2e9859c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2e6c>
    0x24a2871: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a2876: mov    DWORD PTR [rbx+0x8],eax
    0x24a2879: add    rsp,0x8
    0x24a287d: pop    rbx
    0x24a287e: pop    r14
    0x24a2880: ret
    0x24a2881: mov    r14,rax
    0x24a2884: mov    rdi,rbx
    0x24a2887: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a288c: mov    rdi,r14
    0x24a288f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a2850";
}
// XP2 pending 0x24a2970
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::~EffectFactory() {
    /* XP2 assembly
    0x24a2970: push   rbx
    0x24a2971: mov    rbx,rdi
    0x24a2974: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a2979: mov    rdi,rbx
    0x24a297c: pop    rbx
    0x24a297d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a2970";
}
// XP2 pending 0x24a2990
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::GetTypeId() const {
    /* XP2 assembly
    0x24a2990: mov    eax,DWORD PTR [rdi+0x8]
    0x24a2993: ret
    */
    throw "TODO: reconstruct 0x24a2990";
}
// XP2 pending 0x24a29a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::GetTypeName() const {
    /* XP2 assembly
    0x24a29a0: lea    rax,[rip+0x9f5bf5]        # 2e9859c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2e6c>
    0x24a29a7: ret
    */
    throw "TODO: reconstruct 0x24a29a0";
}
// XP2 pending 0x24a29b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a29b0: ret
    */
    throw "TODO: reconstruct 0x24a29b0";
}
// XP2 pending 0x24a29c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a29c0: mov    al,0x1
    0x24a29c2: ret
    */
    throw "TODO: reconstruct 0x24a29c0";
}
// XP2 pending 0x24a29d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a29d0: push   r15
    0x24a29d2: push   r14
    0x24a29d4: push   rbx
    0x24a29d5: sub    rsp,0x20
    0x24a29d9: mov    r14,rdx
    0x24a29dc: mov    rbx,rdi
    0x24a29df: lea    r15,[rsp+0x8]
    0x24a29e4: mov    rdi,r15
    0x24a29e7: call   1e3a980 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::Allocator()@plt>
    0x24a29ec: lea    rdi,[rsp+0x10]
    0x24a29f1: mov    rsi,r15
    0x24a29f4: call   1f18ee0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitWonderPercent> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitWonderPercent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitWonderPercent> const&)@plt>
    0x24a29f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a29fe: test   rdi,rdi
    0x24a2a01: je     24a2a26
    0x24a2a03: mov    rsi,r14
    0x24a2a06: call   1f9fe30 <GameEffects::Effects::AdjustPlayerUnitWonderPercent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a2a0b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a2a10: mov    QWORD PTR [rbx],rax
    0x24a2a13: mov    rax,QWORD PTR [rsp+0x18]
    0x24a2a18: mov    QWORD PTR [rbx+0x8],rax
    0x24a2a1c: xorps  xmm0,xmm0
    0x24a2a1f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a2a24: jmp    24a2a2c
    0x24a2a26: xorps  xmm0,xmm0
    0x24a2a29: movups XMMWORD PTR [rbx],xmm0
    0x24a2a2c: lea    rdi,[rsp+0x10]
    0x24a2a31: call   1e7fa30 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::~shared_ptr()@plt>
    0x24a2a36: lea    rdi,[rsp+0x8]
    0x24a2a3b: call   1e7e9b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::~Allocator()@plt>
    0x24a2a40: mov    rax,rbx
    0x24a2a43: add    rsp,0x20
    0x24a2a47: pop    rbx
    0x24a2a48: pop    r14
    0x24a2a4a: pop    r15
    0x24a2a4c: ret
    0x24a2a4d: mov    rbx,rax
    0x24a2a50: lea    rdi,[rsp+0x10]
    0x24a2a55: call   1e7fa30 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::~shared_ptr()@plt>
    0x24a2a5a: jmp    24a2a5f
    0x24a2a5c: mov    rbx,rax
    0x24a2a5f: lea    rdi,[rsp+0x8]
    0x24a2a64: call   1e7e9b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::~Allocator()@plt>
    0x24a2a69: mov    rdi,rbx
    0x24a2a6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a29d0";
}
// XP2 pending 0x24a2a80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a2a80: xor    eax,eax
    0x24a2a82: cmp    QWORD PTR [rsi],0x0
    0x24a2a86: sete   al
    0x24a2a89: lea    eax,[rax+rax*4]
    0x24a2a8c: ret
    */
    throw "TODO: reconstruct 0x24a2a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>
// XP2 pending 0x24a2db0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>::EffectFactory() {
    /* XP2 assembly
    0x24a2db0: push   r14
    0x24a2db2: push   rbx
    0x24a2db3: push   rax
    0x24a2db4: mov    rbx,rdi
    0x24a2db7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a2dbc: mov    rax,QWORD PTR [rip+0x167a56d]        # 3b1d330 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>+0xa1c48>
    0x24a2dc3: add    rax,0x10
    0x24a2dc7: mov    QWORD PTR [rbx],rax
    0x24a2dca: lea    rdi,[rip+0x96f82c]        # 2e125fd <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb4d>
    0x24a2dd1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a2dd6: mov    DWORD PTR [rbx+0x8],eax
    0x24a2dd9: add    rsp,0x8
    0x24a2ddd: pop    rbx
    0x24a2dde: pop    r14
    0x24a2de0: ret
    0x24a2de1: mov    r14,rax
    0x24a2de4: mov    rdi,rbx
    0x24a2de7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a2dec: mov    rdi,r14
    0x24a2def: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a2db0";
}
// XP2 pending 0x24a2ed0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>::~EffectFactory() {
    /* XP2 assembly
    0x24a2ed0: push   rbx
    0x24a2ed1: mov    rbx,rdi
    0x24a2ed4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a2ed9: mov    rdi,rbx
    0x24a2edc: pop    rbx
    0x24a2edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a2ed0";
}
// XP2 pending 0x24a2ef0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>::GetTypeId() const {
    /* XP2 assembly
    0x24a2ef0: mov    eax,DWORD PTR [rdi+0x8]
    0x24a2ef3: ret
    */
    throw "TODO: reconstruct 0x24a2ef0";
}
// XP2 pending 0x24a2f00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>::GetTypeName() const {
    /* XP2 assembly
    0x24a2f00: lea    rax,[rip+0x96f6f6]        # 2e125fd <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb4d>
    0x24a2f07: ret
    */
    throw "TODO: reconstruct 0x24a2f00";
}
// XP2 pending 0x24a2f10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a2f10: ret
    */
    throw "TODO: reconstruct 0x24a2f10";
}
// XP2 pending 0x24a2f20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a2f20: mov    al,0x1
    0x24a2f22: ret
    */
    throw "TODO: reconstruct 0x24a2f20";
}
// XP2 pending 0x24a2f30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a2f30: push   r15
    0x24a2f32: push   r14
    0x24a2f34: push   rbx
    0x24a2f35: sub    rsp,0x20
    0x24a2f39: mov    r14,rdx
    0x24a2f3c: mov    rbx,rdi
    0x24a2f3f: lea    r15,[rsp+0x8]
    0x24a2f44: mov    rdi,r15
    0x24a2f47: call   1e1f910 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidBuilding>::Allocator()@plt>
    0x24a2f4c: lea    rdi,[rsp+0x10]
    0x24a2f51: mov    rsi,r15
    0x24a2f54: call   1f960a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerValidBuilding> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerValidBuilding>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidBuilding>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidBuilding> const&)@plt>
    0x24a2f59: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a2f5e: test   rdi,rdi
    0x24a2f61: je     24a2f86
    0x24a2f63: mov    rsi,r14
    0x24a2f66: call   1edf6a0 <GameEffects::Effects::AdjustPlayerValidBuilding::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a2f6b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a2f70: mov    QWORD PTR [rbx],rax
    0x24a2f73: mov    rax,QWORD PTR [rsp+0x18]
    0x24a2f78: mov    QWORD PTR [rbx+0x8],rax
    0x24a2f7c: xorps  xmm0,xmm0
    0x24a2f7f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a2f84: jmp    24a2f8c
    0x24a2f86: xorps  xmm0,xmm0
    0x24a2f89: movups XMMWORD PTR [rbx],xmm0
    0x24a2f8c: lea    rdi,[rsp+0x10]
    0x24a2f91: call   1ea94c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerValidBuilding>::~shared_ptr()@plt>
    0x24a2f96: lea    rdi,[rsp+0x8]
    0x24a2f9b: call   1eba8f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidBuilding>::~Allocator()@plt>
    0x24a2fa0: mov    rax,rbx
    0x24a2fa3: add    rsp,0x20
    0x24a2fa7: pop    rbx
    0x24a2fa8: pop    r14
    0x24a2faa: pop    r15
    0x24a2fac: ret
    0x24a2fad: mov    rbx,rax
    0x24a2fb0: lea    rdi,[rsp+0x10]
    0x24a2fb5: call   1ea94c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerValidBuilding>::~shared_ptr()@plt>
    0x24a2fba: jmp    24a2fbf
    0x24a2fbc: mov    rbx,rax
    0x24a2fbf: lea    rdi,[rsp+0x8]
    0x24a2fc4: call   1eba8f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidBuilding>::~Allocator()@plt>
    0x24a2fc9: mov    rdi,rbx
    0x24a2fcc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a2f30";
}
// XP2 pending 0x24a2fe0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a2fe0: xor    eax,eax
    0x24a2fe2: cmp    QWORD PTR [rsi],0x0
    0x24a2fe6: sete   al
    0x24a2fe9: lea    eax,[rax+rax*4]
    0x24a2fec: ret
    */
    throw "TODO: reconstruct 0x24a2fe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>
// XP2 pending 0x24a3310
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>::EffectFactory() {
    /* XP2 assembly
    0x24a3310: push   r14
    0x24a3312: push   rbx
    0x24a3313: push   rax
    0x24a3314: mov    rbx,rdi
    0x24a3317: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a331c: mov    rax,QWORD PTR [rip+0x1668725]        # 3b0ba48 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>+0x902a0>
    0x24a3323: add    rax,0x10
    0x24a3327: mov    QWORD PTR [rbx],rax
    0x24a332a: lea    rdi,[rip+0x9f52aa]        # 2e985db <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2eab>
    0x24a3331: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a3336: mov    DWORD PTR [rbx+0x8],eax
    0x24a3339: add    rsp,0x8
    0x24a333d: pop    rbx
    0x24a333e: pop    r14
    0x24a3340: ret
    0x24a3341: mov    r14,rax
    0x24a3344: mov    rdi,rbx
    0x24a3347: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a334c: mov    rdi,r14
    0x24a334f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a3310";
}
// XP2 pending 0x24a3430
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>::~EffectFactory() {
    /* XP2 assembly
    0x24a3430: push   rbx
    0x24a3431: mov    rbx,rdi
    0x24a3434: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a3439: mov    rdi,rbx
    0x24a343c: pop    rbx
    0x24a343d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a3430";
}
// XP2 pending 0x24a3450
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>::GetTypeId() const {
    /* XP2 assembly
    0x24a3450: mov    eax,DWORD PTR [rdi+0x8]
    0x24a3453: ret
    */
    throw "TODO: reconstruct 0x24a3450";
}
// XP2 pending 0x24a3460
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>::GetTypeName() const {
    /* XP2 assembly
    0x24a3460: lea    rax,[rip+0x9f5174]        # 2e985db <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2eab>
    0x24a3467: ret
    */
    throw "TODO: reconstruct 0x24a3460";
}
// XP2 pending 0x24a3470
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a3470: ret
    */
    throw "TODO: reconstruct 0x24a3470";
}
// XP2 pending 0x24a3480
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a3480: mov    al,0x1
    0x24a3482: ret
    */
    throw "TODO: reconstruct 0x24a3480";
}
// XP2 pending 0x24a3490
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a3490: push   r15
    0x24a3492: push   r14
    0x24a3494: push   rbx
    0x24a3495: sub    rsp,0x20
    0x24a3499: mov    r14,rdx
    0x24a349c: mov    rbx,rdi
    0x24a349f: lea    r15,[rsp+0x8]
    0x24a34a4: mov    rdi,r15
    0x24a34a7: call   1ec74c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidImprovement>::Allocator()@plt>
    0x24a34ac: lea    rdi,[rsp+0x10]
    0x24a34b1: mov    rsi,r15
    0x24a34b4: call   1e95960 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerValidImprovement> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerValidImprovement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidImprovement>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidImprovement> const&)@plt>
    0x24a34b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a34be: test   rdi,rdi
    0x24a34c1: je     24a34e6
    0x24a34c3: mov    rsi,r14
    0x24a34c6: call   1eb31c0 <GameEffects::Effects::AdjustPlayerValidImprovement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a34cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24a34d0: mov    QWORD PTR [rbx],rax
    0x24a34d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24a34d8: mov    QWORD PTR [rbx+0x8],rax
    0x24a34dc: xorps  xmm0,xmm0
    0x24a34df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a34e4: jmp    24a34ec
    0x24a34e6: xorps  xmm0,xmm0
    0x24a34e9: movups XMMWORD PTR [rbx],xmm0
    0x24a34ec: lea    rdi,[rsp+0x10]
    0x24a34f1: call   1f07730 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerValidImprovement>::~shared_ptr()@plt>
    0x24a34f6: lea    rdi,[rsp+0x8]
    0x24a34fb: call   1e44c90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidImprovement>::~Allocator()@plt>
    0x24a3500: mov    rax,rbx
    0x24a3503: add    rsp,0x20
    0x24a3507: pop    rbx
    0x24a3508: pop    r14
    0x24a350a: pop    r15
    0x24a350c: ret
    0x24a350d: mov    rbx,rax
    0x24a3510: lea    rdi,[rsp+0x10]
    0x24a3515: call   1f07730 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerValidImprovement>::~shared_ptr()@plt>
    0x24a351a: jmp    24a351f
    0x24a351c: mov    rbx,rax
    0x24a351f: lea    rdi,[rsp+0x8]
    0x24a3524: call   1e44c90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidImprovement>::~Allocator()@plt>
    0x24a3529: mov    rdi,rbx
    0x24a352c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a3490";
}
// XP2 pending 0x24a3540
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a3540: xor    eax,eax
    0x24a3542: cmp    QWORD PTR [rsi],0x0
    0x24a3546: sete   al
    0x24a3549: lea    eax,[rax+rax*4]
    0x24a354c: ret
    */
    throw "TODO: reconstruct 0x24a3540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>
// XP2 pending 0x24a3aa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>::EffectFactory() {
    /* XP2 assembly
    0x24a3aa0: push   r14
    0x24a3aa2: push   rbx
    0x24a3aa3: push   rax
    0x24a3aa4: mov    rbx,rdi
    0x24a3aa7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a3aac: mov    rax,QWORD PTR [rip+0x167098d]        # 3b14440 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>+0x98bd8>
    0x24a3ab3: add    rax,0x10
    0x24a3ab7: mov    QWORD PTR [rbx],rax
    0x24a3aba: lea    rdi,[rip+0x9f4b41]        # 2e98602 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2ed2>
    0x24a3ac1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a3ac6: mov    DWORD PTR [rbx+0x8],eax
    0x24a3ac9: add    rsp,0x8
    0x24a3acd: pop    rbx
    0x24a3ace: pop    r14
    0x24a3ad0: ret
    0x24a3ad1: mov    r14,rax
    0x24a3ad4: mov    rdi,rbx
    0x24a3ad7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a3adc: mov    rdi,r14
    0x24a3adf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a3aa0";
}
// XP2 pending 0x24a3bc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>::~EffectFactory() {
    /* XP2 assembly
    0x24a3bc0: push   rbx
    0x24a3bc1: mov    rbx,rdi
    0x24a3bc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a3bc9: mov    rdi,rbx
    0x24a3bcc: pop    rbx
    0x24a3bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a3bc0";
}
// XP2 pending 0x24a3be0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>::GetTypeId() const {
    /* XP2 assembly
    0x24a3be0: mov    eax,DWORD PTR [rdi+0x8]
    0x24a3be3: ret
    */
    throw "TODO: reconstruct 0x24a3be0";
}
// XP2 pending 0x24a3bf0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>::GetTypeName() const {
    /* XP2 assembly
    0x24a3bf0: lea    rax,[rip+0x9f4a0b]        # 2e98602 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2ed2>
    0x24a3bf7: ret
    */
    throw "TODO: reconstruct 0x24a3bf0";
}
// XP2 pending 0x24a3c00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a3c00: ret
    */
    throw "TODO: reconstruct 0x24a3c00";
}
// XP2 pending 0x24a3c10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a3c10: mov    al,0x1
    0x24a3c12: ret
    */
    throw "TODO: reconstruct 0x24a3c10";
}
// XP2 pending 0x24a3c20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a3c20: push   r15
    0x24a3c22: push   r14
    0x24a3c24: push   rbx
    0x24a3c25: sub    rsp,0x20
    0x24a3c29: mov    r14,rdx
    0x24a3c2c: mov    rbx,rdi
    0x24a3c2f: lea    r15,[rsp+0x8]
    0x24a3c34: mov    rdi,r15
    0x24a3c37: call   1f2b160 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidUnitBuild>::Allocator()@plt>
    0x24a3c3c: lea    rdi,[rsp+0x10]
    0x24a3c41: mov    rsi,r15
    0x24a3c44: call   1efd980 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerValidUnitBuild> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerValidUnitBuild>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidUnitBuild>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidUnitBuild> const&)@plt>
    0x24a3c49: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a3c4e: test   rdi,rdi
    0x24a3c51: je     24a3c76
    0x24a3c53: mov    rsi,r14
    0x24a3c56: call   1f15dd0 <GameEffects::Effects::AdjustPlayerValidUnitBuild::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a3c5b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a3c60: mov    QWORD PTR [rbx],rax
    0x24a3c63: mov    rax,QWORD PTR [rsp+0x18]
    0x24a3c68: mov    QWORD PTR [rbx+0x8],rax
    0x24a3c6c: xorps  xmm0,xmm0
    0x24a3c6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a3c74: jmp    24a3c7c
    0x24a3c76: xorps  xmm0,xmm0
    0x24a3c79: movups XMMWORD PTR [rbx],xmm0
    0x24a3c7c: lea    rdi,[rsp+0x10]
    0x24a3c81: call   1f06630 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerValidUnitBuild>::~shared_ptr()@plt>
    0x24a3c86: lea    rdi,[rsp+0x8]
    0x24a3c8b: call   1f9a890 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidUnitBuild>::~Allocator()@plt>
    0x24a3c90: mov    rax,rbx
    0x24a3c93: add    rsp,0x20
    0x24a3c97: pop    rbx
    0x24a3c98: pop    r14
    0x24a3c9a: pop    r15
    0x24a3c9c: ret
    0x24a3c9d: mov    rbx,rax
    0x24a3ca0: lea    rdi,[rsp+0x10]
    0x24a3ca5: call   1f06630 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerValidUnitBuild>::~shared_ptr()@plt>
    0x24a3caa: jmp    24a3caf
    0x24a3cac: mov    rbx,rax
    0x24a3caf: lea    rdi,[rsp+0x8]
    0x24a3cb4: call   1f9a890 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerValidUnitBuild>::~Allocator()@plt>
    0x24a3cb9: mov    rdi,rbx
    0x24a3cbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a3c20";
}
// XP2 pending 0x24a3cd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a3cd0: xor    eax,eax
    0x24a3cd2: cmp    QWORD PTR [rsi],0x0
    0x24a3cd6: sete   al
    0x24a3cd9: lea    eax,[rax+rax*4]
    0x24a3cdc: ret
    */
    throw "TODO: reconstruct 0x24a3cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>
// XP2 pending 0x24a4000
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>::EffectFactory() {
    /* XP2 assembly
    0x24a4000: push   r14
    0x24a4002: push   rbx
    0x24a4003: push   rax
    0x24a4004: mov    rbx,rdi
    0x24a4007: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a400c: mov    rax,QWORD PTR [rip+0x166811d]        # 3b0c130 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>+0x90808>
    0x24a4013: add    rax,0x10
    0x24a4017: mov    QWORD PTR [rbx],rax
    0x24a401a: lea    rdi,[rip+0x96f51e]        # 2e1353f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a8f>
    0x24a4021: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a4026: mov    DWORD PTR [rbx+0x8],eax
    0x24a4029: add    rsp,0x8
    0x24a402d: pop    rbx
    0x24a402e: pop    r14
    0x24a4030: ret
    0x24a4031: mov    r14,rax
    0x24a4034: mov    rdi,rbx
    0x24a4037: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a403c: mov    rdi,r14
    0x24a403f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a4000";
}
// XP2 pending 0x24a4120
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>::~EffectFactory() {
    /* XP2 assembly
    0x24a4120: push   rbx
    0x24a4121: mov    rbx,rdi
    0x24a4124: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a4129: mov    rdi,rbx
    0x24a412c: pop    rbx
    0x24a412d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a4120";
}
// XP2 pending 0x24a4140
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>::GetTypeId() const {
    /* XP2 assembly
    0x24a4140: mov    eax,DWORD PTR [rdi+0x8]
    0x24a4143: ret
    */
    throw "TODO: reconstruct 0x24a4140";
}
// XP2 pending 0x24a4150
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>::GetTypeName() const {
    /* XP2 assembly
    0x24a4150: lea    rax,[rip+0x96f3e8]        # 2e1353f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a8f>
    0x24a4157: ret
    */
    throw "TODO: reconstruct 0x24a4150";
}
// XP2 pending 0x24a4160
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a4160: ret
    */
    throw "TODO: reconstruct 0x24a4160";
}
// XP2 pending 0x24a4170
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a4170: mov    al,0x1
    0x24a4172: ret
    */
    throw "TODO: reconstruct 0x24a4170";
}
// XP2 pending 0x24a4180
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a4180: push   r15
    0x24a4182: push   r14
    0x24a4184: push   rbx
    0x24a4185: sub    rsp,0x20
    0x24a4189: mov    r14,rdx
    0x24a418c: mov    rbx,rdi
    0x24a418f: lea    r15,[rsp+0x8]
    0x24a4194: mov    rdi,r15
    0x24a4197: call   1eb8570 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerWMDCount>::Allocator()@plt>
    0x24a419c: lea    rdi,[rsp+0x10]
    0x24a41a1: mov    rsi,r15
    0x24a41a4: call   1e23b60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerWMDCount> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerWMDCount>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerWMDCount>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerWMDCount> const&)@plt>
    0x24a41a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a41ae: test   rdi,rdi
    0x24a41b1: je     24a41d6
    0x24a41b3: mov    rsi,r14
    0x24a41b6: call   1ed1570 <GameEffects::Effects::AdjustPlayerWMDCount::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a41bb: mov    rax,QWORD PTR [rsp+0x10]
    0x24a41c0: mov    QWORD PTR [rbx],rax
    0x24a41c3: mov    rax,QWORD PTR [rsp+0x18]
    0x24a41c8: mov    QWORD PTR [rbx+0x8],rax
    0x24a41cc: xorps  xmm0,xmm0
    0x24a41cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a41d4: jmp    24a41dc
    0x24a41d6: xorps  xmm0,xmm0
    0x24a41d9: movups XMMWORD PTR [rbx],xmm0
    0x24a41dc: lea    rdi,[rsp+0x10]
    0x24a41e1: call   1f2c590 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerWMDCount>::~shared_ptr()@plt>
    0x24a41e6: lea    rdi,[rsp+0x8]
    0x24a41eb: call   1eca410 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerWMDCount>::~Allocator()@plt>
    0x24a41f0: mov    rax,rbx
    0x24a41f3: add    rsp,0x20
    0x24a41f7: pop    rbx
    0x24a41f8: pop    r14
    0x24a41fa: pop    r15
    0x24a41fc: ret
    0x24a41fd: mov    rbx,rax
    0x24a4200: lea    rdi,[rsp+0x10]
    0x24a4205: call   1f2c590 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerWMDCount>::~shared_ptr()@plt>
    0x24a420a: jmp    24a420f
    0x24a420c: mov    rbx,rax
    0x24a420f: lea    rdi,[rsp+0x8]
    0x24a4214: call   1eca410 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerWMDCount>::~Allocator()@plt>
    0x24a4219: mov    rdi,rbx
    0x24a421c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a4180";
}
// XP2 pending 0x24a4230
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a4230: xor    eax,eax
    0x24a4232: cmp    QWORD PTR [rsi],0x0
    0x24a4236: sete   al
    0x24a4239: lea    eax,[rax+rax*4]
    0x24a423c: ret
    */
    throw "TODO: reconstruct 0x24a4230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>
// XP2 pending 0x2590d20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::EffectFactory() {
    /* XP2 assembly
    0x2590d20: push   r14
    0x2590d22: push   rbx
    0x2590d23: push   rax
    0x2590d24: mov    rbx,rdi
    0x2590d27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2590d2c: mov    rax,QWORD PTR [rip+0x158839d]        # 3b190d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>+0x83928>
    0x2590d33: add    rax,0x10
    0x2590d37: mov    QWORD PTR [rbx],rax
    0x2590d3a: lea    rdi,[rip+0x90dfc2]        # 2e9ed03 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x95d3>
    0x2590d41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2590d46: mov    DWORD PTR [rbx+0x8],eax
    0x2590d49: add    rsp,0x8
    0x2590d4d: pop    rbx
    0x2590d4e: pop    r14
    0x2590d50: ret
    0x2590d51: mov    r14,rax
    0x2590d54: mov    rdi,rbx
    0x2590d57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2590d5c: mov    rdi,r14
    0x2590d5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2590d20";
}
// XP2 pending 0x2590e40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::~EffectFactory() {
    /* XP2 assembly
    0x2590e40: push   rbx
    0x2590e41: mov    rbx,rdi
    0x2590e44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2590e49: mov    rdi,rbx
    0x2590e4c: pop    rbx
    0x2590e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2590e40";
}
// XP2 pending 0x2590e60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::GetTypeId() const {
    /* XP2 assembly
    0x2590e60: mov    eax,DWORD PTR [rdi+0x8]
    0x2590e63: ret
    */
    throw "TODO: reconstruct 0x2590e60";
}
// XP2 pending 0x2590e70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::GetTypeName() const {
    /* XP2 assembly
    0x2590e70: lea    rax,[rip+0x90de8c]        # 2e9ed03 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x95d3>
    0x2590e77: ret
    */
    throw "TODO: reconstruct 0x2590e70";
}
// XP2 pending 0x2590e80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2590e80: ret
    */
    throw "TODO: reconstruct 0x2590e80";
}
// XP2 pending 0x2590e90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2590e90: mov    al,0x1
    0x2590e92: ret
    */
    throw "TODO: reconstruct 0x2590e90";
}
// XP2 pending 0x2590ea0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2590ea0: push   r15
    0x2590ea2: push   r14
    0x2590ea4: push   rbx
    0x2590ea5: sub    rsp,0x20
    0x2590ea9: mov    r14,rdx
    0x2590eac: mov    rbx,rdi
    0x2590eaf: lea    r15,[rsp+0x8]
    0x2590eb4: mov    rdi,r15
    0x2590eb7: call   1ea5fb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::Allocator()@plt>
    0x2590ebc: lea    rdi,[rsp+0x10]
    0x2590ec1: mov    rsi,r15
    0x2590ec4: call   1e21be0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerWarmongerMultiplier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerWarmongerMultiplier> const&)@plt>
    0x2590ec9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2590ece: test   rdi,rdi
    0x2590ed1: je     2590ef6
    0x2590ed3: mov    rsi,r14
    0x2590ed6: call   1e52cf0 <GameEffects::Effects::AdjustPlayerWarmongerMultiplier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2590edb: mov    rax,QWORD PTR [rsp+0x10]
    0x2590ee0: mov    QWORD PTR [rbx],rax
    0x2590ee3: mov    rax,QWORD PTR [rsp+0x18]
    0x2590ee8: mov    QWORD PTR [rbx+0x8],rax
    0x2590eec: xorps  xmm0,xmm0
    0x2590eef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2590ef4: jmp    2590efc
    0x2590ef6: xorps  xmm0,xmm0
    0x2590ef9: movups XMMWORD PTR [rbx],xmm0
    0x2590efc: lea    rdi,[rsp+0x10]
    0x2590f01: call   1e7dd50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::~shared_ptr()@plt>
    0x2590f06: lea    rdi,[rsp+0x8]
    0x2590f0b: call   1f286f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::~Allocator()@plt>
    0x2590f10: mov    rax,rbx
    0x2590f13: add    rsp,0x20
    0x2590f17: pop    rbx
    0x2590f18: pop    r14
    0x2590f1a: pop    r15
    0x2590f1c: ret
    0x2590f1d: mov    rbx,rax
    0x2590f20: lea    rdi,[rsp+0x10]
    0x2590f25: call   1e7dd50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::~shared_ptr()@plt>
    0x2590f2a: jmp    2590f2f
    0x2590f2c: mov    rbx,rax
    0x2590f2f: lea    rdi,[rsp+0x8]
    0x2590f34: call   1f286f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::~Allocator()@plt>
    0x2590f39: mov    rdi,rbx
    0x2590f3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2590ea0";
}
// XP2 pending 0x2590f50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2590f50: xor    eax,eax
    0x2590f52: cmp    QWORD PTR [rsi],0x0
    0x2590f56: sete   al
    0x2590f59: lea    eax,[rax+rax*4]
    0x2590f5c: ret
    */
    throw "TODO: reconstruct 0x2590f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange>
// XP2 pending 0x24a46c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange>::EffectFactory() {
    /* XP2 assembly
    0x24a46c0: push   r14
    0x24a46c2: push   rbx
    0x24a46c3: push   rax
    0x24a46c4: mov    rbx,rdi
    0x24a46c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a46cc: mov    rax,QWORD PTR [rip+0x166c3b5]        # 3b10a88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange>+0x950a0>
    0x24a46d3: add    rax,0x10
    0x24a46d7: mov    QWORD PTR [rbx],rax
    0x24a46da: lea    rdi,[rip+0x96e630]        # 2e12d11 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1261>
    0x24a46e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a46e6: mov    DWORD PTR [rbx+0x8],eax
    0x24a46e9: add    rsp,0x8
    0x24a46ed: pop    rbx
    0x24a46ee: pop    r14
    0x24a46f0: ret
    0x24a46f1: mov    r14,rax
    0x24a46f4: mov    rdi,rbx
    0x24a46f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a46fc: mov    rdi,r14
    0x24a46ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a46c0";
}
// XP2 pending 0x24a47e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange>::~EffectFactory() {
    /* XP2 assembly
    0x24a47e0: push   rbx
    0x24a47e1: mov    rbx,rdi
    0x24a47e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a47e9: mov    rdi,rbx
    0x24a47ec: pop    rbx
    0x24a47ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a47e0";
}
// XP2 pending 0x24a4800
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange>::GetTypeId() const {
    /* XP2 assembly
    0x24a4800: mov    eax,DWORD PTR [rdi+0x8]
    0x24a4803: ret
    */
    throw "TODO: reconstruct 0x24a4800";
}
// XP2 pending 0x24a4810
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange>::GetTypeName() const {
    /* XP2 assembly
    0x24a4810: lea    rax,[rip+0x96e4fa]        # 2e12d11 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1261>
    0x24a4817: ret
    */
    throw "TODO: reconstruct 0x24a4810";
}
// XP2 pending 0x24a4820
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a4820: ret
    */
    throw "TODO: reconstruct 0x24a4820";
}
// XP2 pending 0x24a4830
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a4830: mov    al,0x1
    0x24a4832: ret
    */
    throw "TODO: reconstruct 0x24a4830";
}
// XP2 pending 0x24a4840
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a4840: push   r15
    0x24a4842: push   r14
    0x24a4844: push   rbx
    0x24a4845: sub    rsp,0x20
    0x24a4849: mov    r14,rdx
    0x24a484c: mov    rbx,rdi
    0x24a484f: lea    r15,[rsp+0x8]
    0x24a4854: mov    rdi,r15
    0x24a4857: call   1f4a130 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChange>::Allocator()@plt>
    0x24a485c: lea    rdi,[rsp+0x10]
    0x24a4861: mov    rsi,r15
    0x24a4864: call   1f5c160 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChange> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChange> const&)@plt>
    0x24a4869: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a486e: test   rdi,rdi
    0x24a4871: je     24a4896
    0x24a4873: mov    rsi,r14
    0x24a4876: call   1f42840 <GameEffects::Effects::AdjustPlayerYieldChange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a487b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a4880: mov    QWORD PTR [rbx],rax
    0x24a4883: mov    rax,QWORD PTR [rsp+0x18]
    0x24a4888: mov    QWORD PTR [rbx+0x8],rax
    0x24a488c: xorps  xmm0,xmm0
    0x24a488f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a4894: jmp    24a489c
    0x24a4896: xorps  xmm0,xmm0
    0x24a4899: movups XMMWORD PTR [rbx],xmm0
    0x24a489c: lea    rdi,[rsp+0x10]
    0x24a48a1: call   1e33e50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChange>::~shared_ptr()@plt>
    0x24a48a6: lea    rdi,[rsp+0x8]
    0x24a48ab: call   1f23ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChange>::~Allocator()@plt>
    0x24a48b0: mov    rax,rbx
    0x24a48b3: add    rsp,0x20
    0x24a48b7: pop    rbx
    0x24a48b8: pop    r14
    0x24a48ba: pop    r15
    0x24a48bc: ret
    0x24a48bd: mov    rbx,rax
    0x24a48c0: lea    rdi,[rsp+0x10]
    0x24a48c5: call   1e33e50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChange>::~shared_ptr()@plt>
    0x24a48ca: jmp    24a48cf
    0x24a48cc: mov    rbx,rax
    0x24a48cf: lea    rdi,[rsp+0x8]
    0x24a48d4: call   1f23ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChange>::~Allocator()@plt>
    0x24a48d9: mov    rdi,rbx
    0x24a48dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a4840";
}
// XP2 pending 0x24a48f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a48f0: xor    eax,eax
    0x24a48f2: cmp    QWORD PTR [rsi],0x0
    0x24a48f6: sete   al
    0x24a48f9: lea    eax,[rax+rax*4]
    0x24a48fc: ret
    */
    throw "TODO: reconstruct 0x24a48f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>
// XP2 pending 0x24a4c20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::EffectFactory() {
    /* XP2 assembly
    0x24a4c20: push   r14
    0x24a4c22: push   rbx
    0x24a4c23: push   rax
    0x24a4c24: mov    rbx,rdi
    0x24a4c27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a4c2c: mov    rax,QWORD PTR [rip+0x1677855]        # 3b1c488 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>+0xa09e0>
    0x24a4c33: add    rax,0x10
    0x24a4c37: mov    QWORD PTR [rbx],rax
    0x24a4c3a: lea    rdi,[rip+0x96e0f2]        # 2e12d33 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1283>
    0x24a4c41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a4c46: mov    DWORD PTR [rbx+0x8],eax
    0x24a4c49: add    rsp,0x8
    0x24a4c4d: pop    rbx
    0x24a4c4e: pop    r14
    0x24a4c50: ret
    0x24a4c51: mov    r14,rax
    0x24a4c54: mov    rdi,rbx
    0x24a4c57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a4c5c: mov    rdi,r14
    0x24a4c5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a4c20";
}
// XP2 pending 0x24a4d40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::~EffectFactory() {
    /* XP2 assembly
    0x24a4d40: push   rbx
    0x24a4d41: mov    rbx,rdi
    0x24a4d44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a4d49: mov    rdi,rbx
    0x24a4d4c: pop    rbx
    0x24a4d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a4d40";
}
// XP2 pending 0x24a4d60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::GetTypeId() const {
    /* XP2 assembly
    0x24a4d60: mov    eax,DWORD PTR [rdi+0x8]
    0x24a4d63: ret
    */
    throw "TODO: reconstruct 0x24a4d60";
}
// XP2 pending 0x24a4d70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::GetTypeName() const {
    /* XP2 assembly
    0x24a4d70: lea    rax,[rip+0x96dfbc]        # 2e12d33 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1283>
    0x24a4d77: ret
    */
    throw "TODO: reconstruct 0x24a4d70";
}
// XP2 pending 0x24a4d80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a4d80: ret
    */
    throw "TODO: reconstruct 0x24a4d80";
}
// XP2 pending 0x24a4d90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a4d90: mov    al,0x1
    0x24a4d92: ret
    */
    throw "TODO: reconstruct 0x24a4d90";
}
// XP2 pending 0x24a4da0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a4da0: push   r15
    0x24a4da2: push   r14
    0x24a4da4: push   rbx
    0x24a4da5: sub    rsp,0x20
    0x24a4da9: mov    r14,rdx
    0x24a4dac: mov    rbx,rdi
    0x24a4daf: lea    r15,[rsp+0x8]
    0x24a4db4: mov    rdi,r15
    0x24a4db7: call   1f87760 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::Allocator()@plt>
    0x24a4dbc: lea    rdi,[rsp+0x10]
    0x24a4dc1: mov    rsi,r15
    0x24a4dc4: call   1ee5960 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource> const&)@plt>
    0x24a4dc9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a4dce: test   rdi,rdi
    0x24a4dd1: je     24a4df6
    0x24a4dd3: mov    rsi,r14
    0x24a4dd6: call   1f96c40 <GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a4ddb: mov    rax,QWORD PTR [rsp+0x10]
    0x24a4de0: mov    QWORD PTR [rbx],rax
    0x24a4de3: mov    rax,QWORD PTR [rsp+0x18]
    0x24a4de8: mov    QWORD PTR [rbx+0x8],rax
    0x24a4dec: xorps  xmm0,xmm0
    0x24a4def: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a4df4: jmp    24a4dfc
    0x24a4df6: xorps  xmm0,xmm0
    0x24a4df9: movups XMMWORD PTR [rbx],xmm0
    0x24a4dfc: lea    rdi,[rsp+0x10]
    0x24a4e01: call   1f2b2e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::~shared_ptr()@plt>
    0x24a4e06: lea    rdi,[rsp+0x8]
    0x24a4e0b: call   1ee95f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::~Allocator()@plt>
    0x24a4e10: mov    rax,rbx
    0x24a4e13: add    rsp,0x20
    0x24a4e17: pop    rbx
    0x24a4e18: pop    r14
    0x24a4e1a: pop    r15
    0x24a4e1c: ret
    0x24a4e1d: mov    rbx,rax
    0x24a4e20: lea    rdi,[rsp+0x10]
    0x24a4e25: call   1f2b2e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::~shared_ptr()@plt>
    0x24a4e2a: jmp    24a4e2f
    0x24a4e2c: mov    rbx,rax
    0x24a4e2f: lea    rdi,[rsp+0x8]
    0x24a4e34: call   1ee95f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::~Allocator()@plt>
    0x24a4e39: mov    rdi,rbx
    0x24a4e3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a4da0";
}
// XP2 pending 0x24a4e50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a4e50: xor    eax,eax
    0x24a4e52: cmp    QWORD PTR [rsi],0x0
    0x24a4e56: sete   al
    0x24a4e59: lea    eax,[rax+rax*4]
    0x24a4e5c: ret
    */
    throw "TODO: reconstruct 0x24a4e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>
// XP2 pending 0x24a5180
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::EffectFactory() {
    /* XP2 assembly
    0x24a5180: push   r14
    0x24a5182: push   rbx
    0x24a5183: push   rax
    0x24a5184: mov    rbx,rdi
    0x24a5187: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a518c: mov    rax,QWORD PTR [rip+0x1664b1d]        # 3b09cb0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>+0x8e148>
    0x24a5193: add    rax,0x10
    0x24a5197: mov    QWORD PTR [rbx],rax
    0x24a519a: lea    rdi,[rip+0x96dbd7]        # 2e12d78 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x12c8>
    0x24a51a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a51a6: mov    DWORD PTR [rbx+0x8],eax
    0x24a51a9: add    rsp,0x8
    0x24a51ad: pop    rbx
    0x24a51ae: pop    r14
    0x24a51b0: ret
    0x24a51b1: mov    r14,rax
    0x24a51b4: mov    rdi,rbx
    0x24a51b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a51bc: mov    rdi,r14
    0x24a51bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a5180";
}
// XP2 pending 0x24a52a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::~EffectFactory() {
    /* XP2 assembly
    0x24a52a0: push   rbx
    0x24a52a1: mov    rbx,rdi
    0x24a52a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a52a9: mov    rdi,rbx
    0x24a52ac: pop    rbx
    0x24a52ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a52a0";
}
// XP2 pending 0x24a52c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::GetTypeId() const {
    /* XP2 assembly
    0x24a52c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24a52c3: ret
    */
    throw "TODO: reconstruct 0x24a52c0";
}
// XP2 pending 0x24a52d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::GetTypeName() const {
    /* XP2 assembly
    0x24a52d0: lea    rax,[rip+0x96daa1]        # 2e12d78 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x12c8>
    0x24a52d7: ret
    */
    throw "TODO: reconstruct 0x24a52d0";
}
// XP2 pending 0x24a52e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a52e0: ret
    */
    throw "TODO: reconstruct 0x24a52e0";
}
// XP2 pending 0x24a52f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a52f0: mov    al,0x1
    0x24a52f2: ret
    */
    throw "TODO: reconstruct 0x24a52f0";
}
// XP2 pending 0x24a5300
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a5300: push   r15
    0x24a5302: push   r14
    0x24a5304: push   rbx
    0x24a5305: sub    rsp,0x20
    0x24a5309: mov    r14,rdx
    0x24a530c: mov    rbx,rdi
    0x24a530f: lea    r15,[rsp+0x8]
    0x24a5314: mov    rdi,r15
    0x24a5317: call   1fb7fb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::Allocator()@plt>
    0x24a531c: lea    rdi,[rsp+0x10]
    0x24a5321: mov    rsi,r15
    0x24a5324: call   1f41150 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChangePerTributary> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerTributary> const&)@plt>
    0x24a5329: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a532e: test   rdi,rdi
    0x24a5331: je     24a5356
    0x24a5333: mov    rsi,r14
    0x24a5336: call   1ec2260 <GameEffects::Effects::AdjustPlayerYieldChangePerTributary::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a533b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a5340: mov    QWORD PTR [rbx],rax
    0x24a5343: mov    rax,QWORD PTR [rsp+0x18]
    0x24a5348: mov    QWORD PTR [rbx+0x8],rax
    0x24a534c: xorps  xmm0,xmm0
    0x24a534f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a5354: jmp    24a535c
    0x24a5356: xorps  xmm0,xmm0
    0x24a5359: movups XMMWORD PTR [rbx],xmm0
    0x24a535c: lea    rdi,[rsp+0x10]
    0x24a5361: call   1ed3690 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::~shared_ptr()@plt>
    0x24a5366: lea    rdi,[rsp+0x8]
    0x24a536b: call   1e394b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::~Allocator()@plt>
    0x24a5370: mov    rax,rbx
    0x24a5373: add    rsp,0x20
    0x24a5377: pop    rbx
    0x24a5378: pop    r14
    0x24a537a: pop    r15
    0x24a537c: ret
    0x24a537d: mov    rbx,rax
    0x24a5380: lea    rdi,[rsp+0x10]
    0x24a5385: call   1ed3690 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::~shared_ptr()@plt>
    0x24a538a: jmp    24a538f
    0x24a538c: mov    rbx,rax
    0x24a538f: lea    rdi,[rsp+0x8]
    0x24a5394: call   1e394b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::~Allocator()@plt>
    0x24a5399: mov    rdi,rbx
    0x24a539c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a5300";
}
// XP2 pending 0x24a53b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a53b0: xor    eax,eax
    0x24a53b2: cmp    QWORD PTR [rsi],0x0
    0x24a53b6: sete   al
    0x24a53b9: lea    eax,[rax+rax*4]
    0x24a53bc: ret
    */
    throw "TODO: reconstruct 0x24a53b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>
// XP2 pending 0x24a56e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::EffectFactory() {
    /* XP2 assembly
    0x24a56e0: push   r14
    0x24a56e2: push   rbx
    0x24a56e3: push   rax
    0x24a56e4: mov    rbx,rdi
    0x24a56e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a56ec: mov    rax,QWORD PTR [rip+0x16765fd]        # 3b1bcf0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>+0xa00c8>
    0x24a56f3: add    rax,0x10
    0x24a56f7: mov    QWORD PTR [rbx],rax
    0x24a56fa: lea    rdi,[rip+0x96d6a7]        # 2e12da8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x12f8>
    0x24a5701: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a5706: mov    DWORD PTR [rbx+0x8],eax
    0x24a5709: add    rsp,0x8
    0x24a570d: pop    rbx
    0x24a570e: pop    r14
    0x24a5710: ret
    0x24a5711: mov    r14,rax
    0x24a5714: mov    rdi,rbx
    0x24a5717: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a571c: mov    rdi,r14
    0x24a571f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a56e0";
}
// XP2 pending 0x24a5800
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::~EffectFactory() {
    /* XP2 assembly
    0x24a5800: push   rbx
    0x24a5801: mov    rbx,rdi
    0x24a5804: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a5809: mov    rdi,rbx
    0x24a580c: pop    rbx
    0x24a580d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a5800";
}
// XP2 pending 0x24a5820
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::GetTypeId() const {
    /* XP2 assembly
    0x24a5820: mov    eax,DWORD PTR [rdi+0x8]
    0x24a5823: ret
    */
    throw "TODO: reconstruct 0x24a5820";
}
// XP2 pending 0x24a5830
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::GetTypeName() const {
    /* XP2 assembly
    0x24a5830: lea    rax,[rip+0x96d571]        # 2e12da8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x12f8>
    0x24a5837: ret
    */
    throw "TODO: reconstruct 0x24a5830";
}
// XP2 pending 0x24a5840
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a5840: ret
    */
    throw "TODO: reconstruct 0x24a5840";
}
// XP2 pending 0x24a5850
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a5850: mov    al,0x1
    0x24a5852: ret
    */
    throw "TODO: reconstruct 0x24a5850";
}
// XP2 pending 0x24a5860
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a5860: push   r15
    0x24a5862: push   r14
    0x24a5864: push   rbx
    0x24a5865: sub    rsp,0x20
    0x24a5869: mov    r14,rdx
    0x24a586c: mov    rbx,rdi
    0x24a586f: lea    r15,[rsp+0x8]
    0x24a5874: mov    rdi,r15
    0x24a5877: call   1ed4a80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::Allocator()@plt>
    0x24a587c: lea    rdi,[rsp+0x10]
    0x24a5881: mov    rsi,r15
    0x24a5884: call   1e34da0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken> const&)@plt>
    0x24a5889: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a588e: test   rdi,rdi
    0x24a5891: je     24a58b6
    0x24a5893: mov    rsi,r14
    0x24a5896: call   1ee44e0 <GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a589b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a58a0: mov    QWORD PTR [rbx],rax
    0x24a58a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24a58a8: mov    QWORD PTR [rbx+0x8],rax
    0x24a58ac: xorps  xmm0,xmm0
    0x24a58af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a58b4: jmp    24a58bc
    0x24a58b6: xorps  xmm0,xmm0
    0x24a58b9: movups XMMWORD PTR [rbx],xmm0
    0x24a58bc: lea    rdi,[rsp+0x10]
    0x24a58c1: call   1e49850 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::~shared_ptr()@plt>
    0x24a58c6: lea    rdi,[rsp+0x8]
    0x24a58cb: call   1f788d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::~Allocator()@plt>
    0x24a58d0: mov    rax,rbx
    0x24a58d3: add    rsp,0x20
    0x24a58d7: pop    rbx
    0x24a58d8: pop    r14
    0x24a58da: pop    r15
    0x24a58dc: ret
    0x24a58dd: mov    rbx,rax
    0x24a58e0: lea    rdi,[rsp+0x10]
    0x24a58e5: call   1e49850 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::~shared_ptr()@plt>
    0x24a58ea: jmp    24a58ef
    0x24a58ec: mov    rbx,rax
    0x24a58ef: lea    rdi,[rsp+0x8]
    0x24a58f4: call   1f788d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::~Allocator()@plt>
    0x24a58f9: mov    rdi,rbx
    0x24a58fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a5860";
}
// XP2 pending 0x24a5910
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a5910: xor    eax,eax
    0x24a5912: cmp    QWORD PTR [rsi],0x0
    0x24a5916: sete   al
    0x24a5919: lea    eax,[rax+rax*4]
    0x24a591c: ret
    */
    throw "TODO: reconstruct 0x24a5910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>
// XP2 pending 0x24a5c40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::EffectFactory() {
    /* XP2 assembly
    0x24a5c40: push   r14
    0x24a5c42: push   rbx
    0x24a5c43: push   rax
    0x24a5c44: mov    rbx,rdi
    0x24a5c47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a5c4c: mov    rax,QWORD PTR [rip+0x1672bc5]        # 3b18818 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>+0x9cb30>
    0x24a5c53: add    rax,0x10
    0x24a5c57: mov    QWORD PTR [rbx],rax
    0x24a5c5a: lea    rdi,[rip+0x9f29c7]        # 2e98628 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2ef8>
    0x24a5c61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a5c66: mov    DWORD PTR [rbx+0x8],eax
    0x24a5c69: add    rsp,0x8
    0x24a5c6d: pop    rbx
    0x24a5c6e: pop    r14
    0x24a5c70: ret
    0x24a5c71: mov    r14,rax
    0x24a5c74: mov    rdi,rbx
    0x24a5c77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a5c7c: mov    rdi,r14
    0x24a5c7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a5c40";
}
// XP2 pending 0x24a5d60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::~EffectFactory() {
    /* XP2 assembly
    0x24a5d60: push   rbx
    0x24a5d61: mov    rbx,rdi
    0x24a5d64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a5d69: mov    rdi,rbx
    0x24a5d6c: pop    rbx
    0x24a5d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a5d60";
}
// XP2 pending 0x24a5d80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::GetTypeId() const {
    /* XP2 assembly
    0x24a5d80: mov    eax,DWORD PTR [rdi+0x8]
    0x24a5d83: ret
    */
    throw "TODO: reconstruct 0x24a5d80";
}
// XP2 pending 0x24a5d90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::GetTypeName() const {
    /* XP2 assembly
    0x24a5d90: lea    rax,[rip+0x9f2891]        # 2e98628 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2ef8>
    0x24a5d97: ret
    */
    throw "TODO: reconstruct 0x24a5d90";
}
// XP2 pending 0x24a5da0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a5da0: ret
    */
    throw "TODO: reconstruct 0x24a5da0";
}
// XP2 pending 0x24a5db0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a5db0: mov    al,0x1
    0x24a5db2: ret
    */
    throw "TODO: reconstruct 0x24a5db0";
}
// XP2 pending 0x24a5dc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a5dc0: push   r15
    0x24a5dc2: push   r14
    0x24a5dc4: push   rbx
    0x24a5dc5: sub    rsp,0x20
    0x24a5dc9: mov    r14,rdx
    0x24a5dcc: mov    rbx,rdi
    0x24a5dcf: lea    r15,[rsp+0x8]
    0x24a5dd4: mov    rdi,r15
    0x24a5dd7: call   1f5ad60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::Allocator()@plt>
    0x24a5ddc: lea    rdi,[rsp+0x10]
    0x24a5de1: mov    rsi,r15
    0x24a5de4: call   1f85bf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson> const&)@plt>
    0x24a5de9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a5dee: test   rdi,rdi
    0x24a5df1: je     24a5e16
    0x24a5df3: mov    rsi,r14
    0x24a5df6: call   1f840d0 <GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a5dfb: mov    rax,QWORD PTR [rsp+0x10]
    0x24a5e00: mov    QWORD PTR [rbx],rax
    0x24a5e03: mov    rax,QWORD PTR [rsp+0x18]
    0x24a5e08: mov    QWORD PTR [rbx+0x8],rax
    0x24a5e0c: xorps  xmm0,xmm0
    0x24a5e0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a5e14: jmp    24a5e1c
    0x24a5e16: xorps  xmm0,xmm0
    0x24a5e19: movups XMMWORD PTR [rbx],xmm0
    0x24a5e1c: lea    rdi,[rsp+0x10]
    0x24a5e21: call   1f30170 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::~shared_ptr()@plt>
    0x24a5e26: lea    rdi,[rsp+0x8]
    0x24a5e2b: call   1f965b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::~Allocator()@plt>
    0x24a5e30: mov    rax,rbx
    0x24a5e33: add    rsp,0x20
    0x24a5e37: pop    rbx
    0x24a5e38: pop    r14
    0x24a5e3a: pop    r15
    0x24a5e3c: ret
    0x24a5e3d: mov    rbx,rax
    0x24a5e40: lea    rdi,[rsp+0x10]
    0x24a5e45: call   1f30170 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::~shared_ptr()@plt>
    0x24a5e4a: jmp    24a5e4f
    0x24a5e4c: mov    rbx,rax
    0x24a5e4f: lea    rdi,[rsp+0x8]
    0x24a5e54: call   1f965b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::~Allocator()@plt>
    0x24a5e59: mov    rdi,rbx
    0x24a5e5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a5dc0";
}
// XP2 pending 0x24a5e70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a5e70: xor    eax,eax
    0x24a5e72: cmp    QWORD PTR [rsi],0x0
    0x24a5e76: sete   al
    0x24a5e79: lea    eax,[rax+rax*4]
    0x24a5e7c: ret
    */
    throw "TODO: reconstruct 0x24a5e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>
// XP2 pending 0x24a61a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::EffectFactory() {
    /* XP2 assembly
    0x24a61a0: push   r14
    0x24a61a2: push   rbx
    0x24a61a3: push   rax
    0x24a61a4: mov    rbx,rdi
    0x24a61a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a61ac: mov    rax,QWORD PTR [rip+0x1666ce5]        # 3b0ce98 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>+0x910f0>
    0x24a61b3: add    rax,0x10
    0x24a61b7: mov    QWORD PTR [rbx],rax
    0x24a61ba: lea    rdi,[rip+0x96cc22]        # 2e12de3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1333>
    0x24a61c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a61c6: mov    DWORD PTR [rbx+0x8],eax
    0x24a61c9: add    rsp,0x8
    0x24a61cd: pop    rbx
    0x24a61ce: pop    r14
    0x24a61d0: ret
    0x24a61d1: mov    r14,rax
    0x24a61d4: mov    rdi,rbx
    0x24a61d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a61dc: mov    rdi,r14
    0x24a61df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a61a0";
}
// XP2 pending 0x24a62c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::~EffectFactory() {
    /* XP2 assembly
    0x24a62c0: push   rbx
    0x24a62c1: mov    rbx,rdi
    0x24a62c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a62c9: mov    rdi,rbx
    0x24a62cc: pop    rbx
    0x24a62cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a62c0";
}
// XP2 pending 0x24a62e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::GetTypeId() const {
    /* XP2 assembly
    0x24a62e0: mov    eax,DWORD PTR [rdi+0x8]
    0x24a62e3: ret
    */
    throw "TODO: reconstruct 0x24a62e0";
}
// XP2 pending 0x24a62f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::GetTypeName() const {
    /* XP2 assembly
    0x24a62f0: lea    rax,[rip+0x96caec]        # 2e12de3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1333>
    0x24a62f7: ret
    */
    throw "TODO: reconstruct 0x24a62f0";
}
// XP2 pending 0x24a6300
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a6300: ret
    */
    throw "TODO: reconstruct 0x24a6300";
}
// XP2 pending 0x24a6310
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a6310: mov    al,0x1
    0x24a6312: ret
    */
    throw "TODO: reconstruct 0x24a6310";
}
// XP2 pending 0x24a6320
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a6320: push   r15
    0x24a6322: push   r14
    0x24a6324: push   rbx
    0x24a6325: sub    rsp,0x20
    0x24a6329: mov    r14,rdx
    0x24a632c: mov    rbx,rdi
    0x24a632f: lea    r15,[rsp+0x8]
    0x24a6334: mov    rdi,r15
    0x24a6337: call   1f830e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::Allocator()@plt>
    0x24a633c: lea    rdi,[rsp+0x10]
    0x24a6341: mov    rsi,r15
    0x24a6344: call   1eecb60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary> const&)@plt>
    0x24a6349: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a634e: test   rdi,rdi
    0x24a6351: je     24a6376
    0x24a6353: mov    rsi,r14
    0x24a6356: call   1f8dec0 <GameEffects::Effects::AdjustPlayerYieldModifierPerTributary::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a635b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a6360: mov    QWORD PTR [rbx],rax
    0x24a6363: mov    rax,QWORD PTR [rsp+0x18]
    0x24a6368: mov    QWORD PTR [rbx+0x8],rax
    0x24a636c: xorps  xmm0,xmm0
    0x24a636f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a6374: jmp    24a637c
    0x24a6376: xorps  xmm0,xmm0
    0x24a6379: movups XMMWORD PTR [rbx],xmm0
    0x24a637c: lea    rdi,[rsp+0x10]
    0x24a6381: call   1fac970 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::~shared_ptr()@plt>
    0x24a6386: lea    rdi,[rsp+0x8]
    0x24a638b: call   1ed56d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::~Allocator()@plt>
    0x24a6390: mov    rax,rbx
    0x24a6393: add    rsp,0x20
    0x24a6397: pop    rbx
    0x24a6398: pop    r14
    0x24a639a: pop    r15
    0x24a639c: ret
    0x24a639d: mov    rbx,rax
    0x24a63a0: lea    rdi,[rsp+0x10]
    0x24a63a5: call   1fac970 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::~shared_ptr()@plt>
    0x24a63aa: jmp    24a63af
    0x24a63ac: mov    rbx,rax
    0x24a63af: lea    rdi,[rsp+0x8]
    0x24a63b4: call   1ed56d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::~Allocator()@plt>
    0x24a63b9: mov    rdi,rbx
    0x24a63bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a6320";
}
// XP2 pending 0x24a63d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a63d0: xor    eax,eax
    0x24a63d2: cmp    QWORD PTR [rsi],0x0
    0x24a63d6: sete   al
    0x24a63d9: lea    eax,[rax+rax*4]
    0x24a63dc: ret
    */
    throw "TODO: reconstruct 0x24a63d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>
// XP2 pending 0x24a6700
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>::EffectFactory() {
    /* XP2 assembly
    0x24a6700: push   r14
    0x24a6702: push   rbx
    0x24a6703: push   rax
    0x24a6704: mov    rbx,rdi
    0x24a6707: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a670c: mov    rax,QWORD PTR [rip+0x166cdfd]        # 3b13510 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>+0x976a8>
    0x24a6713: add    rax,0x10
    0x24a6717: mov    QWORD PTR [rbx],rax
    0x24a671a: lea    rdi,[rip+0x96c6f4]        # 2e12e15 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1365>
    0x24a6721: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a6726: mov    DWORD PTR [rbx+0x8],eax
    0x24a6729: add    rsp,0x8
    0x24a672d: pop    rbx
    0x24a672e: pop    r14
    0x24a6730: ret
    0x24a6731: mov    r14,rax
    0x24a6734: mov    rdi,rbx
    0x24a6737: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a673c: mov    rdi,r14
    0x24a673f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a6700";
}
// XP2 pending 0x24a6820
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>::~EffectFactory() {
    /* XP2 assembly
    0x24a6820: push   rbx
    0x24a6821: mov    rbx,rdi
    0x24a6824: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a6829: mov    rdi,rbx
    0x24a682c: pop    rbx
    0x24a682d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a6820";
}
// XP2 pending 0x24a6840
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>::GetTypeId() const {
    /* XP2 assembly
    0x24a6840: mov    eax,DWORD PTR [rdi+0x8]
    0x24a6843: ret
    */
    throw "TODO: reconstruct 0x24a6840";
}
// XP2 pending 0x24a6850
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>::GetTypeName() const {
    /* XP2 assembly
    0x24a6850: lea    rax,[rip+0x96c5be]        # 2e12e15 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1365>
    0x24a6857: ret
    */
    throw "TODO: reconstruct 0x24a6850";
}
// XP2 pending 0x24a6860
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a6860: ret
    */
    throw "TODO: reconstruct 0x24a6860";
}
// XP2 pending 0x24a6870
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a6870: mov    al,0x1
    0x24a6872: ret
    */
    throw "TODO: reconstruct 0x24a6870";
}
// XP2 pending 0x24a6880
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a6880: push   r15
    0x24a6882: push   r14
    0x24a6884: push   rbx
    0x24a6885: sub    rsp,0x20
    0x24a6889: mov    r14,rdx
    0x24a688c: mov    rbx,rdi
    0x24a688f: lea    r15,[rsp+0x8]
    0x24a6894: mov    rdi,r15
    0x24a6897: call   1eb6ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotPurchaseCost>::Allocator()@plt>
    0x24a689c: lea    rdi,[rsp+0x10]
    0x24a68a1: mov    rsi,r15
    0x24a68a4: call   1f37210 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlotPurchaseCost> std::__1::shared_ptr<GameEffects::Effects::AdjustPlotPurchaseCost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotPurchaseCost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotPurchaseCost> const&)@plt>
    0x24a68a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a68ae: test   rdi,rdi
    0x24a68b1: je     24a68d6
    0x24a68b3: mov    rsi,r14
    0x24a68b6: call   1f02f10 <GameEffects::Effects::AdjustPlotPurchaseCost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a68bb: mov    rax,QWORD PTR [rsp+0x10]
    0x24a68c0: mov    QWORD PTR [rbx],rax
    0x24a68c3: mov    rax,QWORD PTR [rsp+0x18]
    0x24a68c8: mov    QWORD PTR [rbx+0x8],rax
    0x24a68cc: xorps  xmm0,xmm0
    0x24a68cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a68d4: jmp    24a68dc
    0x24a68d6: xorps  xmm0,xmm0
    0x24a68d9: movups XMMWORD PTR [rbx],xmm0
    0x24a68dc: lea    rdi,[rsp+0x10]
    0x24a68e1: call   1e6c980 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlotPurchaseCost>::~shared_ptr()@plt>
    0x24a68e6: lea    rdi,[rsp+0x8]
    0x24a68eb: call   1ee71e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotPurchaseCost>::~Allocator()@plt>
    0x24a68f0: mov    rax,rbx
    0x24a68f3: add    rsp,0x20
    0x24a68f7: pop    rbx
    0x24a68f8: pop    r14
    0x24a68fa: pop    r15
    0x24a68fc: ret
    0x24a68fd: mov    rbx,rax
    0x24a6900: lea    rdi,[rsp+0x10]
    0x24a6905: call   1e6c980 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlotPurchaseCost>::~shared_ptr()@plt>
    0x24a690a: jmp    24a690f
    0x24a690c: mov    rbx,rax
    0x24a690f: lea    rdi,[rsp+0x8]
    0x24a6914: call   1ee71e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotPurchaseCost>::~Allocator()@plt>
    0x24a6919: mov    rdi,rbx
    0x24a691c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a6880";
}
// XP2 pending 0x24a6930
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a6930: xor    eax,eax
    0x24a6932: cmp    QWORD PTR [rsi],0x0
    0x24a6936: sete   al
    0x24a6939: lea    eax,[rax+rax*4]
    0x24a693c: ret
    */
    throw "TODO: reconstruct 0x24a6930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>
// XP2 pending 0x2608810
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::EffectFactory() {
    /* XP2 assembly
    0x2608810: push   r14
    0x2608812: push   rbx
    0x2608813: push   rax
    0x2608814: mov    rbx,rdi
    0x2608817: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260881c: mov    rax,QWORD PTR [rip+0x150cde5]        # 3b15608 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>+0x72dd0>
    0x2608823: add    rax,0x10
    0x2608827: mov    QWORD PTR [rbx],rax
    0x260882a: lea    rdi,[rip+0x89af7f]        # 2ea37b0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe080>
    0x2608831: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2608836: mov    DWORD PTR [rbx+0x8],eax
    0x2608839: add    rsp,0x8
    0x260883d: pop    rbx
    0x260883e: pop    r14
    0x2608840: ret
    0x2608841: mov    r14,rax
    0x2608844: mov    rdi,rbx
    0x2608847: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260884c: mov    rdi,r14
    0x260884f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2608810";
}
// XP2 pending 0x2608930
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::~EffectFactory() {
    /* XP2 assembly
    0x2608930: push   rbx
    0x2608931: mov    rbx,rdi
    0x2608934: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2608939: mov    rdi,rbx
    0x260893c: pop    rbx
    0x260893d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2608930";
}
// XP2 pending 0x2608950
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::GetTypeId() const {
    /* XP2 assembly
    0x2608950: mov    eax,DWORD PTR [rdi+0x8]
    0x2608953: ret
    */
    throw "TODO: reconstruct 0x2608950";
}
// XP2 pending 0x2608960
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::GetTypeName() const {
    /* XP2 assembly
    0x2608960: lea    rax,[rip+0x89ae49]        # 2ea37b0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe080>
    0x2608967: ret
    */
    throw "TODO: reconstruct 0x2608960";
}
// XP2 pending 0x2608970
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2608970: ret
    */
    throw "TODO: reconstruct 0x2608970";
}
// XP2 pending 0x2608980
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2608980: mov    al,0x1
    0x2608982: ret
    */
    throw "TODO: reconstruct 0x2608980";
}
// XP2 pending 0x2608990
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2608990: push   r15
    0x2608992: push   r14
    0x2608994: push   rbx
    0x2608995: sub    rsp,0x20
    0x2608999: mov    r14,rdx
    0x260899c: mov    rbx,rdi
    0x260899f: lea    r15,[rsp+0x8]
    0x26089a4: mov    rdi,r15
    0x26089a7: call   1f4aee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::Allocator()@plt>
    0x26089ac: lea    rdi,[rsp+0x10]
    0x26089b1: mov    rsi,r15
    0x26089b4: call   1ec8580 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlotPurchaseCostTerrain> std::__1::shared_ptr<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotPurchaseCostTerrain> const&)@plt>
    0x26089b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x26089be: test   rdi,rdi
    0x26089c1: je     26089e6
    0x26089c3: mov    rsi,r14
    0x26089c6: call   1f25900 <GameEffects::Effects::AdjustPlotPurchaseCostTerrain::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26089cb: mov    rax,QWORD PTR [rsp+0x10]
    0x26089d0: mov    QWORD PTR [rbx],rax
    0x26089d3: mov    rax,QWORD PTR [rsp+0x18]
    0x26089d8: mov    QWORD PTR [rbx+0x8],rax
    0x26089dc: xorps  xmm0,xmm0
    0x26089df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26089e4: jmp    26089ec
    0x26089e6: xorps  xmm0,xmm0
    0x26089e9: movups XMMWORD PTR [rbx],xmm0
    0x26089ec: lea    rdi,[rsp+0x10]
    0x26089f1: call   1f19200 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::~shared_ptr()@plt>
    0x26089f6: lea    rdi,[rsp+0x8]
    0x26089fb: call   1f37360 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::~Allocator()@plt>
    0x2608a00: mov    rax,rbx
    0x2608a03: add    rsp,0x20
    0x2608a07: pop    rbx
    0x2608a08: pop    r14
    0x2608a0a: pop    r15
    0x2608a0c: ret
    0x2608a0d: mov    rbx,rax
    0x2608a10: lea    rdi,[rsp+0x10]
    0x2608a15: call   1f19200 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::~shared_ptr()@plt>
    0x2608a1a: jmp    2608a1f
    0x2608a1c: mov    rbx,rax
    0x2608a1f: lea    rdi,[rsp+0x8]
    0x2608a24: call   1f37360 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::~Allocator()@plt>
    0x2608a29: mov    rdi,rbx
    0x2608a2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2608990";
}
// XP2 pending 0x2608a40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2608a40: xor    eax,eax
    0x2608a42: cmp    QWORD PTR [rsi],0x0
    0x2608a46: sete   al
    0x2608a49: lea    eax,[rax+rax*4]
    0x2608a4c: ret
    */
    throw "TODO: reconstruct 0x2608a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>
// XP2 pending 0x24a6c60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>::EffectFactory() {
    /* XP2 assembly
    0x24a6c60: push   r14
    0x24a6c62: push   rbx
    0x24a6c63: push   rax
    0x24a6c64: mov    rbx,rdi
    0x24a6c67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a6c6c: mov    rax,QWORD PTR [rip+0x166ec95]        # 3b15908 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>+0x999e0>
    0x24a6c73: add    rax,0x10
    0x24a6c77: mov    QWORD PTR [rbx],rax
    0x24a6c7a: lea    rdi,[rip+0x96c1b5]        # 2e12e36 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1386>
    0x24a6c81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a6c86: mov    DWORD PTR [rbx+0x8],eax
    0x24a6c89: add    rsp,0x8
    0x24a6c8d: pop    rbx
    0x24a6c8e: pop    r14
    0x24a6c90: ret
    0x24a6c91: mov    r14,rax
    0x24a6c94: mov    rdi,rbx
    0x24a6c97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a6c9c: mov    rdi,r14
    0x24a6c9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a6c60";
}
// XP2 pending 0x24a6d80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>::~EffectFactory() {
    /* XP2 assembly
    0x24a6d80: push   rbx
    0x24a6d81: mov    rbx,rdi
    0x24a6d84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a6d89: mov    rdi,rbx
    0x24a6d8c: pop    rbx
    0x24a6d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a6d80";
}
// XP2 pending 0x24a6da0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>::GetTypeId() const {
    /* XP2 assembly
    0x24a6da0: mov    eax,DWORD PTR [rdi+0x8]
    0x24a6da3: ret
    */
    throw "TODO: reconstruct 0x24a6da0";
}
// XP2 pending 0x24a6db0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>::GetTypeName() const {
    /* XP2 assembly
    0x24a6db0: lea    rax,[rip+0x96c07f]        # 2e12e36 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1386>
    0x24a6db7: ret
    */
    throw "TODO: reconstruct 0x24a6db0";
}
// XP2 pending 0x24a6dc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a6dc0: mov    rdi,rsi
    0x24a6dc3: jmp    1f4a7e0 <GameEffects::Effects::AdjustPlotYield::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24a6dc0";
}
// XP2 pending 0x24a6dd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a6dd0: mov    al,0x1
    0x24a6dd2: ret
    */
    throw "TODO: reconstruct 0x24a6dd0";
}
// XP2 pending 0x24a6de0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a6de0: push   r15
    0x24a6de2: push   r14
    0x24a6de4: push   rbx
    0x24a6de5: sub    rsp,0x20
    0x24a6de9: mov    r14,rdx
    0x24a6dec: mov    r15,rdi
    0x24a6def: lea    rbx,[rsp+0x8]
    0x24a6df4: mov    rdi,rbx
    0x24a6df7: call   1f671f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotYield>::Allocator()@plt>
    0x24a6dfc: lea    rdi,[rsp+0x10]
    0x24a6e01: mov    rsi,rbx
    0x24a6e04: call   1f68b40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlotYield> std::__1::shared_ptr<GameEffects::Effects::AdjustPlotYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotYield> const&)@plt>
    0x24a6e09: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a6e0e: test   rdi,rdi
    0x24a6e11: je     24a6e3a
    0x24a6e13: mov    rsi,r14
    0x24a6e16: call   1f26090 <GameEffects::Effects::AdjustPlotYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a6e1b: test   al,al
    0x24a6e1d: je     24a6e3a
    0x24a6e1f: mov    rax,QWORD PTR [rsp+0x10]
    0x24a6e24: mov    QWORD PTR [r15],rax
    0x24a6e27: mov    rax,QWORD PTR [rsp+0x18]
    0x24a6e2c: mov    QWORD PTR [r15+0x8],rax
    0x24a6e30: xorps  xmm0,xmm0
    0x24a6e33: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a6e38: jmp    24a6e41
    0x24a6e3a: xorps  xmm0,xmm0
    0x24a6e3d: movups XMMWORD PTR [r15],xmm0
    0x24a6e41: lea    rdi,[rsp+0x10]
    0x24a6e46: call   1e18fc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlotYield>::~shared_ptr()@plt>
    0x24a6e4b: lea    rdi,[rsp+0x8]
    0x24a6e50: call   1ed5040 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotYield>::~Allocator()@plt>
    0x24a6e55: mov    rax,r15
    0x24a6e58: add    rsp,0x20
    0x24a6e5c: pop    rbx
    0x24a6e5d: pop    r14
    0x24a6e5f: pop    r15
    0x24a6e61: ret
    0x24a6e62: mov    rbx,rax
    0x24a6e65: lea    rdi,[rsp+0x10]
    0x24a6e6a: call   1e18fc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlotYield>::~shared_ptr()@plt>
    0x24a6e6f: jmp    24a6e74
    0x24a6e71: mov    rbx,rax
    0x24a6e74: lea    rdi,[rsp+0x8]
    0x24a6e79: call   1ed5040 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlotYield>::~Allocator()@plt>
    0x24a6e7e: mov    rdi,rbx
    0x24a6e81: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a6de0";
}
// XP2 pending 0x24a6e90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a6e90: xor    eax,eax
    0x24a6e92: cmp    QWORD PTR [rsi],0x0
    0x24a6e96: sete   al
    0x24a6e99: lea    eax,[rax+rax*4]
    0x24a6e9c: ret
    */
    throw "TODO: reconstruct 0x24a6e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity>
// XP2 pending 0x24a74d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity>::EffectFactory() {
    /* XP2 assembly
    0x24a74d0: push   r14
    0x24a74d2: push   rbx
    0x24a74d3: push   rax
    0x24a74d4: mov    rbx,rdi
    0x24a74d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a74dc: mov    rax,QWORD PTR [rip+0x16707bd]        # 3b17ca0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity>+0x9bcb8>
    0x24a74e3: add    rax,0x10
    0x24a74e7: mov    QWORD PTR [rbx],rax
    0x24a74ea: lea    rdi,[rip+0x96ba00]        # 2e12ef1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1441>
    0x24a74f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a74f6: mov    DWORD PTR [rbx+0x8],eax
    0x24a74f9: add    rsp,0x8
    0x24a74fd: pop    rbx
    0x24a74fe: pop    r14
    0x24a7500: ret
    0x24a7501: mov    r14,rax
    0x24a7504: mov    rdi,rbx
    0x24a7507: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a750c: mov    rdi,r14
    0x24a750f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a74d0";
}
// XP2 pending 0x24a75f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity>::~EffectFactory() {
    /* XP2 assembly
    0x24a75f0: push   rbx
    0x24a75f1: mov    rbx,rdi
    0x24a75f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a75f9: mov    rdi,rbx
    0x24a75fc: pop    rbx
    0x24a75fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a75f0";
}
// XP2 pending 0x24a7610
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity>::GetTypeId() const {
    /* XP2 assembly
    0x24a7610: mov    eax,DWORD PTR [rdi+0x8]
    0x24a7613: ret
    */
    throw "TODO: reconstruct 0x24a7610";
}
// XP2 pending 0x24a7620
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity>::GetTypeName() const {
    /* XP2 assembly
    0x24a7620: lea    rax,[rip+0x96b8ca]        # 2e12ef1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1441>
    0x24a7627: ret
    */
    throw "TODO: reconstruct 0x24a7620";
}
// XP2 pending 0x24a7630
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a7630: ret
    */
    throw "TODO: reconstruct 0x24a7630";
}
// XP2 pending 0x24a7640
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a7640: mov    al,0x1
    0x24a7642: ret
    */
    throw "TODO: reconstruct 0x24a7640";
}
// XP2 pending 0x24a7650
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a7650: push   r15
    0x24a7652: push   r14
    0x24a7654: push   rbx
    0x24a7655: sub    rsp,0x20
    0x24a7659: mov    r14,rdx
    0x24a765c: mov    rbx,rdi
    0x24a765f: lea    r15,[rsp+0x8]
    0x24a7664: mov    rdi,r15
    0x24a7667: call   1f9f110 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPolicyAmenity>::Allocator()@plt>
    0x24a766c: lea    rdi,[rsp+0x10]
    0x24a7671: mov    rsi,r15
    0x24a7674: call   1fa3e10 <std::__1::shared_ptr<GameEffects::Effects::AdjustPolicyAmenity> std::__1::shared_ptr<GameEffects::Effects::AdjustPolicyAmenity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPolicyAmenity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPolicyAmenity> const&)@plt>
    0x24a7679: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a767e: test   rdi,rdi
    0x24a7681: je     24a76a6
    0x24a7683: mov    rsi,r14
    0x24a7686: call   1e1e2a0 <GameEffects::Effects::AdjustPolicyAmenity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a768b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a7690: mov    QWORD PTR [rbx],rax
    0x24a7693: mov    rax,QWORD PTR [rsp+0x18]
    0x24a7698: mov    QWORD PTR [rbx+0x8],rax
    0x24a769c: xorps  xmm0,xmm0
    0x24a769f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a76a4: jmp    24a76ac
    0x24a76a6: xorps  xmm0,xmm0
    0x24a76a9: movups XMMWORD PTR [rbx],xmm0
    0x24a76ac: lea    rdi,[rsp+0x10]
    0x24a76b1: call   1e2c900 <std::__1::shared_ptr<GameEffects::Effects::AdjustPolicyAmenity>::~shared_ptr()@plt>
    0x24a76b6: lea    rdi,[rsp+0x8]
    0x24a76bb: call   1efd920 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPolicyAmenity>::~Allocator()@plt>
    0x24a76c0: mov    rax,rbx
    0x24a76c3: add    rsp,0x20
    0x24a76c7: pop    rbx
    0x24a76c8: pop    r14
    0x24a76ca: pop    r15
    0x24a76cc: ret
    0x24a76cd: mov    rbx,rax
    0x24a76d0: lea    rdi,[rsp+0x10]
    0x24a76d5: call   1e2c900 <std::__1::shared_ptr<GameEffects::Effects::AdjustPolicyAmenity>::~shared_ptr()@plt>
    0x24a76da: jmp    24a76df
    0x24a76dc: mov    rbx,rax
    0x24a76df: lea    rdi,[rsp+0x8]
    0x24a76e4: call   1efd920 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPolicyAmenity>::~Allocator()@plt>
    0x24a76e9: mov    rdi,rbx
    0x24a76ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a7650";
}
// XP2 pending 0x24a7700
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a7700: xor    eax,eax
    0x24a7702: cmp    QWORD PTR [rsi],0x0
    0x24a7706: sete   al
    0x24a7709: lea    eax,[rax+rax*4]
    0x24a770c: ret
    */
    throw "TODO: reconstruct 0x24a7700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing>
// XP2 pending 0x24a7a30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing>::EffectFactory() {
    /* XP2 assembly
    0x24a7a30: push   r14
    0x24a7a32: push   rbx
    0x24a7a33: push   rax
    0x24a7a34: mov    rbx,rdi
    0x24a7a37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a7a3c: mov    rax,QWORD PTR [rip+0x166b62d]        # 3b13070 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing>+0x96fc8>
    0x24a7a43: add    rax,0x10
    0x24a7a47: mov    QWORD PTR [rbx],rax
    0x24a7a4a: lea    rdi,[rip+0x96b4bd]        # 2e12f0e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x145e>
    0x24a7a51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a7a56: mov    DWORD PTR [rbx+0x8],eax
    0x24a7a59: add    rsp,0x8
    0x24a7a5d: pop    rbx
    0x24a7a5e: pop    r14
    0x24a7a60: ret
    0x24a7a61: mov    r14,rax
    0x24a7a64: mov    rdi,rbx
    0x24a7a67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a7a6c: mov    rdi,r14
    0x24a7a6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a7a30";
}
// XP2 pending 0x24a7b50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing>::~EffectFactory() {
    /* XP2 assembly
    0x24a7b50: push   rbx
    0x24a7b51: mov    rbx,rdi
    0x24a7b54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a7b59: mov    rdi,rbx
    0x24a7b5c: pop    rbx
    0x24a7b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a7b50";
}
// XP2 pending 0x24a7b70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing>::GetTypeId() const {
    /* XP2 assembly
    0x24a7b70: mov    eax,DWORD PTR [rdi+0x8]
    0x24a7b73: ret
    */
    throw "TODO: reconstruct 0x24a7b70";
}
// XP2 pending 0x24a7b80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing>::GetTypeName() const {
    /* XP2 assembly
    0x24a7b80: lea    rax,[rip+0x96b387]        # 2e12f0e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x145e>
    0x24a7b87: ret
    */
    throw "TODO: reconstruct 0x24a7b80";
}
// XP2 pending 0x24a7b90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a7b90: ret
    */
    throw "TODO: reconstruct 0x24a7b90";
}
// XP2 pending 0x24a7ba0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a7ba0: mov    al,0x1
    0x24a7ba2: ret
    */
    throw "TODO: reconstruct 0x24a7ba0";
}
// XP2 pending 0x24a7bb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a7bb0: push   r15
    0x24a7bb2: push   r14
    0x24a7bb4: push   rbx
    0x24a7bb5: sub    rsp,0x20
    0x24a7bb9: mov    r14,rdx
    0x24a7bbc: mov    rbx,rdi
    0x24a7bbf: lea    r15,[rsp+0x8]
    0x24a7bc4: mov    rdi,r15
    0x24a7bc7: call   1e65d30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPolicyHousing>::Allocator()@plt>
    0x24a7bcc: lea    rdi,[rsp+0x10]
    0x24a7bd1: mov    rsi,r15
    0x24a7bd4: call   1f8ff60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPolicyHousing> std::__1::shared_ptr<GameEffects::Effects::AdjustPolicyHousing>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPolicyHousing>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPolicyHousing> const&)@plt>
    0x24a7bd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a7bde: test   rdi,rdi
    0x24a7be1: je     24a7c06
    0x24a7be3: mov    rsi,r14
    0x24a7be6: call   1e6c3f0 <GameEffects::Effects::AdjustPolicyHousing::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a7beb: mov    rax,QWORD PTR [rsp+0x10]
    0x24a7bf0: mov    QWORD PTR [rbx],rax
    0x24a7bf3: mov    rax,QWORD PTR [rsp+0x18]
    0x24a7bf8: mov    QWORD PTR [rbx+0x8],rax
    0x24a7bfc: xorps  xmm0,xmm0
    0x24a7bff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a7c04: jmp    24a7c0c
    0x24a7c06: xorps  xmm0,xmm0
    0x24a7c09: movups XMMWORD PTR [rbx],xmm0
    0x24a7c0c: lea    rdi,[rsp+0x10]
    0x24a7c11: call   1f82c40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPolicyHousing>::~shared_ptr()@plt>
    0x24a7c16: lea    rdi,[rsp+0x8]
    0x24a7c1b: call   1f20070 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPolicyHousing>::~Allocator()@plt>
    0x24a7c20: mov    rax,rbx
    0x24a7c23: add    rsp,0x20
    0x24a7c27: pop    rbx
    0x24a7c28: pop    r14
    0x24a7c2a: pop    r15
    0x24a7c2c: ret
    0x24a7c2d: mov    rbx,rax
    0x24a7c30: lea    rdi,[rsp+0x10]
    0x24a7c35: call   1f82c40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPolicyHousing>::~shared_ptr()@plt>
    0x24a7c3a: jmp    24a7c3f
    0x24a7c3c: mov    rbx,rax
    0x24a7c3f: lea    rdi,[rsp+0x8]
    0x24a7c44: call   1f20070 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPolicyHousing>::~Allocator()@plt>
    0x24a7c49: mov    rdi,rbx
    0x24a7c4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a7bb0";
}
// XP2 pending 0x24a7c60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a7c60: xor    eax,eax
    0x24a7c62: cmp    QWORD PTR [rsi],0x0
    0x24a7c66: sete   al
    0x24a7c69: lea    eax,[rax+rax*4]
    0x24a7c6c: ret
    */
    throw "TODO: reconstruct 0x24a7c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>
// XP2 pending 0x2608d70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>::EffectFactory() {
    /* XP2 assembly
    0x2608d70: push   r14
    0x2608d72: push   rbx
    0x2608d73: push   rax
    0x2608d74: mov    rbx,rdi
    0x2608d77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2608d7c: mov    rax,QWORD PTR [rip+0x1503fb5]        # 3b0cd38 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>+0x6a440>
    0x2608d83: add    rax,0x10
    0x2608d87: mov    QWORD PTR [rbx],rax
    0x2608d8a: lea    rdi,[rip+0x89aa48]        # 2ea37d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe0a9>
    0x2608d91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2608d96: mov    DWORD PTR [rbx+0x8],eax
    0x2608d99: add    rsp,0x8
    0x2608d9d: pop    rbx
    0x2608d9e: pop    r14
    0x2608da0: ret
    0x2608da1: mov    r14,rax
    0x2608da4: mov    rdi,rbx
    0x2608da7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2608dac: mov    rdi,r14
    0x2608daf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2608d70";
}
// XP2 pending 0x2608e90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>::~EffectFactory() {
    /* XP2 assembly
    0x2608e90: push   rbx
    0x2608e91: mov    rbx,rdi
    0x2608e94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2608e99: mov    rdi,rbx
    0x2608e9c: pop    rbx
    0x2608e9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2608e90";
}
// XP2 pending 0x2608eb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>::GetTypeId() const {
    /* XP2 assembly
    0x2608eb0: mov    eax,DWORD PTR [rdi+0x8]
    0x2608eb3: ret
    */
    throw "TODO: reconstruct 0x2608eb0";
}
// XP2 pending 0x2608ec0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>::GetTypeName() const {
    /* XP2 assembly
    0x2608ec0: lea    rax,[rip+0x89a912]        # 2ea37d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe0a9>
    0x2608ec7: ret
    */
    throw "TODO: reconstruct 0x2608ec0";
}
// XP2 pending 0x2608ed0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2608ed0: ret
    */
    throw "TODO: reconstruct 0x2608ed0";
}
// XP2 pending 0x2608ee0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2608ee0: mov    al,0x1
    0x2608ee2: ret
    */
    throw "TODO: reconstruct 0x2608ee0";
}
// XP2 pending 0x2608ef0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2608ef0: push   r15
    0x2608ef2: push   r14
    0x2608ef4: push   rbx
    0x2608ef5: sub    rsp,0x20
    0x2608ef9: mov    r14,rdx
    0x2608efc: mov    rbx,rdi
    0x2608eff: lea    r15,[rsp+0x8]
    0x2608f04: mov    rdi,r15
    0x2608f07: call   1ec15b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPopulationAfterConquest>::Allocator()@plt>
    0x2608f0c: lea    rdi,[rsp+0x10]
    0x2608f11: mov    rsi,r15
    0x2608f14: call   1f962f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPopulationAfterConquest> std::__1::shared_ptr<GameEffects::Effects::AdjustPopulationAfterConquest>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPopulationAfterConquest>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPopulationAfterConquest> const&)@plt>
    0x2608f19: mov    rdi,QWORD PTR [rsp+0x10]
    0x2608f1e: test   rdi,rdi
    0x2608f21: je     2608f46
    0x2608f23: mov    rsi,r14
    0x2608f26: call   1f51ac0 <GameEffects::Effects::AdjustPopulationAfterConquest::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2608f2b: mov    rax,QWORD PTR [rsp+0x10]
    0x2608f30: mov    QWORD PTR [rbx],rax
    0x2608f33: mov    rax,QWORD PTR [rsp+0x18]
    0x2608f38: mov    QWORD PTR [rbx+0x8],rax
    0x2608f3c: xorps  xmm0,xmm0
    0x2608f3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2608f44: jmp    2608f4c
    0x2608f46: xorps  xmm0,xmm0
    0x2608f49: movups XMMWORD PTR [rbx],xmm0
    0x2608f4c: lea    rdi,[rsp+0x10]
    0x2608f51: call   1eb0fe0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPopulationAfterConquest>::~shared_ptr()@plt>
    0x2608f56: lea    rdi,[rsp+0x8]
    0x2608f5b: call   1fb2990 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPopulationAfterConquest>::~Allocator()@plt>
    0x2608f60: mov    rax,rbx
    0x2608f63: add    rsp,0x20
    0x2608f67: pop    rbx
    0x2608f68: pop    r14
    0x2608f6a: pop    r15
    0x2608f6c: ret
    0x2608f6d: mov    rbx,rax
    0x2608f70: lea    rdi,[rsp+0x10]
    0x2608f75: call   1eb0fe0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPopulationAfterConquest>::~shared_ptr()@plt>
    0x2608f7a: jmp    2608f7f
    0x2608f7c: mov    rbx,rax
    0x2608f7f: lea    rdi,[rsp+0x8]
    0x2608f84: call   1fb2990 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPopulationAfterConquest>::~Allocator()@plt>
    0x2608f89: mov    rdi,rbx
    0x2608f8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2608ef0";
}
// XP2 pending 0x2608fa0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2608fa0: xor    eax,eax
    0x2608fa2: cmp    QWORD PTR [rsi],0x0
    0x2608fa6: sete   al
    0x2608fa9: lea    eax,[rax+rax*4]
    0x2608fac: ret
    */
    throw "TODO: reconstruct 0x2608fa0";
}
#endif // XP2 scaffold
