#include "GameEffects/Effects/CityFounding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"

#include <algorithm>
#include <bit>
#include <stdexcept>

namespace Simulation::Modifiers {

void RegisterPlotYieldCollections(ModifierRegistry& registry, GameCore::City::Placement& world) {
    const auto bind = [&]<class Collection>() {
        auto factory = std::make_shared<CollectionFactory>();
        factory->type = GameCore::Utilities::MakeHash(Collection::GetTypeName());
        factory->create = [&world](const Object& owner) {
            auto items = std::make_shared<Collection>(world);
            return items->Initialize(owner) ? items : nullptr;
        };
        registry.collections.push_back(std::move(factory));
    };
    bind.operator()<GameEffects::Collections::CityPlotYields>();
    bind.operator()<GameEffects::Collections::PlayerPlotYields>();
}

} // namespace Simulation::Modifiers

namespace GameEffects::Collections {

// Linux XP2 RVA 0x245c440
CityPlotYields::CityPlotYields(GameCore::City::Placement& world) : world_(world) {}

// Linux XP2 RVA 0x233f7b0
// Linux XP2 RVA 0x233f810
CityPlotYields::~CityPlotYields() {
    m_OnPlotYieldsCollectionItemAddedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233f830
const char* CityPlotYields::GetTypeName() { return "COLLECTION_CITY_PLOT_YIELDS"; }

// Linux XP2 RVA 0x233f840
void CityPlotYields::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24640b0
PlayerPlotYields::PlayerPlotYields(GameCore::City::Placement& world) : world_(world) {}

// Linux XP2 RVA 0x2341d50
// Linux XP2 RVA 0x2341db0
PlayerPlotYields::~PlayerPlotYields() {
    m_OnPlotYieldsCollectionItemAddedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2341dd0
const char* PlayerPlotYields::GetTypeName() { return "COLLECTION_PLAYER_PLOT_YIELDS"; }

// Linux XP2 RVA 0x2341de0
void PlayerPlotYields::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2465240
SinglePlotYields::SinglePlotYields(GameCore::City::Placement& world) : world_(world) {}

// Linux XP2 RVA 0x2342310
// Linux XP2 RVA 0x2342370
SinglePlotYields::~SinglePlotYields() {
    m_OnPlotYieldsCollectionItemAddedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2342390
const char* SinglePlotYields::GetTypeName() { return "COLLECTION_SINGLE_PLOT_YIELDS"; }

// Linux XP2 RVA 0x23423a0
void SinglePlotYields::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Collections

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24a7110
AdjustPlotYield::AdjustPlotYield() = default;

// Linux XP2 RVA 0x23fcaa0
int AdjustPlotYield::WholeAmount(int amount_q8) {
    return amount_q8 >> 8;
}

// Linux XP2 RVA 0x23fcab0
int AdjustPlotYield::YieldIndex(std::uint32_t index) {
    return static_cast<int>(index);
}

// Linux XP2 RVA 0x2352f80
bool AdjustPlotYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    std::array<int, 32> amounts;
    const auto last = args.GetNumericValues("Amount", amounts);
    m_Amounts.reserve(last - amounts.begin());
    for (auto it = amounts.begin(); it != last; ++it) m_Amounts.push_back(WholeAmount(*it));

    ArgumentProcessor::ArgumentIndexList types;
    const auto end = args.GetDefinitionIndices("YieldType", GameCore::Definitions::GetYieldDefinitions(), types);
    for (auto it = types.begin(); it != end; ++it) m_Yields.push_back(GameCore::YieldTypes(YieldIndex(*it)));
    return !m_Yields.empty() && (m_Amounts.size() == 1 || m_Amounts.size() == m_Yields.size());
}

bool AdjustPlotYield::Initialize(std::span<const int> amounts_q8, std::span<const int> types) {
    for (int amount : amounts_q8) m_Amounts.push_back(WholeAmount(amount));
    for (int type : types) m_Yields.push_back(GameCore::YieldTypes(type));
    return !m_Yields.empty() && (m_Amounts.size() == 1 || m_Amounts.size() == m_Yields.size());
}

// Linux XP2 RVA 0x2353110
bool AdjustPlotYield::Apply(const ModifierObjectReference& subject, int) {
    auto* object = subject ? subject->QueryInterface<IPlotYieldsInterface>() : nullptr;
    if (!object || m_Amounts.empty() || m_Yields.empty()) return false;
    auto& data = object->EditPlotYields();
    for (std::size_t i = 0; i < m_Yields.size(); ++i)
        data.ChangePlotYield(m_Yields[i], m_Amounts[i < m_Amounts.size() ? i : 0]);
    return true;
}

// Linux XP2 RVA 0x2353270
bool AdjustPlotYield::Remove(const ModifierObjectReference& subject, int) {
    auto* object = subject ? subject->QueryInterface<IPlotYieldsInterface>() : nullptr;
    if (!object || m_Amounts.empty() || m_Yields.empty()) return false;
    auto& data = object->EditPlotYields();
    for (std::size_t i = 0; i < m_Yields.size(); ++i) {
        const int amount = m_Amounts[i < m_Amounts.size() ? i : 0];
        data.ChangePlotYield(m_Yields[i], static_cast<int>(0u - static_cast<std::uint32_t>(amount)));
    }
    return true;
}

Simulation::Modifiers::Effect AdjustPlotYield::Bind() const {
    return Simulation::Modifiers::BindEffect(std::make_shared<AdjustPlotYield>(*this));
}

// Linux XP2 RVA 0x23dd480
bool NoCultureBorderExpansion::Initialize() { return true; }

// Linux XP2 RVA 0x23dd4a0
bool NoCultureBorderExpansion::Apply(GameCore::City::Instance& city) const {
    city.EditCulture().SetNoCultureBorderExpansion(true);
    return true;
}

// Linux XP2 RVA 0x23dd4c0
bool NoCultureBorderExpansion::Remove(GameCore::City::Instance& city) const {
    city.EditCulture().SetNoCultureBorderExpansion(false);
    return true;
}

// Linux XP2 RVA 0x23a4950
bool AdjustDisableSettling::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bDisable = args.GetBooleanValue("Disabled", false);
    return true;
}

// Linux XP2 RVA 0x23a49b0
bool AdjustDisableSettling::Apply(PlayerReference player) {
    player->EditUnits()->SetSettlingDisabled(m_bDisable);
    return true;
}

// Linux XP2 RVA 0x23a49d0
bool AdjustDisableSettling::Remove(PlayerReference player) {
    player->EditUnits()->SetSettlingDisabled(!m_bDisable);
    return true;
}

// Linux XP2 RVA 0x23a4a00
bool AdjustDisableSettling::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2347a80
bool AdjustCityReligionOnCapture::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x2347af0
bool AdjustCityReligionOnCapture::Apply(GameCore::Unit::Instance& unit) const {
    unit.SetDominantOnConquer(enable);
    return false;
}

// Linux XP2 RVA 0x2347b10
bool AdjustCityReligionOnCapture::Remove(GameCore::Unit::Instance&) const { return false; }

// Linux XP2 RVA 0x2347b20
bool AdjustCityReligionOnCapture::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236c560
bool GrantPlot::Apply(Simulation::Harvest::World& world, const GameCore::Unit::Instance& unit) const {
    auto& cities = world.build.game;
    const Simulation::FoundCity::Id owner = unit.GetOwner();
    const auto* map = cities.grants.game.map;
    if (!map) return false;
    const auto* plot = unit.GetPlot(*map);
    if (plot) {
        if (auto* city = world.FindClosest(owner, *plot, true, owner))
            cities.AnnexPlot(*city, plot->location);
    }
    return false;
}

// Linux XP2 RVA 0x236c600
bool GrantPlot::Remove(const GameCore::Unit::Instance&) const { return false; }

// Linux XP2 RVA 0x236c610
bool GrantPlot::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2344de0
bool AdjustBorderExpansion::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2344e60
bool AdjustBorderExpansion::Apply(CityReference city) {
    city->EditCulture().ChangeBorderExpansionModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2344e80
bool AdjustBorderExpansion::Remove(CityReference city) {
    city->EditCulture().ChangeBorderExpansionModifier(static_cast<int>(0u - static_cast<unsigned>(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x2344dc0
const char* AdjustBorderExpansion::GetTypeName() { return "EFFECT_ADJUST_CITY_CULTURE_BORDER_EXPANSION"; }

// Linux XP2 RVA 0x2344dd0
void AdjustBorderExpansion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2347a60
const char* AdjustCityReligionOnCapture::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_ON_CAPTURE"; }

// Linux XP2 RVA 0x2347a70
void AdjustCityReligionOnCapture::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2478490
void AdjustCityReligionOnCapture::Construct() {
    /* XP2 assembly
    0x2478490: push   rbx
    0x2478491: mov    rbx,rdi
    0x2478494: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2478499: mov    rax,QWORD PTR [rip+0x169ff20]        # 3b183c0 <vtable for GameEffects::Effects::AdjustCityReligionOnCapture+0xdcdc8>
    0x24784a0: add    rax,0x10
    0x24784a4: mov    QWORD PTR [rbx],rax
    0x24784a7: pop    rbx
    0x24784a8: ret
    */
    ::xp2::unimplemented(0x2478490);
}

// Linux XP2 RVA 0x23a4930
const char* AdjustDisableSettling::GetTypeName() { return "EFFECT_ADJUST_DISABLE_SETTLING"; }

// Linux XP2 RVA 0x23a4940
void AdjustDisableSettling::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2352ed0
const char* AdjustPlotYield::GetTypeName() { return "EFFECT_ADJUST_PLOT_YIELD"; }

// Linux XP2 RVA 0x2352ee0
void AdjustPlotYield::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlotYield");
    info.Description("Adjusts the yield of a given plot by the specified values.");
    info.Argument("YieldType")
        .Description("One or more yield types separated by a comma.")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
    info.Argument("Amount")
        .Description("The amount of yield change.  Must be either a single value or multiple to match each yield type.")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x236c540
const char* GrantPlot::GetTypeName() { return "EFFECT_GRANT_PLOT"; }

// Linux XP2 RVA 0x236c550
void GrantPlot::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ec210
void GrantPlot::Construct() {
    /* XP2 assembly
    0x24ec210: push   rbx
    0x24ec211: mov    rbx,rdi
    0x24ec214: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ec219: mov    rax,QWORD PTR [rip+0x1629fe0]        # 3b16200 <vtable for GameEffects::Effects::GrantPlot+0xcd3f8>
    0x24ec220: add    rax,0x10
    0x24ec224: mov    QWORD PTR [rbx],rax
    0x24ec227: pop    rbx
    0x24ec228: ret
    */
    ::xp2::unimplemented(0x24ec210);
}

// Linux XP2 RVA 0x23dd460
const char* NoCultureBorderExpansion::GetTypeName() { return "EFFECT_ADJUST_CITY_NO_CULTURE_BORDER_EXPANSION"; }

// Linux XP2 RVA 0x23dd470
void NoCultureBorderExpansion::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2620160
void NoCultureBorderExpansion::Construct() {
    /* XP2 assembly
    0x2620160: push   rbx
    0x2620161: mov    rbx,rdi
    0x2620164: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2620169: mov    rax,QWORD PTR [rip+0x14e8438]        # 3b085a8 <vtable for GameEffects::Effects::NoCultureBorderExpansion+0xa9700>
    0x2620170: add    rax,0x10
    0x2620174: mov    QWORD PTR [rbx],rax
    0x2620177: pop    rbx
    0x2620178: ret
    */
    ::xp2::unimplemented(0x2620160);
}

} // namespace GameEffects::Effects

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ede20
Simulation::Modifiers::ObjectTypeId PlotYields::GetTypeId() const {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(
        std::array{0x4003d094d30ce7a4ULL, 0xf7ff8c89c67b0fa9ULL});
}

// XP2 pending 0x23ede40
std::string PlotYields::GetTypeName() const {
    /* XP2 assembly
    0x23ede40: push   r14
    0x23ede42: push   rbx
    0x23ede43: push   rax
    0x23ede44: mov    rbx,rdi
    0x23ede47: xorps  xmm0,xmm0
    0x23ede4a: movups XMMWORD PTR [rbx],xmm0
    0x23ede4d: mov    QWORD PTR [rbx+0x10],0x0
    0x23ede55: lea    r14,[rip+0xab7357]        # 2ea51b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa83>
    0x23ede5c: mov    rdi,r14
    0x23ede5f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ede64: mov    rdi,rbx
    0x23ede67: mov    rsi,r14
    0x23ede6a: mov    rdx,rax
    0x23ede6d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ede72: mov    rax,rbx
    0x23ede75: add    rsp,0x8
    0x23ede79: pop    rbx
    0x23ede7a: pop    r14
    0x23ede7c: ret
    */
    ::xp2::unimplemented(0x23ede40);
}

// XP2 pending 0x23ede80
std::string PlotYields::GetName() const {
    /* XP2 assembly
    0x23ede80: push   r14
    0x23ede82: push   rbx
    0x23ede83: push   rax
    0x23ede84: mov    rbx,rdi
    0x23ede87: xorps  xmm0,xmm0
    0x23ede8a: movups XMMWORD PTR [rbx],xmm0
    0x23ede8d: mov    QWORD PTR [rbx+0x10],0x0
    0x23ede95: lea    r14,[rip+0xaa8d73]        # 2e96c0f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x14df>
    0x23ede9c: mov    rdi,r14
    0x23ede9f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23edea4: mov    rdi,rbx
    0x23edea7: mov    rsi,r14
    0x23edeaa: mov    rdx,rax
    0x23edead: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23edeb2: mov    rax,rbx
    0x23edeb5: add    rsp,0x8
    0x23edeb9: pop    rbx
    0x23edeba: pop    r14
    0x23edebc: ret
    */
    ::xp2::unimplemented(0x23ede80);
}

// XP2 pending 0x23ee010
std::string PlotYields::ToString() const {
    /* XP2 assembly
    0x23ee010: push   r15
    0x23ee012: push   r14
    0x23ee014: push   r13
    0x23ee016: push   r12
    0x23ee018: push   rbx
    0x23ee019: sub    rsp,0x120
    0x23ee020: mov    r12,rdi
    0x23ee023: lea    r14,[rsp+0x88]
    0x23ee02b: mov    rbx,QWORD PTR [rip+0x172f286]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23ee032: lea    r13,[rbx+0x40]
    0x23ee036: mov    QWORD PTR [rsp+0x18],r13
    0x23ee03b: lea    r15,[rsp+0x20]
    0x23ee040: mov    rax,QWORD PTR [rip+0x172a201]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23ee047: lea    rcx,[rax+0x18]
    0x23ee04b: mov    QWORD PTR [rsp+0x8],rcx
    0x23ee050: add    rax,0x40
    0x23ee054: mov    QWORD PTR [rsp+0x88],rax
    0x23ee05c: mov    QWORD PTR [rsp+0x10],0x0
    0x23ee065: mov    rdi,r14
    0x23ee068: mov    rsi,r15
    0x23ee06b: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23ee070: mov    QWORD PTR [rsp+0x110],0x0
    0x23ee07c: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23ee081: mov    DWORD PTR [rsp+0x118],eax
    0x23ee088: lea    rax,[rbx+0x18]
    0x23ee08c: mov    QWORD PTR [rsp+0x8],rax
    0x23ee091: add    rbx,0x68
    0x23ee095: mov    QWORD PTR [rsp+0x88],rbx
    0x23ee09d: mov    QWORD PTR [rsp+0x18],r13
    0x23ee0a2: mov    rdi,r15
    0x23ee0a5: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23ee0aa: mov    rax,QWORD PTR [rip+0x171ec27]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23ee0b1: add    rax,0x10
    0x23ee0b5: mov    QWORD PTR [rsp+0x20],rax
    0x23ee0ba: xorps  xmm0,xmm0
    0x23ee0bd: movups XMMWORD PTR [rsp+0x70],xmm0
    0x23ee0c2: movups XMMWORD PTR [rsp+0x60],xmm0
    0x23ee0c7: mov    DWORD PTR [rsp+0x80],0x18
    0x23ee0d2: lea    rdi,[rsp+0x18]
    0x23ee0d7: lea    rsi,[rip+0xaa8b31]        # 2e96c0f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x14df>
    0x23ee0de: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ee0e3: mov    rdi,r12
    0x23ee0e6: mov    rsi,r15
    0x23ee0e9: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23ee0ee: lea    rdi,[rsp+0x8]
    0x23ee0f3: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ee0f8: mov    rax,r12
    0x23ee0fb: add    rsp,0x120
    0x23ee102: pop    rbx
    0x23ee103: pop    r12
    0x23ee105: pop    r13
    0x23ee107: pop    r14
    0x23ee109: pop    r15
    0x23ee10b: ret
    0x23ee10c: mov    rbx,rax
    0x23ee10f: mov    rsi,QWORD PTR [rip+0x1720f22]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23ee116: add    rsi,0x8
    0x23ee11a: lea    rdi,[rsp+0x8]
    0x23ee11f: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23ee124: jmp    23ee129
    0x23ee126: mov    rbx,rax
    0x23ee129: mov    rdi,r14
    0x23ee12c: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23ee131: mov    rdi,rbx
    0x23ee134: call   1f76d40 <_Unwind_Resume@plt>
    0x23ee139: mov    rbx,rax
    0x23ee13c: lea    rdi,[rsp+0x8]
    0x23ee141: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ee146: mov    rdi,rbx
    0x23ee149: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23ee010);
}

// XP2 pending 0x23ee150
bool PlotYields::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23ee150: push   rbp
    0x23ee151: push   r15
    0x23ee153: push   r14
    0x23ee155: push   r12
    0x23ee157: push   rbx
    0x23ee158: mov    rbx,rsi
    0x23ee15b: mov    r12,rdi
    0x23ee15e: movabs r14,0xf7ff8c89c67b0fa9
    0x23ee168: movabs r15,0x4003d094d30ce7a4
    0x23ee172: mov    rax,QWORD PTR [rbx]
    0x23ee175: mov    rdi,rbx
    0x23ee178: call   QWORD PTR [rax+0x10]
    0x23ee17b: mov    rdi,rax
    0x23ee17e: mov    rsi,rdx
    0x23ee181: mov    rdx,r15
    0x23ee184: mov    rcx,r14
    0x23ee187: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23ee18c: test   al,al
    0x23ee18e: je     23ee1b1
    0x23ee190: mov    rdi,r12
    0x23ee193: call   1f56b20 <GameEffects::Objects::ModifierObject::GetInstanceId() const@plt>
    0x23ee198: mov    ebp,eax
    0x23ee19a: mov    rax,QWORD PTR [rbx]
    0x23ee19d: mov    rdi,rbx
    0x23ee1a0: call   QWORD PTR [rax+0x28]
    0x23ee1a3: cmp    ebp,eax
    0x23ee1a5: setl   al
    0x23ee1a8: pop    rbx
    0x23ee1a9: pop    r12
    0x23ee1ab: pop    r14
    0x23ee1ad: pop    r15
    0x23ee1af: pop    rbp
    0x23ee1b0: ret
    0x23ee1b1: mov    rax,QWORD PTR [rbx]
    0x23ee1b4: mov    rdi,rbx
    0x23ee1b7: call   QWORD PTR [rax+0x10]
    0x23ee1ba: mov    rdi,rax
    0x23ee1bd: mov    rsi,rdx
    0x23ee1c0: mov    rdx,r15
    0x23ee1c3: mov    rcx,r14
    0x23ee1c6: pop    rbx
    0x23ee1c7: pop    r12
    0x23ee1c9: pop    r14
    0x23ee1cb: pop    r15
    0x23ee1cd: pop    rbp
    0x23ee1ce: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    */
    ::xp2::unimplemented(0x23ee150);
}

// Linux XP2 RVA 0x2438c80
// Linux XP2 RVA 0x2438d00
PlotYields::~PlotYields() = default;

} // namespace GameEffects::Objects

namespace GameEffects {

// Linux XP2 RVA 0x23f1810
PlotYields::~PlotYields() = default;

// Linux XP2 RVA 0x23f1b40
ModifierReferenceList PlotYields::GetModifiers(Handle handle) {
    const auto range = std::ranges::equal_range(effects_, handle, {}, &Simulation::FoundCity::PlotYieldEffect::id);
    if (range.empty() || range.front().id != handle) return {};
    if (!system) throw std::logic_error("plot modifier lookup requires a bound modifier system");
    const auto modifiers = system->GetModifiersAffecting(range.front().object);
    return {modifiers.begin(), modifiers.end()};
}

// Linux XP2 RVA 0x23f1c20
const PlotYieldData* PlotYields::GetPlotYields(Handle handle) const {
    const auto it = std::ranges::lower_bound(effects_, handle, {}, &Simulation::FoundCity::PlotYieldEffect::id);
    if (it == effects_.end() || it->id != handle) return nullptr;
    IModifierObject& object = *it->object;
    const auto* view = object.QueryInterface<IPlotYieldsInterface>();
    return view ? &view->GetPlotYields() : nullptr;
}

} // namespace GameEffects
