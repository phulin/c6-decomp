
#if 0 // XP2 scaffold
// GameEffects::IModifierObject
// XP2 pending 0x241cd60
GameEffects::IModifierObject::IModifierObject() {
    /* XP2 assembly
    0x241cd60: xorps  xmm0,xmm0
    0x241cd63: movups XMMWORD PTR [rdi+0x8],xmm0
    0x241cd67: mov    rax,QWORD PTR [rip+0x16ee042]        # 3b0adb0 <vtable for GameEffects::IModifierObject+0x9a9e8>
    0x241cd6e: add    rax,0x10
    0x241cd72: mov    QWORD PTR [rdi],rax
    0x241cd75: ret
    */
    throw "TODO: reconstruct 0x241cd60";
}
// XP2 pending 0x2439e10
GameEffects::IModifierObject::~IModifierObject() {
    /* XP2 assembly
    0x2439e10: add    rdi,0x8
    0x2439e14: jmp    1f689e0 <std::__1::weak_ptr<GameEffects::IModifierObject>::~weak_ptr()@plt>
    */
    throw "TODO: reconstruct 0x2439e10";
}
// XP2 pending 0x2439e20
GameEffects::IModifierObject::~IModifierObject() {
    /* XP2 assembly
    0x2439e20: ud2
    */
    throw "TODO: reconstruct 0x2439e20";
}
// XP2 pending 0x241f180
GameEffects::ICityInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::ICityInterface>() {
    /* XP2 assembly
    0x241f180: push   r14
    0x241f182: push   rbx
    0x241f183: sub    rsp,0x18
    0x241f187: mov    rbx,rdi
    0x241f18a: mov    rax,QWORD PTR [rbx]
    0x241f18d: mov    r14,QWORD PTR [rax+0x18]
    0x241f191: call   1e44020 <GameEffects::ICityInterface::GetInterfaceTypeId()@plt>
    0x241f196: mov    QWORD PTR [rsp+0x8],rax
    0x241f19b: mov    QWORD PTR [rsp+0x10],rdx
    0x241f1a0: lea    rsi,[rsp+0x8]
    0x241f1a5: mov    edx,0x1
    0x241f1aa: mov    rdi,rbx
    0x241f1ad: call   r14
    0x241f1b0: add    rsp,0x18
    0x241f1b4: pop    rbx
    0x241f1b5: pop    r14
    0x241f1b7: ret
    */
    throw "TODO: reconstruct 0x241f180";
}
// XP2 pending 0x241f270
GameEffects::ITeamInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>() {
    /* XP2 assembly
    0x241f270: push   r14
    0x241f272: push   rbx
    0x241f273: sub    rsp,0x18
    0x241f277: mov    rbx,rdi
    0x241f27a: mov    rax,QWORD PTR [rbx]
    0x241f27d: mov    r14,QWORD PTR [rax+0x18]
    0x241f281: call   1f1c300 <GameEffects::ITeamInterface::GetInterfaceTypeId()@plt>
    0x241f286: mov    QWORD PTR [rsp+0x8],rax
    0x241f28b: mov    QWORD PTR [rsp+0x10],rdx
    0x241f290: lea    rsi,[rsp+0x8]
    0x241f295: mov    edx,0x1
    0x241f29a: mov    rdi,rbx
    0x241f29d: call   r14
    0x241f2a0: add    rsp,0x18
    0x241f2a4: pop    rbx
    0x241f2a5: pop    r14
    0x241f2a7: ret
    */
    throw "TODO: reconstruct 0x241f270";
}
// XP2 pending 0x241f3a0
GameEffects::IPlayerInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>() {
    /* XP2 assembly
    0x241f3a0: push   r14
    0x241f3a2: push   rbx
    0x241f3a3: sub    rsp,0x18
    0x241f3a7: mov    rbx,rdi
    0x241f3aa: mov    rax,QWORD PTR [rbx]
    0x241f3ad: mov    r14,QWORD PTR [rax+0x18]
    0x241f3b1: call   1edf040 <GameEffects::IPlayerInterface::GetInterfaceTypeId()@plt>
    0x241f3b6: mov    QWORD PTR [rsp+0x8],rax
    0x241f3bb: mov    QWORD PTR [rsp+0x10],rdx
    0x241f3c0: lea    rsi,[rsp+0x8]
    0x241f3c5: mov    edx,0x1
    0x241f3ca: mov    rdi,rbx
    0x241f3cd: call   r14
    0x241f3d0: add    rsp,0x18
    0x241f3d4: pop    rbx
    0x241f3d5: pop    r14
    0x241f3d7: ret
    */
    throw "TODO: reconstruct 0x241f3a0";
}
// XP2 pending 0x241f420
GameEffects::IUnitInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IUnitInterface>() {
    /* XP2 assembly
    0x241f420: push   r14
    0x241f422: push   rbx
    0x241f423: sub    rsp,0x18
    0x241f427: mov    rbx,rdi
    0x241f42a: mov    rax,QWORD PTR [rbx]
    0x241f42d: mov    r14,QWORD PTR [rax+0x18]
    0x241f431: call   1e01600 <GameEffects::IUnitInterface::GetInterfaceTypeId()@plt>
    0x241f436: mov    QWORD PTR [rsp+0x8],rax
    0x241f43b: mov    QWORD PTR [rsp+0x10],rdx
    0x241f440: lea    rsi,[rsp+0x8]
    0x241f445: mov    edx,0x1
    0x241f44a: mov    rdi,rbx
    0x241f44d: call   r14
    0x241f450: add    rsp,0x18
    0x241f454: pop    rbx
    0x241f455: pop    r14
    0x241f457: ret
    */
    throw "TODO: reconstruct 0x241f420";
}
// XP2 pending 0x241f4a0
GameEffects::IProposedCombatInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IProposedCombatInterface>() {
    /* XP2 assembly
    0x241f4a0: push   r14
    0x241f4a2: push   rbx
    0x241f4a3: sub    rsp,0x18
    0x241f4a7: mov    rbx,rdi
    0x241f4aa: mov    rax,QWORD PTR [rbx]
    0x241f4ad: mov    r14,QWORD PTR [rax+0x18]
    0x241f4b1: call   1f907d0 <GameEffects::IProposedCombatInterface::GetInterfaceTypeId()@plt>
    0x241f4b6: mov    QWORD PTR [rsp+0x8],rax
    0x241f4bb: mov    QWORD PTR [rsp+0x10],rdx
    0x241f4c0: lea    rsi,[rsp+0x8]
    0x241f4c5: mov    edx,0x1
    0x241f4ca: mov    rdi,rbx
    0x241f4cd: call   r14
    0x241f4d0: add    rsp,0x18
    0x241f4d4: pop    rbx
    0x241f4d5: pop    r14
    0x241f4d7: ret
    */
    throw "TODO: reconstruct 0x241f4a0";
}
// XP2 pending 0x241f640
GameEffects::IPlotInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IPlotInterface>() {
    /* XP2 assembly
    0x241f640: push   r14
    0x241f642: push   rbx
    0x241f643: sub    rsp,0x18
    0x241f647: mov    rbx,rdi
    0x241f64a: mov    rax,QWORD PTR [rbx]
    0x241f64d: mov    r14,QWORD PTR [rax+0x18]
    0x241f651: call   1e6c760 <GameEffects::IPlotInterface::GetInterfaceTypeId()@plt>
    0x241f656: mov    QWORD PTR [rsp+0x8],rax
    0x241f65b: mov    QWORD PTR [rsp+0x10],rdx
    0x241f660: lea    rsi,[rsp+0x8]
    0x241f665: mov    edx,0x1
    0x241f66a: mov    rdi,rbx
    0x241f66d: call   r14
    0x241f670: add    rsp,0x18
    0x241f674: pop    rbx
    0x241f675: pop    r14
    0x241f677: ret
    */
    throw "TODO: reconstruct 0x241f640";
}
// XP2 pending 0x241f680
GameEffects::IPlotYieldsInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IPlotYieldsInterface>() {
    /* XP2 assembly
    0x241f680: push   r14
    0x241f682: push   rbx
    0x241f683: sub    rsp,0x18
    0x241f687: mov    rbx,rdi
    0x241f68a: mov    rax,QWORD PTR [rbx]
    0x241f68d: mov    r14,QWORD PTR [rax+0x18]
    0x241f691: call   1ee7310 <GameEffects::IPlotYieldsInterface::GetInterfaceTypeId()@plt>
    0x241f696: mov    QWORD PTR [rsp+0x8],rax
    0x241f69b: mov    QWORD PTR [rsp+0x10],rdx
    0x241f6a0: lea    rsi,[rsp+0x8]
    0x241f6a5: mov    edx,0x1
    0x241f6aa: mov    rdi,rbx
    0x241f6ad: call   r14
    0x241f6b0: add    rsp,0x18
    0x241f6b4: pop    rbx
    0x241f6b5: pop    r14
    0x241f6b7: ret
    */
    throw "TODO: reconstruct 0x241f680";
}
// XP2 pending 0x2421a20
GameEffects::IGameInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>() {
    /* XP2 assembly
    0x2421a20: push   r14
    0x2421a22: push   rbx
    0x2421a23: sub    rsp,0x18
    0x2421a27: mov    rbx,rdi
    0x2421a2a: mov    rax,QWORD PTR [rbx]
    0x2421a2d: mov    r14,QWORD PTR [rax+0x18]
    0x2421a31: call   1f78770 <GameEffects::IGameInterface::GetInterfaceTypeId()@plt>
    0x2421a36: mov    QWORD PTR [rsp+0x8],rax
    0x2421a3b: mov    QWORD PTR [rsp+0x10],rdx
    0x2421a40: lea    rsi,[rsp+0x8]
    0x2421a45: mov    edx,0x1
    0x2421a4a: mov    rdi,rbx
    0x2421a4d: call   r14
    0x2421a50: add    rsp,0x18
    0x2421a54: pop    rbx
    0x2421a55: pop    r14
    0x2421a57: ret
    */
    throw "TODO: reconstruct 0x2421a20";
}
// XP2 pending 0x2423440
GameEffects::IBeliefInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IBeliefInterface>() {
    /* XP2 assembly
    0x2423440: push   r14
    0x2423442: push   rbx
    0x2423443: sub    rsp,0x18
    0x2423447: mov    rbx,rdi
    0x242344a: mov    rax,QWORD PTR [rbx]
    0x242344d: mov    r14,QWORD PTR [rax+0x18]
    0x2423451: call   1e75790 <GameEffects::IBeliefInterface::GetInterfaceTypeId()@plt>
    0x2423456: mov    QWORD PTR [rsp+0x8],rax
    0x242345b: mov    QWORD PTR [rsp+0x10],rdx
    0x2423460: lea    rsi,[rsp+0x8]
    0x2423465: mov    edx,0x1
    0x242346a: mov    rdi,rbx
    0x242346d: call   r14
    0x2423470: add    rsp,0x18
    0x2423474: pop    rbx
    0x2423475: pop    r14
    0x2423477: ret
    */
    throw "TODO: reconstruct 0x2423440";
}
// XP2 pending 0x2423a20
GameEffects::IDistrictInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IDistrictInterface>() {
    /* XP2 assembly
    0x2423a20: push   r14
    0x2423a22: push   rbx
    0x2423a23: sub    rsp,0x18
    0x2423a27: mov    rbx,rdi
    0x2423a2a: mov    rax,QWORD PTR [rbx]
    0x2423a2d: mov    r14,QWORD PTR [rax+0x18]
    0x2423a31: call   1e04060 <GameEffects::IDistrictInterface::GetInterfaceTypeId()@plt>
    0x2423a36: mov    QWORD PTR [rsp+0x8],rax
    0x2423a3b: mov    QWORD PTR [rsp+0x10],rdx
    0x2423a40: lea    rsi,[rsp+0x8]
    0x2423a45: mov    edx,0x1
    0x2423a4a: mov    rdi,rbx
    0x2423a4d: call   r14
    0x2423a50: add    rsp,0x18
    0x2423a54: pop    rbx
    0x2423a55: pop    r14
    0x2423a57: ret
    */
    throw "TODO: reconstruct 0x2423a20";
}
// XP2 pending 0x2424fb0
GameEffects::ICombatResultsInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::ICombatResultsInterface>() {
    /* XP2 assembly
    0x2424fb0: push   r14
    0x2424fb2: push   rbx
    0x2424fb3: sub    rsp,0x18
    0x2424fb7: mov    rbx,rdi
    0x2424fba: mov    rax,QWORD PTR [rbx]
    0x2424fbd: mov    r14,QWORD PTR [rax+0x18]
    0x2424fc1: call   1f722c0 <GameEffects::ICombatResultsInterface::GetInterfaceTypeId()@plt>
    0x2424fc6: mov    QWORD PTR [rsp+0x8],rax
    0x2424fcb: mov    QWORD PTR [rsp+0x10],rdx
    0x2424fd0: lea    rsi,[rsp+0x8]
    0x2424fd5: mov    edx,0x1
    0x2424fda: mov    rdi,rbx
    0x2424fdd: call   r14
    0x2424fe0: add    rsp,0x18
    0x2424fe4: pop    rbx
    0x2424fe5: pop    r14
    0x2424fe7: ret
    */
    throw "TODO: reconstruct 0x2424fb0";
}
// XP2 pending 0x2426330
GameEffects::IReligionInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IReligionInterface>() {
    /* XP2 assembly
    0x2426330: push   r14
    0x2426332: push   rbx
    0x2426333: sub    rsp,0x18
    0x2426337: mov    rbx,rdi
    0x242633a: mov    rax,QWORD PTR [rbx]
    0x242633d: mov    r14,QWORD PTR [rax+0x18]
    0x2426341: call   1ee5740 <GameEffects::IReligionInterface::GetInterfaceTypeId()@plt>
    0x2426346: mov    QWORD PTR [rsp+0x8],rax
    0x242634b: mov    QWORD PTR [rsp+0x10],rdx
    0x2426350: lea    rsi,[rsp+0x8]
    0x2426355: mov    edx,0x1
    0x242635a: mov    rdi,rbx
    0x242635d: call   r14
    0x2426360: add    rsp,0x18
    0x2426364: pop    rbx
    0x2426365: pop    r14
    0x2426367: ret
    */
    throw "TODO: reconstruct 0x2426330";
}
// XP2 pending 0x2427380
GameEffects::IRandomInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IRandomInterface>() {
    /* XP2 assembly
    0x2427380: push   r14
    0x2427382: push   rbx
    0x2427383: sub    rsp,0x18
    0x2427387: mov    rbx,rdi
    0x242738a: mov    rax,QWORD PTR [rbx]
    0x242738d: mov    r14,QWORD PTR [rax+0x18]
    0x2427391: call   1e59be0 <GameEffects::IRandomInterface::GetInterfaceTypeId()@plt>
    0x2427396: mov    QWORD PTR [rsp+0x8],rax
    0x242739b: mov    QWORD PTR [rsp+0x10],rdx
    0x24273a0: lea    rsi,[rsp+0x8]
    0x24273a5: mov    edx,0x1
    0x24273aa: mov    rdi,rbx
    0x24273ad: call   r14
    0x24273b0: add    rsp,0x18
    0x24273b4: pop    rbx
    0x24273b5: pop    r14
    0x24273b7: ret
    */
    throw "TODO: reconstruct 0x2427380";
}
// XP2 pending 0x2427880
GameEffects::IUnitDeathInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IUnitDeathInterface>() {
    /* XP2 assembly
    0x2427880: push   r14
    0x2427882: push   rbx
    0x2427883: sub    rsp,0x18
    0x2427887: mov    rbx,rdi
    0x242788a: mov    rax,QWORD PTR [rbx]
    0x242788d: mov    r14,QWORD PTR [rax+0x18]
    0x2427891: call   1e88ef0 <GameEffects::IUnitDeathInterface::GetInterfaceTypeId()@plt>
    0x2427896: mov    QWORD PTR [rsp+0x8],rax
    0x242789b: mov    QWORD PTR [rsp+0x10],rdx
    0x24278a0: lea    rsi,[rsp+0x8]
    0x24278a5: mov    edx,0x1
    0x24278aa: mov    rdi,rbx
    0x24278ad: call   r14
    0x24278b0: add    rsp,0x18
    0x24278b4: pop    rbx
    0x24278b5: pop    r14
    0x24278b7: ret
    */
    throw "TODO: reconstruct 0x2427880";
}
// XP2 pending 0x2427cf0
GameEffects::IAllianceInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IAllianceInterface>() {
    /* XP2 assembly
    0x2427cf0: push   r14
    0x2427cf2: push   rbx
    0x2427cf3: sub    rsp,0x18
    0x2427cf7: mov    rbx,rdi
    0x2427cfa: mov    rax,QWORD PTR [rbx]
    0x2427cfd: mov    r14,QWORD PTR [rax+0x18]
    0x2427d01: call   1e38240 <GameEffects::IAllianceInterface::GetInterfaceTypeId()@plt>
    0x2427d06: mov    QWORD PTR [rsp+0x8],rax
    0x2427d0b: mov    QWORD PTR [rsp+0x10],rdx
    0x2427d10: lea    rsi,[rsp+0x8]
    0x2427d15: mov    edx,0x1
    0x2427d1a: mov    rdi,rbx
    0x2427d1d: call   r14
    0x2427d20: add    rsp,0x18
    0x2427d24: pop    rbx
    0x2427d25: pop    r14
    0x2427d27: ret
    */
    throw "TODO: reconstruct 0x2427cf0";
}
// XP2 pending 0x2427ef0
GameEffects::IEmergencyInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IEmergencyInterface>() {
    /* XP2 assembly
    0x2427ef0: push   r14
    0x2427ef2: push   rbx
    0x2427ef3: sub    rsp,0x18
    0x2427ef7: mov    rbx,rdi
    0x2427efa: mov    rax,QWORD PTR [rbx]
    0x2427efd: mov    r14,QWORD PTR [rax+0x18]
    0x2427f01: call   1e19670 <GameEffects::IEmergencyInterface::GetInterfaceTypeId()@plt>
    0x2427f06: mov    QWORD PTR [rsp+0x8],rax
    0x2427f0b: mov    QWORD PTR [rsp+0x10],rdx
    0x2427f10: lea    rsi,[rsp+0x8]
    0x2427f15: mov    edx,0x1
    0x2427f1a: mov    rdi,rbx
    0x2427f1d: call   r14
    0x2427f20: add    rsp,0x18
    0x2427f24: pop    rbx
    0x2427f25: pop    r14
    0x2427f27: ret
    */
    throw "TODO: reconstruct 0x2427ef0";
}
// XP2 pending 0x2429510
GameEffects::IGovernorInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::IGovernorInterface>() {
    /* XP2 assembly
    0x2429510: push   r14
    0x2429512: push   rbx
    0x2429513: sub    rsp,0x18
    0x2429517: mov    rbx,rdi
    0x242951a: mov    rax,QWORD PTR [rbx]
    0x242951d: mov    r14,QWORD PTR [rax+0x18]
    0x2429521: call   1f89bb0 <GameEffects::IGovernorInterface::GetInterfaceTypeId()@plt>
    0x2429526: mov    QWORD PTR [rsp+0x8],rax
    0x242952b: mov    QWORD PTR [rsp+0x10],rdx
    0x2429530: lea    rsi,[rsp+0x8]
    0x2429535: mov    edx,0x1
    0x242953a: mov    rdi,rbx
    0x242953d: call   r14
    0x2429540: add    rsp,0x18
    0x2429544: pop    rbx
    0x2429545: pop    r14
    0x2429547: ret
    */
    throw "TODO: reconstruct 0x2429510";
}
// XP2 pending 0x24296b0
GameEffects::ITradeRouteInterface * GameEffects::IModifierObject::QueryInterface<GameEffects::ITradeRouteInterface>() {
    /* XP2 assembly
    0x24296b0: push   r14
    0x24296b2: push   rbx
    0x24296b3: sub    rsp,0x18
    0x24296b7: mov    rbx,rdi
    0x24296ba: mov    rax,QWORD PTR [rbx]
    0x24296bd: mov    r14,QWORD PTR [rax+0x18]
    0x24296c1: call   1fa8560 <GameEffects::ITradeRouteInterface::GetInterfaceTypeId()@plt>
    0x24296c6: mov    QWORD PTR [rsp+0x8],rax
    0x24296cb: mov    QWORD PTR [rsp+0x10],rdx
    0x24296d0: lea    rsi,[rsp+0x8]
    0x24296d5: mov    edx,0x1
    0x24296da: mov    rdi,rbx
    0x24296dd: call   r14
    0x24296e0: add    rsp,0x18
    0x24296e4: pop    rbx
    0x24296e5: pop    r14
    0x24296e7: ret
    */
    throw "TODO: reconstruct 0x24296b0";
}
// XP2 pending 0x241ee30
GameEffects::ICityInterface * GameEffects::IModifierObject::TryQueryInterface<GameEffects::ICityInterface>() {
    /* XP2 assembly
    0x241ee30: push   r14
    0x241ee32: push   rbx
    0x241ee33: sub    rsp,0x18
    0x241ee37: mov    rbx,rdi
    0x241ee3a: mov    rax,QWORD PTR [rbx]
    0x241ee3d: mov    r14,QWORD PTR [rax+0x18]
    0x241ee41: call   1e44020 <GameEffects::ICityInterface::GetInterfaceTypeId()@plt>
    0x241ee46: mov    QWORD PTR [rsp+0x8],rax
    0x241ee4b: mov    QWORD PTR [rsp+0x10],rdx
    0x241ee50: lea    rsi,[rsp+0x8]
    0x241ee55: xor    edx,edx
    0x241ee57: mov    rdi,rbx
    0x241ee5a: call   r14
    0x241ee5d: add    rsp,0x18
    0x241ee61: pop    rbx
    0x241ee62: pop    r14
    0x241ee64: ret
    */
    throw "TODO: reconstruct 0x241ee30";
}
// XP2 pending 0x241ee70
GameEffects::IDistrictInterface * GameEffects::IModifierObject::TryQueryInterface<GameEffects::IDistrictInterface>() {
    /* XP2 assembly
    0x241ee70: push   r14
    0x241ee72: push   rbx
    0x241ee73: sub    rsp,0x18
    0x241ee77: mov    rbx,rdi
    0x241ee7a: mov    rax,QWORD PTR [rbx]
    0x241ee7d: mov    r14,QWORD PTR [rax+0x18]
    0x241ee81: call   1e04060 <GameEffects::IDistrictInterface::GetInterfaceTypeId()@plt>
    0x241ee86: mov    QWORD PTR [rsp+0x8],rax
    0x241ee8b: mov    QWORD PTR [rsp+0x10],rdx
    0x241ee90: lea    rsi,[rsp+0x8]
    0x241ee95: xor    edx,edx
    0x241ee97: mov    rdi,rbx
    0x241ee9a: call   r14
    0x241ee9d: add    rsp,0x18
    0x241eea1: pop    rbx
    0x241eea2: pop    r14
    0x241eea4: ret
    */
    throw "TODO: reconstruct 0x241ee70";
}
// XP2 pending 0x241eeb0
GameEffects::IPlayerInterface * GameEffects::IModifierObject::TryQueryInterface<GameEffects::IPlayerInterface>() {
    /* XP2 assembly
    0x241eeb0: push   r14
    0x241eeb2: push   rbx
    0x241eeb3: sub    rsp,0x18
    0x241eeb7: mov    rbx,rdi
    0x241eeba: mov    rax,QWORD PTR [rbx]
    0x241eebd: mov    r14,QWORD PTR [rax+0x18]
    0x241eec1: call   1edf040 <GameEffects::IPlayerInterface::GetInterfaceTypeId()@plt>
    0x241eec6: mov    QWORD PTR [rsp+0x8],rax
    0x241eecb: mov    QWORD PTR [rsp+0x10],rdx
    0x241eed0: lea    rsi,[rsp+0x8]
    0x241eed5: xor    edx,edx
    0x241eed7: mov    rdi,rbx
    0x241eeda: call   r14
    0x241eedd: add    rsp,0x18
    0x241eee1: pop    rbx
    0x241eee2: pop    r14
    0x241eee4: ret
    */
    throw "TODO: reconstruct 0x241eeb0";
}
// XP2 pending 0x241eef0
GameEffects::IUnitInterface * GameEffects::IModifierObject::TryQueryInterface<GameEffects::IUnitInterface>() {
    /* XP2 assembly
    0x241eef0: push   r14
    0x241eef2: push   rbx
    0x241eef3: sub    rsp,0x18
    0x241eef7: mov    rbx,rdi
    0x241eefa: mov    rax,QWORD PTR [rbx]
    0x241eefd: mov    r14,QWORD PTR [rax+0x18]
    0x241ef01: call   1e01600 <GameEffects::IUnitInterface::GetInterfaceTypeId()@plt>
    0x241ef06: mov    QWORD PTR [rsp+0x8],rax
    0x241ef0b: mov    QWORD PTR [rsp+0x10],rdx
    0x241ef10: lea    rsi,[rsp+0x8]
    0x241ef15: xor    edx,edx
    0x241ef17: mov    rdi,rbx
    0x241ef1a: call   r14
    0x241ef1d: add    rsp,0x18
    0x241ef21: pop    rbx
    0x241ef22: pop    r14
    0x241ef24: ret
    */
    throw "TODO: reconstruct 0x241eef0";
}
// XP2 pending 0x2424af0
GameEffects::IProposedCombatInterface * GameEffects::IModifierObject::TryQueryInterface<GameEffects::IProposedCombatInterface>() {
    /* XP2 assembly
    0x2424af0: push   r14
    0x2424af2: push   rbx
    0x2424af3: sub    rsp,0x18
    0x2424af7: mov    rbx,rdi
    0x2424afa: mov    rax,QWORD PTR [rbx]
    0x2424afd: mov    r14,QWORD PTR [rax+0x18]
    0x2424b01: call   1f907d0 <GameEffects::IProposedCombatInterface::GetInterfaceTypeId()@plt>
    0x2424b06: mov    QWORD PTR [rsp+0x8],rax
    0x2424b0b: mov    QWORD PTR [rsp+0x10],rdx
    0x2424b10: lea    rsi,[rsp+0x8]
    0x2424b15: xor    edx,edx
    0x2424b17: mov    rdi,rbx
    0x2424b1a: call   r14
    0x2424b1d: add    rsp,0x18
    0x2424b21: pop    rbx
    0x2424b22: pop    r14
    0x2424b24: ret
    */
    throw "TODO: reconstruct 0x2424af0";
}
// XP2 pending 0x2424c50
GameEffects::IReligionInterface * GameEffects::IModifierObject::TryQueryInterface<GameEffects::IReligionInterface>() {
    /* XP2 assembly
    0x2424c50: push   r14
    0x2424c52: push   rbx
    0x2424c53: sub    rsp,0x18
    0x2424c57: mov    rbx,rdi
    0x2424c5a: mov    rax,QWORD PTR [rbx]
    0x2424c5d: mov    r14,QWORD PTR [rax+0x18]
    0x2424c61: call   1ee5740 <GameEffects::IReligionInterface::GetInterfaceTypeId()@plt>
    0x2424c66: mov    QWORD PTR [rsp+0x8],rax
    0x2424c6b: mov    QWORD PTR [rsp+0x10],rdx
    0x2424c70: lea    rsi,[rsp+0x8]
    0x2424c75: xor    edx,edx
    0x2424c77: mov    rdi,rbx
    0x2424c7a: call   r14
    0x2424c7d: add    rsp,0x18
    0x2424c81: pop    rbx
    0x2424c82: pop    r14
    0x2424c84: ret
    */
    throw "TODO: reconstruct 0x2424c50";
}
// XP2 pending 0x2426cc0
GameEffects::IPlotInterface * GameEffects::IModifierObject::TryQueryInterface<GameEffects::IPlotInterface>() {
    /* XP2 assembly
    0x2426cc0: push   r14
    0x2426cc2: push   rbx
    0x2426cc3: sub    rsp,0x18
    0x2426cc7: mov    rbx,rdi
    0x2426cca: mov    rax,QWORD PTR [rbx]
    0x2426ccd: mov    r14,QWORD PTR [rax+0x18]
    0x2426cd1: call   1e6c760 <GameEffects::IPlotInterface::GetInterfaceTypeId()@plt>
    0x2426cd6: mov    QWORD PTR [rsp+0x8],rax
    0x2426cdb: mov    QWORD PTR [rsp+0x10],rdx
    0x2426ce0: lea    rsi,[rsp+0x8]
    0x2426ce5: xor    edx,edx
    0x2426ce7: mov    rdi,rbx
    0x2426cea: call   r14
    0x2426ced: add    rsp,0x18
    0x2426cf1: pop    rbx
    0x2426cf2: pop    r14
    0x2426cf4: ret
    */
    throw "TODO: reconstruct 0x2426cc0";
}
// XP2 pending 0x2426d20
GameEffects::IPlotYieldsInterface * GameEffects::IModifierObject::TryQueryInterface<GameEffects::IPlotYieldsInterface>() {
    /* XP2 assembly
    0x2426d20: push   r14
    0x2426d22: push   rbx
    0x2426d23: sub    rsp,0x18
    0x2426d27: mov    rbx,rdi
    0x2426d2a: mov    rax,QWORD PTR [rbx]
    0x2426d2d: mov    r14,QWORD PTR [rax+0x18]
    0x2426d31: call   1ee7310 <GameEffects::IPlotYieldsInterface::GetInterfaceTypeId()@plt>
    0x2426d36: mov    QWORD PTR [rsp+0x8],rax
    0x2426d3b: mov    QWORD PTR [rsp+0x10],rdx
    0x2426d40: lea    rsi,[rsp+0x8]
    0x2426d45: xor    edx,edx
    0x2426d47: mov    rdi,rbx
    0x2426d4a: call   r14
    0x2426d4d: add    rsp,0x18
    0x2426d51: pop    rbx
    0x2426d52: pop    r14
    0x2426d54: ret
    */
    throw "TODO: reconstruct 0x2426d20";
}
// XP2 pending 0x2427810
GameEffects::IUnitDeathInterface * GameEffects::IModifierObject::TryQueryInterface<GameEffects::IUnitDeathInterface>() {
    /* XP2 assembly
    0x2427810: push   r14
    0x2427812: push   rbx
    0x2427813: sub    rsp,0x18
    0x2427817: mov    rbx,rdi
    0x242781a: mov    rax,QWORD PTR [rbx]
    0x242781d: mov    r14,QWORD PTR [rax+0x18]
    0x2427821: call   1e88ef0 <GameEffects::IUnitDeathInterface::GetInterfaceTypeId()@plt>
    0x2427826: mov    QWORD PTR [rsp+0x8],rax
    0x242782b: mov    QWORD PTR [rsp+0x10],rdx
    0x2427830: lea    rsi,[rsp+0x8]
    0x2427835: xor    edx,edx
    0x2427837: mov    rdi,rbx
    0x242783a: call   r14
    0x242783d: add    rsp,0x18
    0x2427841: pop    rbx
    0x2427842: pop    r14
    0x2427844: ret
    */
    throw "TODO: reconstruct 0x2427810";
}
// XP2 pending 0x2429290
GameEffects::ICombatResultsInterface * GameEffects::IModifierObject::TryQueryInterface<GameEffects::ICombatResultsInterface>() {
    /* XP2 assembly
    0x2429290: push   r14
    0x2429292: push   rbx
    0x2429293: sub    rsp,0x18
    0x2429297: mov    rbx,rdi
    0x242929a: mov    rax,QWORD PTR [rbx]
    0x242929d: mov    r14,QWORD PTR [rax+0x18]
    0x24292a1: call   1f722c0 <GameEffects::ICombatResultsInterface::GetInterfaceTypeId()@plt>
    0x24292a6: mov    QWORD PTR [rsp+0x8],rax
    0x24292ab: mov    QWORD PTR [rsp+0x10],rdx
    0x24292b0: lea    rsi,[rsp+0x8]
    0x24292b5: xor    edx,edx
    0x24292b7: mov    rdi,rbx
    0x24292ba: call   r14
    0x24292bd: add    rsp,0x18
    0x24292c1: pop    rbx
    0x24292c2: pop    r14
    0x24292c4: ret
    */
    throw "TODO: reconstruct 0x2429290";
}
// XP2 pending 0x242acf0
GameEffects::IEmergencyInterface * GameEffects::IModifierObject::TryQueryInterface<GameEffects::IEmergencyInterface>() {
    /* XP2 assembly
    0x242acf0: push   r14
    0x242acf2: push   rbx
    0x242acf3: sub    rsp,0x18
    0x242acf7: mov    rbx,rdi
    0x242acfa: mov    rax,QWORD PTR [rbx]
    0x242acfd: mov    r14,QWORD PTR [rax+0x18]
    0x242ad01: call   1e19670 <GameEffects::IEmergencyInterface::GetInterfaceTypeId()@plt>
    0x242ad06: mov    QWORD PTR [rsp+0x8],rax
    0x242ad0b: mov    QWORD PTR [rsp+0x10],rdx
    0x242ad10: lea    rsi,[rsp+0x8]
    0x242ad15: xor    edx,edx
    0x242ad17: mov    rdi,rbx
    0x242ad1a: call   r14
    0x242ad1d: add    rsp,0x18
    0x242ad21: pop    rbx
    0x242ad22: pop    r14
    0x242ad24: ret
    */
    throw "TODO: reconstruct 0x242acf0";
}
// XP2 pending 0x2be2280
GameEffects::IAllianceInterface * GameEffects::IModifierObject::TryQueryInterface<GameEffects::IAllianceInterface>() {
    /* XP2 assembly
    0x2be2280: push   r14
    0x2be2282: push   rbx
    0x2be2283: sub    rsp,0x18
    0x2be2287: mov    rbx,rdi
    0x2be228a: mov    rax,QWORD PTR [rbx]
    0x2be228d: mov    r14,QWORD PTR [rax+0x18]
    0x2be2291: call   1e38240 <GameEffects::IAllianceInterface::GetInterfaceTypeId()@plt>
    0x2be2296: mov    QWORD PTR [rsp+0x8],rax
    0x2be229b: mov    QWORD PTR [rsp+0x10],rdx
    0x2be22a0: lea    rsi,[rsp+0x8]
    0x2be22a5: xor    edx,edx
    0x2be22a7: mov    rdi,rbx
    0x2be22aa: call   r14
    0x2be22ad: add    rsp,0x18
    0x2be22b1: pop    rbx
    0x2be22b2: pop    r14
    0x2be22b4: ret
    */
    throw "TODO: reconstruct 0x2be2280";
}
#endif // XP2 scaffold
