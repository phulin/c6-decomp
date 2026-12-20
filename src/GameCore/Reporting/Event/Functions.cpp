#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Reporting/Message.hpp"
#include "Data/TypedVariant.hpp"
#include "Localization/String.hpp"
#include <EASTL/algorithm.h>
#include <EASTL/vector.h>

namespace GameCore::Reporting {

// The host composes uncached strings in Localization::String::toUTF8.
// Only the already composed buffer is available to the simulator.
void AddMessage(Data::TypedVariantMap& map, const Localization::String& message) {
    const auto& text = message.composed;
    map.SetVariant(0xc4d568d1, text.buffer ? text.buffer.get() + text.offset : "");
}

} // namespace GameCore::Reporting

namespace GameCore::Reporting::Event {

static bool ms_bEnabled = true;
static eastl::vector<unsigned> ms_kInBlock;

// Linux XP2 RVA 0x2d4b1c0
void BeginBlock(unsigned event) {
    ms_kInBlock.push_back(event);
    Context::Globals::GetEngineUtility()->BeginEventBlock(event);
}

// Linux XP2 RVA 0x2d4b1f0
void EndBlock(unsigned event) {
    if (ms_kInBlock.empty()) return;
    ms_kInBlock.pop_back();
    Context::Globals::GetEngineUtility()->EndEventBlock(event);
}

// Linux XP2 RVA 0x2d4b230
bool IsInBlock(unsigned event) {
    return eastl::find(ms_kInBlock.begin(), ms_kInBlock.end(), event) != ms_kInBlock.end();
}

// Linux XP2 RVA 0x2d49170
bool Enable(bool enabled) {
    return std::exchange(ms_bEnabled, enabled);
}

// Linux XP2 RVA 0x2d49180
bool IsEnabled() {
    return ms_bEnabled;
}

// Linux XP2 RVA 0x2d49190
bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}

static void put_id(Data::TypedVariantMap& map, unsigned key, const Player::ComponentID& id) {
    map.SetVariant(key, id, Data::VariantValueType::dvt_UserType, 0x01000000);
}

// Linux XP2 RVA 0x2d491a0
void AddID(const Player::ComponentID& id, Data::TypedVariantMap& map) {
    switch (id.GetType()) {
    case 1: put_id(map, 0xf0548bb7, id); break;
    case 2: put_id(map, 0x23739f42, id); break;
    case 3: put_id(map, 0xf343dc5a, id); break;
    case 0x26: put_id(map, 0xeab69e5a, id); break;
    case 0x2c: put_id(map, 0xb4f9542d, id); break;
    }
}

// Linux XP2 RVA 0x2d49230
void AddIDs(const Player::ComponentID& first, const Player::ComponentID& second, Data::TypedVariantMap& map) {
    const int type = first.GetType();
    if (type == 0x46) put_id(map, 0x064207e2, first);
    else if (type != 0x2c) AddID(first, map);
    switch (second.GetType()) {
    case 1: put_id(map, type == 1 ? 0x8753bb21 : 0xf0548bb7, second); break;
    case 2: put_id(map, type == 2 ? 0x5474afd4 : 0x23739f42, second); break;
    case 3: put_id(map, type == 3 ? 0x8444eccc : 0xf343dc5a, second); break;
    }
}

// Linux XP2 RVA 0x2d493f0
void AddLocation(const Simulation::PlotCoord& plot, unsigned key, Data::TypedVariantMap& map) {
    map.SetVariant(key, plot, Data::VariantValueType::dvt_None, 0x01000000);
}

// Linux XP2 RVA 0x2d49410
void AddLocation(const Simulation::PlotCoord& plot, Data::TypedVariantMap& map) {
    AddLocation(plot, 0x8c468e3c, map);
}

static int dispatch(unsigned event, const Data::TypedVariantMap& map) {
    Cache::Dispatcher::Send(event, &map);
    auto* engine = Context::Globals::GetEngineUtility();
    return engine ? engine->SendEvent(event, map) : -1;
}

static int send_parameters(Type type, auto fill) {
    if (!IsEnabled() || IsSuspended()) return -1;
    Data::TypedVariantMap map;
    map.SetVariant(0xa1e5a149, type.m_hSubType);
    fill(map);
    return dispatch(type.m_hType, map);
}

static void put_values(Data::TypedVariantMap& map, std::initializer_list<const Value*> values) {
    for (const auto* value : values) map[value->GetKey()] = value->GetValue();
}

// Linux XP2 RVA 0x2d49430
int Send(Type type) {
    return send_parameters(type, [](auto&) {});
}

// Linux XP2 RVA 0x2d494d0
int Send(Type type, const Player::ComponentID& id) {
    return send_parameters(type, [&](auto& map) {
        AddID(id, map);
    });
}

// Linux XP2 RVA 0x2d49580
int Send(Type type, const Player::ComponentID& id, int data1) {
    return send_parameters(type, [&](auto& map) {
        AddID(id, map);
        map.SetVariant(0xd6fcf3e4, data1);
    });
}

// Linux XP2 RVA 0x2d49650
int Send(Type type, const Player::ComponentID& id, int data1, int data2) {
    return send_parameters(type, [&](auto& map) {
        AddID(id, map);
        map.SetVariant(0xd6fcf3e4, data1);
        map.SetVariant(0xa1fbc372, data2);
    });
}

// Linux XP2 RVA 0x2d49730
int Send(Type type, const Player::ComponentID& id, int data1, int data2, int data3) {
    return send_parameters(type, [&](auto& map) {
        AddID(id, map);
        map.SetVariant(0xd6fcf3e4, data1);
        map.SetVariant(0xa1fbc372, data2);
        map.SetVariant(0x38f292c8, data3);
    });
}

// Linux XP2 RVA 0x2d49820
int Send(Type type, const Player::ComponentID& id, float data1) {
    return send_parameters(type, [&](auto& map) {
        AddID(id, map);
        map.SetVariant(0xd6fcf3e4, data1);
    });
}

// Linux XP2 RVA 0x2d498f0
int Send(Type type, const Player::ComponentID& id, FixedPointT<8> value) {
    return Send(type, id, float(value.raw) / 256.0f);
}

// Linux XP2 RVA 0x2d49920
int Send(Type type, const Player::ComponentID& id, const Simulation::PlotCoord& plot) {
    return send_parameters(type, [&](auto& map) {
        AddID(id, map);
        AddLocation(plot, map);
    });
}

// Linux XP2 RVA 0x2d499f0
int Send(Type type, const Player::ComponentID& id, const Player::ComponentID& other) {
    return send_parameters(type, [&](auto& map) {
        AddIDs(id, other, map);
    });
}

// Linux XP2 RVA 0x2d49ab0
int Send(Type type, const Player::ComponentID& id, const Player::ComponentID& other, int data1, int data2) {
    return send_parameters(type, [&](auto& map) {
        AddIDs(id, other, map);
        map.SetVariant(0xd6fcf3e4, data1);
        map.SetVariant(0xa1fbc372, data2);
    });
}

// Linux XP2 RVA 0x2d49b90
int Send(Type type, const Player::ComponentID& id, const Player::ComponentID& other, int data1, int data2, int data3) {
    return send_parameters(type, [&](auto& map) {
        AddIDs(id, other, map);
        map.SetVariant(0xd6fcf3e4, data1);
        map.SetVariant(0xa1fbc372, data2);
        map.SetVariant(0x38f292c8, data3);
    });
}

// Linux XP2 RVA 0x2d49ca0
int Send(Type type, const Player::ComponentID& id, const Simulation::PlotCoord& plot, int data1, int data2) {
    return send_parameters(type, [&](auto& map) {
        AddID(id, map);
        AddLocation(plot, map);
        map.SetVariant(0xd6fcf3e4, data1);
        map.SetVariant(0xa1fbc372, data2);
    });
}

// Linux XP2 RVA 0x2d49d90
int Send(Type type, const Player::ComponentID& id, const Simulation::PlotCoord& plot, int data1, int data2, int data3) {
    return send_parameters(type, [&](auto& map) {
        AddID(id, map);
        AddLocation(plot, map);
        map.SetVariant(0xd6fcf3e4, data1);
        map.SetVariant(0xa1fbc372, data2);
        map.SetVariant(0x38f292c8, data3);
    });
}

// Linux XP2 RVA 0x2d49ec0
int Send(Type type, int data1) {
    return send_parameters(type, [&](auto& map) {
        map.SetVariant(0xd6fcf3e4, data1);
    });
}

// Linux XP2 RVA 0x2d49f70
int Send(Type type, int data1, int data2) {
    return send_parameters(type, [&](auto& map) {
        map.SetVariant(0xd6fcf3e4, data1);
        map.SetVariant(0xa1fbc372, data2);
    });
}

// Linux XP2 RVA 0x2d4a040
int Send(Type type, int data1, int data2, int data3) {
    return send_parameters(type, [&](auto& map) {
        map.SetVariant(0xd6fcf3e4, data1);
        map.SetVariant(0xa1fbc372, data2);
        map.SetVariant(0x38f292c8, data3);
    });
}

// Linux XP2 RVA 0x2d4a120
int Send(Type type, const Simulation::PlotCoord& plot) {
    return send_parameters(type, [&](auto& map) {
        AddLocation(plot, map);
    });
}

// Linux XP2 RVA 0x2d4a1d0
int Send(Type type, const Simulation::PlotCoord& plot, int data1) {
    return send_parameters(type, [&](auto& map) {
        AddLocation(plot, map);
        map.SetVariant(0xd6fcf3e4, data1);
    });
}

// Linux XP2 RVA 0x2d4a2b0
int Send(Type type, const Simulation::PlotCoord& plot, int data1, int data2) {
    return send_parameters(type, [&](auto& map) {
        AddLocation(plot, map);
        map.SetVariant(0xd6fcf3e4, data1);
        map.SetVariant(0xa1fbc372, data2);
    });
}

// Linux XP2 RVA 0x2d4a3a0
int Send(Type type, const Simulation::PlotCoord& plot, int data1, int data2, int data3) {
    return send_parameters(type, [&](auto& map) {
        AddLocation(plot, map);
        map.SetVariant(0xd6fcf3e4, data1);
        map.SetVariant(0xa1fbc372, data2);
        map.SetVariant(0x38f292c8, data3);
    });
}

// Linux XP2 RVA 0x2d4a4b0
int Send(unsigned event, const Data::TypedVariantMap& parameters) {
    if (!IsEnabled() || IsSuspended()) return -1;
    return dispatch(event, parameters);
}

// Linux XP2 RVA 0x2d4a500
int Send(unsigned event, const Data::TypedVariantVectorMap& parameters) {
    if (!IsEnabled() || IsSuspended()) return -1;
    Data::TypedVariantMap map;
    for (const auto& entry : parameters) map[entry.m_key] = entry.m_kVariant;
    return dispatch(event, map);
}

// Linux XP2 RVA 0x2d4a590
int Send(Type type, const Player::ComponentID& id, const Simulation::PlotCoord& plot, Localization::String& message) {
    /* XP2 assembly
    0x2d4a590: push   rbp
    0x2d4a591: push   r15
    0x2d4a593: push   r14
    0x2d4a595: push   r13
    0x2d4a597: push   r12
    0x2d4a599: push   rbx
    0x2d4a59a: sub    rsp,0x58
    0x2d4a59e: mov    r14,rcx
    0x2d4a5a1: mov    r12,rdx
    0x2d4a5a4: mov    rbx,rsi
    0x2d4a5a7: mov    r15,rdi
    0x2d4a5aa: mov    ebp,0xffffffff
    0x2d4a5af: call   1f09490 <GameCore::Reporting::Event::IsEnabled()@plt>
    0x2d4a5b4: test   al,al
    0x2d4a5b6: je     2d4a651
    0x2d4a5bc: call   1f0eda0 <GameCore::Reporting::Event::IsSuspended()@plt>
    0x2d4a5c1: test   al,al
    0x2d4a5c3: jne    2d4a651
    0x2d4a5c9: mov    rbp,r15
    0x2d4a5cc: shr    rbp,0x20
    0x2d4a5d0: mov    r13,rsp
    0x2d4a5d3: mov    rdi,r13
    0x2d4a5d6: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2d4a5db: mov    esi,0xa1e5a149
    0x2d4a5e0: mov    rdi,r13
    0x2d4a5e3: mov    edx,ebp
    0x2d4a5e5: call   1f86e50 <Data::TypedVariantMap::SetVariant(unsigned int, unsigned int)@plt>
    0x2d4a5ea: mov    rsi,rsp
    0x2d4a5ed: mov    rdi,rbx
    0x2d4a5f0: call   1ec0c60 <GameCore::Reporting::Event::AddID(GameCore::Player::ComponentID const&, Data::TypedVariantMap&)@plt>
    0x2d4a5f5: mov    rdi,rsp
    0x2d4a5f8: mov    esi,0x8c468e3c
    0x2d4a5fd: xor    ecx,ecx
    0x2d4a5ff: mov    r8d,0x1000000
    0x2d4a605: mov    rdx,r12
    0x2d4a608: call   1f72030 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::PlotCoord>(unsigned int, GameCore::PlotCoord const&, Data::VariantValueType, unsigned int)@plt>
    0x2d4a60d: mov    rdi,r14
    0x2d4a610: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d4a615: mov    rdi,rsp
    0x2d4a618: mov    esi,0xc4d568d1
    0x2d4a61d: mov    rdx,rax
    0x2d4a620: call   1e93eb0 <Data::TypedVariantMap::SetVariant(unsigned int, char const*)@plt>
    0x2d4a625: mov    rsi,rsp
    0x2d4a628: mov    edi,r15d
    0x2d4a62b: call   1f148f0 <GameCore::Cache::Dispatcher::Send(unsigned int, Data::TypedVariantMap const*)@plt>
    0x2d4a630: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2d4a635: mov    rcx,QWORD PTR [rax]
    0x2d4a638: mov    rdx,rsp
    0x2d4a63b: mov    rdi,rax
    0x2d4a63e: mov    esi,r15d
    0x2d4a641: call   QWORD PTR [rcx+0xa8]
    0x2d4a647: mov    ebp,eax
    0x2d4a649: mov    rdi,rsp
    0x2d4a64c: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d4a651: mov    eax,ebp
    0x2d4a653: add    rsp,0x58
    0x2d4a657: pop    rbx
    0x2d4a658: pop    r12
    0x2d4a65a: pop    r13
    0x2d4a65c: pop    r14
    0x2d4a65e: pop    r15
    0x2d4a660: pop    rbp
    0x2d4a661: ret
    0x2d4a662: mov    rbx,rax
    0x2d4a665: mov    rdi,rsp
    0x2d4a668: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d4a66d: mov    rdi,rbx
    0x2d4a670: call   1f76d40 <_Unwind_Resume@plt>
    */
    return send_parameters(type, [&](auto& map) {
        AddID(id, map);
        AddLocation(plot, map);
        AddMessage(map, message);
    });
}

// Linux XP2 RVA 0x2d4a680
int Send(Type type, const Player::ComponentID& id, const Simulation::PlotCoord& plot, Localization::String& message, int data1, int data2) {
    /* XP2 assembly
    0x2d4a680: push   rbp
    0x2d4a681: push   r15
    0x2d4a683: push   r14
    0x2d4a685: push   r13
    0x2d4a687: push   r12
    0x2d4a689: push   rbx
    0x2d4a68a: sub    rsp,0x68
    0x2d4a68e: mov    ebx,r9d
    0x2d4a691: mov    DWORD PTR [rsp+0xc],r8d
    0x2d4a696: mov    r13,rcx
    0x2d4a699: mov    r15,rdx
    0x2d4a69c: mov    rbp,rsi
    0x2d4a69f: mov    r12,rdi
    0x2d4a6a2: mov    r14d,0xffffffff
    0x2d4a6a8: call   1f09490 <GameCore::Reporting::Event::IsEnabled()@plt>
    0x2d4a6ad: test   al,al
    0x2d4a6af: je     2d4a783
    0x2d4a6b5: call   1f0eda0 <GameCore::Reporting::Event::IsSuspended()@plt>
    0x2d4a6ba: test   al,al
    0x2d4a6bc: jne    2d4a783
    0x2d4a6c2: mov    DWORD PTR [rsp+0x8],ebx
    0x2d4a6c6: mov    rbx,r12
    0x2d4a6c9: shr    rbx,0x20
    0x2d4a6cd: lea    r14,[rsp+0x10]
    0x2d4a6d2: mov    rdi,r14
    0x2d4a6d5: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2d4a6da: mov    esi,0xa1e5a149
    0x2d4a6df: mov    rdi,r14
    0x2d4a6e2: mov    edx,ebx
    0x2d4a6e4: call   1f86e50 <Data::TypedVariantMap::SetVariant(unsigned int, unsigned int)@plt>
    0x2d4a6e9: lea    rsi,[rsp+0x10]
    0x2d4a6ee: mov    rdi,rbp
    0x2d4a6f1: call   1ec0c60 <GameCore::Reporting::Event::AddID(GameCore::Player::ComponentID const&, Data::TypedVariantMap&)@plt>
    0x2d4a6f6: lea    rdi,[rsp+0x10]
    0x2d4a6fb: mov    esi,0x8c468e3c
    0x2d4a700: xor    ecx,ecx
    0x2d4a702: mov    r8d,0x1000000
    0x2d4a708: mov    rdx,r15
    0x2d4a70b: call   1f72030 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::PlotCoord>(unsigned int, GameCore::PlotCoord const&, Data::VariantValueType, unsigned int)@plt>
    0x2d4a710: mov    rdi,r13
    0x2d4a713: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d4a718: lea    rdi,[rsp+0x10]
    0x2d4a71d: mov    esi,0xc4d568d1
    0x2d4a722: mov    rdx,rax
    0x2d4a725: call   1e93eb0 <Data::TypedVariantMap::SetVariant(unsigned int, char const*)@plt>
    0x2d4a72a: lea    rdi,[rsp+0x10]
    0x2d4a72f: mov    esi,0xd6fcf3e4
    0x2d4a734: mov    edx,DWORD PTR [rsp+0xc]
    0x2d4a738: call   1f26920 <Data::TypedVariantMap::SetVariant(unsigned int, int)@plt>
    0x2d4a73d: lea    rdi,[rsp+0x10]
    0x2d4a742: mov    esi,0xa1fbc372
    0x2d4a747: mov    edx,DWORD PTR [rsp+0x8]
    0x2d4a74b: call   1f26920 <Data::TypedVariantMap::SetVariant(unsigned int, int)@plt>
    0x2d4a750: lea    rsi,[rsp+0x10]
    0x2d4a755: mov    edi,r12d
    0x2d4a758: call   1f148f0 <GameCore::Cache::Dispatcher::Send(unsigned int, Data::TypedVariantMap const*)@plt>
    0x2d4a75d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2d4a762: mov    rcx,QWORD PTR [rax]
    0x2d4a765: lea    rdx,[rsp+0x10]
    0x2d4a76a: mov    rdi,rax
    0x2d4a76d: mov    esi,r12d
    0x2d4a770: call   QWORD PTR [rcx+0xa8]
    0x2d4a776: mov    r14d,eax
    0x2d4a779: lea    rdi,[rsp+0x10]
    0x2d4a77e: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d4a783: mov    eax,r14d
    0x2d4a786: add    rsp,0x68
    0x2d4a78a: pop    rbx
    0x2d4a78b: pop    r12
    0x2d4a78d: pop    r13
    0x2d4a78f: pop    r14
    0x2d4a791: pop    r15
    0x2d4a793: pop    rbp
    0x2d4a794: ret
    0x2d4a795: mov    rbx,rax
    0x2d4a798: lea    rdi,[rsp+0x10]
    0x2d4a79d: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d4a7a2: mov    rdi,rbx
    0x2d4a7a5: call   1f76d40 <_Unwind_Resume@plt>
    */
    return send_parameters(type, [&](auto& map) {
        AddID(id, map);
        AddLocation(plot, map);
        AddMessage(map, message);
        map.SetVariant(0xd6fcf3e4, data1);
        map.SetVariant(0xa1fbc372, data2);
    });
}

// Linux XP2 RVA 0x2d4a7b0
int Send(Type type, const Player::ComponentID& id, const Simulation::PlotCoord& plot, Localization::String& message, float data1, float data2) {
    /* XP2 assembly
    0x2d4a7b0: push   rbp
    0x2d4a7b1: push   r15
    0x2d4a7b3: push   r14
    0x2d4a7b5: push   r13
    0x2d4a7b7: push   r12
    0x2d4a7b9: push   rbx
    0x2d4a7ba: sub    rsp,0x68
    0x2d4a7be: movss  DWORD PTR [rsp+0x8],xmm1
    0x2d4a7c4: movss  DWORD PTR [rsp+0xc],xmm0
    0x2d4a7ca: mov    r15,rcx
    0x2d4a7cd: mov    r12,rdx
    0x2d4a7d0: mov    rbx,rsi
    0x2d4a7d3: mov    r14,rdi
    0x2d4a7d6: mov    ebp,0xffffffff
    0x2d4a7db: call   1f09490 <GameCore::Reporting::Event::IsEnabled()@plt>
    0x2d4a7e0: test   al,al
    0x2d4a7e2: je     2d4a8b5
    0x2d4a7e8: call   1f0eda0 <GameCore::Reporting::Event::IsSuspended()@plt>
    0x2d4a7ed: test   al,al
    0x2d4a7ef: jne    2d4a8b5
    0x2d4a7f5: mov    rbp,r14
    0x2d4a7f8: shr    rbp,0x20
    0x2d4a7fc: lea    r13,[rsp+0x10]
    0x2d4a801: mov    rdi,r13
    0x2d4a804: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2d4a809: mov    esi,0xa1e5a149
    0x2d4a80e: mov    rdi,r13
    0x2d4a811: mov    edx,ebp
    0x2d4a813: call   1f86e50 <Data::TypedVariantMap::SetVariant(unsigned int, unsigned int)@plt>
    0x2d4a818: lea    rsi,[rsp+0x10]
    0x2d4a81d: mov    rdi,rbx
    0x2d4a820: call   1ec0c60 <GameCore::Reporting::Event::AddID(GameCore::Player::ComponentID const&, Data::TypedVariantMap&)@plt>
    0x2d4a825: lea    rdi,[rsp+0x10]
    0x2d4a82a: mov    esi,0x8c468e3c
    0x2d4a82f: xor    ecx,ecx
    0x2d4a831: mov    r8d,0x1000000
    0x2d4a837: mov    rdx,r12
    0x2d4a83a: call   1f72030 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::PlotCoord>(unsigned int, GameCore::PlotCoord const&, Data::VariantValueType, unsigned int)@plt>
    0x2d4a83f: mov    rdi,r15
    0x2d4a842: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d4a847: lea    rdi,[rsp+0x10]
    0x2d4a84c: mov    esi,0xc4d568d1
    0x2d4a851: mov    rdx,rax
    0x2d4a854: call   1e93eb0 <Data::TypedVariantMap::SetVariant(unsigned int, char const*)@plt>
    0x2d4a859: lea    rdi,[rsp+0x10]
    0x2d4a85e: mov    esi,0xd6fcf3e4
    0x2d4a863: movss  xmm0,DWORD PTR [rsp+0xc]
    0x2d4a869: call   1e72980 <Data::TypedVariantMap::SetVariant(unsigned int, float)@plt>
    0x2d4a86e: lea    rdi,[rsp+0x10]
    0x2d4a873: mov    esi,0xa1fbc372
    0x2d4a878: movss  xmm0,DWORD PTR [rsp+0x8]
    0x2d4a87e: call   1e72980 <Data::TypedVariantMap::SetVariant(unsigned int, float)@plt>
    0x2d4a883: lea    rsi,[rsp+0x10]
    0x2d4a888: mov    edi,r14d
    0x2d4a88b: call   1f148f0 <GameCore::Cache::Dispatcher::Send(unsigned int, Data::TypedVariantMap const*)@plt>
    0x2d4a890: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2d4a895: mov    rcx,QWORD PTR [rax]
    0x2d4a898: lea    rdx,[rsp+0x10]
    0x2d4a89d: mov    rdi,rax
    0x2d4a8a0: mov    esi,r14d
    0x2d4a8a3: call   QWORD PTR [rcx+0xa8]
    0x2d4a8a9: mov    ebp,eax
    0x2d4a8ab: lea    rdi,[rsp+0x10]
    0x2d4a8b0: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d4a8b5: mov    eax,ebp
    0x2d4a8b7: add    rsp,0x68
    0x2d4a8bb: pop    rbx
    0x2d4a8bc: pop    r12
    0x2d4a8be: pop    r13
    0x2d4a8c0: pop    r14
    0x2d4a8c2: pop    r15
    0x2d4a8c4: pop    rbp
    0x2d4a8c5: ret
    0x2d4a8c6: mov    rbx,rax
    0x2d4a8c9: lea    rdi,[rsp+0x10]
    0x2d4a8ce: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d4a8d3: mov    rdi,rbx
    0x2d4a8d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    return send_parameters(type, [&](auto& map) {
        AddID(id, map);
        AddLocation(plot, map);
        AddMessage(map, message);
        map.SetVariant(0xd6fcf3e4, data1);
        map.SetVariant(0xa1fbc372, data2);
    });
}

// Linux XP2 RVA 0x2d4a8e0
int Send(Type type, const Value& a) {
    return send_parameters(type, [&](auto& map) {
        put_values(map, {&a});
    });
}

// Linux XP2 RVA 0x2d4a9a0
int Send(Type type, const Value& a, const Value& b) {
    return send_parameters(type, [&](auto& map) {
        put_values(map, {&a, &b});
    });
}

// Linux XP2 RVA 0x2d4aa90
int Send(Type type, const Value& a, const Value& b, const Value& c) {
    return send_parameters(type, [&](auto& map) {
        put_values(map, {&a, &b, &c});
    });
}

// Linux XP2 RVA 0x2d4aba0
int Send(Type type, const Value& a, const Value& b, const Value& c, const Value& d) {
    return send_parameters(type, [&](auto& map) {
        put_values(map, {&a, &b, &c, &d});
    });
}

// Linux XP2 RVA 0x2d4acf0
int Send(Type type, const Value& a, const Value& b, const Value& c, const Value& d, const Value& e) {
    return send_parameters(type, [&](auto& map) {
        put_values(map, {&a, &b, &c, &d, &e});
    });
}

// Linux XP2 RVA 0x2d4ae60
int Send(Type type, const Value& a, const Value& b, const Value& c, const Value& d, const Value& e, const Value& f) {
    return send_parameters(type, [&](auto& map) {
        put_values(map, {&a, &b, &c, &d, &e, &f});
    });
}

// Linux XP2 RVA 0x2d4b000
int Send(Type type, const Value& a, const Value& b, const Value& c, const Value& d, const Value& e, const Value& f, const Value& g) {
    return send_parameters(type, [&](auto& map) {
        put_values(map, {&a, &b, &c, &d, &e, &f, &g});
    });
}

} // namespace GameCore::Reporting::Event
