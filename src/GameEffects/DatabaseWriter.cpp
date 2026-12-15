#include "GameEffects/DatabaseWriter.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x23273c0
DatabaseWriter::DatabaseWriter(Connection* connection) : db(connection) {
    if (!db) return;
    types = (*db)("INSERT OR IGNORE INTO Types(Type,Kind) VALUES(?,?)", -1);
    effects = (*db)("INSERT INTO GameEffects(Type, CommonName, Description, Tags, GameCapabilities, "
                    "ContextInterfaces, SubjectInterfaces, SupportsRemove) VALUES(?,?,?,?,?,?,?,?)", -1);
    arguments = (*db)("INSERT INTO GameEffectArguments(Type, Name, CommonName, ArgumentType, DefaultValue, "
                      "Required, MinValue, MaxValue, DatabaseKind, Description) VALUES(?,?,?,?,?,?,?,?,?,?)", -1);
}

// XP2 pending 0x23274b0
void DatabaseWriter::Write() {
    /* XP2 assembly
    0x23274b0: push   rbx
    0x23274b1: mov    rbx,rdi
    0x23274b4: cmp    QWORD PTR [rbx+0x8],0x0
    0x23274b9: je     23274ea
    0x23274bb: cmp    QWORD PTR [rbx+0x10],0x0
    0x23274c0: je     23274ea
    0x23274c2: cmp    QWORD PTR [rbx+0x18],0x0
    0x23274c7: je     23274ea
    0x23274c9: mov    rdi,rbx
    0x23274cc: call   1f3bcf0 <GameEffects::DatabaseWriter::WriteCollectionData()@plt>
    0x23274d1: mov    rdi,rbx
    0x23274d4: call   1e40190 <GameEffects::DatabaseWriter::WriteEffectData()@plt>
    0x23274d9: mov    rdi,rbx
    0x23274dc: call   1e90100 <GameEffects::DatabaseWriter::WriteRequirementData()@plt>
    0x23274e1: mov    rdi,rbx
    0x23274e4: pop    rbx
    0x23274e5: jmp    1f38280 <GameEffects::DatabaseWriter::WriteRequirementSetData()@plt>
    0x23274ea: pop    rbx
    0x23274eb: ret
    */
    ::xp2::unimplemented(0x23274b0);
}

// XP2 pending 0x23274f0
void DatabaseWriter::WriteCollectionData() {
    /* XP2 assembly
    0x23274f0: push   rbp
    0x23274f1: push   r15
    0x23274f3: push   r14
    0x23274f5: push   r13
    0x23274f7: push   r12
    0x23274f9: push   rbx
    0x23274fa: sub    rsp,0xa8
    0x2327501: mov    r15,rdi
    0x2327504: call   1f6d800 <GameEffects::Registry<GameEffects::IModifierCollectionFactory>::GetTypes()@plt>
    0x2327509: mov    rbx,QWORD PTR [rax]
    0x232750c: mov    rbp,QWORD PTR [rax+0x8]
    0x2327510: cmp    rbx,rbp
    0x2327513: je     232756f
    0x2327515: lea    r14,[rip+0xb6e425]        # 2e95941 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x211>
    0x232751c: mov    r12,rsp
    0x232751f: nop
    0x2327520: mov    rdi,QWORD PTR [rbx]
    0x2327523: mov    rax,QWORD PTR [rdi]
    0x2327526: call   QWORD PTR [rax+0x18]
    0x2327529: mov    r13,rax
    0x232752c: mov    rdi,r15
    0x232752f: mov    rsi,r13
    0x2327532: mov    rdx,r14
    0x2327535: call   1e82570 <GameEffects::DatabaseWriter::WriteType(char const*, char const*)@plt>
    0x232753a: mov    rdi,r12
    0x232753d: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x2327542: mov    rdi,QWORD PTR [rbx]
    0x2327545: mov    rax,QWORD PTR [rdi]
    0x2327548: mov    rsi,r12
    0x232754b: call   QWORD PTR [rax+0x20]
    0x232754e: xor    ecx,ecx
    0x2327550: mov    rdi,r15
    0x2327553: mov    rsi,r13
    0x2327556: mov    rdx,r12
    0x2327559: call   1f3ff50 <GameEffects::DatabaseWriter::WriteTypeInfo(char const*, GameEffects::TypeInfo const&, bool*)@plt>
    0x232755e: mov    rdi,r12
    0x2327561: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x2327566: add    rbx,0x8
    0x232756a: cmp    rbp,rbx
    0x232756d: jne    2327520
    0x232756f: add    rsp,0xa8
    0x2327576: pop    rbx
    0x2327577: pop    r12
    0x2327579: pop    r13
    0x232757b: pop    r14
    0x232757d: pop    r15
    0x232757f: pop    rbp
    0x2327580: ret
    0x2327581: mov    rbx,rax
    0x2327584: mov    rdi,rsp
    0x2327587: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x232758c: mov    rdi,rbx
    0x232758f: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23274f0);
}

// XP2 pending 0x23275a0
void DatabaseWriter::WriteEffectData() {
    /* XP2 assembly
    0x23275a0: push   rbp
    0x23275a1: push   r15
    0x23275a3: push   r14
    0x23275a5: push   r13
    0x23275a7: push   r12
    0x23275a9: push   rbx
    0x23275aa: sub    rsp,0xa8
    0x23275b1: mov    r15,rdi
    0x23275b4: call   1eef6e0 <GameEffects::Registry<GameEffects::IModifierEffectFactory>::GetTypes()@plt>
    0x23275b9: mov    rbx,QWORD PTR [rax]
    0x23275bc: mov    rbp,QWORD PTR [rax+0x8]
    0x23275c0: cmp    rbx,rbp
    0x23275c3: je     2327628
    0x23275c5: lea    r14,[rip+0xb6e385]        # 2e95951 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x221>
    0x23275cc: mov    r12,rsp
    0x23275cf: nop
    0x23275d0: mov    rdi,QWORD PTR [rbx]
    0x23275d3: mov    rax,QWORD PTR [rdi]
    0x23275d6: call   QWORD PTR [rax+0x18]
    0x23275d9: mov    r13,rax
    0x23275dc: mov    rdi,r15
    0x23275df: mov    rsi,r13
    0x23275e2: mov    rdx,r14
    0x23275e5: call   1e82570 <GameEffects::DatabaseWriter::WriteType(char const*, char const*)@plt>
    0x23275ea: mov    rdi,r12
    0x23275ed: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x23275f2: mov    rdi,QWORD PTR [rbx]
    0x23275f5: mov    rax,QWORD PTR [rdi]
    0x23275f8: mov    rsi,r12
    0x23275fb: call   QWORD PTR [rax+0x20]
    0x23275fe: mov    rdi,QWORD PTR [rbx]
    0x2327601: mov    rax,QWORD PTR [rdi]
    0x2327604: call   QWORD PTR [rax+0x28]
    0x2327607: xor    ecx,ecx
    0x2327609: mov    rdi,r15
    0x232760c: mov    rsi,r13
    0x232760f: mov    rdx,r12
    0x2327612: call   1f3ff50 <GameEffects::DatabaseWriter::WriteTypeInfo(char const*, GameEffects::TypeInfo const&, bool*)@plt>
    0x2327617: mov    rdi,r12
    0x232761a: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x232761f: add    rbx,0x8
    0x2327623: cmp    rbp,rbx
    0x2327626: jne    23275d0
    0x2327628: add    rsp,0xa8
    0x232762f: pop    rbx
    0x2327630: pop    r12
    0x2327632: pop    r13
    0x2327634: pop    r14
    0x2327636: pop    r15
    0x2327638: pop    rbp
    0x2327639: ret
    0x232763a: jmp    232763c
    0x232763c: mov    rbx,rax
    0x232763f: mov    rdi,rsp
    0x2327642: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x2327647: mov    rdi,rbx
    0x232764a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23275a0);
}

// XP2 pending 0x2327650
void DatabaseWriter::WriteRequirementData() {
    /* XP2 assembly
    0x2327650: push   rbp
    0x2327651: push   r15
    0x2327653: push   r14
    0x2327655: push   r13
    0x2327657: push   r12
    0x2327659: push   rbx
    0x232765a: sub    rsp,0xa8
    0x2327661: mov    r15,rdi
    0x2327664: call   1f7e230 <GameEffects::Registry<GameEffects::IRequirementFactory>::GetTypes()@plt>
    0x2327669: mov    rbx,QWORD PTR [rax]
    0x232766c: mov    rbp,QWORD PTR [rax+0x8]
    0x2327670: cmp    rbx,rbp
    0x2327673: je     23276cf
    0x2327675: lea    r14,[rip+0xb6e2e1]        # 2e9595d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x22d>
    0x232767c: mov    r12,rsp
    0x232767f: nop
    0x2327680: mov    rdi,QWORD PTR [rbx]
    0x2327683: mov    rax,QWORD PTR [rdi]
    0x2327686: call   QWORD PTR [rax+0x10]
    0x2327689: mov    r13,rax
    0x232768c: mov    rdi,r15
    0x232768f: mov    rsi,r13
    0x2327692: mov    rdx,r14
    0x2327695: call   1e82570 <GameEffects::DatabaseWriter::WriteType(char const*, char const*)@plt>
    0x232769a: mov    rdi,r12
    0x232769d: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x23276a2: mov    rdi,QWORD PTR [rbx]
    0x23276a5: mov    rax,QWORD PTR [rdi]
    0x23276a8: mov    rsi,r12
    0x23276ab: call   QWORD PTR [rax+0x18]
    0x23276ae: xor    ecx,ecx
    0x23276b0: mov    rdi,r15
    0x23276b3: mov    rsi,r13
    0x23276b6: mov    rdx,r12
    0x23276b9: call   1f3ff50 <GameEffects::DatabaseWriter::WriteTypeInfo(char const*, GameEffects::TypeInfo const&, bool*)@plt>
    0x23276be: mov    rdi,r12
    0x23276c1: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x23276c6: add    rbx,0x8
    0x23276ca: cmp    rbp,rbx
    0x23276cd: jne    2327680
    0x23276cf: add    rsp,0xa8
    0x23276d6: pop    rbx
    0x23276d7: pop    r12
    0x23276d9: pop    r13
    0x23276db: pop    r14
    0x23276dd: pop    r15
    0x23276df: pop    rbp
    0x23276e0: ret
    0x23276e1: mov    rbx,rax
    0x23276e4: mov    rdi,rsp
    0x23276e7: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x23276ec: mov    rdi,rbx
    0x23276ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2327650);
}

// XP2 pending 0x2327700
void DatabaseWriter::WriteRequirementSetData() {
    /* XP2 assembly
    0x2327700: push   rbp
    0x2327701: push   r15
    0x2327703: push   r14
    0x2327705: push   r13
    0x2327707: push   r12
    0x2327709: push   rbx
    0x232770a: sub    rsp,0xa8
    0x2327711: mov    r15,rdi
    0x2327714: call   1e7d430 <GameEffects::Registry<GameEffects::IRequirementSetFactory>::GetTypes()@plt>
    0x2327719: mov    rbx,QWORD PTR [rax]
    0x232771c: mov    rbp,QWORD PTR [rax+0x8]
    0x2327720: cmp    rbx,rbp
    0x2327723: je     232777f
    0x2327725: lea    r14,[rip+0xb6e242]        # 2e9596e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23e>
    0x232772c: mov    r12,rsp
    0x232772f: nop
    0x2327730: mov    rdi,QWORD PTR [rbx]
    0x2327733: mov    rax,QWORD PTR [rdi]
    0x2327736: call   QWORD PTR [rax+0x10]
    0x2327739: mov    r13,rax
    0x232773c: mov    rdi,r15
    0x232773f: mov    rsi,r13
    0x2327742: mov    rdx,r14
    0x2327745: call   1e82570 <GameEffects::DatabaseWriter::WriteType(char const*, char const*)@plt>
    0x232774a: mov    rdi,r12
    0x232774d: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x2327752: mov    rdi,QWORD PTR [rbx]
    0x2327755: mov    rax,QWORD PTR [rdi]
    0x2327758: mov    rsi,r12
    0x232775b: call   QWORD PTR [rax+0x18]
    0x232775e: xor    ecx,ecx
    0x2327760: mov    rdi,r15
    0x2327763: mov    rsi,r13
    0x2327766: mov    rdx,r12
    0x2327769: call   1f3ff50 <GameEffects::DatabaseWriter::WriteTypeInfo(char const*, GameEffects::TypeInfo const&, bool*)@plt>
    0x232776e: mov    rdi,r12
    0x2327771: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x2327776: add    rbx,0x8
    0x232777a: cmp    rbp,rbx
    0x232777d: jne    2327730
    0x232777f: add    rsp,0xa8
    0x2327786: pop    rbx
    0x2327787: pop    r12
    0x2327789: pop    r13
    0x232778b: pop    r14
    0x232778d: pop    r15
    0x232778f: pop    rbp
    0x2327790: ret
    0x2327791: mov    rbx,rax
    0x2327794: mov    rdi,rsp
    0x2327797: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x232779c: mov    rdi,rbx
    0x232779f: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2327700);
}

// XP2 pending 0x23277b0
void DatabaseWriter::WriteType(const char * szType, const char * szKind) {
    /* XP2 assembly
    0x23277b0: push   r14
    0x23277b2: push   rbx
    0x23277b3: push   rax
    0x23277b4: mov    r14,rdx
    0x23277b7: mov    rdx,rsi
    0x23277ba: mov    rbx,rdi
    0x23277bd: mov    rdi,QWORD PTR [rbx+0x8]
    0x23277c1: mov    rax,QWORD PTR [rdi]
    0x23277c4: mov    esi,0x1
    0x23277c9: mov    ecx,0xffffffff
    0x23277ce: call   QWORD PTR [rax+0x90]
    0x23277d4: mov    rdi,QWORD PTR [rbx+0x8]
    0x23277d8: mov    rax,QWORD PTR [rdi]
    0x23277db: mov    esi,0x2
    0x23277e0: mov    ecx,0xffffffff
    0x23277e5: mov    rdx,r14
    0x23277e8: call   QWORD PTR [rax+0x90]
    0x23277ee: mov    rdi,QWORD PTR [rbx+0x8]
    0x23277f2: mov    rax,QWORD PTR [rdi]
    0x23277f5: call   QWORD PTR [rax+0x10]
    0x23277f8: mov    rdi,QWORD PTR [rbx+0x8]
    0x23277fc: mov    rax,QWORD PTR [rdi]
    0x23277ff: add    rsp,0x8
    0x2327803: pop    rbx
    0x2327804: pop    r14
    0x2327806: jmp    QWORD PTR [rax+0x38]
    */
    ::xp2::unimplemented(0x23277b0);
}

// XP2 pending 0x2327810
void DatabaseWriter::WriteTypeInfo(const char * szType, const GameEffects::TypeInfo & info, bool * pSupportsRemove) {
    /* XP2 assembly
    0x2327810: push   rbp
    0x2327811: push   r15
    0x2327813: push   r14
    0x2327815: push   r13
    0x2327817: push   r12
    0x2327819: push   rbx
    0x232781a: push   rax
    0x232781b: mov    rbx,rcx
    0x232781e: mov    r15,rdx
    0x2327821: mov    r14,rsi
    0x2327824: mov    r13,rdi
    0x2327827: lea    r12,[r13+0x10]
    0x232782b: mov    edx,0x1
    0x2327830: mov    rsi,r12
    0x2327833: mov    rcx,r14
    0x2327836: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x232783b: mov    rdi,r15
    0x232783e: call   1eb65c0 <GameEffects::TypeInfo::GetCommonName() const@plt>
    0x2327843: mov    edx,0x2
    0x2327848: mov    rsi,r12
    0x232784b: mov    rcx,rax
    0x232784e: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x2327853: mov    rdi,r15
    0x2327856: call   1f863c0 <GameEffects::TypeInfo::GetDescription() const@plt>
    0x232785b: mov    edx,0x3
    0x2327860: mov    rsi,r12
    0x2327863: mov    rcx,rax
    0x2327866: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x232786b: mov    rdi,r15
    0x232786e: call   1fae640 <GameEffects::TypeInfo::GetTags() const@plt>
    0x2327873: mov    edx,0x4
    0x2327878: mov    rsi,r12
    0x232787b: mov    rcx,rax
    0x232787e: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x2327883: mov    rdi,r15
    0x2327886: call   1e0d490 <GameEffects::TypeInfo::GetGameCapabilities() const@plt>
    0x232788b: mov    edx,0x5
    0x2327890: mov    rsi,r12
    0x2327893: mov    rcx,rax
    0x2327896: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x232789b: mov    rdi,r15
    0x232789e: call   1ef93f0 <GameEffects::TypeInfo::GetContextInterfaces() const@plt>
    0x23278a3: mov    edx,0x6
    0x23278a8: mov    rsi,r12
    0x23278ab: mov    rcx,rax
    0x23278ae: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x23278b3: mov    rdi,r15
    0x23278b6: call   1eb9060 <GameEffects::TypeInfo::GetSubjectInterfaces() const@plt>
    0x23278bb: mov    edx,0x7
    0x23278c0: mov    rsi,r12
    0x23278c3: mov    rcx,rax
    0x23278c6: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x23278cb: mov    rdi,QWORD PTR [r13+0x10]
    0x23278cf: test   rbx,rbx
    0x23278d2: je     23278e4
    0x23278d4: mov    rax,QWORD PTR [rdi]
    0x23278d7: movzx  edx,BYTE PTR [rbx]
    0x23278da: mov    esi,0x8
    0x23278df: call   QWORD PTR [rax+0x68]
    0x23278e2: jmp    23278ef
    0x23278e4: mov    rax,QWORD PTR [rdi]
    0x23278e7: mov    esi,0x8
    0x23278ec: call   QWORD PTR [rax+0x78]
    0x23278ef: mov    rdi,QWORD PTR [r12]
    0x23278f3: mov    rax,QWORD PTR [rdi]
    0x23278f6: call   QWORD PTR [rax+0x10]
    0x23278f9: mov    rdi,QWORD PTR [r12]
    0x23278fd: mov    rax,QWORD PTR [rdi]
    0x2327900: call   QWORD PTR [rax+0x38]
    0x2327903: mov    rdi,r15
    0x2327906: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x232790b: mov    rbx,QWORD PTR [rax]
    0x232790e: mov    rbp,QWORD PTR [rax+0x8]
    0x2327912: cmp    rbx,rbp
    0x2327915: je     232793a
    0x2327917: nop    WORD PTR [rax+rax*1+0x0]
    0x2327920: mov    rdi,r13
    0x2327923: mov    rsi,r14
    0x2327926: mov    rdx,rbx
    0x2327929: call   1ed1430 <GameEffects::DatabaseWriter::WriteTypeInfoArgument(char const*, GameEffects::TypeInfoArgument const&)@plt>
    0x232792e: add    rbx,0xd0
    0x2327935: cmp    rbp,rbx
    0x2327938: jne    2327920
    0x232793a: add    rsp,0x8
    0x232793e: pop    rbx
    0x232793f: pop    r12
    0x2327941: pop    r13
    0x2327943: pop    r14
    0x2327945: pop    r15
    0x2327947: pop    rbp
    0x2327948: ret
    */
    ::xp2::unimplemented(0x2327810);
}

// XP2 pending 0x2327950
void DatabaseWriter::WriteNullOrString(std::unique_ptr<Database::IDatabaseQuery1> & query, unsigned int index, const char * szValue) {
    /* XP2 assembly
    0x2327950: push   rax
    0x2327951: mov    rax,rcx
    0x2327954: test   rax,rax
    0x2327957: je     2327977
    0x2327959: cmp    BYTE PTR [rax],0x0
    0x232795c: je     2327977
    0x232795e: mov    rdi,QWORD PTR [rsi]
    0x2327961: mov    r8,QWORD PTR [rdi]
    0x2327964: mov    ecx,0xffffffff
    0x2327969: mov    esi,edx
    0x232796b: mov    rdx,rax
    0x232796e: call   QWORD PTR [r8+0x90]
    0x2327975: pop    rax
    0x2327976: ret
    0x2327977: mov    rdi,QWORD PTR [rsi]
    0x232797a: mov    rax,QWORD PTR [rdi]
    0x232797d: mov    esi,edx
    0x232797f: call   QWORD PTR [rax+0x78]
    0x2327982: pop    rax
    0x2327983: ret
    */
    ::xp2::unimplemented(0x2327950);
}

// XP2 pending 0x2327a60
void DatabaseWriter::WriteTypeInfoArgument(const char * szType, const GameEffects::TypeInfoArgument & arg) {
    /* XP2 assembly
    0x2327a60: push   r15
    0x2327a62: push   r14
    0x2327a64: push   r13
    0x2327a66: push   r12
    0x2327a68: push   rbx
    0x2327a69: mov    r12,rdx
    0x2327a6c: mov    rax,rsi
    0x2327a6f: mov    r14,rdi
    0x2327a72: lea    r15,[r14+0x18]
    0x2327a76: mov    edx,0x1
    0x2327a7b: mov    rsi,r15
    0x2327a7e: mov    rcx,rax
    0x2327a81: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x2327a86: mov    rdi,r12
    0x2327a89: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x2327a8e: mov    edx,0x2
    0x2327a93: mov    rsi,r15
    0x2327a96: mov    rcx,rax
    0x2327a99: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x2327a9e: mov    rdi,r12
    0x2327aa1: call   1ec15c0 <GameEffects::TypeInfoArgument::GetCommonName() const@plt>
    0x2327aa6: mov    edx,0x3
    0x2327aab: mov    rsi,r15
    0x2327aae: mov    rcx,rax
    0x2327ab1: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x2327ab6: mov    rdi,r12
    0x2327ab9: call   1f2ab70 <GameEffects::TypeInfoArgument::GetArgumentType() const@plt>
    0x2327abe: mov    edx,0x4
    0x2327ac3: mov    rsi,r15
    0x2327ac6: mov    rcx,rax
    0x2327ac9: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x2327ace: mov    rdi,r12
    0x2327ad1: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x2327ad6: mov    edx,0x5
    0x2327adb: mov    rsi,r15
    0x2327ade: mov    rcx,rax
    0x2327ae1: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x2327ae6: mov    rbx,QWORD PTR [r14+0x18]
    0x2327aea: mov    rax,QWORD PTR [rbx]
    0x2327aed: mov    r13,QWORD PTR [rax+0x68]
    0x2327af1: mov    rdi,r12
    0x2327af4: call   1e461a0 <GameEffects::TypeInfoArgument::GetIsRequired() const@plt>
    0x2327af9: movzx  edx,al
    0x2327afc: mov    esi,0x6
    0x2327b01: mov    rdi,rbx
    0x2327b04: call   r13
    0x2327b07: mov    rdi,r12
    0x2327b0a: call   1ea7e80 <GameEffects::TypeInfoArgument::GetMinValue() const@plt>
    0x2327b0f: mov    edx,0x7
    0x2327b14: mov    rsi,r15
    0x2327b17: mov    rcx,rax
    0x2327b1a: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x2327b1f: mov    rdi,r12
    0x2327b22: call   1f69bd0 <GameEffects::TypeInfoArgument::GetMaxValue() const@plt>
    0x2327b27: mov    edx,0x8
    0x2327b2c: mov    rsi,r15
    0x2327b2f: mov    rcx,rax
    0x2327b32: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x2327b37: mov    rdi,r12
    0x2327b3a: call   1f1f7c0 <GameEffects::TypeInfoArgument::GetDatabaseKind() const@plt>
    0x2327b3f: mov    edx,0x9
    0x2327b44: mov    rsi,r15
    0x2327b47: mov    rcx,rax
    0x2327b4a: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x2327b4f: mov    rdi,r12
    0x2327b52: call   1e7e8f0 <GameEffects::TypeInfoArgument::GetDescription() const@plt>
    0x2327b57: mov    edx,0xa
    0x2327b5c: mov    rsi,r15
    0x2327b5f: mov    rcx,rax
    0x2327b62: call   1faf140 <GameEffects::DatabaseWriter::WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, unsigned int, char const*)@plt>
    0x2327b67: mov    rdi,QWORD PTR [r14+0x18]
    0x2327b6b: mov    rax,QWORD PTR [rdi]
    0x2327b6e: call   QWORD PTR [rax+0x10]
    0x2327b71: mov    rdi,QWORD PTR [r14+0x18]
    0x2327b75: mov    rax,QWORD PTR [rdi]
    0x2327b78: pop    rbx
    0x2327b79: pop    r12
    0x2327b7b: pop    r13
    0x2327b7d: pop    r14
    0x2327b7f: pop    r15
    0x2327b81: jmp    QWORD PTR [rax+0x38]
    */
    ::xp2::unimplemented(0x2327a60);
}

// XP2 pending 0x290d8f0
void DatabaseWriter::Destruct() {
    /* XP2 assembly
    0x290d8f0: push   rbx
    0x290d8f1: mov    rbx,rdi
    0x290d8f4: mov    rdi,QWORD PTR [rbx+0x18]
    0x290d8f8: mov    QWORD PTR [rbx+0x18],0x0
    0x290d900: test   rdi,rdi
    0x290d903: je     290d90a
    0x290d905: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x290d90a: mov    rdi,QWORD PTR [rbx+0x10]
    0x290d90e: mov    QWORD PTR [rbx+0x10],0x0
    0x290d916: test   rdi,rdi
    0x290d919: je     290d920
    0x290d91b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x290d920: mov    rdi,QWORD PTR [rbx+0x8]
    0x290d924: mov    QWORD PTR [rbx+0x8],0x0
    0x290d92c: test   rdi,rdi
    0x290d92f: je     290d937
    0x290d931: pop    rbx
    0x290d932: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x290d937: pop    rbx
    0x290d938: ret
    */
    ::xp2::unimplemented(0x290d8f0);
}

} // namespace GameEffects
