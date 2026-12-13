
#if 0 // XP2 scaffold
// GameCore::AI::CombatOrders
// XP2 pending 0x21a73f0
GameCore::AI::CombatOrders::CombatOrders(GameCore::AI::CombatOrders &&) {
    throw "TODO: reconstruct 0x21a73f0";
}
// XP2 pending 0x21a75e0
GameCore::AI::CombatOrders::CombatOrders(const GameCore::AI::CombatOrders &) {
    throw "TODO: reconstruct 0x21a75e0";
}
// XP2 pending 0x21a7640
GameCore::AI::CombatOrders & GameCore::AI::CombatOrders::operator=(const GameCore::AI::CombatOrders &) {
    throw "TODO: reconstruct 0x21a7640";
}
// XP2 pending 0x21a7330
GameCore::AI::CombatOrders::CombatOrders() {
    throw "TODO: reconstruct 0x21a7330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Tactical
// XP2 pending 0x2195820
GameCore::AI::Tactical::Tactical() {
    throw "TODO: reconstruct 0x2195820";
}
// XP2 pending 0x2195ab0
GameCore::AI::Tactical::~Tactical() {
    throw "TODO: reconstruct 0x2195ab0";
}
// XP2 pending 0x2195b70
bool GameCore::AI::Tactical::Initialize(GameCore::Player::Instance * pPlayer) {
    throw "TODO: reconstruct 0x2195b70";
}
// XP2 pending 0x2196310
void GameCore::AI::Tactical::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    throw "TODO: reconstruct 0x2196310";
}
// XP2 pending 0x2196370
bool GameCore::AI::Tactical::IsInitialized() const {
    throw "TODO: reconstruct 0x2196370";
}
// XP2 pending 0x2196380
void GameCore::AI::Tactical::Uninitialize() {
    throw "TODO: reconstruct 0x2196380";
}
// XP2 pending 0x2195f40
void GameCore::AI::Tactical::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    throw "TODO: reconstruct 0x2195f40";
}
// XP2 pending 0x2195f60
bool GameCore::AI::Tactical::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    throw "TODO: reconstruct 0x2195f60";
}
// XP2 pending 0x2195f90
void GameCore::AI::Tactical::DoTurnEnd(GameCore::AI::Control::ControlPriority priority) {
    throw "TODO: reconstruct 0x2195f90";
}
// XP2 pending 0x219db00
void GameCore::AI::Tactical::PlanCombatMoves(const GameCore::AI::Tactical::UnitList & units, const GameCore::AI::TargetList & targets, GameCore::AI::CombatOrderVector & orders, bool mustBeEqualAttack, bool maximizeSurvival) {
    throw "TODO: reconstruct 0x219db00";
}
// XP2 pending 0x219e910
void GameCore::AI::Tactical::ExecuteAttack(const GameCore::AI::CombatOrderVector & orders) {
    throw "TODO: reconstruct 0x219e910";
}
// XP2 pending 0x2196490
void GameCore::AI::Tactical::RecruitUnits() {
    throw "TODO: reconstruct 0x2196490";
}
// XP2 pending 0x2196470
void GameCore::AI::Tactical::EstablishPriorities() {
    throw "TODO: reconstruct 0x2196470";
}
// XP2 pending 0x2196510
void GameCore::AI::Tactical::AssignMoves() {
    throw "TODO: reconstruct 0x2196510";
}
// XP2 pending 0x219c2d0
void GameCore::AI::Tactical::GatherUnitMoveList() {
    throw "TODO: reconstruct 0x219c2d0";
}
// XP2 pending 0x219c3c0
bool GameCore::AI::Tactical::FindUnitsInStrikingDistance(const GameCore::Map::Plot::Instance * plot, int numTurns, bool allowRangeFire, bool ignoreMeleeInCombatDistrict, GameCore::UnitAITypes excludedUnits) {
    throw "TODO: reconstruct 0x219c3c0";
}
// XP2 pending 0x2196d80
void GameCore::AI::Tactical::PlotAttackUnitMoves(GameCore::AI::AiTargetType targetType, bool allowPoorOdds) {
    throw "TODO: reconstruct 0x2196d80";
}
// XP2 pending 0x21998f0
void GameCore::AI::Tactical::PlotAttackDistrictMoves() {
    throw "TODO: reconstruct 0x21998f0";
}
// XP2 pending 0x2196920
void GameCore::AI::Tactical::PlotBarbarianCampMoves() {
    throw "TODO: reconstruct 0x2196920";
}
// XP2 pending 0x219b860
void GameCore::AI::Tactical::PlotBarbarianRampageMoves() {
    throw "TODO: reconstruct 0x219b860";
}
// XP2 pending 0x21975e0
void GameCore::AI::Tactical::PlotCampDefenseMoves() {
    throw "TODO: reconstruct 0x21975e0";
}
// XP2 pending 0x2197260
void GameCore::AI::Tactical::PlotChaseTargetMoves() {
    throw "TODO: reconstruct 0x2197260";
}
// XP2 pending 0x2196b40
void GameCore::AI::Tactical::PlotCivilianAttackMoves() {
    throw "TODO: reconstruct 0x2196b40";
}
// XP2 pending 0x2197290
void GameCore::AI::Tactical::PlotCoastalRaids() {
    throw "TODO: reconstruct 0x2197290";
}
// XP2 pending 0x21977f0
void GameCore::AI::Tactical::PlotGoodyHutMoves() {
    throw "TODO: reconstruct 0x21977f0";
}
// XP2 pending 0x2197a00
void GameCore::AI::Tactical::PlotHealMoves() {
    throw "TODO: reconstruct 0x2197a00";
}
// XP2 pending 0x219aba0
void GameCore::AI::Tactical::PlotLeaderFormationMoves() {
    throw "TODO: reconstruct 0x219aba0";
}
// XP2 pending 0x219b040
void GameCore::AI::Tactical::PlotSupportFormationMoves() {
    throw "TODO: reconstruct 0x219b040";
}
// XP2 pending 0x2197c00
void GameCore::AI::Tactical::PlotMakeFormationMoves() {
    throw "TODO: reconstruct 0x2197c00";
}
// XP2 pending 0x21984a0
void GameCore::AI::Tactical::PlotMoveToSafety() {
    throw "TODO: reconstruct 0x21984a0";
}
// XP2 pending 0x2197f40
void GameCore::AI::Tactical::PlotPillageMoves(GameCore::AI::AiTargetType targetType) {
    throw "TODO: reconstruct 0x2197f40";
}
// XP2 pending 0x2198100
void GameCore::AI::Tactical::PlotPlunderTrader() {
    throw "TODO: reconstruct 0x2198100";
}
// XP2 pending 0x21982e0
void GameCore::AI::Tactical::PlotPromotionMoves() {
    throw "TODO: reconstruct 0x21982e0";
}
// XP2 pending 0x21987b0
void GameCore::AI::Tactical::PlotWanderMoves() {
    throw "TODO: reconstruct 0x21987b0";
}
// XP2 pending 0x2198bd0
void GameCore::AI::Tactical::PlotWanderNearCampMoves() {
    throw "TODO: reconstruct 0x2198bd0";
}
// XP2 pending 0x21991a0
void GameCore::AI::Tactical::PlotWanderNearCityMoves() {
    throw "TODO: reconstruct 0x21991a0";
}
// XP2 pending 0x219bdc0
void GameCore::AI::Tactical::PlotZombieHordeMoves() {
    throw "TODO: reconstruct 0x219bdc0";
}
// XP2 pending 0x219a1e0
void GameCore::AI::Tactical::PlotAirDeployMoves() {
    throw "TODO: reconstruct 0x219a1e0";
}
// XP2 pending 0x219a540
void GameCore::AI::Tactical::PlotAirRebaseMoves() {
    throw "TODO: reconstruct 0x219a540";
}
// XP2 pending 0x2199cf0
void GameCore::AI::Tactical::PlotAirAssaultMoves() {
    throw "TODO: reconstruct 0x2199cf0";
}
// XP2 pending 0x219ca30
void GameCore::AI::Tactical::ExecuteAttack(const GameCore::AI::AiTarget & target, const GameCore::Map::Plot::Instance * plot, bool mustBeEqualAttack, bool mustSurvive) {
    throw "TODO: reconstruct 0x219ca30";
}
// XP2 pending 0x219d470
void GameCore::AI::Tactical::ExecuteCampDefense(const GameCore::PlotCoord & campLocation) {
    throw "TODO: reconstruct 0x219d470";
}
// XP2 pending 0x219f0f0
void GameCore::AI::Tactical::ExecuteChaseTargetMoves() {
    throw "TODO: reconstruct 0x219f0f0";
}
// XP2 pending 0x219f320
void GameCore::AI::Tactical::ExecuteCivilianAttack(const GameCore::AI::AiTarget & target) {
    throw "TODO: reconstruct 0x219f320";
}
// XP2 pending 0x219f5d0
void GameCore::AI::Tactical::ExecuteCoastalRaids() {
    throw "TODO: reconstruct 0x219f5d0";
}
// XP2 pending 0x219f750
void GameCore::AI::Tactical::ExecuteHealMoves() {
    throw "TODO: reconstruct 0x219f750";
}
// XP2 pending 0x219fa50
void GameCore::AI::Tactical::ExecuteLeaderFormationMoves() {
    throw "TODO: reconstruct 0x219fa50";
}
// XP2 pending 0x219fcb0
void GameCore::AI::Tactical::ExecuteMakeFormationMoves() {
    throw "TODO: reconstruct 0x219fcb0";
}
// XP2 pending 0x219fff0
void GameCore::AI::Tactical::ExecutePillage(const GameCore::AI::AiTarget & target) {
    throw "TODO: reconstruct 0x219fff0";
}
// XP2 pending 0x21a0300
void GameCore::AI::Tactical::ExecutePlunder(const GameCore::AI::AiTarget & target) {
    throw "TODO: reconstruct 0x21a0300";
}
// XP2 pending 0x21a0590
void GameCore::AI::Tactical::ExecutePromotions() {
    throw "TODO: reconstruct 0x21a0590";
}
// XP2 pending 0x219c9d0
void GameCore::AI::Tactical::ExecuteMoveToPlot(GameCore::PlotCoord kLocation, bool bSaveMoves) {
    throw "TODO: reconstruct 0x219c9d0";
}
// XP2 pending 0x21a09f0
void GameCore::AI::Tactical::ExecuteMoveToPlot(GameCore::IDType id, GameCore::PlotCoord kLocation, bool bSaveMoves) {
    throw "TODO: reconstruct 0x21a09f0";
}
// XP2 pending 0x219fe60
void GameCore::AI::Tactical::ExecuteMovesToSafety() {
    throw "TODO: reconstruct 0x219fe60";
}
// XP2 pending 0x219c720
bool GameCore::AI::Tactical::FindClosestUnit(const GameCore::Map::Plot::Instance * pPlot, int iNumTurnsAway, GameCore::UnitAITypes requiredType) {
    throw "TODO: reconstruct 0x219c720";
}
// XP2 pending 0x21a0b40
GameCore::PlotCoord GameCore::AI::Tactical::FindNearbyTarget(GameCore::Unit::Instance * pUnit, int iRange, GameCore::AI::AiTargetType eType) {
    throw "TODO: reconstruct 0x21a0b40";
}
// XP2 pending 0x219d260
bool GameCore::AI::Tactical::MoveToEmptySpaceNearTarget(GameCore::Unit::Instance * pUnit, GameCore::PlotCoord kTarget, bool bLand) {
    throw "TODO: reconstruct 0x219d260";
}
// XP2 pending 0x21a0970
void GameCore::AI::Tactical::RemoveUnitFromTurnList(GameCore::IDType unit) {
    throw "TODO: reconstruct 0x21a0970";
}
// XP2 pending 0x21a1020
int GameCore::AI::Tactical::EstimateDamageToTarget(const GameCore::AI::AiTarget & target, const GameCore::Map::Plot::Instance * plot) {
    throw "TODO: reconstruct 0x21a1020";
}
// XP2 pending 0x2196060
void GameCore::AI::Tactical::OnTurnDeactivate(GameCore::AI::Control::ControlPriority) {
    throw "TODO: reconstruct 0x2196060";
}
// XP2 pending 0x2195e90
void GameCore::AI::Tactical::InitArchive() {
    throw "TODO: reconstruct 0x2195e90";
}
// XP2 pending 0x2195510
void GameCore::AI::Tactical::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2195510";
}
// XP2 pending 0x2195480
void GameCore::AI::Tactical::Write(Serialization::OStream & stream) const {
    throw "TODO: reconstruct 0x2195480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TacticalAiControlCallbacks
// XP2 pending 0x2195b40
GameCore::AI::TacticalAiControlCallbacks::TacticalAiControlCallbacks(GameCore::AI::Tactical * ai) {
    throw "TODO: reconstruct 0x2195b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TacticalAiRecruiter
// XP2 pending 0x21a34e0
GameCore::AI::TacticalAiRecruiter::TacticalAiRecruiter() {
    throw "TODO: reconstruct 0x21a34e0";
}
// XP2 pending 0x21a3d10
bool GameCore::AI::TacticalAiRecruiter::ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    throw "TODO: reconstruct 0x21a3d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TacticalUnit
// XP2 pending 0x21a3990
GameCore::AI::TacticalUnit::TacticalUnit(const GameCore::AI::TacticalUnit &) {
    throw "TODO: reconstruct 0x21a3990";
}
// XP2 pending 0x21a68d0
GameCore::AI::TacticalUnit::TacticalUnit(GameCore::AI::TacticalUnit &&) {
    throw "TODO: reconstruct 0x21a68d0";
}
// XP2 pending 0x21a3520
GameCore::AI::TacticalUnit::TacticalUnit() {
    throw "TODO: reconstruct 0x21a3520";
}
// XP2 pending 0x21a6d10
bool GameCore::AI::TacticalUnit::operator<(const GameCore::AI::TacticalUnit & unit) const {
    throw "TODO: reconstruct 0x21a6d10";
}
// XP2 pending 0x21a3560
void GameCore::AI::TacticalUnit::SetID(int iID) {
    throw "TODO: reconstruct 0x21a3560";
}
// XP2 pending 0x21a36a0
int GameCore::AI::TacticalUnit::GetID() const {
    throw "TODO: reconstruct 0x21a36a0";
}
// XP2 pending 0x21a3bb0
void GameCore::AI::TacticalUnit::SetMovesToTarget(int iMoves) {
    throw "TODO: reconstruct 0x21a3bb0";
}
// XP2 pending 0x21a6d40
int GameCore::AI::TacticalUnit::GetMovesToTarget() const {
    throw "TODO: reconstruct 0x21a6d40";
}
// XP2 pending 0x21a3600
void GameCore::AI::TacticalUnit::SetTarget(const GameCore::Map::Plot::Instance * pPlot) {
    throw "TODO: reconstruct 0x21a3600";
}
// XP2 pending 0x21a3a20
const GameCore::Map::Plot::Instance * GameCore::AI::TacticalUnit::GetTarget() const {
    throw "TODO: reconstruct 0x21a3a20";
}
// XP2 pending 0x21a3a60
int GameCore::AI::TacticalUnit::GetAuxIntData() const {
    throw "TODO: reconstruct 0x21a3a60";
}
// XP2 pending 0x21a3580
void GameCore::AI::TacticalUnit::SetAuxIntData(int iAuxData) {
    throw "TODO: reconstruct 0x21a3580";
}
// XP2 pending 0x21a36d0
void GameCore::AI::TacticalUnit::SetIntermediateLocation(const GameCore::PlotCoord & loc) {
    throw "TODO: reconstruct 0x21a36d0";
}
// XP2 pending 0x21a3a10
const GameCore::PlotCoord & GameCore::AI::TacticalUnit::GetIntermediateLocation() const {
    throw "TODO: reconstruct 0x21a3a10";
}
// XP2 pending 0x21a3570
void GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes type) {
    throw "TODO: reconstruct 0x21a3570";
}
// XP2 pending 0x21a3690
GameCore::UnitTypes GameCore::AI::TacticalUnit::GetUnitType() const {
    throw "TODO: reconstruct 0x21a3690";
}
// XP2 pending 0x21a3c10
void GameCore::AI::TacticalUnit::SetExpectedTargetDamage(int damage) {
    throw "TODO: reconstruct 0x21a3c10";
}
// XP2 pending 0x21a3940
int GameCore::AI::TacticalUnit::GetExpectedTargetDamage() const {
    throw "TODO: reconstruct 0x21a3940";
}
// XP2 pending 0x21a3c20
void GameCore::AI::TacticalUnit::SetExpectedSelfDamage(int damage) {
    throw "TODO: reconstruct 0x21a3c20";
}
// XP2 pending 0x21a3930
int GameCore::AI::TacticalUnit::GetExpectedSelfDamage() const {
    throw "TODO: reconstruct 0x21a3930";
}
#endif // XP2 scaffold
