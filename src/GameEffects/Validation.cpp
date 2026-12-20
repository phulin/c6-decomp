#include "GameEffects/Validation.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

namespace GameEffects {
namespace {

template<class Interface, class Target>
int CheckReferences(Validation& validation, Target* target, const Target* (Interface::*get)() const,
                    const char* warning) {
    if (validation.log_priority < 3) return 0;
    int count = 0;
    for (const auto& [id, weak] : validation.objects.GetObjects()) {
        auto object = weak.lock();
        if (!object) continue;
        auto* view = object->TryQueryInterface<Interface>();
        if (!view || (view->*get)() != target) continue;
        if (!count) {
            if (validation.message) validation.message(warning);
            if (validation.warning) validation.warning();
        }
        if (validation.log_references) validation.log_references(object);
        ++count;
    }
    return count;
}

} // namespace


// Linux XP2 RVA 0x233d5b0
Validation::Validation(Instance& instance) : owner(&instance), objects(instance.pool()) {}

Validation::Validation(const ObjectPool& pool, std::int32_t priority,
                       std::function<void()> warn, ReferenceLog references)
    : objects(pool), log_priority(priority), warning(std::move(warn)), log_references(std::move(references)) {}

// Linux XP2 RVA 0x2328ad0
void Validation::PreInit_Database_CheckDynamicModifiers() {
    using GameCore::Context::Globals;
    auto* db = Globals::GetContext() ? Globals::GetGameplayDatabase() : nullptr;
    if (!db) return;
    using Query = std::unique_ptr<Database::IDatabaseQuery1>;
    Query modifiers(db->Query("SELECT ModifierType from DynamicModifiers where ModifierType not in (select Type from Types)", -1));
    Query collections(db->Query("SELECT CollectionType  from DynamicModifiers where CollectionType not in (select Type from Types)", -1));
    Query effects(db->Query("SELECT EffectType from DynamicModifiers where EffectType not in (select Type from Types)", -1));

    // Linux XP2 RVA 0x233d5d0
    const auto checkMissing = [this](Query& query) {
        if (!query) return;
        while (query->Step()) {
            std::string type(query->GetText(0));
            if (missing_type) missing_type(type);
        }
        query->Reset();
    };
    checkMissing(modifiers);
    checkMissing(collections);
    checkMissing(effects);

    Query modifierKinds(db->Query("select ModifierType from DynamicModifiers inner join Types on Types.Type = DynamicModifiers.ModifierType where Types.Kind <> 'KIND_MODIFIER'", -1));
    Query collectionKinds(db->Query("select CollectionType from DynamicModifiers inner join Types on Types.Type = DynamicModifiers.CollectionType where Types.Kind <> 'KIND_COLLECTION'", -1));
    Query effectKinds(db->Query("select EffectType from DynamicModifiers inner join Types on Types.Type = DynamicModifiers.EffectType where Types.Kind <> 'KIND_EFFECT'", -1));
    // Linux XP2 RVA 0x233d680
    const auto checkKind = [this](Query& query, const char* expected) {
        if (!query) return;
        while (query->Step()) {
            std::string type(query->GetText(0));
            if (wrong_kind) wrong_kind(type, expected);
        }
        query->Reset();
    };
    // At 0x2328ba3 XP2 passes the original three stack slots again.
    checkKind(modifiers, "KIND_MODIFIER");
    checkKind(collections, "KIND_COLLECTION");
    checkKind(effects, "KIND_EFFECT");
}

// Linux XP2 RVA 0x2328db0
void Validation::PostInit_CheckCachedModifierDefinitions() {
    if (!owner) return;
    if (log_priority >= 2 && message) message("Checking Cached Modifier Definitions...");
    auto& system = owner->GetModifierSystem();
    auto& library = system.GetLibrary();
    const auto definitions = system.GetModifierDefinitions();
    for (const auto& definition : definitions) {
        auto factory = library.GetModifierFactoryByType(definition->GetTypeId());
        const auto result = factory ? static_cast<ValidateDefinitionResult>(factory->ValidateDefinition(definition))
                                    : ValidateDefinitionResult::NotSupported;
        if (result == ValidateDefinitionResult::Valid) {
            const auto text = "Modifier <" + definition->GetId() + "> is valid.";
            if (log_priority >= 3 && message) message(text);
            continue;
        }
        const char* reason = "Unknown";
        if (result == ValidateDefinitionResult::NotSupported)
            reason = "Cannot find modifier type in DynamicModifiers.";
        else if (result == ValidateDefinitionResult::InvalidArguments)
            reason = "Invalid Arguments";
        if (invalid_modifier) invalid_modifier(definition->GetId(), reason);
    }
    if (log_priority >= 2 && message) message("Finished Checking.");
}

// Linux XP2 RVA 0x233d5c0
Validation::~Validation() = default;

// Linux XP2 RVA 0x233d790
int Validation::Check_NoCityReferences(GameCore::City::Instance* target) {
    return CheckReferences(*this, target, &ICityInterface::GetCity,
                           "There are outstanding references to this city!");
}

// XP2 pending 0x233d8d0
void Validation::LogAllReferences(const GameEffects::ModifierObjectReference & o) {
    /* XP2 assembly
    0x233d8d0: push   r15
    0x233d8d2: push   r14
    0x233d8d4: push   r12
    0x233d8d6: push   rbx
    0x233d8d7: sub    rsp,0x68
    0x233d8db: mov    r14,rsi
    0x233d8de: mov    r15,rdi
    0x233d8e1: mov    rsi,QWORD PTR [r14]
    0x233d8e4: mov    rax,QWORD PTR [rsi]
    0x233d8e7: lea    rbx,[rsp+0x38]
    0x233d8ec: mov    rdi,rbx
    0x233d8ef: call   QWORD PTR [rax+0x48]
    0x233d8f2: mov    rdi,rbx
    0x233d8f5: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233d8fa: lea    rdi,[rsp+0x38]
    0x233d8ff: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233d904: mov    rdi,QWORD PTR [r15]
    0x233d907: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x233d90c: lea    rdi,[rsp+0x38]
    0x233d911: mov    rsi,rax
    0x233d914: mov    rdx,r14
    0x233d917: call   1f402d0 <GameEffects::ModifierSystem::GetModifiersReferencing(std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233d91c: mov    rax,QWORD PTR [rsp+0x40]
    0x233d921: cmp    rax,QWORD PTR [rsp+0x38]
    0x233d926: je     233d99d
    0x233d928: xorps  xmm0,xmm0
    0x233d92b: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x233d930: mov    QWORD PTR [rsp+0x30],0x0
    0x233d939: lea    rbx,[rip+0xb591f9]        # 2e96b39 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1409>
    0x233d940: mov    rdi,rbx
    0x233d943: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233d948: lea    rdi,[rsp+0x20]
    0x233d94d: mov    rsi,rbx
    0x233d950: mov    rdx,rax
    0x233d953: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233d958: lea    rdi,[rsp+0x20]
    0x233d95d: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233d962: lea    rdi,[rsp+0x20]
    0x233d967: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233d96c: mov    rbx,QWORD PTR [rsp+0x38]
    0x233d971: mov    r12,QWORD PTR [rsp+0x40]
    0x233d976: cmp    rbx,r12
    0x233d979: je     233d99d
    0x233d97b: nop    DWORD PTR [rax+rax*1+0x0]
    0x233d980: mov    rdi,QWORD PTR [rbx]
    0x233d983: mov    rax,QWORD PTR [rdi]
    0x233d986: call   QWORD PTR [rax+0x80]
    0x233d98c: mov    rdi,rax
    0x233d98f: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233d994: add    rbx,0x10
    0x233d998: cmp    r12,rbx
    0x233d99b: jne    233d980
    0x233d99d: mov    rdi,QWORD PTR [r15]
    0x233d9a0: call   1ea6540 <GameEffects::Instance::GetRequirementSystem()@plt>
    0x233d9a5: mov    r12,rax
    0x233d9a8: lea    rdi,[rsp+0x20]
    0x233d9ad: mov    rsi,r12
    0x233d9b0: mov    rdx,r14
    0x233d9b3: call   1f22a70 <GameEffects::RequirementSystem::GetRequirementSetsReferencing(std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233d9b8: mov    rax,QWORD PTR [rsp+0x28]
    0x233d9bd: cmp    rax,QWORD PTR [rsp+0x20]
    0x233d9c2: je     233da2d
    0x233d9c4: xorps  xmm0,xmm0
    0x233d9c7: movaps XMMWORD PTR [rsp],xmm0
    0x233d9cb: mov    QWORD PTR [rsp+0x10],0x0
    0x233d9d4: lea    r15,[rip+0xb59195]        # 2e96b70 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1440>
    0x233d9db: mov    rdi,r15
    0x233d9de: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233d9e3: mov    rdi,rsp
    0x233d9e6: mov    rsi,r15
    0x233d9e9: mov    rdx,rax
    0x233d9ec: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233d9f1: mov    rdi,rsp
    0x233d9f4: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233d9f9: mov    rdi,rsp
    0x233d9fc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233da01: mov    rbx,QWORD PTR [rsp+0x20]
    0x233da06: mov    r15,QWORD PTR [rsp+0x28]
    0x233da0b: cmp    rbx,r15
    0x233da0e: je     233da2d
    0x233da10: mov    rdi,QWORD PTR [rbx]
    0x233da13: mov    rax,QWORD PTR [rdi]
    0x233da16: call   QWORD PTR [rax+0x98]
    0x233da1c: mov    rdi,rax
    0x233da1f: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233da24: add    rbx,0x10
    0x233da28: cmp    r15,rbx
    0x233da2b: jne    233da10
    0x233da2d: mov    rdi,rsp
    0x233da30: mov    rsi,r12
    0x233da33: mov    rdx,r14
    0x233da36: call   1e45a20 <GameEffects::RequirementSystem::GetRequirementsReferencing(std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233da3b: mov    rax,QWORD PTR [rsp+0x8]
    0x233da40: cmp    rax,QWORD PTR [rsp]
    0x233da44: je     233dabd
    0x233da46: xorps  xmm0,xmm0
    0x233da49: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x233da4e: mov    QWORD PTR [rsp+0x60],0x0
    0x233da57: lea    rbx,[rip+0xb59112]        # 2e96b70 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1440>
    0x233da5e: mov    rdi,rbx
    0x233da61: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233da66: lea    rdi,[rsp+0x50]
    0x233da6b: mov    rsi,rbx
    0x233da6e: mov    rdx,rax
    0x233da71: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233da76: lea    rdi,[rsp+0x50]
    0x233da7b: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233da80: lea    rdi,[rsp+0x50]
    0x233da85: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233da8a: mov    rbx,QWORD PTR [rsp]
    0x233da8e: mov    r14,QWORD PTR [rsp+0x8]
    0x233da93: cmp    rbx,r14
    0x233da96: je     233dabd
    0x233da98: nop    DWORD PTR [rax+rax*1+0x0]
    0x233daa0: mov    rdi,QWORD PTR [rbx]
    0x233daa3: mov    rax,QWORD PTR [rdi]
    0x233daa6: call   QWORD PTR [rax+0xa0]
    0x233daac: mov    rdi,rax
    0x233daaf: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233dab4: add    rbx,0x10
    0x233dab8: cmp    r14,rbx
    0x233dabb: jne    233daa0
    0x233dabd: mov    rdi,rsp
    0x233dac0: call   1f8ebb0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirement>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirement> > >::~__vector_base()@plt>
    0x233dac5: lea    rdi,[rsp+0x20]
    0x233daca: call   1f3d420 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirementSet>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirementSet> > >::~__vector_base()@plt>
    0x233dacf: lea    rdi,[rsp+0x38]
    0x233dad4: call   1f540c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::~__vector_base()@plt>
    0x233dad9: add    rsp,0x68
    0x233dadd: pop    rbx
    0x233dade: pop    r12
    0x233dae0: pop    r14
    0x233dae2: pop    r15
    0x233dae4: ret
    0x233dae5: mov    rbx,rax
    0x233dae8: lea    rdi,[rsp+0x50]
    0x233daed: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233daf2: jmp    233db32
    0x233daf4: jmp    233db2f
    0x233daf6: mov    rbx,rax
    0x233daf9: mov    rdi,rsp
    0x233dafc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233db01: jmp    233db3f
    0x233db03: jmp    233db3c
    0x233db05: mov    rbx,rax
    0x233db08: lea    rdi,[rsp+0x20]
    0x233db0d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233db12: jmp    233db4e
    0x233db14: jmp    233db4b
    0x233db16: jmp    233db3c
    0x233db18: jmp    233db4b
    0x233db1a: mov    rbx,rax
    0x233db1d: lea    rdi,[rsp+0x38]
    0x233db22: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233db27: mov    rdi,rbx
    0x233db2a: call   1f76d40 <_Unwind_Resume@plt>
    0x233db2f: mov    rbx,rax
    0x233db32: mov    rdi,rsp
    0x233db35: call   1f8ebb0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirement>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirement> > >::~__vector_base()@plt>
    0x233db3a: jmp    233db3f
    0x233db3c: mov    rbx,rax
    0x233db3f: lea    rdi,[rsp+0x20]
    0x233db44: call   1f3d420 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirementSet>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirementSet> > >::~__vector_base()@plt>
    0x233db49: jmp    233db4e
    0x233db4b: mov    rbx,rax
    0x233db4e: lea    rdi,[rsp+0x38]
    0x233db53: call   1f540c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::~__vector_base()@plt>
    0x233db58: mov    rdi,rbx
    0x233db5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233d8d0);
}

// Linux XP2 RVA 0x233db60
int Validation::Check_NoDistrictReferences(GameCore::District::Instance* target) {
    return CheckReferences(*this, target, &IDistrictInterface::GetDistrict,
                           "There are outstanding references to this district!");
}

// Linux XP2 RVA 0x233dca0
int Validation::Check_NoPlayerReferences(GameCore::Player::Instance* target) {
    return CheckReferences(*this, target, &IPlayerInterface::GetPlayer,
                           "There are outstanding references to this player!");
}

} // namespace GameEffects
