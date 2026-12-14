#include "xp2/GameCore/WorldBuilder/Map/CommandSetFeature.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

// XP2 pending 0x2d5edc0
CommandSetFeature::CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5edc0: push   rbp
    0x2d5edc1: push   r15
    0x2d5edc3: push   r14
    0x2d5edc5: push   rbx
    0x2d5edc6: push   rax
    0x2d5edc7: mov    ebp,esi
    0x2d5edc9: mov    rbx,rdi
    0x2d5edcc: mov    esi,0x2
    0x2d5edd1: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5edd6: mov    rax,QWORD PTR [rip+0xdba3cb]        # 3b191a8 <vtable for GameCore::WorldBuilder::Map::CommandSetFeature+0x215d0>
    0x2d5eddd: add    rax,0x10
    0x2d5ede1: mov    QWORD PTR [rbx],rax
    0x2d5ede4: mov    DWORD PTR [rbx+0x10],ebp
    0x2d5ede7: mov    DWORD PTR [rbx+0x14],0xffffffff
    0x2d5edee: lea    r14,[rbx+0x18]
    0x2d5edf2: mov    rdi,r14
    0x2d5edf5: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2d5edfa: lea    rdi,[rbx+0x38]
    0x2d5edfe: call   1f98650 <eastl::vector<GameCore::TerrainTypes, eastl::allocator>::vector()@plt>
    0x2d5ee03: mov    QWORD PTR [rbx+0x58],0xffffffffffffffff
    0x2d5ee0b: add    rsp,0x8
    0x2d5ee0f: pop    rbx
    0x2d5ee10: pop    r14
    0x2d5ee12: pop    r15
    0x2d5ee14: pop    rbp
    0x2d5ee15: ret
    0x2d5ee16: mov    r15,rax
    0x2d5ee19: mov    rdi,r14
    0x2d5ee1c: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d5ee21: jmp    2d5ee26
    0x2d5ee23: mov    r15,rax
    0x2d5ee26: mov    rdi,rbx
    0x2d5ee29: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5ee2e: mov    rdi,r15
    0x2d5ee31: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5edc0);
}

// XP2 pending 0x2d5ee40
CommandSetFeature::CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eDirection, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5ee40: push   rbp
    0x2d5ee41: push   r15
    0x2d5ee43: push   r14
    0x2d5ee45: push   rbx
    0x2d5ee46: push   rax
    0x2d5ee47: mov    r14d,edx
    0x2d5ee4a: mov    ebp,esi
    0x2d5ee4c: mov    rbx,rdi
    0x2d5ee4f: mov    esi,0x2
    0x2d5ee54: mov    rdx,rcx
    0x2d5ee57: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5ee5c: mov    rax,QWORD PTR [rip+0xdba345]        # 3b191a8 <vtable for GameCore::WorldBuilder::Map::CommandSetFeature+0x215d0>
    0x2d5ee63: add    rax,0x10
    0x2d5ee67: mov    QWORD PTR [rbx],rax
    0x2d5ee6a: mov    DWORD PTR [rbx+0x10],ebp
    0x2d5ee6d: mov    DWORD PTR [rbx+0x14],r14d
    0x2d5ee71: lea    r14,[rbx+0x18]
    0x2d5ee75: mov    rdi,r14
    0x2d5ee78: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2d5ee7d: lea    rdi,[rbx+0x38]
    0x2d5ee81: call   1f98650 <eastl::vector<GameCore::TerrainTypes, eastl::allocator>::vector()@plt>
    0x2d5ee86: mov    QWORD PTR [rbx+0x58],0xffffffffffffffff
    0x2d5ee8e: add    rsp,0x8
    0x2d5ee92: pop    rbx
    0x2d5ee93: pop    r14
    0x2d5ee95: pop    r15
    0x2d5ee97: pop    rbp
    0x2d5ee98: ret
    0x2d5ee99: mov    r15,rax
    0x2d5ee9c: mov    rdi,r14
    0x2d5ee9f: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d5eea4: jmp    2d5eea9
    0x2d5eea6: mov    r15,rax
    0x2d5eea9: mov    rdi,rbx
    0x2d5eeac: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5eeb1: mov    rdi,r15
    0x2d5eeb4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5ee40);
}

// XP2 pending 0x2d5eec0
const char * CommandSetFeature::GetName() const {
    /* XP2 assembly
    0x2d5eec0: lea    rax,[rip+0x22b450]        # 2f8a317 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x67>
    0x2d5eec7: ret
    */
    xp2::unimplemented(0x2d5eec0);
}

// XP2 pending 0x2d5eed0
bool CommandSetFeature::CanRedo() const {
    /* XP2 assembly
    0x2d5eed0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5eed0);
}

// XP2 pending 0x2d5eee0
bool CommandSetFeature::Redo() {
    /* XP2 assembly
    0x2d5eee0: push   r15
    0x2d5eee2: push   r14
    0x2d5eee4: push   r12
    0x2d5eee6: push   rbx
    0x2d5eee7: sub    rsp,0x18
    0x2d5eeeb: mov    rbx,rdi
    0x2d5eeee: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5eef3: mov    r14,rax
    0x2d5eef6: test   r14,r14
    0x2d5eef9: je     2d5efba
    0x2d5eeff: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5ef04: mov    rdi,rax
    0x2d5ef07: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d5ef0c: mov    r15,rax
    0x2d5ef0f: lea    r12,[rbx+0x18]
    0x2d5ef13: mov    rdi,r12
    0x2d5ef16: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x2d5ef1b: mov    esi,DWORD PTR [rbx+0x10]
    0x2d5ef1e: mov    edx,DWORD PTR [rbx+0x14]
    0x2d5ef21: lea    rdi,[rsp+0x8]
    0x2d5ef26: call   1f9c9b0 <GameCore::Map::Terrain::Builder::FeatureParam::FeatureParam(GameCore::FeatureTypes, GameCore::DirectionTypes)@plt>
    0x2d5ef2b: lea    rdi,[rsp+0x6]
    0x2d5ef30: call   1e1fe80 <GameCore::Map::Terrain::Builder::FeatureCheckOptions::FeatureCheckOptions()@plt>
    0x2d5ef35: lea    rdi,[rsp+0x7]
    0x2d5ef3a: mov    esi,0x1
    0x2d5ef3f: call   1e29fa0 <GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::operator=(bool)@plt>
    0x2d5ef44: mov    rdx,QWORD PTR [rsp+0x8]
    0x2d5ef49: movzx  ecx,WORD PTR [rsp+0x6]
    0x2d5ef4e: mov    rdi,r15
    0x2d5ef51: mov    rsi,r14
    0x2d5ef54: mov    r8,r12
    0x2d5ef57: call   1f2c500 <GameCore::Map::Terrain::Builder::GetFeaturePlacementPlotList(GameCore::Map::Plot::Instance const*, GameCore::Map::Terrain::Builder::FeatureParam, GameCore::Map::Terrain::Builder::FeatureCheckOptions, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2d5ef5c: lea    rsi,[rbx+0x38]
    0x2d5ef60: mov    rdi,r12
    0x2d5ef63: call   2d5efd0 <GameCore::WorldBuilder::Map::GetTerrainTypesAtPlots(eastl::vector<int, eastl::allocator> const&, eastl::vector<GameCore::TerrainTypes, eastl::allocator>&)>
    0x2d5ef68: mov    rdi,r14
    0x2d5ef6b: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2d5ef70: mov    DWORD PTR [rbx+0x58],eax
    0x2d5ef73: mov    rdi,r14
    0x2d5ef76: call   1e802f0 <GameCore::Map::Plot::Instance::GetFeature() const@plt>
    0x2d5ef7b: mov    QWORD PTR [rsp+0x10],rax
    0x2d5ef80: lea    rdi,[rsp+0x10]
    0x2d5ef85: call   1e4f5b0 <GameCore::Map::Feature::Instance::GetDirection() const@plt>
    0x2d5ef8a: mov    DWORD PTR [rbx+0x5c],eax
    0x2d5ef8d: cmp    DWORD PTR [rbx+0x58],0xffffffff
    0x2d5ef91: je     2d5efa8
    0x2d5ef93: mov    edx,0xffffffff
    0x2d5ef98: mov    ecx,0xffffffff
    0x2d5ef9d: mov    rdi,r15
    0x2d5efa0: mov    rsi,r14
    0x2d5efa3: call   1ed22c0 <GameCore::Map::Terrain::Builder::SetFeatureType(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes, GameCore::DirectionTypes)@plt>
    0x2d5efa8: mov    rdx,QWORD PTR [rsp+0x8]
    0x2d5efad: mov    rdi,r15
    0x2d5efb0: mov    rsi,r14
    0x2d5efb3: call   1e90c60 <GameCore::Map::Terrain::Builder::SetFeatureType(GameCore::Map::Plot::Instance*, GameCore::Map::Terrain::Builder::FeatureParam)@plt>
    0x2d5efb8: jmp    2d5efbc
    0x2d5efba: xor    eax,eax
    0x2d5efbc: add    rsp,0x18
    0x2d5efc0: pop    rbx
    0x2d5efc1: pop    r12
    0x2d5efc3: pop    r14
    0x2d5efc5: pop    r15
    0x2d5efc7: ret
    */
    xp2::unimplemented(0x2d5eee0);
}

// XP2 pending 0x2d5f060
bool CommandSetFeature::CanUndo() const {
    /* XP2 assembly
    0x2d5f060: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5f060);
}

// XP2 pending 0x2d5f070
bool CommandSetFeature::Undo() {
    /* XP2 assembly
    0x2d5f070: push   rbp
    0x2d5f071: push   r15
    0x2d5f073: push   r14
    0x2d5f075: push   r13
    0x2d5f077: push   r12
    0x2d5f079: push   rbx
    0x2d5f07a: sub    rsp,0x28
    0x2d5f07e: mov    rbx,rdi
    0x2d5f081: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5f086: mov    QWORD PTR [rsp+0x18],rax
    0x2d5f08b: test   rax,rax
    0x2d5f08e: je     2d5f17d
    0x2d5f094: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5f099: mov    r13,rax
    0x2d5f09c: mov    rdi,r13
    0x2d5f09f: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d5f0a4: mov    QWORD PTR [rsp+0x10],rax
    0x2d5f0a9: mov    QWORD PTR [rsp+0x8],rbx
    0x2d5f0ae: cmp    DWORD PTR [rbx+0x10],0xffffffff
    0x2d5f0b2: je     2d5f14d
    0x2d5f0b8: mov    edx,0xffffffff
    0x2d5f0bd: mov    ecx,0xffffffff
    0x2d5f0c2: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d5f0c7: mov    rsi,QWORD PTR [rsp+0x18]
    0x2d5f0cc: call   1ed22c0 <GameCore::Map::Terrain::Builder::SetFeatureType(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes, GameCore::DirectionTypes)@plt>
    0x2d5f0d1: mov    rax,QWORD PTR [rsp+0x8]
    0x2d5f0d6: lea    rbx,[rax+0x18]
    0x2d5f0da: mov    rdi,rbx
    0x2d5f0dd: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2d5f0e2: test   eax,eax
    0x2d5f0e4: je     2d5f14d
    0x2d5f0e6: mov    rax,QWORD PTR [rsp+0x8]
    0x2d5f0eb: lea    r12,[rax+0x38]
    0x2d5f0ef: xor    r14d,r14d
    0x2d5f0f2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d5f100: mov    rax,QWORD PTR [r13+0x0]
    0x2d5f104: mov    rbp,QWORD PTR [rax+0x40]
    0x2d5f108: mov    rdi,rbx
    0x2d5f10b: mov    esi,r14d
    0x2d5f10e: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d5f113: mov    esi,DWORD PTR [rax]
    0x2d5f115: mov    rdi,r13
    0x2d5f118: call   rbp
    0x2d5f11a: mov    r15,rax
    0x2d5f11d: test   r15,r15
    0x2d5f120: je     2d5f13c
    0x2d5f122: mov    rdi,r12
    0x2d5f125: mov    esi,r14d
    0x2d5f128: call   1efe470 <eastl::vector<GameCore::TerrainTypes, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d5f12d: mov    edx,DWORD PTR [rax]
    0x2d5f12f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d5f134: mov    rsi,r15
    0x2d5f137: call   1e7ef10 <GameCore::Map::Terrain::Builder::SetTerrainType(GameCore::Map::Plot::Instance*, GameCore::TerrainTypes)@plt>
    0x2d5f13c: add    r14d,0x1
    0x2d5f140: mov    rdi,rbx
    0x2d5f143: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2d5f148: cmp    r14d,eax
    0x2d5f14b: jb     2d5f100
    0x2d5f14d: mov    rax,QWORD PTR [rsp+0x8]
    0x2d5f152: mov    esi,DWORD PTR [rax+0x58]
    0x2d5f155: cmp    esi,0xffffffff
    0x2d5f158: je     2d5f181
    0x2d5f15a: mov    edx,DWORD PTR [rax+0x5c]
    0x2d5f15d: lea    rdi,[rsp+0x20]
    0x2d5f162: call   1f9c9b0 <GameCore::Map::Terrain::Builder::FeatureParam::FeatureParam(GameCore::FeatureTypes, GameCore::DirectionTypes)@plt>
    0x2d5f167: mov    rdx,QWORD PTR [rsp+0x20]
    0x2d5f16c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d5f171: mov    rsi,QWORD PTR [rsp+0x18]
    0x2d5f176: call   1e90c60 <GameCore::Map::Terrain::Builder::SetFeatureType(GameCore::Map::Plot::Instance*, GameCore::Map::Terrain::Builder::FeatureParam)@plt>
    0x2d5f17b: jmp    2d5f183
    0x2d5f17d: xor    eax,eax
    0x2d5f17f: jmp    2d5f183
    0x2d5f181: mov    al,0x1
    0x2d5f183: add    rsp,0x28
    0x2d5f187: pop    rbx
    0x2d5f188: pop    r12
    0x2d5f18a: pop    r13
    0x2d5f18c: pop    r14
    0x2d5f18e: pop    r15
    0x2d5f190: pop    rbp
    0x2d5f191: ret
    */
    xp2::unimplemented(0x2d5f070);
}

// XP2 pending 0x2d62190
// XP2 pending 0x2d621c0
CommandSetFeature::~CommandSetFeature() {
    /* XP2 assembly
    0x2d62190: push   rbx
    0x2d62191: mov    rbx,rdi
    0x2d62194: mov    rax,QWORD PTR [rip+0xdb700d]        # 3b191a8 <vtable for GameCore::WorldBuilder::Map::CommandSetFeature+0x215d0>
    0x2d6219b: add    rax,0x10
    0x2d6219f: mov    QWORD PTR [rbx],rax
    0x2d621a2: lea    rdi,[rbx+0x38]
    0x2d621a6: call   1f093e0 <eastl::vector<GameCore::TerrainTypes, eastl::allocator>::~vector()@plt>
    0x2d621ab: lea    rdi,[rbx+0x18]
    0x2d621af: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d621b4: mov    rdi,rbx
    0x2d621b7: pop    rbx
    0x2d621b8: jmp    1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x2d621c0: push   rbx
    0x2d621c1: mov    rbx,rdi
    0x2d621c4: call   1ea3cc0 <GameCore::WorldBuilder::Map::CommandSetFeature::~CommandSetFeature()@plt>
    0x2d621c9: mov    rdi,rbx
    0x2d621cc: pop    rbx
    0x2d621cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d62190);
}

// XP2 pending 0x2d621e0
unsigned int CommandSetFeature::GetType() const {
    /* XP2 assembly
    0x2d621e0: mov    eax,0xe925fc8c
    0x2d621e5: ret
    */
    xp2::unimplemented(0x2d621e0);
}

} // namespace xp2::GameCore::WorldBuilder::Map
