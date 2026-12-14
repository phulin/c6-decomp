
#if 0 // XP2 scaffold
// GameCore::XP2::Reporting::Notification::Manager
// XP2 pending 0x2d7be20
GameCore::XP2::Reporting::Notification::Manager::~Manager() {
    /* XP2 assembly
    0x2d7be20: push   rbx
    0x2d7be21: mov    rbx,rdi
    0x2d7be24: call   1ee62f0 <GameCore::Reporting::Notification::Manager::~Manager()@plt>
    0x2d7be29: mov    rdi,rbx
    0x2d7be2c: pop    rbx
    0x2d7be2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d7be20";
}
// XP2 pending 0x2d7bbf0
GameCore::XP2::Reporting::Notification::Manager * GameCore::XP2::Reporting::Notification::Manager::CreateComponent() {
    /* XP2 assembly
    0x2d7bbf0: push   rbp
    0x2d7bbf1: push   r14
    0x2d7bbf3: push   rbx
    0x2d7bbf4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d7bbf9: mov    ebp,eax
    0x2d7bbfb: lea    rdx,[rip+0x214ba3]        # 2f907a5 <typeinfo name for GameCore::Map::Territory::Builder* (GameCore::Map::IInstance*)+0x35>
    0x2d7bc02: mov    edi,0x240
    0x2d7bc07: mov    ecx,0x36
    0x2d7bc0c: mov    r8d,0x33
    0x2d7bc12: xor    r9d,r9d
    0x2d7bc15: mov    esi,ebp
    0x2d7bc17: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d7bc1c: mov    rbx,rax
    0x2d7bc1f: mov    rdi,rbx
    0x2d7bc22: call   1f20780 <GameCore::XP2::Reporting::Notification::Manager::Manager()@plt>
    0x2d7bc27: mov    rax,rbx
    0x2d7bc2a: pop    rbx
    0x2d7bc2b: pop    r14
    0x2d7bc2d: pop    rbp
    0x2d7bc2e: ret
    0x2d7bc2f: mov    r14,rax
    0x2d7bc32: lea    rdx,[rip+0x214b6c]        # 2f907a5 <typeinfo name for GameCore::Map::Territory::Builder* (GameCore::Map::IInstance*)+0x35>
    0x2d7bc39: mov    ecx,0x36
    0x2d7bc3e: mov    r8d,0x33
    0x2d7bc44: xor    r9d,r9d
    0x2d7bc47: mov    rdi,rbx
    0x2d7bc4a: mov    esi,ebp
    0x2d7bc4c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d7bc51: mov    rdi,r14
    0x2d7bc54: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d7bbf0";
}
// XP2 pending 0x2d7bc60
GameCore::XP2::Reporting::Notification::Manager::Manager() {
    /* XP2 assembly
    0x2d7bc60: push   rbx
    0x2d7bc61: mov    rbx,rdi
    0x2d7bc64: call   1ed2be0 <GameCore::Reporting::Notification::Manager::Manager()@plt>
    0x2d7bc69: mov    rax,QWORD PTR [rip+0xd9e2b8]        # 3b19f28 <vtable for GameCore::XP2::Reporting::Notification::Manager+0x1e8d8>
    0x2d7bc70: add    rax,0x10
    0x2d7bc74: mov    QWORD PTR [rbx],rax
    0x2d7bc77: pop    rbx
    0x2d7bc78: ret
    */
    throw "TODO: reconstruct 0x2d7bc60";
}
// XP2 pending 0x2d7bc80
void GameCore::XP2::Reporting::Notification::Manager::RegisterNotifications() {
    /* XP2 assembly
    0x2d7bc80: push   rax
    0x2d7bc81: call   1e235f0 <GameCore::Reporting::Notification::Manager::RegisterNotifications()@plt>
    0x2d7bc86: call   1e31af0 <GameCore::Reporting::Notification::ChooseArtifactPlayer::Register()@plt>
    0x2d7bc8b: call   1f48c00 <GameCore::Reporting::Notification::ChooseBelief::Register()@plt>
    0x2d7bc90: call   1e9b350 <GameCore::Reporting::Notification::ChooseCityProduction::Register()@plt>
    0x2d7bc95: call   1ead290 <GameCore::Reporting::Notification::ChooseDragnetPriority::Register()@plt>
    0x2d7bc9a: call   1f7b1e0 <GameCore::Reporting::Notification::ChooseEscapeRoute::Register()@plt>
    0x2d7bc9f: call   1f31fe0 <GameCore::Reporting::Notification::ChoosePantheon::Register()@plt>
    0x2d7bca4: call   1fb2b00 <GameCore::Reporting::Notification::ChooseReligion::Register()@plt>
    0x2d7bca9: call   1ee9d20 <GameCore::Reporting::Notification::ChooseTech::Register()@plt>
    0x2d7bcae: call   1eb78d0 <GameCore::Reporting::Notification::ClaimGreatPerson::Register()@plt>
    0x2d7bcb3: call   1e8a720 <GameCore::Reporting::Notification::CommandUnits::Register()@plt>
    0x2d7bcb8: call   1f1cf10 <GameCore::Reporting::Notification::CityRangeAttack::Register()@plt>
    0x2d7bcbd: call   1e1c840 <GameCore::Reporting::Notification::FillCivicSlot::Register()@plt>
    0x2d7bcc2: call   1f12460 <GameCore::Reporting::Notification::ConsiderGovernmentChange::Register()@plt>
    0x2d7bcc7: call   1f764a0 <GameCore::Reporting::Notification::ConsiderRazeCity::Register()@plt>
    0x2d7bccc: call   1eae5d0 <GameCore::Reporting::Notification::ChooseCivic::Register()@plt>
    0x2d7bcd1: call   1e37cf0 <GameCore::Reporting::Notification::GiveInfluenceToken::Register()@plt>
    0x2d7bcd6: call   1f64fe0 <GameCore::Reporting::Notification::PromoteUnit::Register()@plt>
    0x2d7bcdb: call   1ea2ce0 <GameCore::Reporting::Notification::DiplomacySession::Register()@plt>
    0x2d7bce0: call   1f92410 <GameCore::Reporting::Notification::PlayerDefeated::Register()@plt>
    0x2d7bce5: call   1ef02c0 <GameCore::Reporting::Notification::ReciprocalPlayer::Register()@plt>
    0x2d7bcea: call   1e7ce30 <GameCore::Reporting::Notification::BoostCivic::Register()@plt>
    0x2d7bcef: call   1ef70f0 <GameCore::Reporting::Notification::BoostTech::Register()@plt>
    0x2d7bcf4: call   1f3f5a0 <GameCore::Reporting::Notification::CivicDiscovered::Register()@plt>
    0x2d7bcf9: call   1f49970 <GameCore::Reporting::Notification::TechDiscovered::Register()@plt>
    0x2d7bcfe: call   1f0e700 <GameCore::Reporting::Notification::PrideMomentRecorded::Register()@plt>
    0x2d7bd03: call   1f4ee70 <GameCore::Reporting::Notification::GovernorAppointment::Register()@plt>
    0x2d7bd08: call   1fad820 <GameCore::Reporting::Notification::GovernorOpportunity::Register()@plt>
    0x2d7bd0d: call   1ec0570 <GameCore::Reporting::Notification::GovernorPromotionNotification::Register()@plt>
    0x2d7bd12: call   1f37c30 <GameCore::Reporting::Notification::GovernorIdleNotification::Register()@plt>
    0x2d7bd17: call   1f23f10 <GameCore::Reporting::Notification::ConsiderDisloyalCity::Register()@plt>
    0x2d7bd1c: call   1f77fc0 <GameCore::Reporting::Notification::AcknowledgeEmergency::Register()@plt>
    0x2d7bd21: call   1f38570 <GameCore::Reporting::Notification::EmergencyHappenings::Register()@plt>
    0x2d7bd26: call   1eb5c20 <GameCore::Reporting::Notification::CommemorationAvailable::Register()@plt>
    0x2d7bd2b: call   1f65010 <GameCore::Reporting::Notification::DedicationQuest::Register()@plt>
    0x2d7bd30: call   1e0bee0 <GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Register()@plt>
    0x2d7bd35: call   1e74180 <GameCore::Reporting::Notification::ConsiderCongress::Register()@plt>
    0x2d7bd3a: call   1ef12c0 <GameCore::Reporting::Notification::CongressInSession::Register()@plt>
    0x2d7bd3f: pop    rax
    0x2d7bd40: jmp    1e232b0 <GameCore::Reporting::Notification::CongressResults::Register()@plt>
    */
    throw "TODO: reconstruct 0x2d7bc80";
}
#endif // XP2 scaffold
