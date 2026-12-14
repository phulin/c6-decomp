#include "xp2/GameCore/Lua/Args/functions.hpp"

namespace xp2::GameCore::Lua::Args {

// XP2 pending 0x276e560
void pushValue(xp2::Type<"lua_State"> * L, int t, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x276e560: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x276e560);
}

// XP2 pending 0x276e570
GameCore::PlayerTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x276e570: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x276e570);
}

// XP2 pending 0x276e6c0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::AI::DiplomaticThreat t, xp2::Specialization<"GameCore::AI::DiplomaticThreat">) {
    /* XP2 assembly
    0x276e6c0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x276e6c0);
}

// XP2 pending 0x276e740
void pushValue(xp2::Type<"lua_State"> * L, GameCore::AI::DiplomaticTrust t, xp2::Specialization<"GameCore::AI::DiplomaticTrust">) {
    /* XP2 assembly
    0x276e740: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x276e740);
}

// XP2 pending 0x276e7c0
void pushValue(xp2::Type<"lua_State"> * L, const char * t, xp2::Specialization<"const char *">) {
    /* XP2 assembly
    0x276e7c0: jmp    1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    */
    xp2::unimplemented(0x276e7c0);
}

// XP2 pending 0x276faa0
int toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x276faa0: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x276faa0);
}

// XP2 pending 0x276fb20
void pushValue(xp2::Type<"lua_State"> * L, GameCore::BarbarianTribeTypes t, xp2::Specialization<"GameCore::BarbarianTribeTypes">) {
    /* XP2 assembly
    0x276fb20: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x276fb20);
}

// XP2 pending 0x276fba0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::BarbarianNameTypes t, xp2::Specialization<"GameCore::BarbarianNameTypes">) {
    /* XP2 assembly
    0x276fba0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x276fba0);
}

// XP2 pending 0x276fd10
void pushValue(xp2::Type<"lua_State"> * L, GameCore::PlayerTypes t, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x276fd10: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x276fd10);
}

// XP2 pending 0x276fe30
void pushValue(xp2::Type<"lua_State"> * L, bool t, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x276fe30: jmp    1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x276fe30);
}

// XP2 pending 0x276fe40
GameCore::UnitTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::UnitTypes">) {
    /* XP2 assembly
    0x276fe40: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x276fe40);
}

// XP2 pending 0x2773a40
void pushValue(xp2::Type<"lua_State"> * L, unsigned int t, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x2773a40: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2773a40);
}

// XP2 pending 0x27762a0
GameCore::BuildingTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x27762a0: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27762a0);
}

// XP2 pending 0x27763a0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::GreatWorkListIndex t, xp2::Specialization<"GameCore::GreatWorkListIndex">) {
    /* XP2 assembly
    0x27763a0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27763a0);
}

// XP2 pending 0x2776430
void pushValue(xp2::Type<"lua_State"> * L, GameCore::GreatWorkSlotTypes t, xp2::Specialization<"GameCore::GreatWorkSlotTypes">) {
    /* XP2 assembly
    0x2776430: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2776430);
}

// XP2 pending 0x27764b0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::GreatWorkTypes t, xp2::Specialization<"GameCore::GreatWorkTypes">) {
    /* XP2 assembly
    0x27764b0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27764b0);
}

// XP2 pending 0x27764c0
GameCore::GreatWorkListIndex toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::GreatWorkListIndex">) {
    /* XP2 assembly
    0x27764c0: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27764c0);
}

// XP2 pending 0x27766a0
GameCore::YieldTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::YieldTypes">) {
    /* XP2 assembly
    0x27766a0: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27766a0);
}

// XP2 pending 0x2776730
bool toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2776730: jmp    1e16f30 <lua_toboolean(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2776730);
}

// XP2 pending 0x2779910
void pushValue(xp2::Type<"lua_State"> * L, const GameCore::FixedPoint t, xp2::Specialization<"FixedPointT<8> ">) {
    /* XP2 assembly
    0x2779910: push   rbx
    0x2779911: mov    rbx,rdi
    0x2779914: mov    rdi,rsi
    0x2779917: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277991c: cvtss2sd xmm0,xmm0
    0x2779920: mov    rdi,rbx
    0x2779923: pop    rbx
    0x2779924: jmp    1e24050 <lua_pushnumber(lua_State*, double)@plt>
    */
    xp2::unimplemented(0x2779910);
}

// XP2 pending 0x2779a00
void pushValue(xp2::Type<"lua_State"> * L, const GameCore::IdentityConversionOutcome t, xp2::Specialization<"const GameCore::IdentityConversionOutcome">) {
    /* XP2 assembly
    0x2779a00: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2779a00);
}

// XP2 pending 0x2779a70
void pushValue(xp2::Type<"lua_State"> * L, const int t, xp2::Specialization<"const int">) {
    /* XP2 assembly
    0x2779a70: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2779a70);
}

// XP2 pending 0x2779b30
void pushValue(xp2::Type<"lua_State"> * L, GameCore::LoyaltyLevels t, xp2::Specialization<"GameCore::LoyaltyLevels">) {
    /* XP2 assembly
    0x2779b30: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2779b30);
}

// XP2 pending 0x277aa50
GameCore::DistrictTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::DistrictTypes">) {
    /* XP2 assembly
    0x277aa50: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x277aa50);
}

// XP2 pending 0x277bc00
void pushValue(xp2::Type<"lua_State"> * L, GameCore::HappinessTypes t, xp2::Specialization<"GameCore::HappinessTypes">) {
    /* XP2 assembly
    0x277bc00: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x277bc00);
}

// XP2 pending 0x277f670
void pushValue(xp2::Type<"lua_State"> * L, GameCore::ReligionTypes t, xp2::Specialization<"GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x277f670: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x277f670);
}

// XP2 pending 0x277f6d0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::BeliefTypes t, xp2::Specialization<"GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x277f6d0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x277f6d0);
}

// XP2 pending 0x277f7d0
GameCore::ReligionTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x277f7d0: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x277f7d0);
}

// XP2 pending 0x2782150
void pushValue(xp2::Type<"lua_State"> * L, GameCore::DistrictTypes t, xp2::Specialization<"GameCore::DistrictTypes">) {
    /* XP2 assembly
    0x2782150: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2782150);
}

// XP2 pending 0x27821e0
GameCore::DefenseTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::DefenseTypes">) {
    /* XP2 assembly
    0x27821e0: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27821e0);
}

// XP2 pending 0x278ae90
void pushValue(xp2::Type<"lua_State"> * L, GameCore::TurnPhaseTypes t, xp2::Specialization<"GameCore::TurnPhaseTypes">) {
    /* XP2 assembly
    0x278ae90: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x278ae90);
}

// XP2 pending 0x278af20
void pushValue(xp2::Type<"lua_State"> * L, GameCore::TurnSegmentTypes t, xp2::Specialization<"GameCore::TurnSegmentTypes">) {
    /* XP2 assembly
    0x278af20: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x278af20);
}

// XP2 pending 0x278c500
GameCore::ResourceTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::ResourceTypes">) {
    /* XP2 assembly
    0x278c500: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x278c500);
}

// XP2 pending 0x278ea30
void pushValue(xp2::Type<"lua_State"> * L, GameCore::EraTypes t, xp2::Specialization<"GameCore::EraTypes">) {
    /* XP2 assembly
    0x278ea30: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x278ea30);
}

// XP2 pending 0x278f910
GameCore::GreatPersonIndividualTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x278f910: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x278f910);
}

// XP2 pending 0x2792b70
void pushValue(xp2::Type<"lua_State"> * L, GameCore::MomentTypes t, xp2::Specialization<"GameCore::MomentTypes">) {
    /* XP2 assembly
    0x2792b70: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2792b70);
}

// XP2 pending 0x2796880
GameCore::BeliefTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x2796880: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2796880);
}

// XP2 pending 0x2797620
void pushValue(xp2::Type<"lua_State"> * L, GameCore::GovernorTypes t, xp2::Specialization<"GameCore::GovernorTypes">) {
    /* XP2 assembly
    0x2797620: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2797620);
}

// XP2 pending 0x27a11a0
void pushValue(xp2::Type<"lua_State"> * L, const xp2::Type<"std::__1::string"> t, xp2::Specialization<"std::__1::basic_string<char> ">) {
    /* XP2 assembly
    0x27a11a0: test   BYTE PTR [rsi],0x1
    0x27a11a3: jne    27a11ae
    0x27a11a5: add    rsi,0x1
    0x27a11a9: jmp    1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a11ae: mov    rsi,QWORD PTR [rsi+0x10]
    0x27a11b2: jmp    1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    */
    xp2::unimplemented(0x27a11a0);
}

// XP2 pending 0x27a1360
GameCore::GovernmentTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x27a1360: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27a1360);
}

// XP2 pending 0x27a13e0
GameCore::CivicTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::CivicTypes">) {
    /* XP2 assembly
    0x27a13e0: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27a13e0);
}

// XP2 pending 0x27a1620
GameCore::TechTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::TechTypes">) {
    /* XP2 assembly
    0x27a1620: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27a1620);
}

// XP2 pending 0x27a1680
void pushValue(xp2::Type<"lua_State"> * L, GameCore::CivicTypes t, xp2::Specialization<"GameCore::CivicTypes">) {
    /* XP2 assembly
    0x27a1680: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27a1680);
}

// XP2 pending 0x27a1760
GameCore::GovernmentBonusTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::GovernmentBonusTypes">) {
    /* XP2 assembly
    0x27a1760: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27a1760);
}

// XP2 pending 0x27a18a0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::BuildingTypes t, xp2::Specialization<"GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x27a18a0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27a18a0);
}

// XP2 pending 0x27a32b0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::DiplomaticVisibilityTypes t, xp2::Specialization<"GameCore::DiplomaticVisibilityTypes">) {
    /* XP2 assembly
    0x27a32b0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27a32b0);
}

// XP2 pending 0x27a3340
GameCore::DiplomaticVisibilitySources toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::DiplomaticVisibilitySources">) {
    /* XP2 assembly
    0x27a3340: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27a3340);
}

// XP2 pending 0x27a3490
void pushValue(xp2::Type<"lua_State"> * L, GameCore::TechTypes t, xp2::Specialization<"GameCore::TechTypes">) {
    /* XP2 assembly
    0x27a3490: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27a3490);
}

// XP2 pending 0x27a4a90
void pushValue(xp2::Type<"lua_State"> * L, GameCore::HashID t, xp2::Specialization<"GameCore::HashID">) {
    /* XP2 assembly
    0x27a4a90: push   rbx
    0x27a4a91: sub    rsp,0x10
    0x27a4a95: mov    rbx,rdi
    0x27a4a98: mov    DWORD PTR [rsp+0x8],esi
    0x27a4a9c: lea    rdi,[rsp+0x8]
    0x27a4aa1: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x27a4aa6: mov    rdi,rbx
    0x27a4aa9: mov    esi,eax
    0x27a4aab: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a4ab0: add    rsp,0x10
    0x27a4ab4: pop    rbx
    0x27a4ab5: ret
    */
    xp2::unimplemented(0x27a4a90);
}

// XP2 pending 0x27a4b30
GameCore::HashID toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::HashID">) {
    /* XP2 assembly
    0x27a4b30: push   rax
    0x27a4b31: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a4b36: mov    rdi,rsp
    0x27a4b39: mov    esi,eax
    0x27a4b3b: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x27a4b40: mov    eax,DWORD PTR [rsp]
    0x27a4b43: pop    rcx
    0x27a4b44: ret
    */
    xp2::unimplemented(0x27a4b30);
}

// XP2 pending 0x27a4e60
GameCore::GreatPersonClassTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::GreatPersonClassTypes">) {
    /* XP2 assembly
    0x27a4e60: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27a4e60);
}

// XP2 pending 0x27a8080
GameCore::ProjectTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::ProjectTypes">) {
    /* XP2 assembly
    0x27a8080: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27a8080);
}

// XP2 pending 0x27ab330
GameCore::QuestTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::QuestTypes">) {
    /* XP2 assembly
    0x27ab330: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27ab330);
}

// XP2 pending 0x27af0b0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::UnitTypes t, xp2::Specialization<"GameCore::UnitTypes">) {
    /* XP2 assembly
    0x27af0b0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27af0b0);
}

// XP2 pending 0x27af540
void pushValue(xp2::Type<"lua_State"> * L, GameCore::MilitaryFormationTypes t, xp2::Specialization<"GameCore::MilitaryFormationTypes">) {
    /* XP2 assembly
    0x27af540: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27af540);
}

// XP2 pending 0x27af5b0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::FormationClassTypes t, xp2::Specialization<"GameCore::FormationClassTypes">) {
    /* XP2 assembly
    0x27af5b0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27af5b0);
}

// XP2 pending 0x27af650
void pushValue(xp2::Type<"lua_State"> * L, GameCore::UnitOperationTypes t, xp2::Specialization<"GameCore::UnitOperationTypes">) {
    /* XP2 assembly
    0x27af650: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27af650);
}

// XP2 pending 0x27b1150
void pushValue(xp2::Type<"lua_State"> * L, GameCore::GreatPersonIndividualTypes t, xp2::Specialization<"GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x27b1150: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27b1150);
}

// XP2 pending 0x27b11b0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::GreatPersonClassTypes t, xp2::Specialization<"GameCore::GreatPersonClassTypes">) {
    /* XP2 assembly
    0x27b11b0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x27b11b0);
}

// XP2 pending 0x2c9fe10
GameCore::AI::Operation::OPERATION_POINTS toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::AI::Operation::OPERATION_POINTS">) {
    /* XP2 assembly
    0x2c9fe10: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2c9fe10);
}

// XP2 pending 0x2ca00d0
const char * toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"const char *">) {
    /* XP2 assembly
    0x2ca00d0: jmp    1ebce50 <lua_tostring(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2ca00d0);
}

// XP2 pending 0x2ca01f0
unsigned int toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x2ca01f0: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2ca01f0);
}

// XP2 pending 0x2ca0a80
GameCore::BarbarianTribeTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::BarbarianTribeTypes">) {
    /* XP2 assembly
    0x2ca0a80: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2ca0a80);
}

// XP2 pending 0x2ca0b20
GameCore::BarbarianNameTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::BarbarianNameTypes">) {
    /* XP2 assembly
    0x2ca0b20: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2ca0b20);
}

// XP2 pending 0x2caaef0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::Diplomacy::Deal::Item::Types t, xp2::Specialization<"GameCore::Diplomacy::Deal::Item::Types">) {
    /* XP2 assembly
    0x2caaef0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2caaef0);
}

// XP2 pending 0x2cc9f30
GameCore::DirectionTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::DirectionTypes">) {
    /* XP2 assembly
    0x2cc9f30: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cc9f30);
}

// XP2 pending 0x2cc9f90
void pushValue(xp2::Type<"lua_State"> * L, GameCore::FlowDirectionTypes t, xp2::Specialization<"GameCore::FlowDirectionTypes">) {
    /* XP2 assembly
    0x2cc9f90: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cc9f90);
}

// XP2 pending 0x2cca060
void pushValue(xp2::Type<"lua_State"> * L, GameCore::RouteTypes t, xp2::Specialization<"GameCore::RouteTypes">) {
    /* XP2 assembly
    0x2cca060: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cca060);
}

// XP2 pending 0x2cca0c0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::ImprovementTypes t, xp2::Specialization<"GameCore::ImprovementTypes">) {
    /* XP2 assembly
    0x2cca0c0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cca0c0);
}

// XP2 pending 0x2cd0480
void pushValue(xp2::Type<"lua_State"> * L, GameCore::EndTurnBlockingTypes t, xp2::Specialization<"GameCore::EndTurnBlockingTypes">) {
    /* XP2 assembly
    0x2cd0480: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd0480);
}

// XP2 pending 0x2cd0500
void pushValue(xp2::Type<"lua_State"> * L, GameCore::Notifications::Group::Types t, xp2::Specialization<"GameCore::Notifications::Group::Types">) {
    /* XP2 assembly
    0x2cd0500: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd0500);
}

// XP2 pending 0x2cd05d0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::Notifications::Severity::Types t, xp2::Specialization<"GameCore::Notifications::Severity::Types">) {
    /* XP2 assembly
    0x2cd05d0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd05d0);
}

// XP2 pending 0x2cd0630
void pushValue(xp2::Type<"lua_State"> * L, GameCore::Notifications::Types t, xp2::Specialization<"GameCore::Notifications::Types">) {
    /* XP2 assembly
    0x2cd0630: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd0630);
}

// XP2 pending 0x2cd7300
void pushValue(xp2::Type<"lua_State"> * L, GameCore::CivilizationTypes t, xp2::Specialization<"GameCore::CivilizationTypes">) {
    /* XP2 assembly
    0x2cd7300: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd7300);
}

// XP2 pending 0x2cd7430
void pushValue(xp2::Type<"lua_State"> * L, GameCore::CivilizationLevelTypes t, xp2::Specialization<"GameCore::CivilizationLevelTypes">) {
    /* XP2 assembly
    0x2cd7430: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd7430);
}

// XP2 pending 0x2cd7490
void pushValue(xp2::Type<"lua_State"> * L, GameCore::LeaderTypes t, xp2::Specialization<"GameCore::LeaderTypes">) {
    /* XP2 assembly
    0x2cd7490: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd7490);
}

// XP2 pending 0x2cd74f0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::HandicapTypes t, xp2::Specialization<"GameCore::HandicapTypes">) {
    /* XP2 assembly
    0x2cd74f0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd74f0);
}

// XP2 pending 0x2cd7550
void pushValue(xp2::Type<"lua_State"> * L, GameCore::PlayerColorTypes t, xp2::Specialization<"GameCore::PlayerColorTypes">) {
    /* XP2 assembly
    0x2cd7550: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd7550);
}

// XP2 pending 0x2cd75b0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::SlotStatus t, xp2::Specialization<"GameCore::SlotStatus">) {
    /* XP2 assembly
    0x2cd75b0: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd75b0);
}

// XP2 pending 0x2cd8010
GameCore::FixedPoint toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"FixedPointT<8> ">) {
    /* XP2 assembly
    0x2cd8010: push   rbx
    0x2cd8011: mov    rbx,rdi
    0x2cd8014: mov    rdi,rsi
    0x2cd8017: mov    esi,edx
    0x2cd8019: call   1f21cc0 <lua_tonumber(lua_State*, int)@plt>
    0x2cd801e: cvtsd2ss xmm0,xmm0
    0x2cd8022: mov    rdi,rbx
    0x2cd8025: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2cd802a: mov    rax,rbx
    0x2cd802d: pop    rbx
    0x2cd802e: ret
    */
    xp2::unimplemented(0x2cd8010);
}

// XP2 pending 0x2cd8210
GameCore::BoostSource toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::BoostSource">) {
    /* XP2 assembly
    0x2cd8210: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd8210);
}

// XP2 pending 0x2cd82f0
GameCore::PolicyTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::PolicyTypes">) {
    /* XP2 assembly
    0x2cd82f0: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd82f0);
}

// XP2 pending 0x2cd8370
void pushValue(xp2::Type<"lua_State"> * L, GameCore::PolicyTypes t, xp2::Specialization<"GameCore::PolicyTypes">) {
    /* XP2 assembly
    0x2cd8370: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd8370);
}

// XP2 pending 0x2cd9390
GameCore::WarTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::WarTypes">) {
    /* XP2 assembly
    0x2cd9390: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd9390);
}

// XP2 pending 0x2cd94f0
GameCore::AllianceTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::AllianceTypes">) {
    /* XP2 assembly
    0x2cd94f0: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd94f0);
}

// XP2 pending 0x2cd9640
GameCore::DiplomaticVisibilityTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::DiplomaticVisibilityTypes">) {
    /* XP2 assembly
    0x2cd9640: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2cd9640);
}

// XP2 pending 0x2ce45a0
GameCore::UnitPromotionTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::UnitPromotionTypes">) {
    /* XP2 assembly
    0x2ce45a0: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2ce45a0);
}

// XP2 pending 0x2ce6360
void pushValue(xp2::Type<"lua_State"> * L, GameCore::YieldTypes t, xp2::Specialization<"GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2ce6360: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2ce6360);
}

// XP2 pending 0x2ce6520
void pushValue(xp2::Type<"lua_State"> * L, GameCore::RelicSource t, xp2::Specialization<"GameCore::RelicSource">) {
    /* XP2 assembly
    0x2ce6520: jmp    1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2ce6520);
}

// XP2 pending 0x2ce6590
GameCore::RelicSource toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::RelicSource">) {
    /* XP2 assembly
    0x2ce6590: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    */
    xp2::unimplemented(0x2ce6590);
}

} // namespace xp2::GameCore::Lua::Args
