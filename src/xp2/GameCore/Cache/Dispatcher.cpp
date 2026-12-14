#include "xp2/GameCore/Cache/Dispatcher.hpp"

namespace xp2::GameCore::Cache {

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

// XP2 pending 0x2723400
void Dispatcher::Register(unsigned int hEvent, xp2::Type<"GameCore::Cache::Dispatcher::SendEventHandler"> kSendEventHandler, xp2::Type<"GameCore::Cache::Dispatcher::CacheEventHandler"> kCacheEventHandler) {
    /* XP2 assembly
    0x2723400: push   r15
    0x2723402: push   r14
    0x2723404: push   r13
    0x2723406: push   r12
    0x2723408: push   rbx
    0x2723409: sub    rsp,0xe0
    0x2723410: mov    r14,rdx
    0x2723413: mov    r15,rsi
    0x2723416: mov    DWORD PTR [rsp+0x4],edi
    0x272341a: lea    r13,[rip+0x14de8df]        # 3c01d00 <GameCore::Cache::ms_mHandlers>
    0x2723421: lea    r12,[rsp+0x38]
    0x2723426: lea    rdx,[rsp+0x4]
    0x272342b: mov    rdi,r12
    0x272342e: mov    rsi,r13
    0x2723431: call   1f1ae60 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&)@plt>
    0x2723436: lea    rbx,[rsp+0x8]
    0x272343b: mov    rdi,rbx
    0x272343e: mov    rsi,r13
    0x2723441: call   1f325c0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x2723446: mov    rdi,r12
    0x2723449: mov    rsi,rbx
    0x272344c: call   1fac5f0 <bool eastl::operator!=<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false>(eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false> const&)@plt>
    0x2723451: test   al,al
    0x2723453: je     2723480
    0x2723455: lea    rdi,[rsp+0x38]
    0x272345a: call   1e4e7e0 <eastl::hashtable_iterator<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false, false>::operator*() const@plt>
    0x272345f: lea    r13,[rax+0x8]
    0x2723463: lea    r12,[rsp+0xc8]
    0x272346b: mov    rdi,r12
    0x272346e: mov    rsi,r15
    0x2723471: call   1e823e0 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void> const&)@plt>
    0x2723476: lea    r15,[rsp+0xb0]
    0x272347e: jmp    27234f2
    0x2723480: lea    rbx,[rsp+0x48]
    0x2723485: mov    rdi,rbx
    0x2723488: call   1fa6ce0 <eastl::vector<GameCore::Cache::Entry, eastl::allocator>::vector()@plt>
    0x272348d: lea    rdi,[rsp+0x8]
    0x2723492: lea    rsi,[rsp+0x4]
    0x2723497: mov    rdx,rbx
    0x272349a: call   1ef2ef0 <eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >::pair(unsigned int const&, eastl::vector<GameCore::Cache::Entry, eastl::allocator> const&)@plt>
    0x272349f: lea    rsi,[rip+0x14de85a]        # 3c01d00 <GameCore::Cache::ms_mHandlers>
    0x27234a6: lea    rdi,[rsp+0x68]
    0x27234ab: lea    rdx,[rsp+0x8]
    0x27234b0: call   1f19da0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::insert(eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> > const&)@plt>
    0x27234b5: lea    rdi,[rsp+0x8]
    0x27234ba: call   1e9eb20 <eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >::~pair()@plt>
    0x27234bf: lea    rdi,[rsp+0x48]
    0x27234c4: call   1f66360 <eastl::vector<GameCore::Cache::Entry, eastl::allocator>::~vector()@plt>
    0x27234c9: lea    rdi,[rsp+0x68]
    0x27234ce: call   1eea950 <eastl::hashtable_iterator<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false, false>::operator->() const@plt>
    0x27234d3: lea    r13,[rax+0x8]
    0x27234d7: lea    r12,[rsp+0x98]
    0x27234df: mov    rdi,r12
    0x27234e2: mov    rsi,r15
    0x27234e5: call   1e823e0 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void> const&)@plt>
    0x27234ea: lea    r15,[rsp+0x80]
    0x27234f2: mov    rdi,r15
    0x27234f5: mov    rsi,r14
    0x27234f8: call   1f9ae60 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void> const&)@plt>
    0x27234fd: lea    rbx,[rsp+0x8]
    0x2723502: mov    rdi,rbx
    0x2723505: mov    rsi,r12
    0x2723508: mov    rdx,r15
    0x272350b: call   1f4c900 <GameCore::Cache::Entry::Entry(fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2723510: mov    rdi,r13
    0x2723513: mov    rsi,rbx
    0x2723516: call   1e25100 <eastl::vector<GameCore::Cache::Entry, eastl::allocator>::push_back(GameCore::Cache::Entry&&)@plt>
    0x272351b: add    rsp,0xe0
    0x2723522: pop    rbx
    0x2723523: pop    r12
    0x2723525: pop    r13
    0x2723527: pop    r14
    0x2723529: pop    r15
    0x272352b: ret
    0x272352c: mov    rbx,rax
    0x272352f: lea    rdi,[rsp+0x8]
    0x2723534: call   1e9eb20 <eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >::~pair()@plt>
    0x2723539: jmp    272353e
    0x272353b: mov    rbx,rax
    0x272353e: lea    rdi,[rsp+0x48]
    0x2723543: call   1f66360 <eastl::vector<GameCore::Cache::Entry, eastl::allocator>::~vector()@plt>
    0x2723548: mov    rdi,rbx
    0x272354b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2723400);
}

// XP2 pending 0x2723550
void Dispatcher::Send(unsigned int hEvent, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap) {
    /* XP2 assembly
    0x2723550: push   r15
    0x2723552: push   r14
    0x2723554: push   r12
    0x2723556: push   rbx
    0x2723557: sub    rsp,0x88
    0x272355e: mov    r14,rsi
    0x2723561: mov    DWORD PTR [rsp+0x4],edi
    0x2723565: call   1e47f00 <GameCore::Cache::Dispatcher::AreUpdatesEnabled()@plt>
    0x272356a: test   al,al
    0x272356c: je     272362f
    0x2723572: lea    r12,[rip+0x14de787]        # 3c01d00 <GameCore::Cache::ms_mHandlers>
    0x2723579: lea    r15,[rsp+0x8]
    0x272357e: lea    rdx,[rsp+0x4]
    0x2723583: mov    rdi,r15
    0x2723586: mov    rsi,r12
    0x2723589: call   1f1ae60 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&)@plt>
    0x272358e: lea    rbx,[rsp+0x18]
    0x2723593: mov    rdi,rbx
    0x2723596: mov    rsi,r12
    0x2723599: call   1f325c0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x272359e: mov    rdi,r15
    0x27235a1: mov    rsi,rbx
    0x27235a4: call   1fac5f0 <bool eastl::operator!=<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false>(eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false> const&)@plt>
    0x27235a9: test   al,al
    0x27235ab: je     272362f
    0x27235b1: lea    rdi,[rsp+0x18]
    0x27235b6: call   1e7be60 <GameCore::Events::EventData1::EventData1()@plt>
    0x27235bb: test   r14,r14
    0x27235be: je     27235cd
    0x27235c0: lea    rsi,[rsp+0x18]
    0x27235c5: mov    rdi,r14
    0x27235c8: call   2723650 <GameCore::Cache::GetEventData(Data::TypedVariantMap const&, GameCore::Events::EventData1&)>
    0x27235cd: lea    rdi,[rsp+0x8]
    0x27235d2: call   1e4e7e0 <eastl::hashtable_iterator<eastl::pair<unsigned int const, eastl::vector<GameCore::Cache::Entry, eastl::allocator> >, false, false>::operator*() const@plt>
    0x27235d7: mov    r15,rax
    0x27235da: add    r15,0x8
    0x27235de: mov    rdi,r15
    0x27235e1: call   1fa8540 <eastl::vector<GameCore::Cache::Entry, eastl::allocator>::begin()@plt>
    0x27235e6: mov    rbx,rax
    0x27235e9: mov    rdi,r15
    0x27235ec: call   1e3e620 <eastl::vector<GameCore::Cache::Entry, eastl::allocator>::end()@plt>
    0x27235f1: cmp    rbx,rax
    0x27235f4: je     272362f
    0x27235f6: lea    r12,[rsp+0x18]
    0x27235fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2723600: mov    rdi,rbx
    0x2723603: call   1f16140 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::empty() const@plt>
    0x2723608: test   al,al
    0x272360a: jne    272361e
    0x272360c: mov    esi,DWORD PTR [rsp+0x4]
    0x2723610: mov    rdi,rbx
    0x2723613: mov    rdx,r12
    0x2723616: mov    rcx,r14
    0x2723619: call   1f435f0 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::operator()(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*) const@plt>
    0x272361e: add    rbx,0x30
    0x2723622: mov    rdi,r15
    0x2723625: call   1e3e620 <eastl::vector<GameCore::Cache::Entry, eastl::allocator>::end()@plt>
    0x272362a: cmp    rbx,rax
    0x272362d: jne    2723600
    0x272362f: add    rsp,0x88
    0x2723636: pop    rbx
    0x2723637: pop    r12
    0x2723639: pop    r14
    0x272363b: pop    r15
    0x272363d: ret
    */
    xp2::unimplemented(0x2723550);
}

// XP2 pending 0x2723640
bool Dispatcher::AreUpdatesEnabled() {
    /* XP2 assembly
    0x2723640: mov    al,BYTE PTR [rip+0x14dc6a2]        # 3bffce8 <GameCore::Cache::ms_bEventStreamCacheUpdatesEnabled>
    0x2723646: ret
    */
    xp2::unimplemented(0x2723640);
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

// XP2 pending 0x2723ef0
bool Dispatcher::EnableUpdates(bool bState) {
    /* XP2 assembly
    0x2723ef0: mov    al,BYTE PTR [rip+0x14dbdf2]        # 3bffce8 <GameCore::Cache::ms_bEventStreamCacheUpdatesEnabled>
    0x2723ef6: mov    BYTE PTR [rip+0x14dbdeb],dil        # 3bffce8 <GameCore::Cache::ms_bEventStreamCacheUpdatesEnabled>
    0x2723efd: ret
    */
    xp2::unimplemented(0x2723ef0);
}

// XP2 pending 0x2723f00
unsigned int Dispatcher::GetMaxIdleReserveBytes() {
    /* XP2 assembly
    0x2723f00: mov    eax,DWORD PTR [rip+0x14dbde6]        # 3bffcec <GameCore::Cache::ms_uiMaxIdleReserveBytes>
    0x2723f06: ret
    */
    xp2::unimplemented(0x2723f00);
}

// XP2 pending 0x2723f10
void Dispatcher::SetMaxIdleReserveBytes(unsigned int uiSizeBytes) {
    /* XP2 assembly
    0x2723f10: mov    DWORD PTR [rip+0x14dbdd6],edi        # 3bffcec <GameCore::Cache::ms_uiMaxIdleReserveBytes>
    0x2723f16: ret
    */
    xp2::unimplemented(0x2723f10);
}

// XP2 pending 0x2723f20
unsigned int Dispatcher::GetMaxIdleReserveEntries(unsigned int uiEntrySize) {
    /* XP2 assembly
    0x2723f20: push   rbx
    0x2723f21: mov    ebx,edi
    0x2723f23: call   1f96cc0 <GameCore::Cache::Dispatcher::GetMaxIdleReserveBytes()@plt>
    0x2723f28: mov    ecx,eax
    0x2723f2a: xor    eax,eax
    0x2723f2c: test   ebx,ebx
    0x2723f2e: je     2723f3a
    0x2723f30: test   ecx,ecx
    0x2723f32: je     2723f3a
    0x2723f34: xor    edx,edx
    0x2723f36: mov    eax,ecx
    0x2723f38: div    ebx
    0x2723f3a: pop    rbx
    0x2723f3b: ret
    */
    xp2::unimplemented(0x2723f20);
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

} // namespace xp2::GameCore::Cache
