#include "GameCore/Cache/Entry.hpp"
#include <EASTL/hash_map.h>
#include <cstring>

namespace GameCore::Cache {

static bool ms_bEventStreamCacheUpdatesEnabled = true;
static eastl::hash_map<unsigned int, eastl::vector<Entry>> ms_mHandlers;

// Linux XP2 RVA 0x2723650
void GetEventData(const Data::TypedVariantMap& parameters, Events::EventData1& data) {
    for (const auto& [key, value] : parameters) {
        auto component = [&](GameCore::Player::ComponentID& id) {
            if (value.bytes.size() < sizeof(id)) return;
            GameCore::Player::ComponentID source;
            std::memcpy(&source, value.bytes.data(), sizeof(source));
            id.Set(source.GetOwner(), source.GetID());
        };
        switch (key) {
        case 0xa1e5a149: data.hSubType = value.AsUnsigned(); break;
        case 0xd6fcf3e4:
            if (value.GetType() == Data::VariantValueType::dvt_Float) data.fData1 = float(value);
            else data.iData1 = value.AsInt();
            break;
        case 0xa1fbc372:
            if (value.GetType() == Data::VariantValueType::dvt_Float) data.fData2 = float(value);
            else data.iData2 = value.AsInt();
            break;
        case 0xc4d568d1:
            if (value.GetType() == Data::VariantValueType::dvt_char8 && value.GetElementCount())
                data.pszMessage = value.AsString();
            break;
        case 0x8c468e3c:
            if (value.bytes.size() >= sizeof(data.kLocation))
                std::memcpy(&data.kLocation, value.bytes.data(), sizeof(data.kLocation));
            break;
        case 0x53777b05: data.kLocation.x = value.AsInt(); break;
        case 0x4a6c4a44: data.kLocation.y = value.AsInt(); break;
        case 0xf0548bb7: component(data.kUnit1); break;
        case 0x8753bb21: component(data.kUnit2); break;
        case 0x23739f42: component(data.kCity1); break;
        case 0x5474afd4: component(data.kCity2); break;
        case 0xf343dc5a: component(data.kDistrict1); break;
        case 0x8444eccc: component(data.kDistrict2); break;
        case 0xd6ee6f87: data.kUnit1.SetOwner(value.AsInt()); break;
        case 0x1a446f19: data.kUnit2.SetOwner(value.AsInt()); break;
        case 0x438a2440: data.kUnit1.SetID(value.AsUnsigned()); break;
        case 0xfb364325: data.kUnit2.SetID(value.AsUnsigned()); break;
        case 0x3fefdf17: data.kCity1.SetOwner(value.AsInt()); break;
        case 0xf345df89: data.kCity2.SetOwner(value.AsInt()); break;
        case 0x7b21f796: data.kCity1.SetID(value.AsUnsigned()); break;
        case 0xc39d90f3: data.kCity2.SetID(value.AsUnsigned()); break;
        case 0x65677463: data.kDistrict1.SetOwner(value.AsInt()); break;
        case 0xa9cd74fd: data.kDistrict2.SetOwner(value.AsInt()); break;
        case 0x949929e4: data.kDistrict1.SetID(value.AsUnsigned()); break;
        case 0x2c254e81: data.kDistrict2.SetID(value.AsUnsigned()); break;
        case 0x064207e2:
            component(data.kComponentID1);
            data.kComponentID1.SetType(0x46);
            break;
        case 0x82dc566d:
            data.kComponentID1.SetOwner(value.AsInt());
            data.kComponentID1.SetType(0x46);
            break;
        case 0x4a1faafb:
            data.kComponentID1.SetID(value.AsUnsigned());
            data.kComponentID1.SetType(0x46);
            break;
        }
    }
}

// XP2 pending 0x2722f80
void Dispatcher::Initialize() {
    /* XP2 assembly
    0x2722f80: push   r14
    0x2722f82: push   rbx
    0x2722f83: push   rax
    0x2722f84: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2722f89: mov    rbx,QWORD PTR [rax]
    0x2722f8c: lea    rdx,[rip+0x7e50b9]        # 2f0804c <typeinfo name for GameCore::Cache::Context::Instance+0x2c>
    0x2722f93: mov    esi,0x81646182
    0x2722f98: xor    ecx,ecx
    0x2722f9a: xor    r8d,r8d
    0x2722f9d: mov    rdi,rax
    0x2722fa0: call   QWORD PTR [rbx+0x40]
    0x2722fa3: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2722fa8: mov    rbx,rax
    0x2722fab: mov    rax,QWORD PTR [rbx]
    0x2722fae: mov    r14,QWORD PTR [rax+0x28]
    0x2722fb2: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2722fb7: mov    rcx,QWORD PTR [rax]
    0x2722fba: mov    esi,0x949cdc80
    0x2722fbf: mov    rdi,rax
    0x2722fc2: call   QWORD PTR [rcx+0x20]
    0x2722fc5: movzx  edx,al
    0x2722fc8: mov    esi,0x81646182
    0x2722fcd: mov    rdi,rbx
    0x2722fd0: call   r14
    0x2722fd3: call   1faade0 <GameCore::Cache::Dispatcher::Uninitialize()@plt>
    0x2722fd8: call   1f02860 <GameCore::Cache::AiGrandStrategic::EventStream::Manager::Initialize()@plt>
    0x2722fdd: call   1ea5330 <GameCore::Cache::CityBuildings::EventStream::Manager::Initialize()@plt>
    0x2722fe2: call   1f3a290 <GameCore::Cache::CityBuildQueue::EventStream::Manager::Initialize()@plt>
    0x2722fe7: call   1f41460 <GameCore::Cache::CityCitizens::EventStream::Manager::Initialize()@plt>
    0x2722fec: call   1f852b0 <GameCore::Cache::City::EventStream::Manager::Initialize()@plt>
    0x2722ff1: call   1e75590 <GameCore::Cache::District::EventStream::Manager::Initialize()@plt>
    0x2722ff6: call   1e84130 <GameCore::Cache::Game::EventStream::Manager::Initialize()@plt>
    0x2722ffb: call   1e77130 <GameCore::Cache::GameGreatPeople::EventStream::Manager::Initialize()@plt>
    0x2723000: call   1e5a740 <GameCore::Cache::GameNationalParks::EventStream::Manager::Initialize()@plt>
    0x2723005: call   1e3ff40 <GameCore::Cache::Game::Fallout::EventStream::Manager::Initialize()@plt>
    0x272300a: call   1f86710 <GameCore::Cache::GameReligion::EventStream::Manager::Initialize()@plt>
    0x272300f: call   1f43ad0 <GameCore::Cache::GameVictory::EventStream::Manager::Initialize()@plt>
    0x2723014: call   1efbb40 <GameCore::Cache::GameHistoryManager::EventStream::Manager::Initialize()@plt>
    0x2723019: call   1e96ba0 <GameCore::Cache::GameEras::EventStream::Manager::Initialize()@plt>
    0x272301e: call   1ea99d0 <GameCore::Cache::ObjectPairing::EventStream::Manager::Initialize()@plt>
    0x2723023: call   1ec5ff0 <GameCore::Cache::Map::EventStream::Manager::Initialize()@plt>
    0x2723028: call   1ebc800 <GameCore::Cache::PlayerCulture::EventStream::Manager::Initialize()@plt>
    0x272302d: call   1f44a50 <GameCore::Cache::Player::EventStream::Manager::Initialize()@plt>
    0x2723032: call   1f14730 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Initialize()@plt>
    0x2723037: call   1f4a800 <GameCore::Cache::PlayerInfluence::EventStream::Manager::Initialize()@plt>
    0x272303c: call   1eec750 <GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Initialize()@plt>
    0x2723041: call   1f89030 <GameCore::Cache::PlayerReligion::EventStream::Manager::Initialize()@plt>
    0x2723046: call   1f5ac30 <GameCore::Cache::PlayerTechs::EventStream::Manager::Initialize()@plt>
    0x272304b: call   1ed9e00 <GameCore::Cache::PlayerResources::EventStream::Manager::Initialize()@plt>
    0x2723050: call   1e54240 <GameCore::Cache::PlayerStats::EventStream::Manager::Initialize()@plt>
    0x2723055: call   1e1c1f0 <GameCore::Cache::PlayerTrade::EventStream::Manager::Initialize()@plt>
    0x272305a: call   1ec0be0 <GameCore::Cache::PlayerTreasury::EventStream::Manager::Initialize()@plt>
    0x272305f: call   1f7ebc0 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Initialize()@plt>
    0x2723064: call   1e1d830 <GameCore::Cache::PlayerAi::EventStream::Manager::Initialize()@plt>
    0x2723069: call   1e089a0 <GameCore::Cache::Unit::EventStream::Manager::Initialize()@plt>
    0x272306e: call   1fa2360 <GameCore::Cache::UnitGreatPerson::EventStream::Manager::Initialize()@plt>
    0x2723073: call   1ea5470 <GameCore::Cache::UnitRockBand::EventStream::Manager::Initialize()@plt>
    0x2723078: call   1ee41a0 <GameCore::Cache::UnitExperience::EventStream::Manager::Initialize()@plt>
    0x272307d: call   1f7a090 <GameCore::Cache::UnitTrade::EventStream::Manager::Initialize()@plt>
    0x2723082: call   1e1a4d0 <GameCore::Cache::UnitArchaeology::EventStream::Manager::Initialize()@plt>
    0x2723087: call   1e46a50 <GameCore::Cache::PlayerWMDs::EventStream::Manager::Initialize()@plt>
    0x272308c: call   1eeb3c0 <GameCore::Cache::PlayerImprovements::EventStream::Manager::Initialize()@plt>
    0x2723091: call   1f43010 <GameCore::Cache::PlayerGovernors::EventStream::Manager::Initialize()@plt>
    0x2723096: call   1f6abc0 <GameCore::Cache::Emergency::EventStream::Manager::Initialize()@plt>
    0x272309b: call   1eb5020 <GameCore::Cache::Map::Terrain::EventStream::Manager::Initialize()@plt>
    0x27230a0: call   1e35380 <GameCore::Cache::Game::Climate::EventStream::Manager::Initialize()@plt>
    0x27230a5: call   1e257c0 <GameCore::Cache::UnitAbility::EventStream::Manager::Initialize()@plt>
    0x27230aa: call   1ee2b00 <GameCore::Cache::GameHeroesManager::EventStream::Manager::Initialize()@plt>
    0x27230af: call   1f82700 <GameCore::Cache::Game::Economic::EventStream::Manager::Initialize()@plt>
    0x27230b4: mov    BYTE PTR [rip+0x14dcc2d],0x1        # 3bffce8 <GameCore::Cache::ms_bEventStreamCacheUpdatesEnabled>
    0x27230bb: add    rsp,0x8
    0x27230bf: pop    rbx
    0x27230c0: pop    r14
    0x27230c2: ret
    */
    xp2::unimplemented(0x2722f80);
}

// XP2 pending 0x27230d0
void Dispatcher::Uninitialize() {
    /* XP2 assembly
    0x27230d0: push   rax
    0x27230d1: mov    BYTE PTR [rip+0x14dcc10],0x0        # 3bffce8 <GameCore::Cache::ms_bEventStreamCacheUpdatesEnabled>
    0x27230d8: call   1f37470 <GameCore::Cache::AiGrandStrategic::EventStream::Manager::Uninitialize()@plt>
    0x27230dd: call   1f37580 <GameCore::Cache::CityBuildings::EventStream::Manager::Uninitialize()@plt>
    0x27230e2: call   1eeaff0 <GameCore::Cache::CityBuildQueue::EventStream::Manager::Uninitialize()@plt>
    0x27230e7: call   1f3c470 <GameCore::Cache::CityCitizens::EventStream::Manager::Uninitialize()@plt>
    0x27230ec: call   1ee4a00 <GameCore::Cache::City::EventStream::Manager::Uninitialize()@plt>
    0x27230f1: call   1f63860 <GameCore::Cache::District::EventStream::Manager::Uninitialize()@plt>
    0x27230f6: call   1ebe060 <GameCore::Cache::Game::EventStream::Manager::Uninitialize()@plt>
    0x27230fb: call   1e72350 <GameCore::Cache::GameGreatPeople::EventStream::Manager::Uninitialize()@plt>
    0x2723100: call   1f99670 <GameCore::Cache::GameNationalParks::EventStream::Manager::Uninitialize()@plt>
    0x2723105: call   1efad50 <GameCore::Cache::Game::Fallout::EventStream::Manager::Uninitialize()@plt>
    0x272310a: call   1ed3030 <GameCore::Cache::GameReligion::EventStream::Manager::Uninitialize()@plt>
    0x272310f: call   1e45e50 <GameCore::Cache::GameVictory::EventStream::Manager::Uninitialize()@plt>
    0x2723114: call   1dffdc0 <GameCore::Cache::GameHistoryManager::EventStream::Manager::Uninitialize()@plt>
    0x2723119: call   1e1cff0 <GameCore::Cache::GameEras::EventStream::Manager::Uninitialize()@plt>
    0x272311e: call   1f02ac0 <GameCore::Cache::ObjectPairing::EventStream::Manager::Uninitialize()@plt>
    0x2723123: call   1f0ca90 <GameCore::Cache::Map::EventStream::Manager::Uninitialize()@plt>
    0x2723128: call   1f110a0 <GameCore::Cache::PlayerCulture::EventStream::Manager::Uninitialize()@plt>
    0x272312d: call   1e9c870 <GameCore::Cache::Player::EventStream::Manager::Uninitialize()@plt>
    0x2723132: call   1e1ec00 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Uninitialize()@plt>
    0x2723137: call   1ebae60 <GameCore::Cache::PlayerInfluence::EventStream::Manager::Uninitialize()@plt>
    0x272313c: call   1f59730 <GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Uninitialize()@plt>
    0x2723141: call   1f105a0 <GameCore::Cache::PlayerReligion::EventStream::Manager::Uninitialize()@plt>
    0x2723146: call   1f78ee0 <GameCore::Cache::PlayerTechs::EventStream::Manager::Uninitialize()@plt>
    0x272314b: call   1f8e8f0 <GameCore::Cache::PlayerResources::EventStream::Manager::Uninitialize()@plt>
    0x2723150: call   1f99a00 <GameCore::Cache::PlayerStats::EventStream::Manager::Uninitialize()@plt>
    0x2723155: call   1e65ed0 <GameCore::Cache::PlayerTrade::EventStream::Manager::Uninitialize()@plt>
    0x272315a: call   1eca6d0 <GameCore::Cache::PlayerTreasury::EventStream::Manager::Uninitialize()@plt>
    0x272315f: call   1e7bf80 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Uninitialize()@plt>
    0x2723164: call   1e03710 <GameCore::Cache::PlayerAi::EventStream::Manager::Uninitialize()@plt>
    0x2723169: call   1f889b0 <GameCore::Cache::Unit::EventStream::Manager::Uninitialize()@plt>
    0x272316e: call   1f07b80 <GameCore::Cache::UnitGreatPerson::EventStream::Manager::Uninitialize()@plt>
    0x2723173: call   1e06780 <GameCore::Cache::UnitRockBand::EventStream::Manager::Uninitialize()@plt>
    0x2723178: call   1e6cf10 <GameCore::Cache::UnitExperience::EventStream::Manager::Uninitialize()@plt>
    0x272317d: call   1ee7250 <GameCore::Cache::UnitTrade::EventStream::Manager::Uninitialize()@plt>
    0x2723182: call   1e6fa90 <GameCore::Cache::UnitArchaeology::EventStream::Manager::Uninitialize()@plt>
    0x2723187: call   1fafdf0 <GameCore::Cache::PlayerWMDs::EventStream::Manager::Uninitialize()@plt>
    0x272318c: call   1e878a0 <GameCore::Cache::PlayerImprovements::EventStream::Manager::Uninitialize()@plt>
    0x2723191: call   1f41c80 <GameCore::Cache::PlayerGovernors::EventStream::Manager::Uninitialize()@plt>
    0x2723196: call   1f87cf0 <GameCore::Cache::Emergency::EventStream::Manager::Uninitialize()@plt>
    0x272319b: call   1ee45c0 <GameCore::Cache::Map::Terrain::EventStream::Manager::Uninitialize()@plt>
    0x27231a0: call   1ecc290 <GameCore::Cache::Game::Climate::EventStream::Manager::Uninitialize()@plt>
    0x27231a5: call   1e76f20 <GameCore::Cache::UnitAbility::EventStream::Manager::Uninitialize()@plt>
    0x27231aa: call   1e92380 <GameCore::Cache::GameHeroesManager::EventStream::Manager::Uninitialize()@plt>
    0x27231af: call   1f2db80 <GameCore::Cache::Game::Economic::EventStream::Manager::Uninitialize()@plt>
    0x27231b4: lea    rdi,[rip+0x14deb45]        # 3c01d00 <GameCore::Cache::ms_mHandlers>
    0x27231bb: call   1f48090 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    0x27231c0: lea    rdi,[rip+0x14deb61]        # 3c01d28 <GameCore::Cache::ms_kComponentManagers>
    0x27231c7: call   1fa8280 <std::__1::__list_imp<std::__1::unique_ptr<GameCore::Cache::System::EventStream::IComponentManager, std::__1::default_delete<GameCore::Cache::System::EventStream::IComponentManager> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Cache::System::EventStream::IComponentManager, std::__1::default_delete<GameCore::Cache::System::EventStream::IComponentManager> > > >::clear()@plt>
    0x27231cc: mov    rdi,QWORD PTR [rip+0x13e6605]        # 3b097d8 <GameCore::Cache::ms_mKeyToName-0xf8568>
    0x27231d3: call   1e98c60 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, char const*>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, char const*> >, true, true>::clear()@plt>
    0x27231d8: mov    rdi,QWORD PTR [rip+0x13ed601]        # 3b107e0 <GameCore::Cache::ms_kNameBufferAllocator-0xf1590>
    0x27231df: pop    rax
    0x27231e0: jmp    1f45fd0 <String::PaletteAllocator<1024u, Platform::StaticHeapAllocator<5, 0> >::Release()@plt>
    */
    xp2::unimplemented(0x27230d0);
}

// XP2 pending 0x27231f0
void Dispatcher::RegisterEntryType(unsigned int hType, const char * pszName) {
    /* XP2 assembly
    0x27231f0: push   r15
    0x27231f2: push   r14
    0x27231f4: push   r12
    0x27231f6: push   rbx
    0x27231f7: sub    rsp,0x18
    0x27231fb: mov    rbx,rsi
    0x27231fe: mov    DWORD PTR [rsp+0x4],edi
    0x2723202: test   rbx,rbx
    0x2723205: je     27232aa
    0x272320b: cmp    BYTE PTR [rbx],0x0
    0x272320e: je     27232aa
    0x2723214: mov    r14,QWORD PTR [rip+0x13e65bd]        # 3b097d8 <GameCore::Cache::ms_mKeyToName-0xf8568>
    0x272321b: lea    r15,[rsp+0x8]
    0x2723220: lea    rdx,[rsp+0x4]
    0x2723225: mov    rdi,r15
    0x2723228: mov    rsi,r14
    0x272322b: call   1ee9510 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, char const*>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, char const*> >, true, true>::find(unsigned int const&)@plt>
    0x2723230: lea    r12,[rsp+0x10]
    0x2723235: mov    rdi,r12
    0x2723238: mov    rsi,r14
    0x272323b: call   1f2d230 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, char const*>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, char const*> >, true, true>::end()@plt>
    0x2723240: mov    rdi,r15
    0x2723243: mov    rsi,r12
    0x2723246: call   1e3e9c0 <bool eastl::operator==<eastl::pair<unsigned int const, char const*>, eastl::pair<unsigned int const, char const*>*, eastl::pair<unsigned int const, char const*>&, eastl::pair<unsigned int const, char const*>*, eastl::pair<unsigned int const, char const*>&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, char const*>, eastl::pair<unsigned int const, char const*>*, eastl::pair<unsigned int const, char const*>&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, char const*>, eastl::pair<unsigned int const, char const*>*, eastl::pair<unsigned int const, char const*>&> const&)@plt>
    0x272324b: test   al,al
    0x272324d: je     2723294
    0x272324f: mov    rdi,rbx
    0x2723252: call   27232c0 <String::Length(char const*)>
    0x2723257: lea    esi,[rax+0x1]
    0x272325a: mov    rdi,QWORD PTR [rip+0x13ed57f]        # 3b107e0 <GameCore::Cache::ms_kNameBufferAllocator-0xf1590>
    0x2723261: mov    edx,0x1
    0x2723266: call   1ecfe60 <String::PaletteAllocator<1024u, Platform::StaticHeapAllocator<5, 0> >::Alloc(unsigned int, unsigned int)@plt>
    0x272326b: mov    r14,rax
    0x272326e: test   r14,r14
    0x2723271: je     27232aa
    0x2723273: mov    rdi,r14
    0x2723276: mov    rsi,rbx
    0x2723279: call   27232d0 <String::Copy(char*, char const*)>
    0x272327e: mov    rdi,QWORD PTR [rip+0x13e6553]        # 3b097d8 <GameCore::Cache::ms_mKeyToName-0xf8568>
    0x2723285: lea    rsi,[rsp+0x4]
    0x272328a: call   1ed3d20 <eastl::map<unsigned int, char const*, eastl::less<unsigned int>, eastl::allocator>::operator[](unsigned int const&)@plt>
    0x272328f: mov    QWORD PTR [rax],r14
    0x2723292: jmp    27232aa
    0x2723294: lea    rdi,[rsp+0x8]
    0x2723299: call   1ef3c40 <eastl::rbtree_iterator<eastl::pair<unsigned int const, char const*>, eastl::pair<unsigned int const, char const*>*, eastl::pair<unsigned int const, char const*>&>::operator*() const@plt>
    0x272329e: mov    rsi,QWORD PTR [rax+0x8]
    0x27232a2: mov    rdi,rbx
    0x27232a5: call   27232e0 <String::Compare(char const*, char const*)>
    0x27232aa: add    rsp,0x18
    0x27232ae: pop    rbx
    0x27232af: pop    r12
    0x27232b1: pop    r14
    0x27232b3: pop    r15
    0x27232b5: ret
    */
    xp2::unimplemented(0x27231f0);
}

// XP2 pending 0x27232f0
void Dispatcher::RegisterEntryType(const char * pszName) {
    /* XP2 assembly
    0x27232f0: push   rbx
    0x27232f1: mov    rbx,rdi
    0x27232f4: test   rbx,rbx
    0x27232f7: je     2723311
    0x27232f9: cmp    BYTE PTR [rbx],0x0
    0x27232fc: je     2723311
    0x27232fe: mov    rdi,rbx
    0x2723301: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2723306: mov    edi,eax
    0x2723308: mov    rsi,rbx
    0x272330b: pop    rbx
    0x272330c: jmp    1ec58a0 <GameCore::Cache::Dispatcher::RegisterEntryType(unsigned int, char const*)@plt>
    0x2723311: pop    rbx
    0x2723312: ret
    */
    xp2::unimplemented(0x27232f0);
}

// XP2 pending 0x2723320
const char * Dispatcher::GetEntryTypeName(unsigned int uiType) {
    /* XP2 assembly
    0x2723320: push   r15
    0x2723322: push   r14
    0x2723324: push   rbx
    0x2723325: sub    rsp,0x20
    0x2723329: mov    DWORD PTR [rsp+0xc],edi
    0x272332d: mov    r14,QWORD PTR [rip+0x13e64a4]        # 3b097d8 <GameCore::Cache::ms_mKeyToName-0xf8568>
    0x2723334: lea    rbx,[rsp+0x10]
    0x2723339: lea    rdx,[rsp+0xc]
    0x272333e: mov    rdi,rbx
    0x2723341: mov    rsi,r14
    0x2723344: call   1ee9510 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, char const*>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, char const*> >, true, true>::find(unsigned int const&)@plt>
    0x2723349: lea    r15,[rsp+0x18]
    0x272334e: mov    rdi,r15
    0x2723351: mov    rsi,rbx
    0x2723354: call   1e2f510 <eastl::rbtree_iterator<eastl::pair<unsigned int const, char const*>, eastl::pair<unsigned int const, char const*> const*, eastl::pair<unsigned int const, char const*> const&>::rbtree_iterator(eastl::rbtree_iterator<eastl::pair<unsigned int const, char const*>, eastl::pair<unsigned int const, char const*>*, eastl::pair<unsigned int const, char const*>&> const&)@plt>
    0x2723359: lea    rbx,[rsp+0x10]
    0x272335e: mov    rdi,rbx
    0x2723361: mov    rsi,r14
    0x2723364: call   1f2d230 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, char const*>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, char const*> >, true, true>::end()@plt>
    0x2723369: mov    rdi,r15
    0x272336c: mov    rsi,rbx
    0x272336f: call   1e94390 <bool eastl::operator!=<eastl::pair<unsigned int const, char const*>, eastl::pair<unsigned int const, char const*> const*, eastl::pair<unsigned int const, char const*> const&, eastl::pair<unsigned int const, char const*>*, eastl::pair<unsigned int const, char const*>&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, char const*>, eastl::pair<unsigned int const, char const*> const*, eastl::pair<unsigned int const, char const*> const&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, char const*>, eastl::pair<unsigned int const, char const*>*, eastl::pair<unsigned int const, char const*>&> const&)@plt>
    0x2723374: test   al,al
    0x2723376: je     2723388
    0x2723378: lea    rdi,[rsp+0x18]
    0x272337d: call   1f8bc30 <eastl::rbtree_iterator<eastl::pair<unsigned int const, char const*>, eastl::pair<unsigned int const, char const*> const*, eastl::pair<unsigned int const, char const*> const&>::operator*() const@plt>
    0x2723382: mov    rax,QWORD PTR [rax+0x8]
    0x2723386: jmp    272338f
    0x2723388: lea    rax,[rip+0x6d99c3]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x272338f: add    rsp,0x20
    0x2723393: pop    rbx
    0x2723394: pop    r14
    0x2723396: pop    r15
    0x2723398: ret
    */
    xp2::unimplemented(0x2723320);
}

// XP2 pending 0x27233a0
void Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager * pkComponentManager) {
    /* XP2 assembly
    0x27233a0: push   rbx
    0x27233a1: sub    rsp,0x10
    0x27233a5: mov    QWORD PTR [rsp+0x8],rdi
    0x27233aa: lea    rdi,[rip+0x14de977]        # 3c01d28 <GameCore::Cache::ms_kComponentManagers>
    0x27233b1: lea    rsi,[rsp+0x8]
    0x27233b6: call   1f6a3c0 <std::__1::list<std::__1::unique_ptr<GameCore::Cache::System::EventStream::IComponentManager, std::__1::default_delete<GameCore::Cache::System::EventStream::IComponentManager> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Cache::System::EventStream::IComponentManager, std::__1::default_delete<GameCore::Cache::System::EventStream::IComponentManager> > > >::push_back(std::__1::unique_ptr<GameCore::Cache::System::EventStream::IComponentManager, std::__1::default_delete<GameCore::Cache::System::EventStream::IComponentManager> >&&)@plt>
    0x27233bb: mov    rdi,QWORD PTR [rsp+0x8]
    0x27233c0: mov    QWORD PTR [rsp+0x8],0x0
    0x27233c9: test   rdi,rdi
    0x27233cc: je     27233d3
    0x27233ce: call   1e79f60 <operator delete(void*)@plt>
    0x27233d3: add    rsp,0x10
    0x27233d7: pop    rbx
    0x27233d8: ret
    0x27233d9: mov    rbx,rax
    0x27233dc: mov    rdi,QWORD PTR [rsp+0x8]
    0x27233e1: mov    QWORD PTR [rsp+0x8],0x0
    0x27233ea: test   rdi,rdi
    0x27233ed: je     27233f4
    0x27233ef: call   1e79f60 <operator delete(void*)@plt>
    0x27233f4: mov    rdi,rbx
    0x27233f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27233a0);
}

// Linux XP2 RVA 0x2723400
void Dispatcher::Register(unsigned int hEvent, Dispatcher::SendEventHandler kSendEventHandler, Dispatcher::CacheEventHandler kCacheEventHandler) {
    ms_mHandlers[hEvent].push_back(Entry(kSendEventHandler, kCacheEventHandler));
}

// Linux XP2 RVA 0x2723550
void Dispatcher::Send(unsigned int hEvent, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!AreUpdatesEnabled()) return;
    auto found = ms_mHandlers.find(hEvent);
    if (found == ms_mHandlers.end()) return;
    Events::EventData1 data;
    if (pkEventVariantMap) GetEventData(*pkEventVariantMap, data);
    for (const Entry& entry : found->second) {
        if (entry.m_kSendHandler) entry.m_kSendHandler(hEvent, &data, pkEventVariantMap);
    }
}

// Linux XP2 RVA 0x2723640
bool Dispatcher::AreUpdatesEnabled() {
    return ms_bEventStreamCacheUpdatesEnabled;
}

// XP2 pending 0x2723e40
void Dispatcher::Receive(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2723e40: push   r15
    0x2723e42: push   r14
    0x2723e44: push   r12
    0x2723e46: push   rbx
    0x2723e47: sub    rsp,0x28
    0x2723e4b: mov    r14,rdi
    0x2723e4e: lea    r12,[rip+0x14ddeab]        # 3c01d00 <GameCore::Cache::ms_mHandlers>
    0x2723e55: lea    r15,[rsp+0x8]
    0x2723e5a: mov    rdi,r15
    0x2723e5d: mov    rsi,r12
    0x2723e60: mov    rdx,r14
    0x2723e63: call   1f1ae60 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&)@plt>
    0x2723e68: lea    rbx,[rsp+0x18]
    0x2723e6d: mov    rdi,rbx
    0x2723e70: mov    rsi,r12
    0x2723e73: call   1f325c0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x2723e78: mov    rdi,r15
    0x2723e7b: mov    rsi,rbx
    0x2723e7e: call   1fac5f0 <bool eastl::operator!=<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false>(eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false> const&)@plt>
    0x2723e83: test   al,al
    0x2723e85: je     2723ede
    0x2723e87: lea    rdi,[rsp+0x8]
    0x2723e8c: call   1e4e7e0 <eastl::hashtable_iterator<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false, false>::operator*() const@plt>
    0x2723e91: mov    r15,rax
    0x2723e94: add    r15,0x8
    0x2723e98: mov    rdi,r15
    0x2723e9b: call   1fa8540 <eastl::vector<GameCore::Cache::Entry, eastl::allocator>::begin()@plt>
    0x2723ea0: mov    rbx,rax
    0x2723ea3: jmp    2723eb4
    0x2723ea5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2723eb0: add    rbx,0x30
    0x2723eb4: mov    rdi,r15
    0x2723eb7: call   1e3e620 <eastl::vector<GameCore::Cache::Entry, eastl::allocator>::end()@plt>
    0x2723ebc: cmp    rbx,rax
    0x2723ebf: je     2723ede
    0x2723ec1: lea    r12,[rbx+0x18]
    0x2723ec5: mov    rdi,r12
    0x2723ec8: call   1e4d090 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::empty() const@plt>
    0x2723ecd: test   al,al
    0x2723ecf: jne    2723eb0
    0x2723ed1: mov    rdi,r12
    0x2723ed4: mov    rsi,r14
    0x2723ed7: call   1f94590 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::operator()(GameCore::Events::CacheEventData const&) const@plt>
    0x2723edc: jmp    2723eb0
    0x2723ede: add    rsp,0x28
    0x2723ee2: pop    rbx
    0x2723ee3: pop    r12
    0x2723ee5: pop    r14
    0x2723ee7: pop    r15
    0x2723ee9: ret
    */
    xp2::unimplemented(0x2723e40);
}

// Linux XP2 RVA 0x2723ef0
bool Dispatcher::EnableUpdates(bool bState) {
    return std::exchange(ms_bEventStreamCacheUpdatesEnabled, bState);
}

static unsigned ms_uiMaxIdleReserveBytes = 32768;

// Linux XP2 RVA 0x2723f00
unsigned int Dispatcher::GetMaxIdleReserveBytes() {
    return ms_uiMaxIdleReserveBytes;
}

// Linux XP2 RVA 0x2723f10
void Dispatcher::SetMaxIdleReserveBytes(unsigned int bytes) {
    ms_uiMaxIdleReserveBytes = bytes;
}

// Linux XP2 RVA 0x2723f20
unsigned int Dispatcher::GetMaxIdleReserveEntries(unsigned int entrySize) {
    const unsigned bytes = GetMaxIdleReserveBytes();
    return entrySize && bytes ? bytes / entrySize : 0;
}

// XP2 pending 0x2723f40
void Dispatcher::LogStatus() {
    /* XP2 assembly
    0x2723f40: push   r14
    0x2723f42: push   rbx
    0x2723f43: push   rax
    0x2723f44: call   1e41530 <GameCore::Cache::Dispatcher::GetLogFile()@plt>
    0x2723f49: mov    rbx,rax
    0x2723f4c: test   rbx,rbx
    0x2723f4f: je     2723fb3
    0x2723f51: mov    rax,QWORD PTR [rbx]
    0x2723f54: mov    rdi,rbx
    0x2723f57: call   QWORD PTR [rax+0x38]
    0x2723f5a: test   al,al
    0x2723f5c: je     2723fb3
    0x2723f5e: mov    rax,QWORD PTR [rbx]
    0x2723f61: mov    r14,QWORD PTR [rax+0x10]
    0x2723f65: call   1e35440 <GameCore::Cache::Game::GetInstance()@plt>
    0x2723f6a: mov    rdi,rax
    0x2723f6d: call   1fb8fb0 <GameCore::Cache::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2723f72: mov    ecx,eax
    0x2723f74: lea    rsi,[rip+0x7e40c8]        # 2f08043 <typeinfo name for GameCore::Cache::Context::Instance+0x23>
    0x2723f7b: xor    eax,eax
    0x2723f7d: mov    rdi,rbx
    0x2723f80: mov    edx,ecx
    0x2723f82: call   r14
    0x2723f85: mov    rbx,QWORD PTR [rip+0x14ddda4]        # 3c01d30 <GameCore::Cache::ms_kComponentManagers+0x8>
    0x2723f8c: lea    r14,[rip+0x14ddd95]        # 3c01d28 <GameCore::Cache::ms_kComponentManagers>
    0x2723f93: cmp    rbx,r14
    0x2723f96: je     2723fb3
    0x2723f98: nop    DWORD PTR [rax+rax*1+0x0]
    0x2723fa0: mov    rdi,QWORD PTR [rbx+0x10]
    0x2723fa4: mov    rax,QWORD PTR [rdi]
    0x2723fa7: call   QWORD PTR [rax+0x10]
    0x2723faa: mov    rbx,QWORD PTR [rbx+0x8]
    0x2723fae: cmp    rbx,r14
    0x2723fb1: jne    2723fa0
    0x2723fb3: add    rsp,0x8
    0x2723fb7: pop    rbx
    0x2723fb8: pop    r14
    0x2723fba: ret
    */
    xp2::unimplemented(0x2723f40);
}

// XP2 pending 0x2723fc0
GameCore::Interfaces::ILogFile1 * Dispatcher::GetLogFile() {
    /* XP2 assembly
    0x2723fc0: push   rax
    0x2723fc1: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2723fc6: mov    rcx,QWORD PTR [rax]
    0x2723fc9: mov    rcx,QWORD PTR [rcx+0x48]
    0x2723fcd: mov    esi,0x81646182
    0x2723fd2: mov    rdi,rax
    0x2723fd5: pop    rax
    0x2723fd6: jmp    rcx
    */
    xp2::unimplemented(0x2723fc0);
}

// XP2 pending 0x2723fe0
void Dispatcher::DoProfile() {
    /* XP2 assembly
    0x2723fe0: jmp    1e3f9f0 <GameCore::Cache::Dispatcher::LogStatus()@plt>
    */
    xp2::unimplemented(0x2723fe0);
}

// XP2 pending 0x2723ff0
void Dispatcher::CachingEventPlaybackComplete() {
    /* XP2 assembly
    0x2723ff0: push   r14
    0x2723ff2: push   rbx
    0x2723ff3: push   rax
    0x2723ff4: mov    rbx,QWORD PTR [rip+0x14ddd35]        # 3c01d30 <GameCore::Cache::ms_kComponentManagers+0x8>
    0x2723ffb: lea    r14,[rip+0x14ddd26]        # 3c01d28 <GameCore::Cache::ms_kComponentManagers>
    0x2724002: cmp    rbx,r14
    0x2724005: je     2724023
    0x2724007: nop    WORD PTR [rax+rax*1+0x0]
    0x2724010: mov    rdi,QWORD PTR [rbx+0x10]
    0x2724014: mov    rax,QWORD PTR [rdi]
    0x2724017: call   QWORD PTR [rax+0x20]
    0x272401a: mov    rbx,QWORD PTR [rbx+0x8]
    0x272401e: cmp    rbx,r14
    0x2724021: jne    2724010
    0x2724023: add    rsp,0x8
    0x2724027: pop    rbx
    0x2724028: pop    r14
    0x272402a: ret
    */
    xp2::unimplemented(0x2723ff0);
}

} // namespace GameCore::Cache
