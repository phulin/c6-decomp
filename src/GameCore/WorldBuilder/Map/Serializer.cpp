#include <strings.h>
#include <memory>
#include "Database/Interfaces.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/WorldBuilder/Map/Serializer.hpp"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d636d0
static void ApplyMapAttribute(GameCore::Configuration::Game::Instance& config, const char* name, const char*) {
    (void)config.EditMapConfiguration();
    if (strcasecmp(name, "MapScript")) (void)strcasecmp(name, "Ruleset");
}

// Linux XP2 RVA 0x2d635a0
bool ReadMapConfiguration(IDatabasePtr db, GameCore::Configuration::Game::Instance& config) {
    auto& map = config.EditMapConfiguration();
    bool found = false;
    {
        std::unique_ptr<Database::IDatabaseQuery1> size(db->Query(
            "SELECT MapSizeType from Map Where ID = ? LIMIT 1", -1));
        if (size) {
            size->Bind(1, "Default", false);
            if (size->Step()) {
                map.SetMapSize(GameCore::Utilities::MakeHash(size->GetText(0)));
                found = true;
            }
        }
    }
    std::unique_ptr<Database::IDatabaseQuery1> attributes(db->Query("SELECT Name, Value from MapAttributes", -1));
    while (attributes && attributes->Step()) {
        const char* name = attributes->GetText(0);
        ApplyMapAttribute(config, name, attributes->GetText(1));
    }
    return found;
}

// XP2 pending 0x2d663a0
bool Serializer::Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d663a0: push   r15
    0x2d663a2: push   r14
    0x2d663a4: push   rbx
    0x2d663a5: mov    r14,rdi
    0x2d663a8: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d663ad: mov    r15,rax
    0x2d663b0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d663b5: mov    rbx,rax
    0x2d663b8: mov    rdi,r14
    0x2d663bb: mov    rsi,rbx
    0x2d663be: call   1e18c50 <GameCore::WorldBuilder::Map::WriteMap(Database::IDatabaseConnection1*, GameCore::Map::Instance const*)@plt>
    0x2d663c3: mov    rdi,r14
    0x2d663c6: mov    rsi,rbx
    0x2d663c9: call   1f40720 <GameCore::WorldBuilder::Map::WritePlots(Database::IDatabaseConnection1*, GameCore::Map::Instance const*)@plt>
    0x2d663ce: mov    rdi,r15
    0x2d663d1: call   1e9e370 <GameCore::WorldBuilder::Manager::IsAdvancedMode() const@plt>
    0x2d663d6: test   al,al
    0x2d663d8: je     2d663ea
    0x2d663da: mov    rdi,r14
    0x2d663dd: mov    rsi,rbx
    0x2d663e0: pop    rbx
    0x2d663e1: pop    r14
    0x2d663e3: pop    r15
    0x2d663e5: jmp    1e6f1a0 <GameCore::WorldBuilder::Map::WriteStartPositions(Database::IDatabaseConnection1*, GameCore::Map::Instance const*)@plt>
    0x2d663ea: mov    al,0x1
    0x2d663ec: pop    rbx
    0x2d663ed: pop    r14
    0x2d663ef: pop    r15
    0x2d663f1: ret
    */
    xp2::unimplemented(0x2d663a0);
}

// XP2 pending 0x2d66400
bool Serializer::Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d66400: push   rbp
    0x2d66401: push   r14
    0x2d66403: push   rbx
    0x2d66404: mov    rbp,rdi
    0x2d66407: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d6640c: mov    rbx,rax
    0x2d6640f: mov    rdi,rbp
    0x2d66412: mov    rsi,rbx
    0x2d66415: call   1f6f9f0 <GameCore::WorldBuilder::Map::ReadMap(Database::IDatabaseConnection1*, GameCore::Map::Instance*)@plt>
    0x2d6641a: mov    r14d,eax
    0x2d6641d: mov    rdi,rbp
    0x2d66420: mov    rsi,rbx
    0x2d66423: call   1e25dc0 <GameCore::WorldBuilder::Map::ReadPlots(Database::IDatabaseConnection1*, GameCore::Map::Instance*)@plt>
    0x2d66428: mov    rdi,rbp
    0x2d6642b: mov    rsi,rbx
    0x2d6642e: call   1f731f0 <GameCore::WorldBuilder::Map::ReadStartPositions(Database::IDatabaseConnection1*, GameCore::Map::Instance*)@plt>
    0x2d66433: test   r14b,r14b
    0x2d66436: je     2d66466
    0x2d66438: call   1faa300 <GameCore::Map::River::Manager::Edit()@plt>
    0x2d6643d: mov    rcx,QWORD PTR [rax]
    0x2d66440: mov    rdi,rax
    0x2d66443: call   QWORD PTR [rcx+0x58]
    0x2d66446: mov    rdi,rbx
    0x2d66449: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d6644e: mov    rdi,rax
    0x2d66451: call   1f984c0 <GameCore::Map::Terrain::Builder::AnalyzeChokepoints()@plt>
    0x2d66456: mov    rdi,rbx
    0x2d66459: call   1f6b730 <GameCore::Map::Instance::GetCityPlots()@plt>
    0x2d6645e: mov    rdi,rax
    0x2d66461: call   1e280f0 <GameCore::Map::CityPlots::RestoreValidDomainData()@plt>
    0x2d66466: mov    eax,r14d
    0x2d66469: pop    rbx
    0x2d6646a: pop    r14
    0x2d6646c: pop    rbp
    0x2d6646d: ret
    */
    xp2::unimplemented(0x2d66400);
}

// Linux XP2 RVA 0x2d66470
bool Serializer::ReadConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Configuration::Game::Instance & kConfig) {
    return ReadMapConfiguration(pkDatabase, kConfig);
}

// Linux XP2 RVA 0x2d66480
bool Serializer::ReadRequiredConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Configuration::Game::Instance & kConfig) {
    return ReadMapConfiguration(pkDatabase, kConfig);
}

// XP2 pending 0x2d66490
void Serializer::ReadCityOwnership(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d66490: push   rbp
    0x2d66491: push   r15
    0x2d66493: push   r14
    0x2d66495: push   r13
    0x2d66497: push   r12
    0x2d66499: push   rbx
    0x2d6649a: sub    rsp,0x18
    0x2d6649e: mov    rbx,rdi
    0x2d664a1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d664a6: mov    r14,rax
    0x2d664a9: mov    rax,QWORD PTR [rbx]
    0x2d664ac: lea    rsi,[rip+0x224fd1]        # 2f8b484 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::Map::CommandSetRevealed>+0x914>
    0x2d664b3: mov    edx,0xffffffff
    0x2d664b8: mov    rdi,rbx
    0x2d664bb: call   QWORD PTR [rax+0x18]
    0x2d664be: mov    rbx,rax
    0x2d664c1: test   rbx,rbx
    0x2d664c4: je     2d66620
    0x2d664ca: lea    r12,[rsp+0x10]
    0x2d664cf: jmp    2d664f0
    0x2d664d1: mov    rdi,r12
    0x2d664d4: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d664d9: mov    rdi,rbp
    0x2d664dc: mov    esi,eax
    0x2d664de: call   1effd20 <GameCore::Map::Plot::CityAttributes::SetWorkingCity(unsigned int)@plt>
    0x2d664e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d664f0: mov    rax,QWORD PTR [rbx]
    0x2d664f3: mov    rdi,rbx
    0x2d664f6: call   QWORD PTR [rax+0x20]
    0x2d664f9: test   al,al
    0x2d664fb: je     2d66618
    0x2d66501: mov    rax,QWORD PTR [rbx]
    0x2d66504: xor    esi,esi
    0x2d66506: mov    rdi,rbx
    0x2d66509: call   QWORD PTR [rax+0xf8]
    0x2d6650f: mov    rcx,QWORD PTR [r14]
    0x2d66512: mov    rdi,r14
    0x2d66515: mov    esi,eax
    0x2d66517: call   QWORD PTR [rcx+0x40]
    0x2d6651a: mov    r13,rax
    0x2d6651d: test   r13,r13
    0x2d66520: je     2d664f0
    0x2d66522: mov    rax,QWORD PTR [r14]
    0x2d66525: mov    rdi,r14
    0x2d66528: call   QWORD PTR [rax+0xd0]
    0x2d6652e: mov    rbp,rax
    0x2d66531: mov    rax,QWORD PTR [rbx]
    0x2d66534: mov    esi,0x1
    0x2d66539: mov    rdi,rbx
    0x2d6653c: call   QWORD PTR [rax+0xf8]
    0x2d66542: mov    rdi,rsp
    0x2d66545: mov    rsi,rbp
    0x2d66548: mov    edx,eax
    0x2d6654a: call   1f4ccc0 <GameCore::Map::CityContainer::GetCity(unsigned int) const@plt>
    0x2d6654f: mov    rdi,rsp
    0x2d66552: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d66557: test   al,al
    0x2d66559: je     2d665af
    0x2d6655b: mov    rdi,rsp
    0x2d6655e: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d66563: mov    ebp,eax
    0x2d66565: mov    rdi,r13
    0x2d66568: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d6656d: cmp    ebp,eax
    0x2d6656f: jne    2d665af
    0x2d66571: mov    rdi,r14
    0x2d66574: call   1f6b730 <GameCore::Map::Instance::GetCityPlots()@plt>
    0x2d66579: mov    r15,rax
    0x2d6657c: lea    rdi,[rsp+0x8]
    0x2d66581: mov    rsi,r13
    0x2d66584: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d66589: mov    rax,rsp
    0x2d6658c: mov    rdi,rax
    0x2d6658f: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d66594: mov    ebp,eax
    0x2d66596: mov    rdi,rsp
    0x2d66599: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d6659e: mov    rdi,r15
    0x2d665a1: lea    rsi,[rsp+0x8]
    0x2d665a6: mov    edx,ebp
    0x2d665a8: mov    ecx,eax
    0x2d665aa: call   1e8aa20 <GameCore::Map::CityPlots::SetPurchasedByCity(GameCore::PlotCoord, GameCore::PlayerTypes, int)@plt>
    0x2d665af: mov    rax,QWORD PTR [r14]
    0x2d665b2: mov    rdi,r14
    0x2d665b5: call   QWORD PTR [rax+0xd0]
    0x2d665bb: mov    rbp,rax
    0x2d665be: mov    rax,QWORD PTR [rbx]
    0x2d665c1: mov    esi,0x2
    0x2d665c6: mov    rdi,rbx
    0x2d665c9: call   QWORD PTR [rax+0xf8]
    0x2d665cf: mov    rdi,r12
    0x2d665d2: mov    rsi,rbp
    0x2d665d5: mov    edx,eax
    0x2d665d7: call   1f4ccc0 <GameCore::Map::CityContainer::GetCity(unsigned int) const@plt>
    0x2d665dc: mov    rdi,r12
    0x2d665df: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d665e4: test   al,al
    0x2d665e6: je     2d664f0
    0x2d665ec: mov    rdi,r12
    0x2d665ef: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d665f4: mov    ebp,eax
    0x2d665f6: mov    rdi,rsp
    0x2d665f9: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d665fe: cmp    ebp,eax
    0x2d66600: jne    2d664f0
    0x2d66606: mov    rax,QWORD PTR [r13+0x0]
    0x2d6660a: mov    rdi,r13
    0x2d6660d: call   QWORD PTR [rax+0x40]
    0x2d66610: mov    rbp,rax
    0x2d66613: jmp    2d664d1
    0x2d66618: mov    rdi,rbx
    0x2d6661b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d66620: add    rsp,0x18
    0x2d66624: pop    rbx
    0x2d66625: pop    r12
    0x2d66627: pop    r13
    0x2d66629: pop    r14
    0x2d6662b: pop    r15
    0x2d6662d: pop    rbp
    0x2d6662e: ret
    0x2d6662f: jmp    2d66637
    0x2d66631: jmp    2d66637
    0x2d66633: jmp    2d66637
    0x2d66635: jmp    2d66637
    0x2d66637: mov    rbp,rax
    0x2d6663a: mov    rdi,rbx
    0x2d6663d: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d66642: mov    rdi,rbp
    0x2d66645: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d66490);
}

// XP2 pending 0x2d66650
void Serializer::ReadCityDependentAttributes(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d66650: push   rbp
    0x2d66651: push   r15
    0x2d66653: push   r14
    0x2d66655: push   r13
    0x2d66657: push   r12
    0x2d66659: push   rbx
    0x2d6665a: sub    rsp,0x18
    0x2d6665e: mov    r14,rdi
    0x2d66661: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d66666: mov    r15,rax
    0x2d66669: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2d6666e: mov    r12,rax
    0x2d66671: mov    rdi,r12
    0x2d66674: call   1f56080 <GameCore::Configuration::Game::Instance::GetGameValues() const@plt>
    0x2d66679: mov    rcx,QWORD PTR [rax]
    0x2d6667c: mov    rdi,rax
    0x2d6667f: call   QWORD PTR [rcx+0x28]
    0x2d66682: mov    rbp,rax
    0x2d66685: mov    rdi,r12
    0x2d66688: call   1f56080 <GameCore::Configuration::Game::Instance::GetGameValues() const@plt>
    0x2d6668d: mov    rbx,rax
    0x2d66690: mov    rax,QWORD PTR [rbx]
    0x2d66693: mov    r13,QWORD PTR [rax+0x70]
    0x2d66697: mov    rax,QWORD PTR [rbp+0x0]
    0x2d6669b: lea    rsi,[rip+0x1bf255]        # 2f258f7 <GameCore::Configuration::Game::CurrentVersion+0x1b>
    0x2d666a2: mov    rdi,rbp
    0x2d666a5: call   QWORD PTR [rax+0x10]
    0x2d666a8: mov    rdi,rbx
    0x2d666ab: mov    esi,eax
    0x2d666ad: call   r13
    0x2d666b0: mov    rdi,rax
    0x2d666b3: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x2d666b8: mov    BYTE PTR [rsp+0xa],al
    0x2d666bc: mov    rdi,r12
    0x2d666bf: call   1f56080 <GameCore::Configuration::Game::Instance::GetGameValues() const@plt>
    0x2d666c4: mov    rbx,rax
    0x2d666c7: mov    rax,QWORD PTR [rbx]
    0x2d666ca: mov    r12,QWORD PTR [rax+0x70]
    0x2d666ce: mov    rax,QWORD PTR [rbp+0x0]
    0x2d666d2: lea    rsi,[rip+0x224ddd]        # 2f8b4b6 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::Map::CommandSetRevealed>+0x946>
    0x2d666d9: mov    rdi,rbp
    0x2d666dc: call   QWORD PTR [rax+0x10]
    0x2d666df: mov    rdi,rbx
    0x2d666e2: mov    esi,eax
    0x2d666e4: call   r12
    0x2d666e7: mov    rdi,rax
    0x2d666ea: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x2d666ef: mov    BYTE PTR [rsp+0xb],al
    0x2d666f3: lea    rdi,[rip+0x221c58]        # 2f88352 <GameSummaryRepository_CurrentVersion+0xce2>
    0x2d666fa: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d666ff: mov    DWORD PTR [rsp+0xc],eax
    0x2d66703: lea    rdi,[rip+0x1316b3]        # 2e97dbd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x268d>
    0x2d6670a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d6670f: mov    r13d,eax
    0x2d66712: mov    rax,QWORD PTR [r14]
    0x2d66715: lea    rsi,[rip+0x224dad]        # 2f8b4c9 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::Map::CommandSetRevealed>+0x959>
    0x2d6671c: mov    edx,0xffffffff
    0x2d66721: mov    rdi,r14
    0x2d66724: call   QWORD PTR [rax+0x18]
    0x2d66727: mov    rbx,rax
    0x2d6672a: test   rbx,rbx
    0x2d6672d: je     2d66801
    0x2d66733: mov    rdi,r15
    0x2d66736: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2d6673b: mov    QWORD PTR [rsp+0x10],rax
    0x2d66740: mov    rax,QWORD PTR [rbx]
    0x2d66743: mov    rdi,rbx
    0x2d66746: call   QWORD PTR [rax+0x20]
    0x2d66749: test   al,al
    0x2d6674b: je     2d667f9
    0x2d66751: mov    rax,QWORD PTR [rbx]
    0x2d66754: xor    esi,esi
    0x2d66756: mov    rdi,rbx
    0x2d66759: call   QWORD PTR [rax+0xf8]
    0x2d6675f: mov    rcx,QWORD PTR [r15]
    0x2d66762: mov    rdi,r15
    0x2d66765: mov    esi,eax
    0x2d66767: call   QWORD PTR [rcx+0x40]
    0x2d6676a: mov    r12,rax
    0x2d6676d: test   r12,r12
    0x2d66770: je     2d66740
    0x2d66772: mov    rax,QWORD PTR [rbx]
    0x2d66775: mov    esi,0x1
    0x2d6677a: mov    rdi,rbx
    0x2d6677d: call   QWORD PTR [rax+0xe8]
    0x2d66783: mov    rdi,rax
    0x2d66786: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d6678b: cmp    eax,DWORD PTR [rsp+0xc]
    0x2d6678f: sete   cl
    0x2d66792: cmp    eax,r13d
    0x2d66795: sete   dl
    0x2d66798: test   BYTE PTR [rsp+0xb],dl
    0x2d6679c: jne    2d66740
    0x2d6679e: test   eax,eax
    0x2d667a0: je     2d66740
    0x2d667a2: and    cl,BYTE PTR [rsp+0xa]
    0x2d667a6: jne    2d66740
    0x2d667a8: mov    edi,eax
    0x2d667aa: call   1eecf80 <GameCore::Types::GetIndex(GameCore::ImprovementTypes)@plt>
    0x2d667af: mov    ebp,eax
    0x2d667b1: cmp    ebp,0xffffffff
    0x2d667b4: je     2d66740
    0x2d667b6: mov    rax,QWORD PTR [rbx]
    0x2d667b9: mov    esi,0x2
    0x2d667be: mov    rdi,rbx
    0x2d667c1: call   QWORD PTR [rax+0xf8]
    0x2d667c7: cmp    eax,0xffffffff
    0x2d667ca: je     2d667d5
    0x2d667cc: mov    edi,eax
    0x2d667ce: call   1e4fdd0 <GameCore::WorldBuilder::Player::Serializer::SerializedIDToPlayerID(int)@plt>
    0x2d667d3: jmp    2d667da
    0x2d667d5: mov    eax,0xffffffff
    0x2d667da: mov    r8d,0xffffffff
    0x2d667e0: xor    r9d,r9d
    0x2d667e3: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d667e8: mov    rsi,r12
    0x2d667eb: mov    edx,ebp
    0x2d667ed: mov    ecx,eax
    0x2d667ef: call   1eff830 <GameCore::Map::Improvement::Builder::SetImprovementType(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::DirectionTypes, bool)@plt>
    0x2d667f4: jmp    2d66740
    0x2d667f9: mov    rdi,rbx
    0x2d667fc: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d66801: mov    rax,QWORD PTR [r14]
    0x2d66804: lea    rsi,[rip+0x224d01]        # 2f8b50c <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::Map::CommandSetRevealed>+0x99c>
    0x2d6680b: mov    edx,0xffffffff
    0x2d66810: mov    rdi,r14
    0x2d66813: call   QWORD PTR [rax+0x18]
    0x2d66816: mov    rbx,rax
    0x2d66819: test   rbx,rbx
    0x2d6681c: je     2d668d5
    0x2d66822: mov    rdi,r15
    0x2d66825: call   1f48ba0 <GameCore::Map::Instance::GetRouteBuilder()@plt>
    0x2d6682a: mov    r14,rax
    0x2d6682d: mov    rax,QWORD PTR [rbx]
    0x2d66830: mov    rdi,rbx
    0x2d66833: call   QWORD PTR [rax+0x20]
    0x2d66836: test   al,al
    0x2d66838: je     2d668e4
    0x2d6683e: mov    rax,QWORD PTR [rbx]
    0x2d66841: xor    esi,esi
    0x2d66843: mov    rdi,rbx
    0x2d66846: call   QWORD PTR [rax+0xf8]
    0x2d6684c: mov    rcx,QWORD PTR [r15]
    0x2d6684f: mov    rdi,r15
    0x2d66852: mov    esi,eax
    0x2d66854: call   QWORD PTR [rcx+0x40]
    0x2d66857: mov    rbp,rax
    0x2d6685a: test   rbp,rbp
    0x2d6685d: je     2d6682d
    0x2d6685f: mov    rax,QWORD PTR [rbx]
    0x2d66862: mov    esi,0x1
    0x2d66867: mov    rdi,rbx
    0x2d6686a: call   QWORD PTR [rax+0xe8]
    0x2d66870: mov    rdi,rax
    0x2d66873: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d66878: mov    edi,eax
    0x2d6687a: call   1fa52b0 <GameCore::Types::GetIndex(GameCore::RouteTypes)@plt>
    0x2d6687f: mov    ecx,0xffffffff
    0x2d66884: mov    rdi,r14
    0x2d66887: mov    rsi,rbp
    0x2d6688a: mov    edx,eax
    0x2d6688c: call   1f63620 <GameCore::Map::Route::Builder::SetRouteType(GameCore::Map::Plot::Instance*, GameCore::RouteTypes, GameCore::PlayerTypes)@plt>
    0x2d66891: mov    rax,QWORD PTR [rbx]
    0x2d66894: mov    esi,0x2
    0x2d66899: mov    rdi,rbx
    0x2d6689c: call   QWORD PTR [rax+0xe8]
    0x2d668a2: mov    rdi,rax
    0x2d668a5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d668aa: mov    edi,eax
    0x2d668ac: call   1f033d0 <GameCore::Types::GetIndex(GameCore::EraTypes)@plt>
    0x2d668b1: mov    rax,QWORD PTR [rbx]
    0x2d668b4: mov    esi,0x3
    0x2d668b9: mov    rdi,rbx
    0x2d668bc: call   QWORD PTR [rax+0xf0]
    0x2d668c2: movzx  edx,al
    0x2d668c5: mov    rdi,r14
    0x2d668c8: mov    rsi,rbp
    0x2d668cb: call   1ee9fc0 <GameCore::Map::Route::Builder::SetRoutePillaged(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2d668d0: jmp    2d6682d
    0x2d668d5: add    rsp,0x18
    0x2d668d9: pop    rbx
    0x2d668da: pop    r12
    0x2d668dc: pop    r13
    0x2d668de: pop    r14
    0x2d668e0: pop    r15
    0x2d668e2: pop    rbp
    0x2d668e3: ret
    0x2d668e4: mov    rdi,rbx
    0x2d668e7: add    rsp,0x18
    0x2d668eb: pop    rbx
    0x2d668ec: pop    r12
    0x2d668ee: pop    r13
    0x2d668f0: pop    r14
    0x2d668f2: pop    r15
    0x2d668f4: pop    rbp
    0x2d668f5: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d668fa: jmp    2d66914
    0x2d668fc: jmp    2d66914
    0x2d668fe: jmp    2d66914
    0x2d66900: jmp    2d66914
    0x2d66902: jmp    2d66914
    0x2d66904: jmp    2d66914
    0x2d66906: jmp    2d66914
    0x2d66908: jmp    2d66914
    0x2d6690a: jmp    2d66914
    0x2d6690c: jmp    2d66914
    0x2d6690e: jmp    2d66914
    0x2d66910: jmp    2d66914
    0x2d66912: jmp    2d66914
    0x2d66914: mov    rbp,rax
    0x2d66917: mov    rdi,rbx
    0x2d6691a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d6691f: mov    rdi,rbp
    0x2d66922: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d66650);
}

} // namespace GameCore::WorldBuilder::Map
