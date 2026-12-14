#include "xp2/GameCore/Cache/Map/River/RiverDataModel.hpp"

namespace xp2::GameCore::Cache::Map::River {

// XP2 pending 0x2815330
unsigned int RiverDataModel::GetNumRivers() const {
    /* XP2 assembly
    0x2815330: push   rax
    0x2815331: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815336: mov    rdi,rax
    0x2815339: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x281533e: mov    rdi,rax
    0x2815341: pop    rax
    0x2815342: jmp    1f1a210 <GameCore::Map::River::RiverDataModel::GetNumRivers() const@plt>
    */
    xp2::unimplemented(0x2815330);
}

// XP2 pending 0x2815350
GameCore::NamedRiverTypes RiverDataModel::GetRiverTypeAtIndex(unsigned int uiIndex) const {
    /* XP2 assembly
    0x2815350: push   rbx
    0x2815351: mov    ebx,esi
    0x2815353: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815358: mov    rdi,rax
    0x281535b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815360: mov    rdi,rax
    0x2815363: mov    esi,ebx
    0x2815365: pop    rbx
    0x2815366: jmp    1f0a190 <GameCore::Map::River::RiverDataModel::GetRiverTypeAtIndex(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2815350);
}

// XP2 pending 0x2815370
GameCore::Cache::Map::River::RiverID RiverDataModel::GetRiverIDAtIndex(unsigned int uiIndex) const {
    /* XP2 assembly
    0x2815370: push   rbx
    0x2815371: mov    ebx,esi
    0x2815373: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815378: mov    rdi,rax
    0x281537b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815380: mov    rdi,rax
    0x2815383: mov    esi,ebx
    0x2815385: pop    rbx
    0x2815386: jmp    1ec5b00 <GameCore::Map::River::RiverDataModel::GetRiverIDAtIndex(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2815370);
}

// XP2 pending 0x2815390
int RiverDataModel::GetRiverIndexByID(GameCore::Cache::Map::River::RiverID kID) const {
    /* XP2 assembly
    0x2815390: push   rbx
    0x2815391: mov    ebx,esi
    0x2815393: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815398: mov    rdi,rax
    0x281539b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28153a0: mov    rdi,rax
    0x28153a3: mov    esi,ebx
    0x28153a5: pop    rbx
    0x28153a6: jmp    1f74a40 <GameCore::Map::River::RiverDataModel::GetRiverIndexByID(int) const@plt>
    */
    xp2::unimplemented(0x2815390);
}

// XP2 pending 0x28153b0
GameCore::Cache::Map::River::NamedRiverTypesVector RiverDataModel::GetRiverTypes(int iPlotIndex) const {
    /* XP2 assembly
    0x28153b0: push   rbp
    0x28153b1: push   rbx
    0x28153b2: push   rax
    0x28153b3: mov    ebp,edx
    0x28153b5: mov    rbx,rdi
    0x28153b8: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28153bd: mov    rdi,rax
    0x28153c0: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28153c5: mov    rdi,rbx
    0x28153c8: mov    rsi,rax
    0x28153cb: mov    edx,ebp
    0x28153cd: call   1e35ea0 <GameCore::Map::River::RiverDataModel::GetRiverTypes(int) const@plt>
    0x28153d2: mov    rax,rbx
    0x28153d5: add    rsp,0x8
    0x28153d9: pop    rbx
    0x28153da: pop    rbp
    0x28153db: ret
    */
    xp2::unimplemented(0x28153b0);
}

// XP2 pending 0x28153e0
const GameCore::Cache::Map::River::RiverIDVector & RiverDataModel::GetRiverIDs(int iPlotIndex) const {
    /* XP2 assembly
    0x28153e0: push   rbx
    0x28153e1: mov    ebx,esi
    0x28153e3: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28153e8: mov    rdi,rax
    0x28153eb: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28153f0: mov    rdi,rax
    0x28153f3: mov    esi,ebx
    0x28153f5: call   1f7d9d0 <GameCore::Map::River::RiverDataModel::GetRiverIDs(int) const@plt>
    0x28153fa: pop    rbx
    0x28153fb: ret
    */
    xp2::unimplemented(0x28153e0);
}

// XP2 pending 0x2815400
GameCore::Cache::Map::River::RiverID RiverDataModel::GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const {
    /* XP2 assembly
    0x2815400: push   rbp
    0x2815401: push   rbx
    0x2815402: push   rax
    0x2815403: mov    ebx,edx
    0x2815405: mov    ebp,esi
    0x2815407: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x281540c: mov    rdi,rax
    0x281540f: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815414: mov    rdi,rax
    0x2815417: mov    esi,ebp
    0x2815419: mov    edx,ebx
    0x281541b: add    rsp,0x8
    0x281541f: pop    rbx
    0x2815420: pop    rbp
    0x2815421: jmp    1e05960 <GameCore::Map::River::RiverDataModel::GetRiverIDAtEdge(int, GameCore::DirectionTypes) const@plt>
    */
    xp2::unimplemented(0x2815400);
}

// XP2 pending 0x2815430
xp2::Type<"Localization::String"> RiverDataModel::GetRiverNameString(int iPlotIndex) const {
    /* XP2 assembly
    0x2815430: push   rbp
    0x2815431: push   rbx
    0x2815432: push   rax
    0x2815433: mov    ebp,edx
    0x2815435: mov    rbx,rdi
    0x2815438: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x281543d: mov    rdi,rax
    0x2815440: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815445: mov    rdi,rbx
    0x2815448: mov    rsi,rax
    0x281544b: mov    edx,ebp
    0x281544d: call   1e3b540 <GameCore::Map::River::RiverDataModel::GetRiverNameString(int) const@plt>
    0x2815452: mov    rax,rbx
    0x2815455: add    rsp,0x8
    0x2815459: pop    rbx
    0x281545a: pop    rbp
    0x281545b: ret
    */
    xp2::unimplemented(0x2815430);
}

// XP2 pending 0x2815460
xp2::Type<"Localization::String"> RiverDataModel::GetRiverName(GameCore::NamedRiverTypes eRiver) const {
    /* XP2 assembly
    0x2815460: push   rbp
    0x2815461: push   rbx
    0x2815462: push   rax
    0x2815463: mov    ebp,edx
    0x2815465: mov    rbx,rdi
    0x2815468: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x281546d: mov    rdi,rax
    0x2815470: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815475: mov    rdi,rbx
    0x2815478: mov    rsi,rax
    0x281547b: mov    edx,ebp
    0x281547d: call   1e0e1c0 <GameCore::Map::River::RiverDataModel::GetRiverName(GameCore::NamedRiverTypes) const@plt>
    0x2815482: mov    rax,rbx
    0x2815485: add    rsp,0x8
    0x2815489: pop    rbx
    0x281548a: pop    rbp
    0x281548b: ret
    */
    xp2::unimplemented(0x2815460);
}

// XP2 pending 0x2815490
GameCore::Cache::Map::River::PlotIndexPairVectorPtr RiverDataModel::GetRiverEdges(GameCore::NamedRiverTypes eRiver) const {
    /* XP2 assembly
    0x2815490: push   rbx
    0x2815491: mov    ebx,esi
    0x2815493: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815498: mov    rdi,rax
    0x281549b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28154a0: mov    rdi,rax
    0x28154a3: mov    esi,ebx
    0x28154a5: pop    rbx
    0x28154a6: jmp    1e3c8e0 <GameCore::Map::River::RiverDataModel::GetRiverEdges(GameCore::NamedRiverTypes) const@plt>
    */
    xp2::unimplemented(0x2815490);
}

// XP2 pending 0x28154b0
GameCore::Cache::Map::River::PlotIndexPairVectorPtr RiverDataModel::GetRiverEdgesAtIndex(unsigned int uiIndex) const {
    /* XP2 assembly
    0x28154b0: push   rbx
    0x28154b1: mov    ebx,esi
    0x28154b3: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28154b8: mov    rdi,rax
    0x28154bb: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28154c0: mov    rdi,rax
    0x28154c3: mov    esi,ebx
    0x28154c5: pop    rbx
    0x28154c6: jmp    1e4e030 <GameCore::Map::River::RiverDataModel::GetRiverEdgesAtIndex(unsigned int) const@plt>
    */
    xp2::unimplemented(0x28154b0);
}

// XP2 pending 0x28154d0
GameCore::Cache::Map::River::PlotIndexVectorPtr RiverDataModel::GetRiverPlotsAtIndex(unsigned int uiIndex) const {
    /* XP2 assembly
    0x28154d0: push   rbx
    0x28154d1: mov    ebx,esi
    0x28154d3: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28154d8: mov    rdi,rax
    0x28154db: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28154e0: mov    rdi,rax
    0x28154e3: mov    esi,ebx
    0x28154e5: pop    rbx
    0x28154e6: jmp    1f91e20 <GameCore::Map::River::RiverDataModel::GetRiverPlotsAtIndex(unsigned int) const@plt>
    */
    xp2::unimplemented(0x28154d0);
}

// XP2 pending 0x28154f0
GameCore::PlotCoord RiverDataModel::GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const {
    /* XP2 assembly
    0x28154f0: push   rbp
    0x28154f1: push   rbx
    0x28154f2: push   rax
    0x28154f3: mov    ebp,edx
    0x28154f5: mov    rbx,rdi
    0x28154f8: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28154fd: mov    rdi,rax
    0x2815500: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815505: mov    rdi,rbx
    0x2815508: mov    rsi,rax
    0x281550b: mov    edx,ebp
    0x281550d: call   1fb6f70 <GameCore::Map::River::RiverDataModel::GetFloodplainLocation(GameCore::NamedRiverTypes) const@plt>
    0x2815512: mov    rax,rbx
    0x2815515: add    rsp,0x8
    0x2815519: pop    rbx
    0x281551a: pop    rbp
    0x281551b: ret
    */
    xp2::unimplemented(0x28154f0);
}

// XP2 pending 0x2815520
GameCore::Cache::Map::River::PlotIndexVectorPtr RiverDataModel::GetFloodplainPlots(GameCore::NamedRiverTypes eRiver) const {
    /* XP2 assembly
    0x2815520: push   rbx
    0x2815521: mov    ebx,esi
    0x2815523: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815528: mov    rdi,rax
    0x281552b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815530: mov    rdi,rax
    0x2815533: mov    esi,ebx
    0x2815535: pop    rbx
    0x2815536: jmp    1e57570 <GameCore::Map::River::RiverDataModel::GetFloodplainPlots(GameCore::NamedRiverTypes) const@plt>
    */
    xp2::unimplemented(0x2815520);
}

// XP2 pending 0x2815540
GameCore::Cache::Map::River::PlotIndexVectorPtr RiverDataModel::GetFloodplainPlotsAtIndex(unsigned int uiIndex) const {
    /* XP2 assembly
    0x2815540: push   rbx
    0x2815541: mov    ebx,esi
    0x2815543: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815548: mov    rdi,rax
    0x281554b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815550: mov    rdi,rax
    0x2815553: mov    esi,ebx
    0x2815555: pop    rbx
    0x2815556: jmp    1e31290 <GameCore::Map::River::RiverDataModel::GetFloodplainPlotsAtIndex(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2815540);
}

// XP2 pending 0x2815560
int RiverDataModel::GetNumFloodableRivers() const {
    /* XP2 assembly
    0x2815560: push   rax
    0x2815561: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815566: mov    rdi,rax
    0x2815569: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x281556e: mov    rdi,rax
    0x2815571: pop    rax
    0x2815572: jmp    1f55f70 <GameCore::Map::River::RiverDataModel::GetNumFloodableRivers() const@plt>
    */
    xp2::unimplemented(0x2815560);
}

// XP2 pending 0x2815580
int RiverDataModel::GetNumFloods() const {
    /* XP2 assembly
    0x2815580: push   rax
    0x2815581: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815586: mov    rdi,rax
    0x2815589: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x281558e: mov    rdi,rax
    0x2815591: pop    rax
    0x2815592: jmp    1e39970 <GameCore::Map::River::RiverDataModel::GetNumFloods() const@plt>
    */
    xp2::unimplemented(0x2815580);
}

// XP2 pending 0x28155a0
GameCore::NamedRiverTypes RiverDataModel::GetRiverForFloodplain(int iPlotIndex) const {
    /* XP2 assembly
    0x28155a0: push   rbx
    0x28155a1: mov    ebx,esi
    0x28155a3: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28155a8: mov    rdi,rax
    0x28155ab: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28155b0: mov    rdi,rax
    0x28155b3: mov    esi,ebx
    0x28155b5: pop    rbx
    0x28155b6: jmp    1e2bf90 <GameCore::Map::River::RiverDataModel::GetRiverForFloodplain(int) const@plt>
    */
    xp2::unimplemented(0x28155a0);
}

// XP2 pending 0x28155c0
bool RiverDataModel::CanBeFlooded(int iPlotIndex) const {
    /* XP2 assembly
    0x28155c0: push   rbx
    0x28155c1: mov    ebx,esi
    0x28155c3: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28155c8: mov    rdi,rax
    0x28155cb: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28155d0: mov    rdi,rax
    0x28155d3: mov    esi,ebx
    0x28155d5: pop    rbx
    0x28155d6: jmp    1ead1b0 <GameCore::Map::River::RiverDataModel::CanBeFlooded(int) const@plt>
    */
    xp2::unimplemented(0x28155c0);
}

// XP2 pending 0x28155e0
bool RiverDataModel::IsFlooded(int iPlotIndex, GameCore::Cache::Map::River::FloodInfo * pkFloodInfo) const {
    /* XP2 assembly
    0x28155e0: push   rbp
    0x28155e1: push   rbx
    0x28155e2: push   rax
    0x28155e3: mov    rbx,rdx
    0x28155e6: mov    ebp,esi
    0x28155e8: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28155ed: mov    rdi,rax
    0x28155f0: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28155f5: mov    rdi,rax
    0x28155f8: mov    esi,ebp
    0x28155fa: mov    rdx,rbx
    0x28155fd: add    rsp,0x8
    0x2815601: pop    rbx
    0x2815602: pop    rbp
    0x2815603: jmp    1e07870 <GameCore::Map::River::RiverDataModel::IsFlooded(int, GameCore::Map::Reflection::RiverFlood1*) const@plt>
    */
    xp2::unimplemented(0x28155e0);
}

// XP2 pending 0x2815610
bool RiverDataModel::HasDistrictOnFloodplain(GameCore::DistrictTypes eDistrict, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const {
    /* XP2 assembly
    0x2815610: push   rbp
    0x2815611: push   r15
    0x2815613: push   r14
    0x2815615: push   r12
    0x2815617: push   rbx
    0x2815618: mov    r14,r9
    0x281561b: mov    r15d,r8d
    0x281561e: mov    r12d,ecx
    0x2815621: mov    ebp,edx
    0x2815623: mov    ebx,esi
    0x2815625: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x281562a: mov    rdi,rax
    0x281562d: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815632: mov    rdi,rax
    0x2815635: mov    esi,ebx
    0x2815637: mov    edx,ebp
    0x2815639: mov    ecx,r12d
    0x281563c: mov    r8d,r15d
    0x281563f: mov    r9,r14
    0x2815642: pop    rbx
    0x2815643: pop    r12
    0x2815645: pop    r14
    0x2815647: pop    r15
    0x2815649: pop    rbp
    0x281564a: jmp    1f29570 <GameCore::Map::River::RiverDataModel::HasDistrictOnFloodplain(GameCore::DistrictTypes, GameCore::NamedRiverTypes, bool, GameCore::PlayerTypes, GameCore::PlayerTypes&) const@plt>
    */
    xp2::unimplemented(0x2815610);
}

// XP2 pending 0x2815650
bool RiverDataModel::HasWonderOnFloodplain(GameCore::BuildingTypes eBuilding, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const {
    /* XP2 assembly
    0x2815650: push   rbp
    0x2815651: push   r15
    0x2815653: push   r14
    0x2815655: push   r12
    0x2815657: push   rbx
    0x2815658: mov    r14,r9
    0x281565b: mov    r15d,r8d
    0x281565e: mov    r12d,ecx
    0x2815661: mov    ebp,edx
    0x2815663: mov    ebx,esi
    0x2815665: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x281566a: mov    rdi,rax
    0x281566d: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815672: mov    rdi,rax
    0x2815675: mov    esi,ebx
    0x2815677: mov    edx,ebp
    0x2815679: mov    ecx,r12d
    0x281567c: mov    r8d,r15d
    0x281567f: mov    r9,r14
    0x2815682: pop    rbx
    0x2815683: pop    r12
    0x2815685: pop    r14
    0x2815687: pop    r15
    0x2815689: pop    rbp
    0x281568a: jmp    1e1e2b0 <GameCore::Map::River::RiverDataModel::HasWonderOnFloodplain(GameCore::BuildingTypes, GameCore::NamedRiverTypes, bool, GameCore::PlayerTypes, GameCore::PlayerTypes&) const@plt>
    */
    xp2::unimplemented(0x2815650);
}

// XP2 pending 0x2815690
bool RiverDataModel::AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const {
    /* XP2 assembly
    0x2815690: push   rbp
    0x2815691: push   rbx
    0x2815692: push   rax
    0x2815693: mov    ebx,edx
    0x2815695: mov    ebp,esi
    0x2815697: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x281569c: mov    rdi,rax
    0x281569f: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28156a4: mov    rdi,rax
    0x28156a7: mov    esi,ebp
    0x28156a9: mov    edx,ebx
    0x28156ab: add    rsp,0x8
    0x28156af: pop    rbx
    0x28156b0: pop    rbp
    0x28156b1: jmp    1e7e930 <GameCore::Map::River::RiverDataModel::AvoidsRandomEvent(int, GameCore::RandomEventTypes) const@plt>
    */
    xp2::unimplemented(0x2815690);
}

// XP2 pending 0x28156c0
RiverDataModel::RiverDataModel() {
    /* XP2 assembly
    0x28156c0: push   rbx
    0x28156c1: mov    rbx,rdi
    0x28156c4: call   1e47ca0 <GameCore::Map::River::IRiverDataModel::IRiverDataModel()@plt>
    0x28156c9: mov    rax,QWORD PTR [rip+0x1307a98]        # 3b1d168 <vtable for GameCore::Cache::Map::River::RiverDataModel+0x63ef0>
    0x28156d0: add    rax,0x10
    0x28156d4: mov    QWORD PTR [rbx],rax
    0x28156d7: pop    rbx
    0x28156d8: ret
    */
    xp2::unimplemented(0x28156c0);
}

// XP2 pending 0x28156f0
RiverDataModel::~RiverDataModel() {
    /* XP2 assembly
    0x28156f0: push   rbx
    0x28156f1: mov    rbx,rdi
    0x28156f4: call   1f46860 <GameCore::Map::River::IRiverDataModel::~IRiverDataModel()@plt>
    0x28156f9: mov    rdi,rbx
    0x28156fc: pop    rbx
    0x28156fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x28156f0);
}

} // namespace xp2::GameCore::Cache::Map::River
