#include "xp2/GameCore/Cache/EventStreamPolicy.hpp"

namespace xp2::GameCore::Cache {

// XP2 pending 0x2706ed0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>">) {
    /* XP2 assembly
    0x2706ed0: push   rbp
    0x2706ed1: push   rbx
    0x2706ed2: push   rax
    0x2706ed3: mov    ebp,esi
    0x2706ed5: mov    rbx,rdi
    0x2706ed8: call   1f0a6e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::is_element_valid(unsigned int) const@plt>
    0x2706edd: test   al,al
    0x2706edf: je     2706ef7
    0x2706ee1: mov    rdi,rbx
    0x2706ee4: mov    esi,ebp
    0x2706ee6: call   1f506a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::Free(unsigned int)@plt>
    0x2706eeb: mov    rdi,rbx
    0x2706eee: call   1dffbe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::size() const@plt>
    0x2706ef3: test   eax,eax
    0x2706ef5: je     2706efe
    0x2706ef7: add    rsp,0x8
    0x2706efb: pop    rbx
    0x2706efc: pop    rbp
    0x2706efd: ret
    0x2706efe: mov    rdi,rbx
    0x2706f01: call   1f708b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::entry_size() const@plt>
    0x2706f06: mov    edi,eax
    0x2706f08: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x2706f0d: mov    rdi,rbx
    0x2706f10: mov    esi,eax
    0x2706f12: add    rsp,0x8
    0x2706f16: pop    rbx
    0x2706f17: pop    rbp
    0x2706f18: jmp    1f67210 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2706ed0);
}

// XP2 pending 0x270c6a0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>">) {
    /* XP2 assembly
    0x270c6a0: push   rbp
    0x270c6a1: push   rbx
    0x270c6a2: push   rax
    0x270c6a3: mov    ebp,esi
    0x270c6a5: mov    rbx,rdi
    0x270c6a8: call   1f57fa0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::is_element_valid(unsigned int) const@plt>
    0x270c6ad: test   al,al
    0x270c6af: je     270c6c7
    0x270c6b1: mov    rdi,rbx
    0x270c6b4: mov    esi,ebp
    0x270c6b6: call   1e93a30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::Free(unsigned int)@plt>
    0x270c6bb: mov    rdi,rbx
    0x270c6be: call   1fb7fe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::size() const@plt>
    0x270c6c3: test   eax,eax
    0x270c6c5: je     270c6ce
    0x270c6c7: add    rsp,0x8
    0x270c6cb: pop    rbx
    0x270c6cc: pop    rbp
    0x270c6cd: ret
    0x270c6ce: mov    rdi,rbx
    0x270c6d1: call   1f65590 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::entry_size() const@plt>
    0x270c6d6: mov    edi,eax
    0x270c6d8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x270c6dd: mov    rdi,rbx
    0x270c6e0: mov    esi,eax
    0x270c6e2: add    rsp,0x8
    0x270c6e6: pop    rbx
    0x270c6e7: pop    rbp
    0x270c6e8: jmp    1e50f00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x270c6a0);
}

// XP2 pending 0x270ee60
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>">) {
    /* XP2 assembly
    0x270ee60: push   rbp
    0x270ee61: push   rbx
    0x270ee62: push   rax
    0x270ee63: mov    ebp,esi
    0x270ee65: mov    rbx,rdi
    0x270ee68: call   1eb9cc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::is_element_valid(unsigned int) const@plt>
    0x270ee6d: test   al,al
    0x270ee6f: je     270ee87
    0x270ee71: mov    rdi,rbx
    0x270ee74: mov    esi,ebp
    0x270ee76: call   1f2cf50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::Free(unsigned int)@plt>
    0x270ee7b: mov    rdi,rbx
    0x270ee7e: call   1edab30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::size() const@plt>
    0x270ee83: test   eax,eax
    0x270ee85: je     270ee8e
    0x270ee87: add    rsp,0x8
    0x270ee8b: pop    rbx
    0x270ee8c: pop    rbp
    0x270ee8d: ret
    0x270ee8e: mov    rdi,rbx
    0x270ee91: call   1e55af0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::entry_size() const@plt>
    0x270ee96: mov    edi,eax
    0x270ee98: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x270ee9d: mov    rdi,rbx
    0x270eea0: mov    esi,eax
    0x270eea2: add    rsp,0x8
    0x270eea6: pop    rbx
    0x270eea7: pop    rbp
    0x270eea8: jmp    1f47010 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x270ee60);
}

// XP2 pending 0x2710c90
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>">) {
    /* XP2 assembly
    0x2710c90: push   rbp
    0x2710c91: push   rbx
    0x2710c92: push   rax
    0x2710c93: mov    ebp,esi
    0x2710c95: mov    rbx,rdi
    0x2710c98: call   1e8bb60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::is_element_valid(unsigned int) const@plt>
    0x2710c9d: test   al,al
    0x2710c9f: je     2710cb7
    0x2710ca1: mov    rdi,rbx
    0x2710ca4: mov    esi,ebp
    0x2710ca6: call   1efd130 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::Free(unsigned int)@plt>
    0x2710cab: mov    rdi,rbx
    0x2710cae: call   1f76b10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::size() const@plt>
    0x2710cb3: test   eax,eax
    0x2710cb5: je     2710cbe
    0x2710cb7: add    rsp,0x8
    0x2710cbb: pop    rbx
    0x2710cbc: pop    rbp
    0x2710cbd: ret
    0x2710cbe: mov    rdi,rbx
    0x2710cc1: call   1f76730 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::entry_size() const@plt>
    0x2710cc6: mov    edi,eax
    0x2710cc8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x2710ccd: mov    rdi,rbx
    0x2710cd0: mov    esi,eax
    0x2710cd2: add    rsp,0x8
    0x2710cd6: pop    rbx
    0x2710cd7: pop    rbp
    0x2710cd8: jmp    1fadc00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2710c90);
}

// XP2 pending 0x2717980
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>">) {
    /* XP2 assembly
    0x2717980: push   rbp
    0x2717981: push   rbx
    0x2717982: push   rax
    0x2717983: mov    ebp,esi
    0x2717985: mov    rbx,rdi
    0x2717988: call   1f02390 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::is_element_valid(unsigned int) const@plt>
    0x271798d: test   al,al
    0x271798f: je     27179a7
    0x2717991: mov    rdi,rbx
    0x2717994: mov    esi,ebp
    0x2717996: call   1e8a740 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::Free(unsigned int)@plt>
    0x271799b: mov    rdi,rbx
    0x271799e: call   1ee5fe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::size() const@plt>
    0x27179a3: test   eax,eax
    0x27179a5: je     27179ae
    0x27179a7: add    rsp,0x8
    0x27179ab: pop    rbx
    0x27179ac: pop    rbp
    0x27179ad: ret
    0x27179ae: mov    rdi,rbx
    0x27179b1: call   1ec3760 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::entry_size() const@plt>
    0x27179b6: mov    edi,eax
    0x27179b8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27179bd: mov    rdi,rbx
    0x27179c0: mov    esi,eax
    0x27179c2: add    rsp,0x8
    0x27179c6: pop    rbx
    0x27179c7: pop    rbp
    0x27179c8: jmp    1e12060 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2717980);
}

// XP2 pending 0x27265c0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>">) {
    /* XP2 assembly
    0x27265c0: push   rbp
    0x27265c1: push   rbx
    0x27265c2: push   rax
    0x27265c3: mov    ebp,esi
    0x27265c5: mov    rbx,rdi
    0x27265c8: call   1f17270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::is_element_valid(unsigned int) const@plt>
    0x27265cd: test   al,al
    0x27265cf: je     27265e7
    0x27265d1: mov    rdi,rbx
    0x27265d4: mov    esi,ebp
    0x27265d6: call   1ecc1d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::Free(unsigned int)@plt>
    0x27265db: mov    rdi,rbx
    0x27265de: call   1e6db80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::size() const@plt>
    0x27265e3: test   eax,eax
    0x27265e5: je     27265ee
    0x27265e7: add    rsp,0x8
    0x27265eb: pop    rbx
    0x27265ec: pop    rbp
    0x27265ed: ret
    0x27265ee: mov    rdi,rbx
    0x27265f1: call   1f151e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::entry_size() const@plt>
    0x27265f6: mov    edi,eax
    0x27265f8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27265fd: mov    rdi,rbx
    0x2726600: mov    esi,eax
    0x2726602: add    rsp,0x8
    0x2726606: pop    rbx
    0x2726607: pop    rbp
    0x2726608: jmp    1e4cac0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27265c0);
}

// XP2 pending 0x27292b0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>">) {
    /* XP2 assembly
    0x27292b0: push   rbp
    0x27292b1: push   rbx
    0x27292b2: push   rax
    0x27292b3: mov    ebp,esi
    0x27292b5: mov    rbx,rdi
    0x27292b8: call   1e03bf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::is_element_valid(unsigned int) const@plt>
    0x27292bd: test   al,al
    0x27292bf: je     27292d7
    0x27292c1: mov    rdi,rbx
    0x27292c4: mov    esi,ebp
    0x27292c6: call   1e7ae40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::Free(unsigned int)@plt>
    0x27292cb: mov    rdi,rbx
    0x27292ce: call   1efea80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::size() const@plt>
    0x27292d3: test   eax,eax
    0x27292d5: je     27292de
    0x27292d7: add    rsp,0x8
    0x27292db: pop    rbx
    0x27292dc: pop    rbp
    0x27292dd: ret
    0x27292de: mov    rdi,rbx
    0x27292e1: call   1ec5fc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::entry_size() const@plt>
    0x27292e6: mov    edi,eax
    0x27292e8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27292ed: mov    rdi,rbx
    0x27292f0: mov    esi,eax
    0x27292f2: add    rsp,0x8
    0x27292f6: pop    rbx
    0x27292f7: pop    rbp
    0x27292f8: jmp    1e374a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27292b0);
}

// XP2 pending 0x2729300
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>">) {
    /* XP2 assembly
    0x2729300: push   rbp
    0x2729301: push   rbx
    0x2729302: push   rax
    0x2729303: mov    ebp,esi
    0x2729305: mov    rbx,rdi
    0x2729308: call   1e88610 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::is_element_valid(unsigned int) const@plt>
    0x272930d: test   al,al
    0x272930f: je     2729327
    0x2729311: mov    rdi,rbx
    0x2729314: mov    esi,ebp
    0x2729316: call   1f49160 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::Free(unsigned int)@plt>
    0x272931b: mov    rdi,rbx
    0x272931e: call   1e85470 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::size() const@plt>
    0x2729323: test   eax,eax
    0x2729325: je     272932e
    0x2729327: add    rsp,0x8
    0x272932b: pop    rbx
    0x272932c: pop    rbp
    0x272932d: ret
    0x272932e: mov    rdi,rbx
    0x2729331: call   1f3fdb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::entry_size() const@plt>
    0x2729336: mov    edi,eax
    0x2729338: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x272933d: mov    rdi,rbx
    0x2729340: mov    esi,eax
    0x2729342: add    rsp,0x8
    0x2729346: pop    rbx
    0x2729347: pop    rbp
    0x2729348: jmp    1e28620 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2729300);
}

// XP2 pending 0x273e4a0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>">) {
    /* XP2 assembly
    0x273e4a0: push   rbp
    0x273e4a1: push   rbx
    0x273e4a2: push   rax
    0x273e4a3: mov    ebp,esi
    0x273e4a5: mov    rbx,rdi
    0x273e4a8: call   1ea0730 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::is_element_valid(unsigned int) const@plt>
    0x273e4ad: test   al,al
    0x273e4af: je     273e4c7
    0x273e4b1: mov    rdi,rbx
    0x273e4b4: mov    esi,ebp
    0x273e4b6: call   1fa11f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::Free(unsigned int)@plt>
    0x273e4bb: mov    rdi,rbx
    0x273e4be: call   1f2a2a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::size() const@plt>
    0x273e4c3: test   eax,eax
    0x273e4c5: je     273e4ce
    0x273e4c7: add    rsp,0x8
    0x273e4cb: pop    rbx
    0x273e4cc: pop    rbp
    0x273e4cd: ret
    0x273e4ce: mov    rdi,rbx
    0x273e4d1: call   1ef1c40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::entry_size() const@plt>
    0x273e4d6: mov    edi,eax
    0x273e4d8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x273e4dd: mov    rdi,rbx
    0x273e4e0: mov    esi,eax
    0x273e4e2: add    rsp,0x8
    0x273e4e6: pop    rbx
    0x273e4e7: pop    rbp
    0x273e4e8: jmp    1f09ac0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x273e4a0);
}

// XP2 pending 0x273e4f0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>">) {
    /* XP2 assembly
    0x273e4f0: push   rbp
    0x273e4f1: push   rbx
    0x273e4f2: push   rax
    0x273e4f3: mov    ebp,esi
    0x273e4f5: mov    rbx,rdi
    0x273e4f8: call   1e287f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::is_element_valid(unsigned int) const@plt>
    0x273e4fd: test   al,al
    0x273e4ff: je     273e517
    0x273e501: mov    rdi,rbx
    0x273e504: mov    esi,ebp
    0x273e506: call   1e26760 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::Free(unsigned int)@plt>
    0x273e50b: mov    rdi,rbx
    0x273e50e: call   1f7cbf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::size() const@plt>
    0x273e513: test   eax,eax
    0x273e515: je     273e51e
    0x273e517: add    rsp,0x8
    0x273e51b: pop    rbx
    0x273e51c: pop    rbp
    0x273e51d: ret
    0x273e51e: mov    rdi,rbx
    0x273e521: call   1ecdb70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::entry_size() const@plt>
    0x273e526: mov    edi,eax
    0x273e528: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x273e52d: mov    rdi,rbx
    0x273e530: mov    esi,eax
    0x273e532: add    rsp,0x8
    0x273e536: pop    rbx
    0x273e537: pop    rbp
    0x273e538: jmp    1eae240 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x273e4f0);
}

// XP2 pending 0x273e540
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>">) {
    /* XP2 assembly
    0x273e540: push   rbp
    0x273e541: push   rbx
    0x273e542: push   rax
    0x273e543: mov    ebp,esi
    0x273e545: mov    rbx,rdi
    0x273e548: call   1ecf230 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::is_element_valid(unsigned int) const@plt>
    0x273e54d: test   al,al
    0x273e54f: je     273e567
    0x273e551: mov    rdi,rbx
    0x273e554: mov    esi,ebp
    0x273e556: call   1ee3400 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::Free(unsigned int)@plt>
    0x273e55b: mov    rdi,rbx
    0x273e55e: call   1e1ba40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::size() const@plt>
    0x273e563: test   eax,eax
    0x273e565: je     273e56e
    0x273e567: add    rsp,0x8
    0x273e56b: pop    rbx
    0x273e56c: pop    rbp
    0x273e56d: ret
    0x273e56e: mov    rdi,rbx
    0x273e571: call   1f2c920 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::entry_size() const@plt>
    0x273e576: mov    edi,eax
    0x273e578: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x273e57d: mov    rdi,rbx
    0x273e580: mov    esi,eax
    0x273e582: add    rsp,0x8
    0x273e586: pop    rbx
    0x273e587: pop    rbp
    0x273e588: jmp    1f09970 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x273e540);
}

// XP2 pending 0x273e590
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>">) {
    /* XP2 assembly
    0x273e590: push   rbp
    0x273e591: push   rbx
    0x273e592: push   rax
    0x273e593: mov    ebp,esi
    0x273e595: mov    rbx,rdi
    0x273e598: call   1f05650 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::is_element_valid(unsigned int) const@plt>
    0x273e59d: test   al,al
    0x273e59f: je     273e5b7
    0x273e5a1: mov    rdi,rbx
    0x273e5a4: mov    esi,ebp
    0x273e5a6: call   1f09900 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::Free(unsigned int)@plt>
    0x273e5ab: mov    rdi,rbx
    0x273e5ae: call   1e94d00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::size() const@plt>
    0x273e5b3: test   eax,eax
    0x273e5b5: je     273e5be
    0x273e5b7: add    rsp,0x8
    0x273e5bb: pop    rbx
    0x273e5bc: pop    rbp
    0x273e5bd: ret
    0x273e5be: mov    rdi,rbx
    0x273e5c1: call   1f9b2a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::entry_size() const@plt>
    0x273e5c6: mov    edi,eax
    0x273e5c8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x273e5cd: mov    rdi,rbx
    0x273e5d0: mov    esi,eax
    0x273e5d2: add    rsp,0x8
    0x273e5d6: pop    rbx
    0x273e5d7: pop    rbp
    0x273e5d8: jmp    1e446f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x273e590);
}

// XP2 pending 0x273e5e0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>">) {
    /* XP2 assembly
    0x273e5e0: push   rbp
    0x273e5e1: push   rbx
    0x273e5e2: push   rax
    0x273e5e3: mov    ebp,esi
    0x273e5e5: mov    rbx,rdi
    0x273e5e8: call   1e41880 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::is_element_valid(unsigned int) const@plt>
    0x273e5ed: test   al,al
    0x273e5ef: je     273e607
    0x273e5f1: mov    rdi,rbx
    0x273e5f4: mov    esi,ebp
    0x273e5f6: call   1e80bc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::Free(unsigned int)@plt>
    0x273e5fb: mov    rdi,rbx
    0x273e5fe: call   1f892b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::size() const@plt>
    0x273e603: test   eax,eax
    0x273e605: je     273e60e
    0x273e607: add    rsp,0x8
    0x273e60b: pop    rbx
    0x273e60c: pop    rbp
    0x273e60d: ret
    0x273e60e: mov    rdi,rbx
    0x273e611: call   1f237b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::entry_size() const@plt>
    0x273e616: mov    edi,eax
    0x273e618: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x273e61d: mov    rdi,rbx
    0x273e620: mov    esi,eax
    0x273e622: add    rsp,0x8
    0x273e626: pop    rbx
    0x273e627: pop    rbp
    0x273e628: jmp    1e8ae60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x273e5e0);
}

// XP2 pending 0x273e630
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>">) {
    /* XP2 assembly
    0x273e630: push   rbp
    0x273e631: push   rbx
    0x273e632: push   rax
    0x273e633: mov    ebp,esi
    0x273e635: mov    rbx,rdi
    0x273e638: call   1f72670 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::is_element_valid(unsigned int) const@plt>
    0x273e63d: test   al,al
    0x273e63f: je     273e657
    0x273e641: mov    rdi,rbx
    0x273e644: mov    esi,ebp
    0x273e646: call   1e6e560 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::Free(unsigned int)@plt>
    0x273e64b: mov    rdi,rbx
    0x273e64e: call   1f0df90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::size() const@plt>
    0x273e653: test   eax,eax
    0x273e655: je     273e65e
    0x273e657: add    rsp,0x8
    0x273e65b: pop    rbx
    0x273e65c: pop    rbp
    0x273e65d: ret
    0x273e65e: mov    rdi,rbx
    0x273e661: call   1e5af10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::entry_size() const@plt>
    0x273e666: mov    edi,eax
    0x273e668: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x273e66d: mov    rdi,rbx
    0x273e670: mov    esi,eax
    0x273e672: add    rsp,0x8
    0x273e676: pop    rbx
    0x273e677: pop    rbp
    0x273e678: jmp    1e8e540 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x273e630);
}

// XP2 pending 0x2748d40
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>">) {
    /* XP2 assembly
    0x2748d40: push   rbp
    0x2748d41: push   rbx
    0x2748d42: push   rax
    0x2748d43: mov    ebp,esi
    0x2748d45: mov    rbx,rdi
    0x2748d48: call   1f7b4e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::is_element_valid(unsigned int) const@plt>
    0x2748d4d: test   al,al
    0x2748d4f: je     2748d67
    0x2748d51: mov    rdi,rbx
    0x2748d54: mov    esi,ebp
    0x2748d56: call   1f8d370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::Free(unsigned int)@plt>
    0x2748d5b: mov    rdi,rbx
    0x2748d5e: call   1dffd90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::size() const@plt>
    0x2748d63: test   eax,eax
    0x2748d65: je     2748d6e
    0x2748d67: add    rsp,0x8
    0x2748d6b: pop    rbx
    0x2748d6c: pop    rbp
    0x2748d6d: ret
    0x2748d6e: mov    rdi,rbx
    0x2748d71: call   1e97bd0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::entry_size() const@plt>
    0x2748d76: mov    edi,eax
    0x2748d78: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x2748d7d: mov    rdi,rbx
    0x2748d80: mov    esi,eax
    0x2748d82: add    rsp,0x8
    0x2748d86: pop    rbx
    0x2748d87: pop    rbp
    0x2748d88: jmp    1f161d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2748d40);
}

// XP2 pending 0x274d830
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>">) {
    /* XP2 assembly
    0x274d830: push   rbp
    0x274d831: push   rbx
    0x274d832: push   rax
    0x274d833: mov    ebp,esi
    0x274d835: mov    rbx,rdi
    0x274d838: call   1e3cba0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::is_element_valid(unsigned int) const@plt>
    0x274d83d: test   al,al
    0x274d83f: je     274d857
    0x274d841: mov    rdi,rbx
    0x274d844: mov    esi,ebp
    0x274d846: call   1eb13f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::Free(unsigned int)@plt>
    0x274d84b: mov    rdi,rbx
    0x274d84e: call   1f3f490 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::size() const@plt>
    0x274d853: test   eax,eax
    0x274d855: je     274d85e
    0x274d857: add    rsp,0x8
    0x274d85b: pop    rbx
    0x274d85c: pop    rbp
    0x274d85d: ret
    0x274d85e: mov    rdi,rbx
    0x274d861: call   1e778b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::entry_size() const@plt>
    0x274d866: mov    edi,eax
    0x274d868: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x274d86d: mov    rdi,rbx
    0x274d870: mov    esi,eax
    0x274d872: add    rsp,0x8
    0x274d876: pop    rbx
    0x274d877: pop    rbp
    0x274d878: jmp    1f1e330 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x274d830);
}

// XP2 pending 0x274f700
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>">) {
    /* XP2 assembly
    0x274f700: push   rbp
    0x274f701: push   rbx
    0x274f702: push   rax
    0x274f703: mov    ebp,esi
    0x274f705: mov    rbx,rdi
    0x274f708: call   1eee7c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::is_element_valid(unsigned int) const@plt>
    0x274f70d: test   al,al
    0x274f70f: je     274f727
    0x274f711: mov    rdi,rbx
    0x274f714: mov    esi,ebp
    0x274f716: call   1ef1a70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::Free(unsigned int)@plt>
    0x274f71b: mov    rdi,rbx
    0x274f71e: call   1ee0d20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::size() const@plt>
    0x274f723: test   eax,eax
    0x274f725: je     274f72e
    0x274f727: add    rsp,0x8
    0x274f72b: pop    rbx
    0x274f72c: pop    rbp
    0x274f72d: ret
    0x274f72e: mov    rdi,rbx
    0x274f731: call   1f92120 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::entry_size() const@plt>
    0x274f736: mov    edi,eax
    0x274f738: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x274f73d: mov    rdi,rbx
    0x274f740: mov    esi,eax
    0x274f742: add    rsp,0x8
    0x274f746: pop    rbx
    0x274f747: pop    rbp
    0x274f748: jmp    1ee22c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x274f700);
}

// XP2 pending 0x274f750
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>">) {
    /* XP2 assembly
    0x274f750: push   rbp
    0x274f751: push   rbx
    0x274f752: push   rax
    0x274f753: mov    ebp,esi
    0x274f755: mov    rbx,rdi
    0x274f758: call   1f312f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::is_element_valid(unsigned int) const@plt>
    0x274f75d: test   al,al
    0x274f75f: je     274f777
    0x274f761: mov    rdi,rbx
    0x274f764: mov    esi,ebp
    0x274f766: call   1ee73f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::Free(unsigned int)@plt>
    0x274f76b: mov    rdi,rbx
    0x274f76e: call   1e002b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::size() const@plt>
    0x274f773: test   eax,eax
    0x274f775: je     274f77e
    0x274f777: add    rsp,0x8
    0x274f77b: pop    rbx
    0x274f77c: pop    rbp
    0x274f77d: ret
    0x274f77e: mov    rdi,rbx
    0x274f781: call   1ebb090 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::entry_size() const@plt>
    0x274f786: mov    edi,eax
    0x274f788: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x274f78d: mov    rdi,rbx
    0x274f790: mov    esi,eax
    0x274f792: add    rsp,0x8
    0x274f796: pop    rbx
    0x274f797: pop    rbp
    0x274f798: jmp    1f07900 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x274f750);
}

// XP2 pending 0x2753660
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>">) {
    /* XP2 assembly
    0x2753660: push   rbp
    0x2753661: push   rbx
    0x2753662: push   rax
    0x2753663: mov    ebp,esi
    0x2753665: mov    rbx,rdi
    0x2753668: call   1fb62e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::is_element_valid(unsigned int) const@plt>
    0x275366d: test   al,al
    0x275366f: je     2753687
    0x2753671: mov    rdi,rbx
    0x2753674: mov    esi,ebp
    0x2753676: call   1f5e870 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::Free(unsigned int)@plt>
    0x275367b: mov    rdi,rbx
    0x275367e: call   1e4dbf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::size() const@plt>
    0x2753683: test   eax,eax
    0x2753685: je     275368e
    0x2753687: add    rsp,0x8
    0x275368b: pop    rbx
    0x275368c: pop    rbp
    0x275368d: ret
    0x275368e: mov    rdi,rbx
    0x2753691: call   1eb8940 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::entry_size() const@plt>
    0x2753696: mov    edi,eax
    0x2753698: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x275369d: mov    rdi,rbx
    0x27536a0: mov    esi,eax
    0x27536a2: add    rsp,0x8
    0x27536a6: pop    rbx
    0x27536a7: pop    rbp
    0x27536a8: jmp    1f1a930 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2753660);
}

// XP2 pending 0x27536b0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>">) {
    /* XP2 assembly
    0x27536b0: push   rbp
    0x27536b1: push   rbx
    0x27536b2: push   rax
    0x27536b3: mov    ebp,esi
    0x27536b5: mov    rbx,rdi
    0x27536b8: call   1ef22d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::is_element_valid(unsigned int) const@plt>
    0x27536bd: test   al,al
    0x27536bf: je     27536d7
    0x27536c1: mov    rdi,rbx
    0x27536c4: mov    esi,ebp
    0x27536c6: call   1ec75b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::Free(unsigned int)@plt>
    0x27536cb: mov    rdi,rbx
    0x27536ce: call   1eb1300 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::size() const@plt>
    0x27536d3: test   eax,eax
    0x27536d5: je     27536de
    0x27536d7: add    rsp,0x8
    0x27536db: pop    rbx
    0x27536dc: pop    rbp
    0x27536dd: ret
    0x27536de: mov    rdi,rbx
    0x27536e1: call   1f13430 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::entry_size() const@plt>
    0x27536e6: mov    edi,eax
    0x27536e8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27536ed: mov    rdi,rbx
    0x27536f0: mov    esi,eax
    0x27536f2: add    rsp,0x8
    0x27536f6: pop    rbx
    0x27536f7: pop    rbp
    0x27536f8: jmp    1ec2030 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27536b0);
}

// XP2 pending 0x2759590
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>">) {
    /* XP2 assembly
    0x2759590: push   rbp
    0x2759591: push   rbx
    0x2759592: push   rax
    0x2759593: mov    ebp,esi
    0x2759595: mov    rbx,rdi
    0x2759598: call   1f391f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::is_element_valid(unsigned int) const@plt>
    0x275959d: test   al,al
    0x275959f: je     27595b7
    0x27595a1: mov    rdi,rbx
    0x27595a4: mov    esi,ebp
    0x27595a6: call   1e2bd50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::Free(unsigned int)@plt>
    0x27595ab: mov    rdi,rbx
    0x27595ae: call   1e6f490 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::size() const@plt>
    0x27595b3: test   eax,eax
    0x27595b5: je     27595be
    0x27595b7: add    rsp,0x8
    0x27595bb: pop    rbx
    0x27595bc: pop    rbp
    0x27595bd: ret
    0x27595be: mov    rdi,rbx
    0x27595c1: call   1f9d950 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::entry_size() const@plt>
    0x27595c6: mov    edi,eax
    0x27595c8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27595cd: mov    rdi,rbx
    0x27595d0: mov    esi,eax
    0x27595d2: add    rsp,0x8
    0x27595d6: pop    rbx
    0x27595d7: pop    rbp
    0x27595d8: jmp    1e434d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2759590);
}

// XP2 pending 0x275c830
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>">) {
    /* XP2 assembly
    0x275c830: push   rbp
    0x275c831: push   rbx
    0x275c832: push   rax
    0x275c833: mov    ebp,esi
    0x275c835: mov    rbx,rdi
    0x275c838: call   1ebe7c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::is_element_valid(unsigned int) const@plt>
    0x275c83d: test   al,al
    0x275c83f: je     275c857
    0x275c841: mov    rdi,rbx
    0x275c844: mov    esi,ebp
    0x275c846: call   1f86d80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::Free(unsigned int)@plt>
    0x275c84b: mov    rdi,rbx
    0x275c84e: call   1e9e770 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::size() const@plt>
    0x275c853: test   eax,eax
    0x275c855: je     275c85e
    0x275c857: add    rsp,0x8
    0x275c85b: pop    rbx
    0x275c85c: pop    rbp
    0x275c85d: ret
    0x275c85e: mov    rdi,rbx
    0x275c861: call   1e6ae10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::entry_size() const@plt>
    0x275c866: mov    edi,eax
    0x275c868: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x275c86d: mov    rdi,rbx
    0x275c870: mov    esi,eax
    0x275c872: add    rsp,0x8
    0x275c876: pop    rbx
    0x275c877: pop    rbp
    0x275c878: jmp    1e98bd0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x275c830);
}

// XP2 pending 0x2760100
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>">) {
    /* XP2 assembly
    0x2760100: push   rbp
    0x2760101: push   rbx
    0x2760102: push   rax
    0x2760103: mov    ebp,esi
    0x2760105: mov    rbx,rdi
    0x2760108: call   1edce00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::is_element_valid(unsigned int) const@plt>
    0x276010d: test   al,al
    0x276010f: je     2760127
    0x2760111: mov    rdi,rbx
    0x2760114: mov    esi,ebp
    0x2760116: call   1f27060 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::Free(unsigned int)@plt>
    0x276011b: mov    rdi,rbx
    0x276011e: call   1f66cc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::size() const@plt>
    0x2760123: test   eax,eax
    0x2760125: je     276012e
    0x2760127: add    rsp,0x8
    0x276012b: pop    rbx
    0x276012c: pop    rbp
    0x276012d: ret
    0x276012e: mov    rdi,rbx
    0x2760131: call   1f16d90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::entry_size() const@plt>
    0x2760136: mov    edi,eax
    0x2760138: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x276013d: mov    rdi,rbx
    0x2760140: mov    esi,eax
    0x2760142: add    rsp,0x8
    0x2760146: pop    rbx
    0x2760147: pop    rbp
    0x2760148: jmp    1f05210 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2760100);
}

// XP2 pending 0x2760150
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>">) {
    /* XP2 assembly
    0x2760150: push   rbp
    0x2760151: push   rbx
    0x2760152: push   rax
    0x2760153: mov    ebp,esi
    0x2760155: mov    rbx,rdi
    0x2760158: call   1e00940 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::is_element_valid(unsigned int) const@plt>
    0x276015d: test   al,al
    0x276015f: je     2760177
    0x2760161: mov    rdi,rbx
    0x2760164: mov    esi,ebp
    0x2760166: call   1e62a10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::Free(unsigned int)@plt>
    0x276016b: mov    rdi,rbx
    0x276016e: call   1f88f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::size() const@plt>
    0x2760173: test   eax,eax
    0x2760175: je     276017e
    0x2760177: add    rsp,0x8
    0x276017b: pop    rbx
    0x276017c: pop    rbp
    0x276017d: ret
    0x276017e: mov    rdi,rbx
    0x2760181: call   1e35430 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::entry_size() const@plt>
    0x2760186: mov    edi,eax
    0x2760188: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x276018d: mov    rdi,rbx
    0x2760190: mov    esi,eax
    0x2760192: add    rsp,0x8
    0x2760196: pop    rbx
    0x2760197: pop    rbp
    0x2760198: jmp    1eddb40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2760150);
}

// XP2 pending 0x27657c0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>">) {
    /* XP2 assembly
    0x27657c0: push   rbp
    0x27657c1: push   rbx
    0x27657c2: push   rax
    0x27657c3: mov    ebp,esi
    0x27657c5: mov    rbx,rdi
    0x27657c8: call   1f56170 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27657cd: test   al,al
    0x27657cf: je     27657e7
    0x27657d1: mov    rdi,rbx
    0x27657d4: mov    esi,ebp
    0x27657d6: call   1e2f280 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::Free(unsigned int)@plt>
    0x27657db: mov    rdi,rbx
    0x27657de: call   1efaec0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::size() const@plt>
    0x27657e3: test   eax,eax
    0x27657e5: je     27657ee
    0x27657e7: add    rsp,0x8
    0x27657eb: pop    rbx
    0x27657ec: pop    rbp
    0x27657ed: ret
    0x27657ee: mov    rdi,rbx
    0x27657f1: call   1faaff0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::entry_size() const@plt>
    0x27657f6: mov    edi,eax
    0x27657f8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27657fd: mov    rdi,rbx
    0x2765800: mov    esi,eax
    0x2765802: add    rsp,0x8
    0x2765806: pop    rbx
    0x2765807: pop    rbp
    0x2765808: jmp    1efb400 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27657c0);
}

// XP2 pending 0x27689b0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>">) {
    /* XP2 assembly
    0x27689b0: push   rbp
    0x27689b1: push   rbx
    0x27689b2: push   rax
    0x27689b3: mov    ebp,esi
    0x27689b5: mov    rbx,rdi
    0x27689b8: call   1f6ef30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27689bd: test   al,al
    0x27689bf: je     27689d7
    0x27689c1: mov    rdi,rbx
    0x27689c4: mov    esi,ebp
    0x27689c6: call   1f4fe80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::Free(unsigned int)@plt>
    0x27689cb: mov    rdi,rbx
    0x27689ce: call   1f924c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::size() const@plt>
    0x27689d3: test   eax,eax
    0x27689d5: je     27689de
    0x27689d7: add    rsp,0x8
    0x27689db: pop    rbx
    0x27689dc: pop    rbp
    0x27689dd: ret
    0x27689de: mov    rdi,rbx
    0x27689e1: call   1e05350 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::entry_size() const@plt>
    0x27689e6: mov    edi,eax
    0x27689e8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27689ed: mov    rdi,rbx
    0x27689f0: mov    esi,eax
    0x27689f2: add    rsp,0x8
    0x27689f6: pop    rbx
    0x27689f7: pop    rbp
    0x27689f8: jmp    1ed5880 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27689b0);
}

// XP2 pending 0x276b740
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>">) {
    /* XP2 assembly
    0x276b740: push   rbp
    0x276b741: push   rbx
    0x276b742: push   rax
    0x276b743: mov    ebp,esi
    0x276b745: mov    rbx,rdi
    0x276b748: call   1f52930 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::is_element_valid(unsigned int) const@plt>
    0x276b74d: test   al,al
    0x276b74f: je     276b767
    0x276b751: mov    rdi,rbx
    0x276b754: mov    esi,ebp
    0x276b756: call   1e6a7a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::Free(unsigned int)@plt>
    0x276b75b: mov    rdi,rbx
    0x276b75e: call   1f82300 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::size() const@plt>
    0x276b763: test   eax,eax
    0x276b765: je     276b76e
    0x276b767: add    rsp,0x8
    0x276b76b: pop    rbx
    0x276b76c: pop    rbp
    0x276b76d: ret
    0x276b76e: mov    rdi,rbx
    0x276b771: call   1f276d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::entry_size() const@plt>
    0x276b776: mov    edi,eax
    0x276b778: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x276b77d: mov    rdi,rbx
    0x276b780: mov    esi,eax
    0x276b782: add    rsp,0x8
    0x276b786: pop    rbx
    0x276b787: pop    rbp
    0x276b788: jmp    1eecc00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x276b740);
}

// XP2 pending 0x27bdb50
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>">) {
    /* XP2 assembly
    0x27bdb50: push   rbp
    0x27bdb51: push   rbx
    0x27bdb52: push   rax
    0x27bdb53: mov    ebp,esi
    0x27bdb55: mov    rbx,rdi
    0x27bdb58: call   1f46810 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::is_element_valid(unsigned int) const@plt>
    0x27bdb5d: test   al,al
    0x27bdb5f: je     27bdb77
    0x27bdb61: mov    rdi,rbx
    0x27bdb64: mov    esi,ebp
    0x27bdb66: call   1f646b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::Free(unsigned int)@plt>
    0x27bdb6b: mov    rdi,rbx
    0x27bdb6e: call   1f15920 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::size() const@plt>
    0x27bdb73: test   eax,eax
    0x27bdb75: je     27bdb7e
    0x27bdb77: add    rsp,0x8
    0x27bdb7b: pop    rbx
    0x27bdb7c: pop    rbp
    0x27bdb7d: ret
    0x27bdb7e: mov    rdi,rbx
    0x27bdb81: call   1ebcc10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::entry_size() const@plt>
    0x27bdb86: mov    edi,eax
    0x27bdb88: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27bdb8d: mov    rdi,rbx
    0x27bdb90: mov    esi,eax
    0x27bdb92: add    rsp,0x8
    0x27bdb96: pop    rbx
    0x27bdb97: pop    rbp
    0x27bdb98: jmp    1f76140 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27bdb50);
}

// XP2 pending 0x27bdba0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>">) {
    /* XP2 assembly
    0x27bdba0: push   rbp
    0x27bdba1: push   rbx
    0x27bdba2: push   rax
    0x27bdba3: mov    ebp,esi
    0x27bdba5: mov    rbx,rdi
    0x27bdba8: call   1fa8620 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27bdbad: test   al,al
    0x27bdbaf: je     27bdbc7
    0x27bdbb1: mov    rdi,rbx
    0x27bdbb4: mov    esi,ebp
    0x27bdbb6: call   1f4a5f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::Free(unsigned int)@plt>
    0x27bdbbb: mov    rdi,rbx
    0x27bdbbe: call   1f14040 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::size() const@plt>
    0x27bdbc3: test   eax,eax
    0x27bdbc5: je     27bdbce
    0x27bdbc7: add    rsp,0x8
    0x27bdbcb: pop    rbx
    0x27bdbcc: pop    rbp
    0x27bdbcd: ret
    0x27bdbce: mov    rdi,rbx
    0x27bdbd1: call   1f49010 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::entry_size() const@plt>
    0x27bdbd6: mov    edi,eax
    0x27bdbd8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27bdbdd: mov    rdi,rbx
    0x27bdbe0: mov    esi,eax
    0x27bdbe2: add    rsp,0x8
    0x27bdbe6: pop    rbx
    0x27bdbe7: pop    rbp
    0x27bdbe8: jmp    1e4b6e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27bdba0);
}

// XP2 pending 0x27bdbf0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>">) {
    /* XP2 assembly
    0x27bdbf0: push   rbp
    0x27bdbf1: push   rbx
    0x27bdbf2: push   rax
    0x27bdbf3: mov    ebp,esi
    0x27bdbf5: mov    rbx,rdi
    0x27bdbf8: call   1f30bf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::is_element_valid(unsigned int) const@plt>
    0x27bdbfd: test   al,al
    0x27bdbff: je     27bdc17
    0x27bdc01: mov    rdi,rbx
    0x27bdc04: mov    esi,ebp
    0x27bdc06: call   1f55d70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::Free(unsigned int)@plt>
    0x27bdc0b: mov    rdi,rbx
    0x27bdc0e: call   1eb6d30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::size() const@plt>
    0x27bdc13: test   eax,eax
    0x27bdc15: je     27bdc1e
    0x27bdc17: add    rsp,0x8
    0x27bdc1b: pop    rbx
    0x27bdc1c: pop    rbp
    0x27bdc1d: ret
    0x27bdc1e: mov    rdi,rbx
    0x27bdc21: call   1f80a30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::entry_size() const@plt>
    0x27bdc26: mov    edi,eax
    0x27bdc28: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27bdc2d: mov    rdi,rbx
    0x27bdc30: mov    esi,eax
    0x27bdc32: add    rsp,0x8
    0x27bdc36: pop    rbx
    0x27bdc37: pop    rbp
    0x27bdc38: jmp    1f02360 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27bdbf0);
}

// XP2 pending 0x27bdc40
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>">) {
    /* XP2 assembly
    0x27bdc40: push   rbp
    0x27bdc41: push   rbx
    0x27bdc42: push   rax
    0x27bdc43: mov    ebp,esi
    0x27bdc45: mov    rbx,rdi
    0x27bdc48: call   1ec9660 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::is_element_valid(unsigned int) const@plt>
    0x27bdc4d: test   al,al
    0x27bdc4f: je     27bdc67
    0x27bdc51: mov    rdi,rbx
    0x27bdc54: mov    esi,ebp
    0x27bdc56: call   1f25e40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::Free(unsigned int)@plt>
    0x27bdc5b: mov    rdi,rbx
    0x27bdc5e: call   1eee3b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::size() const@plt>
    0x27bdc63: test   eax,eax
    0x27bdc65: je     27bdc6e
    0x27bdc67: add    rsp,0x8
    0x27bdc6b: pop    rbx
    0x27bdc6c: pop    rbp
    0x27bdc6d: ret
    0x27bdc6e: mov    rdi,rbx
    0x27bdc71: call   1f85080 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::entry_size() const@plt>
    0x27bdc76: mov    edi,eax
    0x27bdc78: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27bdc7d: mov    rdi,rbx
    0x27bdc80: mov    esi,eax
    0x27bdc82: add    rsp,0x8
    0x27bdc86: pop    rbx
    0x27bdc87: pop    rbp
    0x27bdc88: jmp    1f8ced0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27bdc40);
}

// XP2 pending 0x27c5140
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>">) {
    /* XP2 assembly
    0x27c5140: push   rbp
    0x27c5141: push   rbx
    0x27c5142: push   rax
    0x27c5143: mov    ebp,esi
    0x27c5145: mov    rbx,rdi
    0x27c5148: call   1e5bbd0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::is_element_valid(unsigned int) const@plt>
    0x27c514d: test   al,al
    0x27c514f: je     27c5167
    0x27c5151: mov    rdi,rbx
    0x27c5154: mov    esi,ebp
    0x27c5156: call   1f97d50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::Free(unsigned int)@plt>
    0x27c515b: mov    rdi,rbx
    0x27c515e: call   1ebb720 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::size() const@plt>
    0x27c5163: test   eax,eax
    0x27c5165: je     27c516e
    0x27c5167: add    rsp,0x8
    0x27c516b: pop    rbx
    0x27c516c: pop    rbp
    0x27c516d: ret
    0x27c516e: mov    rdi,rbx
    0x27c5171: call   1e57800 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::entry_size() const@plt>
    0x27c5176: mov    edi,eax
    0x27c5178: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27c517d: mov    rdi,rbx
    0x27c5180: mov    esi,eax
    0x27c5182: add    rsp,0x8
    0x27c5186: pop    rbx
    0x27c5187: pop    rbp
    0x27c5188: jmp    1e334d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27c5140);
}

// XP2 pending 0x27c6e10
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>">) {
    /* XP2 assembly
    0x27c6e10: push   rbp
    0x27c6e11: push   rbx
    0x27c6e12: push   rax
    0x27c6e13: mov    ebp,esi
    0x27c6e15: mov    rbx,rdi
    0x27c6e18: call   1fa4140 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::is_element_valid(unsigned int) const@plt>
    0x27c6e1d: test   al,al
    0x27c6e1f: je     27c6e37
    0x27c6e21: mov    rdi,rbx
    0x27c6e24: mov    esi,ebp
    0x27c6e26: call   1ef2670 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::Free(unsigned int)@plt>
    0x27c6e2b: mov    rdi,rbx
    0x27c6e2e: call   1e1ec40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::size() const@plt>
    0x27c6e33: test   eax,eax
    0x27c6e35: je     27c6e3e
    0x27c6e37: add    rsp,0x8
    0x27c6e3b: pop    rbx
    0x27c6e3c: pop    rbp
    0x27c6e3d: ret
    0x27c6e3e: mov    rdi,rbx
    0x27c6e41: call   1f938d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::entry_size() const@plt>
    0x27c6e46: mov    edi,eax
    0x27c6e48: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27c6e4d: mov    rdi,rbx
    0x27c6e50: mov    esi,eax
    0x27c6e52: add    rsp,0x8
    0x27c6e56: pop    rbx
    0x27c6e57: pop    rbp
    0x27c6e58: jmp    1f74df0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27c6e10);
}

// XP2 pending 0x27cc8f0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>">) {
    /* XP2 assembly
    0x27cc8f0: push   rbp
    0x27cc8f1: push   rbx
    0x27cc8f2: push   rax
    0x27cc8f3: mov    ebp,esi
    0x27cc8f5: mov    rbx,rdi
    0x27cc8f8: call   1e09b50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::is_element_valid(unsigned int) const@plt>
    0x27cc8fd: test   al,al
    0x27cc8ff: je     27cc917
    0x27cc901: mov    rdi,rbx
    0x27cc904: mov    esi,ebp
    0x27cc906: call   1f82000 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::Free(unsigned int)@plt>
    0x27cc90b: mov    rdi,rbx
    0x27cc90e: call   1f1c950 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::size() const@plt>
    0x27cc913: test   eax,eax
    0x27cc915: je     27cc91e
    0x27cc917: add    rsp,0x8
    0x27cc91b: pop    rbx
    0x27cc91c: pop    rbp
    0x27cc91d: ret
    0x27cc91e: mov    rdi,rbx
    0x27cc921: call   1f345c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::entry_size() const@plt>
    0x27cc926: mov    edi,eax
    0x27cc928: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27cc92d: mov    rdi,rbx
    0x27cc930: mov    esi,eax
    0x27cc932: add    rsp,0x8
    0x27cc936: pop    rbx
    0x27cc937: pop    rbp
    0x27cc938: jmp    1e546b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27cc8f0);
}

// XP2 pending 0x27cfc80
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>">) {
    /* XP2 assembly
    0x27cfc80: push   rbp
    0x27cfc81: push   rbx
    0x27cfc82: push   rax
    0x27cfc83: mov    ebp,esi
    0x27cfc85: mov    rbx,rdi
    0x27cfc88: call   1f02dc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::is_element_valid(unsigned int) const@plt>
    0x27cfc8d: test   al,al
    0x27cfc8f: je     27cfca7
    0x27cfc91: mov    rdi,rbx
    0x27cfc94: mov    esi,ebp
    0x27cfc96: call   1e7e540 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::Free(unsigned int)@plt>
    0x27cfc9b: mov    rdi,rbx
    0x27cfc9e: call   1efb380 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::size() const@plt>
    0x27cfca3: test   eax,eax
    0x27cfca5: je     27cfcae
    0x27cfca7: add    rsp,0x8
    0x27cfcab: pop    rbx
    0x27cfcac: pop    rbp
    0x27cfcad: ret
    0x27cfcae: mov    rdi,rbx
    0x27cfcb1: call   1e86b60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::entry_size() const@plt>
    0x27cfcb6: mov    edi,eax
    0x27cfcb8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27cfcbd: mov    rdi,rbx
    0x27cfcc0: mov    esi,eax
    0x27cfcc2: add    rsp,0x8
    0x27cfcc6: pop    rbx
    0x27cfcc7: pop    rbp
    0x27cfcc8: jmp    1f43a40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27cfc80);
}

// XP2 pending 0x27d30f0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>">) {
    /* XP2 assembly
    0x27d30f0: push   rbp
    0x27d30f1: push   rbx
    0x27d30f2: push   rax
    0x27d30f3: mov    ebp,esi
    0x27d30f5: mov    rbx,rdi
    0x27d30f8: call   1ef5470 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::is_element_valid(unsigned int) const@plt>
    0x27d30fd: test   al,al
    0x27d30ff: je     27d3117
    0x27d3101: mov    rdi,rbx
    0x27d3104: mov    esi,ebp
    0x27d3106: call   1f939e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::Free(unsigned int)@plt>
    0x27d310b: mov    rdi,rbx
    0x27d310e: call   1e4eac0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::size() const@plt>
    0x27d3113: test   eax,eax
    0x27d3115: je     27d311e
    0x27d3117: add    rsp,0x8
    0x27d311b: pop    rbx
    0x27d311c: pop    rbp
    0x27d311d: ret
    0x27d311e: mov    rdi,rbx
    0x27d3121: call   1ec66a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::entry_size() const@plt>
    0x27d3126: mov    edi,eax
    0x27d3128: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27d312d: mov    rdi,rbx
    0x27d3130: mov    esi,eax
    0x27d3132: add    rsp,0x8
    0x27d3136: pop    rbx
    0x27d3137: pop    rbp
    0x27d3138: jmp    1e16430 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27d30f0);
}

// XP2 pending 0x27d3140
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>">) {
    /* XP2 assembly
    0x27d3140: push   rbp
    0x27d3141: push   rbx
    0x27d3142: push   rax
    0x27d3143: mov    ebp,esi
    0x27d3145: mov    rbx,rdi
    0x27d3148: call   1efe2f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::is_element_valid(unsigned int) const@plt>
    0x27d314d: test   al,al
    0x27d314f: je     27d3167
    0x27d3151: mov    rdi,rbx
    0x27d3154: mov    esi,ebp
    0x27d3156: call   1e1aa80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::Free(unsigned int)@plt>
    0x27d315b: mov    rdi,rbx
    0x27d315e: call   1eb2270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::size() const@plt>
    0x27d3163: test   eax,eax
    0x27d3165: je     27d316e
    0x27d3167: add    rsp,0x8
    0x27d316b: pop    rbx
    0x27d316c: pop    rbp
    0x27d316d: ret
    0x27d316e: mov    rdi,rbx
    0x27d3171: call   1eec570 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::entry_size() const@plt>
    0x27d3176: mov    edi,eax
    0x27d3178: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27d317d: mov    rdi,rbx
    0x27d3180: mov    esi,eax
    0x27d3182: add    rsp,0x8
    0x27d3186: pop    rbx
    0x27d3187: pop    rbp
    0x27d3188: jmp    1f4e6f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27d3140);
}

// XP2 pending 0x27d3190
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>">) {
    /* XP2 assembly
    0x27d3190: push   rbp
    0x27d3191: push   rbx
    0x27d3192: push   rax
    0x27d3193: mov    ebp,esi
    0x27d3195: mov    rbx,rdi
    0x27d3198: call   1e4ca10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::is_element_valid(unsigned int) const@plt>
    0x27d319d: test   al,al
    0x27d319f: je     27d31b7
    0x27d31a1: mov    rdi,rbx
    0x27d31a4: mov    esi,ebp
    0x27d31a6: call   1e0dd10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::Free(unsigned int)@plt>
    0x27d31ab: mov    rdi,rbx
    0x27d31ae: call   1e78a80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::size() const@plt>
    0x27d31b3: test   eax,eax
    0x27d31b5: je     27d31be
    0x27d31b7: add    rsp,0x8
    0x27d31bb: pop    rbx
    0x27d31bc: pop    rbp
    0x27d31bd: ret
    0x27d31be: mov    rdi,rbx
    0x27d31c1: call   1efa940 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::entry_size() const@plt>
    0x27d31c6: mov    edi,eax
    0x27d31c8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27d31cd: mov    rdi,rbx
    0x27d31d0: mov    esi,eax
    0x27d31d2: add    rsp,0x8
    0x27d31d6: pop    rbx
    0x27d31d7: pop    rbp
    0x27d31d8: jmp    1f5f610 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27d3190);
}

// XP2 pending 0x27d94e0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>">) {
    /* XP2 assembly
    0x27d94e0: push   rbp
    0x27d94e1: push   rbx
    0x27d94e2: push   rax
    0x27d94e3: mov    ebp,esi
    0x27d94e5: mov    rbx,rdi
    0x27d94e8: call   1e080e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::is_element_valid(unsigned int) const@plt>
    0x27d94ed: test   al,al
    0x27d94ef: je     27d9507
    0x27d94f1: mov    rdi,rbx
    0x27d94f4: mov    esi,ebp
    0x27d94f6: call   1f80660 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::Free(unsigned int)@plt>
    0x27d94fb: mov    rdi,rbx
    0x27d94fe: call   1faf860 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::size() const@plt>
    0x27d9503: test   eax,eax
    0x27d9505: je     27d950e
    0x27d9507: add    rsp,0x8
    0x27d950b: pop    rbx
    0x27d950c: pop    rbp
    0x27d950d: ret
    0x27d950e: mov    rdi,rbx
    0x27d9511: call   1f19f80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::entry_size() const@plt>
    0x27d9516: mov    edi,eax
    0x27d9518: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27d951d: mov    rdi,rbx
    0x27d9520: mov    esi,eax
    0x27d9522: add    rsp,0x8
    0x27d9526: pop    rbx
    0x27d9527: pop    rbp
    0x27d9528: jmp    1e220d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27d94e0);
}

// XP2 pending 0x27db4b0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>">) {
    /* XP2 assembly
    0x27db4b0: push   rbp
    0x27db4b1: push   rbx
    0x27db4b2: push   rax
    0x27db4b3: mov    ebp,esi
    0x27db4b5: mov    rbx,rdi
    0x27db4b8: call   1fa44c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::is_element_valid(unsigned int) const@plt>
    0x27db4bd: test   al,al
    0x27db4bf: je     27db4d7
    0x27db4c1: mov    rdi,rbx
    0x27db4c4: mov    esi,ebp
    0x27db4c6: call   1ef4ff0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::Free(unsigned int)@plt>
    0x27db4cb: mov    rdi,rbx
    0x27db4ce: call   1e007d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::size() const@plt>
    0x27db4d3: test   eax,eax
    0x27db4d5: je     27db4de
    0x27db4d7: add    rsp,0x8
    0x27db4db: pop    rbx
    0x27db4dc: pop    rbp
    0x27db4dd: ret
    0x27db4de: mov    rdi,rbx
    0x27db4e1: call   1e919c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::entry_size() const@plt>
    0x27db4e6: mov    edi,eax
    0x27db4e8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27db4ed: mov    rdi,rbx
    0x27db4f0: mov    esi,eax
    0x27db4f2: add    rsp,0x8
    0x27db4f6: pop    rbx
    0x27db4f7: pop    rbp
    0x27db4f8: jmp    1f91590 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27db4b0);
}

// XP2 pending 0x27dd030
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>">) {
    /* XP2 assembly
    0x27dd030: push   rbp
    0x27dd031: push   rbx
    0x27dd032: push   rax
    0x27dd033: mov    ebp,esi
    0x27dd035: mov    rbx,rdi
    0x27dd038: call   1faaa90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27dd03d: test   al,al
    0x27dd03f: je     27dd057
    0x27dd041: mov    rdi,rbx
    0x27dd044: mov    esi,ebp
    0x27dd046: call   1f741c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::Free(unsigned int)@plt>
    0x27dd04b: mov    rdi,rbx
    0x27dd04e: call   1e272f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::size() const@plt>
    0x27dd053: test   eax,eax
    0x27dd055: je     27dd05e
    0x27dd057: add    rsp,0x8
    0x27dd05b: pop    rbx
    0x27dd05c: pop    rbp
    0x27dd05d: ret
    0x27dd05e: mov    rdi,rbx
    0x27dd061: call   1e933f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::entry_size() const@plt>
    0x27dd066: mov    edi,eax
    0x27dd068: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27dd06d: mov    rdi,rbx
    0x27dd070: mov    esi,eax
    0x27dd072: add    rsp,0x8
    0x27dd076: pop    rbx
    0x27dd077: pop    rbp
    0x27dd078: jmp    1e05f50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27dd030);
}

// XP2 pending 0x27dee50
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>">) {
    /* XP2 assembly
    0x27dee50: push   rbp
    0x27dee51: push   rbx
    0x27dee52: push   rax
    0x27dee53: mov    ebp,esi
    0x27dee55: mov    rbx,rdi
    0x27dee58: call   1e9ae70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27dee5d: test   al,al
    0x27dee5f: je     27dee77
    0x27dee61: mov    rdi,rbx
    0x27dee64: mov    esi,ebp
    0x27dee66: call   1fa0080 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::Free(unsigned int)@plt>
    0x27dee6b: mov    rdi,rbx
    0x27dee6e: call   1f13440 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::size() const@plt>
    0x27dee73: test   eax,eax
    0x27dee75: je     27dee7e
    0x27dee77: add    rsp,0x8
    0x27dee7b: pop    rbx
    0x27dee7c: pop    rbp
    0x27dee7d: ret
    0x27dee7e: mov    rdi,rbx
    0x27dee81: call   1f56370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::entry_size() const@plt>
    0x27dee86: mov    edi,eax
    0x27dee88: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27dee8d: mov    rdi,rbx
    0x27dee90: mov    esi,eax
    0x27dee92: add    rsp,0x8
    0x27dee96: pop    rbx
    0x27dee97: pop    rbp
    0x27dee98: jmp    1e1ce60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27dee50);
}

// XP2 pending 0x27e0a90
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>">) {
    /* XP2 assembly
    0x27e0a90: push   rbp
    0x27e0a91: push   rbx
    0x27e0a92: push   rax
    0x27e0a93: mov    ebp,esi
    0x27e0a95: mov    rbx,rdi
    0x27e0a98: call   1ed2650 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::is_element_valid(unsigned int) const@plt>
    0x27e0a9d: test   al,al
    0x27e0a9f: je     27e0ab7
    0x27e0aa1: mov    rdi,rbx
    0x27e0aa4: mov    esi,ebp
    0x27e0aa6: call   1f9b620 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::Free(unsigned int)@plt>
    0x27e0aab: mov    rdi,rbx
    0x27e0aae: call   1f547b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::size() const@plt>
    0x27e0ab3: test   eax,eax
    0x27e0ab5: je     27e0abe
    0x27e0ab7: add    rsp,0x8
    0x27e0abb: pop    rbx
    0x27e0abc: pop    rbp
    0x27e0abd: ret
    0x27e0abe: mov    rdi,rbx
    0x27e0ac1: call   1e25580 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::entry_size() const@plt>
    0x27e0ac6: mov    edi,eax
    0x27e0ac8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27e0acd: mov    rdi,rbx
    0x27e0ad0: mov    esi,eax
    0x27e0ad2: add    rsp,0x8
    0x27e0ad6: pop    rbx
    0x27e0ad7: pop    rbp
    0x27e0ad8: jmp    1ee5d70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27e0a90);
}

// XP2 pending 0x27e6670
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>">) {
    /* XP2 assembly
    0x27e6670: push   rbp
    0x27e6671: push   rbx
    0x27e6672: push   rax
    0x27e6673: mov    ebp,esi
    0x27e6675: mov    rbx,rdi
    0x27e6678: call   1e44030 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::is_element_valid(unsigned int) const@plt>
    0x27e667d: test   al,al
    0x27e667f: je     27e6697
    0x27e6681: mov    rdi,rbx
    0x27e6684: mov    esi,ebp
    0x27e6686: call   1ef97f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::Free(unsigned int)@plt>
    0x27e668b: mov    rdi,rbx
    0x27e668e: call   1e63480 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::size() const@plt>
    0x27e6693: test   eax,eax
    0x27e6695: je     27e669e
    0x27e6697: add    rsp,0x8
    0x27e669b: pop    rbx
    0x27e669c: pop    rbp
    0x27e669d: ret
    0x27e669e: mov    rdi,rbx
    0x27e66a1: call   1eb49b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::entry_size() const@plt>
    0x27e66a6: mov    edi,eax
    0x27e66a8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27e66ad: mov    rdi,rbx
    0x27e66b0: mov    esi,eax
    0x27e66b2: add    rsp,0x8
    0x27e66b6: pop    rbx
    0x27e66b7: pop    rbp
    0x27e66b8: jmp    1e932a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27e6670);
}

// XP2 pending 0x27e8f50
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>">) {
    /* XP2 assembly
    0x27e8f50: push   rbp
    0x27e8f51: push   rbx
    0x27e8f52: push   rax
    0x27e8f53: mov    ebp,esi
    0x27e8f55: mov    rbx,rdi
    0x27e8f58: call   1e1ace0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::is_element_valid(unsigned int) const@plt>
    0x27e8f5d: test   al,al
    0x27e8f5f: je     27e8f77
    0x27e8f61: mov    rdi,rbx
    0x27e8f64: mov    esi,ebp
    0x27e8f66: call   1fa6c40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::Free(unsigned int)@plt>
    0x27e8f6b: mov    rdi,rbx
    0x27e8f6e: call   1e892f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::size() const@plt>
    0x27e8f73: test   eax,eax
    0x27e8f75: je     27e8f7e
    0x27e8f77: add    rsp,0x8
    0x27e8f7b: pop    rbx
    0x27e8f7c: pop    rbp
    0x27e8f7d: ret
    0x27e8f7e: mov    rdi,rbx
    0x27e8f81: call   1fa3900 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::entry_size() const@plt>
    0x27e8f86: mov    edi,eax
    0x27e8f88: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27e8f8d: mov    rdi,rbx
    0x27e8f90: mov    esi,eax
    0x27e8f92: add    rsp,0x8
    0x27e8f96: pop    rbx
    0x27e8f97: pop    rbp
    0x27e8f98: jmp    1ee5820 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27e8f50);
}

// XP2 pending 0x27eaf80
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>">) {
    /* XP2 assembly
    0x27eaf80: push   rbp
    0x27eaf81: push   rbx
    0x27eaf82: push   rax
    0x27eaf83: mov    ebp,esi
    0x27eaf85: mov    rbx,rdi
    0x27eaf88: call   1f671b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::is_element_valid(unsigned int) const@plt>
    0x27eaf8d: test   al,al
    0x27eaf8f: je     27eafa7
    0x27eaf91: mov    rdi,rbx
    0x27eaf94: mov    esi,ebp
    0x27eaf96: call   1ef6ed0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::Free(unsigned int)@plt>
    0x27eaf9b: mov    rdi,rbx
    0x27eaf9e: call   1e9cf40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::size() const@plt>
    0x27eafa3: test   eax,eax
    0x27eafa5: je     27eafae
    0x27eafa7: add    rsp,0x8
    0x27eafab: pop    rbx
    0x27eafac: pop    rbp
    0x27eafad: ret
    0x27eafae: mov    rdi,rbx
    0x27eafb1: call   1f92e70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::entry_size() const@plt>
    0x27eafb6: mov    edi,eax
    0x27eafb8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27eafbd: mov    rdi,rbx
    0x27eafc0: mov    esi,eax
    0x27eafc2: add    rsp,0x8
    0x27eafc6: pop    rbx
    0x27eafc7: pop    rbp
    0x27eafc8: jmp    1f27ae0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27eaf80);
}

// XP2 pending 0x27ed850
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>">) {
    /* XP2 assembly
    0x27ed850: push   rbp
    0x27ed851: push   rbx
    0x27ed852: push   rax
    0x27ed853: mov    ebp,esi
    0x27ed855: mov    rbx,rdi
    0x27ed858: call   1f98990 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::is_element_valid(unsigned int) const@plt>
    0x27ed85d: test   al,al
    0x27ed85f: je     27ed877
    0x27ed861: mov    rdi,rbx
    0x27ed864: mov    esi,ebp
    0x27ed866: call   1f19ee0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::Free(unsigned int)@plt>
    0x27ed86b: mov    rdi,rbx
    0x27ed86e: call   1e4e4c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::size() const@plt>
    0x27ed873: test   eax,eax
    0x27ed875: je     27ed87e
    0x27ed877: add    rsp,0x8
    0x27ed87b: pop    rbx
    0x27ed87c: pop    rbp
    0x27ed87d: ret
    0x27ed87e: mov    rdi,rbx
    0x27ed881: call   1eb12d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::entry_size() const@plt>
    0x27ed886: mov    edi,eax
    0x27ed888: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27ed88d: mov    rdi,rbx
    0x27ed890: mov    esi,eax
    0x27ed892: add    rsp,0x8
    0x27ed896: pop    rbx
    0x27ed897: pop    rbp
    0x27ed898: jmp    1f92f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27ed850);
}

// XP2 pending 0x27ef590
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>">) {
    /* XP2 assembly
    0x27ef590: push   rbp
    0x27ef591: push   rbx
    0x27ef592: push   rax
    0x27ef593: mov    ebp,esi
    0x27ef595: mov    rbx,rdi
    0x27ef598: call   1f1c750 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::is_element_valid(unsigned int) const@plt>
    0x27ef59d: test   al,al
    0x27ef59f: je     27ef5b7
    0x27ef5a1: mov    rdi,rbx
    0x27ef5a4: mov    esi,ebp
    0x27ef5a6: call   1ee9030 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::Free(unsigned int)@plt>
    0x27ef5ab: mov    rdi,rbx
    0x27ef5ae: call   1e1b2c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::size() const@plt>
    0x27ef5b3: test   eax,eax
    0x27ef5b5: je     27ef5be
    0x27ef5b7: add    rsp,0x8
    0x27ef5bb: pop    rbx
    0x27ef5bc: pop    rbp
    0x27ef5bd: ret
    0x27ef5be: mov    rdi,rbx
    0x27ef5c1: call   1ea0dc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::entry_size() const@plt>
    0x27ef5c6: mov    edi,eax
    0x27ef5c8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27ef5cd: mov    rdi,rbx
    0x27ef5d0: mov    esi,eax
    0x27ef5d2: add    rsp,0x8
    0x27ef5d6: pop    rbx
    0x27ef5d7: pop    rbp
    0x27ef5d8: jmp    1e67fd0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27ef590);
}

// XP2 pending 0x27f1c20
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>">) {
    /* XP2 assembly
    0x27f1c20: push   rbp
    0x27f1c21: push   rbx
    0x27f1c22: push   rax
    0x27f1c23: mov    ebp,esi
    0x27f1c25: mov    rbx,rdi
    0x27f1c28: call   1f7b650 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::is_element_valid(unsigned int) const@plt>
    0x27f1c2d: test   al,al
    0x27f1c2f: je     27f1c47
    0x27f1c31: mov    rdi,rbx
    0x27f1c34: mov    esi,ebp
    0x27f1c36: call   1e3e0e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::Free(unsigned int)@plt>
    0x27f1c3b: mov    rdi,rbx
    0x27f1c3e: call   1f22b90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::size() const@plt>
    0x27f1c43: test   eax,eax
    0x27f1c45: je     27f1c4e
    0x27f1c47: add    rsp,0x8
    0x27f1c4b: pop    rbx
    0x27f1c4c: pop    rbp
    0x27f1c4d: ret
    0x27f1c4e: mov    rdi,rbx
    0x27f1c51: call   1e24530 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::entry_size() const@plt>
    0x27f1c56: mov    edi,eax
    0x27f1c58: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27f1c5d: mov    rdi,rbx
    0x27f1c60: mov    esi,eax
    0x27f1c62: add    rsp,0x8
    0x27f1c66: pop    rbx
    0x27f1c67: pop    rbp
    0x27f1c68: jmp    1f827f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27f1c20);
}

// XP2 pending 0x27f6870
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>">) {
    /* XP2 assembly
    0x27f6870: push   rbp
    0x27f6871: push   rbx
    0x27f6872: push   rax
    0x27f6873: mov    ebp,esi
    0x27f6875: mov    rbx,rdi
    0x27f6878: call   1e7f0f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27f687d: test   al,al
    0x27f687f: je     27f6897
    0x27f6881: mov    rdi,rbx
    0x27f6884: mov    esi,ebp
    0x27f6886: call   1ea08f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::Free(unsigned int)@plt>
    0x27f688b: mov    rdi,rbx
    0x27f688e: call   1fb37f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::size() const@plt>
    0x27f6893: test   eax,eax
    0x27f6895: je     27f689e
    0x27f6897: add    rsp,0x8
    0x27f689b: pop    rbx
    0x27f689c: pop    rbp
    0x27f689d: ret
    0x27f689e: mov    rdi,rbx
    0x27f68a1: call   1efdb00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::entry_size() const@plt>
    0x27f68a6: mov    edi,eax
    0x27f68a8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27f68ad: mov    rdi,rbx
    0x27f68b0: mov    esi,eax
    0x27f68b2: add    rsp,0x8
    0x27f68b6: pop    rbx
    0x27f68b7: pop    rbp
    0x27f68b8: jmp    1f0f7d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27f6870);
}

// XP2 pending 0x27fb740
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>">) {
    /* XP2 assembly
    0x27fb740: push   rbp
    0x27fb741: push   rbx
    0x27fb742: push   rax
    0x27fb743: mov    ebp,esi
    0x27fb745: mov    rbx,rdi
    0x27fb748: call   1ea2230 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27fb74d: test   al,al
    0x27fb74f: je     27fb767
    0x27fb751: mov    rdi,rbx
    0x27fb754: mov    esi,ebp
    0x27fb756: call   1faa250 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::Free(unsigned int)@plt>
    0x27fb75b: mov    rdi,rbx
    0x27fb75e: call   1eee1e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::size() const@plt>
    0x27fb763: test   eax,eax
    0x27fb765: je     27fb76e
    0x27fb767: add    rsp,0x8
    0x27fb76b: pop    rbx
    0x27fb76c: pop    rbp
    0x27fb76d: ret
    0x27fb76e: mov    rdi,rbx
    0x27fb771: call   1f07420 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::entry_size() const@plt>
    0x27fb776: mov    edi,eax
    0x27fb778: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27fb77d: mov    rdi,rbx
    0x27fb780: mov    esi,eax
    0x27fb782: add    rsp,0x8
    0x27fb786: pop    rbx
    0x27fb787: pop    rbp
    0x27fb788: jmp    1e15ba0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27fb740);
}

// XP2 pending 0x27fd320
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>">) {
    /* XP2 assembly
    0x27fd320: push   rbp
    0x27fd321: push   rbx
    0x27fd322: push   rax
    0x27fd323: mov    ebp,esi
    0x27fd325: mov    rbx,rdi
    0x27fd328: call   1fac7d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27fd32d: test   al,al
    0x27fd32f: je     27fd347
    0x27fd331: mov    rdi,rbx
    0x27fd334: mov    esi,ebp
    0x27fd336: call   1e42ce0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::Free(unsigned int)@plt>
    0x27fd33b: mov    rdi,rbx
    0x27fd33e: call   1f9a8c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::size() const@plt>
    0x27fd343: test   eax,eax
    0x27fd345: je     27fd34e
    0x27fd347: add    rsp,0x8
    0x27fd34b: pop    rbx
    0x27fd34c: pop    rbp
    0x27fd34d: ret
    0x27fd34e: mov    rdi,rbx
    0x27fd351: call   1f4bc10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::entry_size() const@plt>
    0x27fd356: mov    edi,eax
    0x27fd358: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27fd35d: mov    rdi,rbx
    0x27fd360: mov    esi,eax
    0x27fd362: add    rsp,0x8
    0x27fd366: pop    rbx
    0x27fd367: pop    rbp
    0x27fd368: jmp    1ec8e00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27fd320);
}

// XP2 pending 0x27ffc10
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>">) {
    /* XP2 assembly
    0x27ffc10: push   rbp
    0x27ffc11: push   rbx
    0x27ffc12: push   rax
    0x27ffc13: mov    ebp,esi
    0x27ffc15: mov    rbx,rdi
    0x27ffc18: call   1f42510 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::is_element_valid(unsigned int) const@plt>
    0x27ffc1d: test   al,al
    0x27ffc1f: je     27ffc37
    0x27ffc21: mov    rdi,rbx
    0x27ffc24: mov    esi,ebp
    0x27ffc26: call   1f384c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::Free(unsigned int)@plt>
    0x27ffc2b: mov    rdi,rbx
    0x27ffc2e: call   1e7fea0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::size() const@plt>
    0x27ffc33: test   eax,eax
    0x27ffc35: je     27ffc3e
    0x27ffc37: add    rsp,0x8
    0x27ffc3b: pop    rbx
    0x27ffc3c: pop    rbp
    0x27ffc3d: ret
    0x27ffc3e: mov    rdi,rbx
    0x27ffc41: call   1ef0070 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::entry_size() const@plt>
    0x27ffc46: mov    edi,eax
    0x27ffc48: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x27ffc4d: mov    rdi,rbx
    0x27ffc50: mov    esi,eax
    0x27ffc52: add    rsp,0x8
    0x27ffc56: pop    rbx
    0x27ffc57: pop    rbp
    0x27ffc58: jmp    1f8d8f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x27ffc10);
}

// XP2 pending 0x2801be0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>">) {
    /* XP2 assembly
    0x2801be0: push   rbp
    0x2801be1: push   rbx
    0x2801be2: push   rax
    0x2801be3: mov    ebp,esi
    0x2801be5: mov    rbx,rdi
    0x2801be8: call   1f628b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::is_element_valid(unsigned int) const@plt>
    0x2801bed: test   al,al
    0x2801bef: je     2801c07
    0x2801bf1: mov    rdi,rbx
    0x2801bf4: mov    esi,ebp
    0x2801bf6: call   1f95460 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::Free(unsigned int)@plt>
    0x2801bfb: mov    rdi,rbx
    0x2801bfe: call   1f781b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::size() const@plt>
    0x2801c03: test   eax,eax
    0x2801c05: je     2801c0e
    0x2801c07: add    rsp,0x8
    0x2801c0b: pop    rbx
    0x2801c0c: pop    rbp
    0x2801c0d: ret
    0x2801c0e: mov    rdi,rbx
    0x2801c11: call   1fa1d60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::entry_size() const@plt>
    0x2801c16: mov    edi,eax
    0x2801c18: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x2801c1d: mov    rdi,rbx
    0x2801c20: mov    esi,eax
    0x2801c22: add    rsp,0x8
    0x2801c26: pop    rbx
    0x2801c27: pop    rbp
    0x2801c28: jmp    1e39d70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2801be0);
}

// XP2 pending 0x28039f0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>">) {
    /* XP2 assembly
    0x28039f0: push   rbp
    0x28039f1: push   rbx
    0x28039f2: push   rax
    0x28039f3: mov    ebp,esi
    0x28039f5: mov    rbx,rdi
    0x28039f8: call   1faf7c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::is_element_valid(unsigned int) const@plt>
    0x28039fd: test   al,al
    0x28039ff: je     2803a17
    0x2803a01: mov    rdi,rbx
    0x2803a04: mov    esi,ebp
    0x2803a06: call   1e881e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::Free(unsigned int)@plt>
    0x2803a0b: mov    rdi,rbx
    0x2803a0e: call   1f38a00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::size() const@plt>
    0x2803a13: test   eax,eax
    0x2803a15: je     2803a1e
    0x2803a17: add    rsp,0x8
    0x2803a1b: pop    rbx
    0x2803a1c: pop    rbp
    0x2803a1d: ret
    0x2803a1e: mov    rdi,rbx
    0x2803a21: call   1e54b20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::entry_size() const@plt>
    0x2803a26: mov    edi,eax
    0x2803a28: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x2803a2d: mov    rdi,rbx
    0x2803a30: mov    esi,eax
    0x2803a32: add    rsp,0x8
    0x2803a36: pop    rbx
    0x2803a37: pop    rbp
    0x2803a38: jmp    1f2e520 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x28039f0);
}

// XP2 pending 0x28086c0
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>">) {
    /* XP2 assembly
    0x28086c0: push   rbp
    0x28086c1: push   rbx
    0x28086c2: push   rax
    0x28086c3: mov    ebp,esi
    0x28086c5: mov    rbx,rdi
    0x28086c8: call   1ea5120 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::is_element_valid(unsigned int) const@plt>
    0x28086cd: test   al,al
    0x28086cf: je     28086e7
    0x28086d1: mov    rdi,rbx
    0x28086d4: mov    esi,ebp
    0x28086d6: call   1f0f480 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::Free(unsigned int)@plt>
    0x28086db: mov    rdi,rbx
    0x28086de: call   1e94a00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::size() const@plt>
    0x28086e3: test   eax,eax
    0x28086e5: je     28086ee
    0x28086e7: add    rsp,0x8
    0x28086eb: pop    rbx
    0x28086ec: pop    rbp
    0x28086ed: ret
    0x28086ee: mov    rdi,rbx
    0x28086f1: call   1f56f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::entry_size() const@plt>
    0x28086f6: mov    edi,eax
    0x28086f8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x28086fd: mov    rdi,rbx
    0x2808700: mov    esi,eax
    0x2808702: add    rsp,0x8
    0x2808706: pop    rbx
    0x2808707: pop    rbp
    0x2808708: jmp    1f637e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x28086c0);
}

// XP2 pending 0x280a190
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>">) {
    /* XP2 assembly
    0x280a190: push   rbp
    0x280a191: push   rbx
    0x280a192: push   rax
    0x280a193: mov    ebp,esi
    0x280a195: mov    rbx,rdi
    0x280a198: call   1ece140 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::is_element_valid(unsigned int) const@plt>
    0x280a19d: test   al,al
    0x280a19f: je     280a1b7
    0x280a1a1: mov    rdi,rbx
    0x280a1a4: mov    esi,ebp
    0x280a1a6: call   1e7d490 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::Free(unsigned int)@plt>
    0x280a1ab: mov    rdi,rbx
    0x280a1ae: call   1e7fba0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::size() const@plt>
    0x280a1b3: test   eax,eax
    0x280a1b5: je     280a1be
    0x280a1b7: add    rsp,0x8
    0x280a1bb: pop    rbx
    0x280a1bc: pop    rbp
    0x280a1bd: ret
    0x280a1be: mov    rdi,rbx
    0x280a1c1: call   1f5cfb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::entry_size() const@plt>
    0x280a1c6: mov    edi,eax
    0x280a1c8: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x280a1cd: mov    rdi,rbx
    0x280a1d0: mov    esi,eax
    0x280a1d2: add    rsp,0x8
    0x280a1d6: pop    rbx
    0x280a1d7: pop    rbp
    0x280a1d8: jmp    1e616c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x280a190);
}

// XP2 pending 0x2815d60
void EventStreamPolicy::FreeNode(xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>"> & kInstances, unsigned int uiID, xp2::Specialization<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>">) {
    /* XP2 assembly
    0x2815d60: push   rbp
    0x2815d61: push   rbx
    0x2815d62: push   rax
    0x2815d63: mov    ebp,esi
    0x2815d65: mov    rbx,rdi
    0x2815d68: call   1e413d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::is_element_valid(unsigned int) const@plt>
    0x2815d6d: test   al,al
    0x2815d6f: je     2815d87
    0x2815d71: mov    rdi,rbx
    0x2815d74: mov    esi,ebp
    0x2815d76: call   1edcf30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::Free(unsigned int)@plt>
    0x2815d7b: mov    rdi,rbx
    0x2815d7e: call   1f48f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::size() const@plt>
    0x2815d83: test   eax,eax
    0x2815d85: je     2815d8e
    0x2815d87: add    rsp,0x8
    0x2815d8b: pop    rbx
    0x2815d8c: pop    rbp
    0x2815d8d: ret
    0x2815d8e: mov    rdi,rbx
    0x2815d91: call   1f471c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::entry_size() const@plt>
    0x2815d96: mov    edi,eax
    0x2815d98: call   1e88450 <GameCore::Cache::Dispatcher::GetMaxIdleReserveEntries(unsigned int)@plt>
    0x2815d9d: mov    rdi,rbx
    0x2815da0: mov    esi,eax
    0x2815da2: add    rsp,0x8
    0x2815da6: pop    rbx
    0x2815da7: pop    rbp
    0x2815da8: jmp    1e245b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::max_reserve(unsigned int)@plt>
    */
    xp2::unimplemented(0x2815d60);
}

} // namespace xp2::GameCore::Cache
