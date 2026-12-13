
#if 0 // XP2 scaffold
// GameCore::Cache::City::BuildQueue
// XP2 pending 0x271b280
GameCore::Cache::City::BuildQueue::~BuildQueue() {
    throw "TODO: reconstruct 0x271b280";
}
// XP2 pending 0x27096e0
GameCore::Cache::City::BuildQueue::BuildQueue(GameCore::Cache::City::Instance * pkParent) {
    throw "TODO: reconstruct 0x27096e0";
}
// XP2 pending 0x27096f0
void GameCore::Cache::City::BuildQueue::Initialize(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bInitailizeChildObjects) {
    throw "TODO: reconstruct 0x27096f0";
}
// XP2 pending 0x2709700
void GameCore::Cache::City::BuildQueue::Update(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bUpdateChildObjects, bool bSyncCheck) {
    throw "TODO: reconstruct 0x2709700";
}
// XP2 pending 0x2709de0
void GameCore::Cache::City::BuildQueue::Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    throw "TODO: reconstruct 0x2709de0";
}
// XP2 pending 0x2709e40
GameCore::Cache::City::Instance * GameCore::Cache::City::BuildQueue::GetCity() const {
    throw "TODO: reconstruct 0x2709e40";
}
// XP2 pending 0x2709df0
const GameCore::Cache::City::BuildQueueNode * GameCore::Cache::City::BuildQueue::GetAt(uint uiIndex) const {
    throw "TODO: reconstruct 0x2709df0";
}
// XP2 pending 0x2709e30
uint GameCore::Cache::City::BuildQueue::GetSize() const {
    throw "TODO: reconstruct 0x2709e30";
}
// XP2 pending 0x2709e50
int GameCore::Cache::City::BuildQueue::GetProductionYield() const {
    throw "TODO: reconstruct 0x2709e50";
}
// XP2 pending 0x270a110
uint32 GameCore::Cache::City::BuildQueue::GetPreviousProductionTypeHash() const {
    throw "TODO: reconstruct 0x270a110";
}
// XP2 pending 0x270a120
uint32 GameCore::Cache::City::BuildQueue::GetCurrentProductionTypeHash() const {
    throw "TODO: reconstruct 0x270a120";
}
// XP2 pending 0x270a190
GameCore::BuildingTypes GameCore::Cache::City::BuildQueue::GetCurrentProductionBuilding() const {
    throw "TODO: reconstruct 0x270a190";
}
// XP2 pending 0x270a200
GameCore::DistrictTypes GameCore::Cache::City::BuildQueue::GetCurrentProductionDistrict() const {
    throw "TODO: reconstruct 0x270a200";
}
// XP2 pending 0x270a270
GameCore::UnitTypes GameCore::Cache::City::BuildQueue::GetCurrentProductionUnit() const {
    throw "TODO: reconstruct 0x270a270";
}
// XP2 pending 0x270a2e0
GameCore::ProjectTypes GameCore::Cache::City::BuildQueue::GetCurrentProductionProject() const {
    throw "TODO: reconstruct 0x270a2e0";
}
// XP2 pending 0x270a350
uint32 GameCore::Cache::City::BuildQueue::GetCurrentProductionTypeModifier() const {
    throw "TODO: reconstruct 0x270a350";
}
// XP2 pending 0x270a360
bool GameCore::Cache::City::BuildQueue::CanProduce(uint eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, Data::TypedVariantMap * pkResults) const {
    throw "TODO: reconstruct 0x270a360";
}
// XP2 pending 0x270a400
bool GameCore::Cache::City::BuildQueue::CanProduce(const GameCore::City::Operations::Request & kRequest, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const {
    throw "TODO: reconstruct 0x270a400";
}
// XP2 pending 0x270a480
bool GameCore::Cache::City::BuildQueue::CanProduce(uint eProductionHash, const Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const {
    throw "TODO: reconstruct 0x270a480";
}
// XP2 pending 0x270a530
bool GameCore::Cache::City::BuildQueue::CanProduce(uint eProductionHash, const Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const {
    throw "TODO: reconstruct 0x270a530";
}
// XP2 pending 0x270a600
bool GameCore::Cache::City::BuildQueue::CanProduce(const Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const {
    throw "TODO: reconstruct 0x270a600";
}
// XP2 pending 0x270a650
bool GameCore::Cache::City::BuildQueue::CanProduce(const Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const {
    throw "TODO: reconstruct 0x270a650";
}
// XP2 pending 0x270a6c0
int GameCore::Cache::City::BuildQueue::GetTurnsLeft() const {
    throw "TODO: reconstruct 0x270a6c0";
}
// XP2 pending 0x270a730
int GameCore::Cache::City::BuildQueue::GetTurnsLeft(GameCore::HashID eProductionHash) const {
    throw "TODO: reconstruct 0x270a730";
}
// XP2 pending 0x270a810
int GameCore::Cache::City::BuildQueue::GetTurnsLeft(GameCore::HashID eProductionHash, uint eTypeModifier) const {
    throw "TODO: reconstruct 0x270a810";
}
// XP2 pending 0x270a900
bool GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::HashID eProductionHash) const {
    throw "TODO: reconstruct 0x270a900";
}
// XP2 pending 0x270a9e0
bool GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes eUnit) const {
    throw "TODO: reconstruct 0x270a9e0";
}
// XP2 pending 0x270aa20
bool GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::BuildingTypes eBuilding) const {
    throw "TODO: reconstruct 0x270aa20";
}
// XP2 pending 0x270aa00
bool GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::DistrictTypes eDistrict) const {
    throw "TODO: reconstruct 0x270aa00";
}
// XP2 pending 0x270aa40
bool GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::ProjectTypes eProject) const {
    throw "TODO: reconstruct 0x270aa40";
}
// XP2 pending 0x270ab80
bool GameCore::Cache::City::BuildQueue::HasBeenPlaced(GameCore::HashID eProductionHash) const {
    throw "TODO: reconstruct 0x270ab80";
}
// XP2 pending 0x270aa60
bool GameCore::Cache::City::BuildQueue::HasBeenPlaced(GameCore::BuildingTypes eBuilding) const {
    throw "TODO: reconstruct 0x270aa60";
}
// XP2 pending 0x270aaa0
bool GameCore::Cache::City::BuildQueue::HasBeenPlaced(GameCore::DistrictTypes eDistrict) const {
    throw "TODO: reconstruct 0x270aaa0";
}
// XP2 pending 0x270af70
int GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::HashID eProductionHash) const {
    throw "TODO: reconstruct 0x270af70";
}
// XP2 pending 0x270afe0
int GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::UnitTypes eUnit) const {
    throw "TODO: reconstruct 0x270afe0";
}
// XP2 pending 0x270b050
int GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::BuildingTypes eBuilding) const {
    throw "TODO: reconstruct 0x270b050";
}
// XP2 pending 0x270b0c0
int GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::DistrictTypes eDistrict) const {
    throw "TODO: reconstruct 0x270b0c0";
}
// XP2 pending 0x270b130
int GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::ProjectTypes eProject) const {
    throw "TODO: reconstruct 0x270b130";
}
// XP2 pending 0x270aae0
int GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::HashID eProductionHash) const {
    throw "TODO: reconstruct 0x270aae0";
}
// XP2 pending 0x270b1a0
int GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::BuildingTypes eBuilding) const {
    throw "TODO: reconstruct 0x270b1a0";
}
// XP2 pending 0x270b1e0
int GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::DistrictTypes eDistrict) const {
    throw "TODO: reconstruct 0x270b1e0";
}
// XP2 pending 0x270aea0
int GameCore::Cache::City::BuildQueue::GetNumConstructionsAtLocation(int iPlotIndex) const {
    throw "TODO: reconstruct 0x270aea0";
}
// XP2 pending 0x270aef0
void GameCore::Cache::City::BuildQueue::GetConstructionsAtLocation(int iPlotIndex, GameCore::Cache::City::BuildQueue::BuildingTypeArray & kBuildings) const {
    throw "TODO: reconstruct 0x270aef0";
}
// XP2 pending 0x2709e60
int GameCore::Cache::City::BuildQueue::GetProductionProgress(GameCore::HashID eProductionHash) const {
    throw "TODO: reconstruct 0x2709e60";
}
// XP2 pending 0x2709f40
int GameCore::Cache::City::BuildQueue::GetUnitProgress(GameCore::UnitTypes eUnit) const {
    throw "TODO: reconstruct 0x2709f40";
}
// XP2 pending 0x2709f80
int GameCore::Cache::City::BuildQueue::GetBuildingProgress(GameCore::BuildingTypes eBuilding) const {
    throw "TODO: reconstruct 0x2709f80";
}
// XP2 pending 0x2709f60
int GameCore::Cache::City::BuildQueue::GetDistrictProgress(GameCore::DistrictTypes eDistrict) const {
    throw "TODO: reconstruct 0x2709f60";
}
// XP2 pending 0x2709fa0
int GameCore::Cache::City::BuildQueue::GetProjectProgress(GameCore::ProjectTypes eProject) const {
    throw "TODO: reconstruct 0x2709fa0";
}
// XP2 pending 0x2709fc0
int GameCore::Cache::City::BuildQueue::GetUnitCost(GameCore::UnitTypes eUnit) const {
    throw "TODO: reconstruct 0x2709fc0";
}
// XP2 pending 0x2709fe0
int GameCore::Cache::City::BuildQueue::GetUnitCorpsCost(GameCore::UnitTypes eUnit) const {
    throw "TODO: reconstruct 0x2709fe0";
}
// XP2 pending 0x270a000
int GameCore::Cache::City::BuildQueue::GetUnitArmyCost(GameCore::UnitTypes eUnit) const {
    throw "TODO: reconstruct 0x270a000";
}
// XP2 pending 0x270a020
int GameCore::Cache::City::BuildQueue::GetUnitResourceCost(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    throw "TODO: reconstruct 0x270a020";
}
// XP2 pending 0x270a070
int GameCore::Cache::City::BuildQueue::GetUnitCorpsResourceCost(GameCore::UnitTypes eUnit) const {
    throw "TODO: reconstruct 0x270a070";
}
// XP2 pending 0x270a090
int GameCore::Cache::City::BuildQueue::GetUnitArmyResourceCost(GameCore::UnitTypes eUnit) const {
    throw "TODO: reconstruct 0x270a090";
}
// XP2 pending 0x270a0b0
int GameCore::Cache::City::BuildQueue::GetBuildingCost(GameCore::BuildingTypes eBuilding) const {
    throw "TODO: reconstruct 0x270a0b0";
}
// XP2 pending 0x270a0d0
int GameCore::Cache::City::BuildQueue::GetDistrictCost(GameCore::DistrictTypes eDistrict) const {
    throw "TODO: reconstruct 0x270a0d0";
}
// XP2 pending 0x270a0f0
int GameCore::Cache::City::BuildQueue::GetProjectCost(GameCore::ProjectTypes eProject) const {
    throw "TODO: reconstruct 0x270a0f0";
}
// XP2 pending 0x270b210
uint GameCore::Cache::City::BuildQueue::GetConstructionLocationListSize() const {
    throw "TODO: reconstruct 0x270b210";
}
// XP2 pending 0x270b220
uint GameCore::Cache::City::BuildQueue::GetConstructionLocationList(short * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b220";
}
// XP2 pending 0x270b280
uint GameCore::Cache::City::BuildQueue::GetUnitListSize() const {
    throw "TODO: reconstruct 0x270b280";
}
// XP2 pending 0x270b290
void GameCore::Cache::City::BuildQueue::GetUnitsProgress(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b290";
}
// XP2 pending 0x270b2f0
void GameCore::Cache::City::BuildQueue::GetUnitsCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b2f0";
}
// XP2 pending 0x270b350
void GameCore::Cache::City::BuildQueue::GetUnitsCorpsCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b350";
}
// XP2 pending 0x270b3b0
void GameCore::Cache::City::BuildQueue::GetUnitsArmyCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b3b0";
}
// XP2 pending 0x270b410
void GameCore::Cache::City::BuildQueue::GetUnitsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b410";
}
// XP2 pending 0x270b470
void GameCore::Cache::City::BuildQueue::GetUnitsCorpsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b470";
}
// XP2 pending 0x270b4d0
void GameCore::Cache::City::BuildQueue::GetUnitsArmyResourceCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b4d0";
}
// XP2 pending 0x270b530
uint GameCore::Cache::City::BuildQueue::GetBuildingListSize() const {
    throw "TODO: reconstruct 0x270b530";
}
// XP2 pending 0x270b540
void GameCore::Cache::City::BuildQueue::GetBuildingsProgress(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b540";
}
// XP2 pending 0x270b5a0
void GameCore::Cache::City::BuildQueue::GetBuildingsCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b5a0";
}
// XP2 pending 0x270b600
uint GameCore::Cache::City::BuildQueue::GetDistrictListSize() const {
    throw "TODO: reconstruct 0x270b600";
}
// XP2 pending 0x270b610
void GameCore::Cache::City::BuildQueue::GetDistrictsProgress(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b610";
}
// XP2 pending 0x270b670
void GameCore::Cache::City::BuildQueue::GetDistrictsCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b670";
}
// XP2 pending 0x270b6d0
uint GameCore::Cache::City::BuildQueue::GetProjectListSize() const {
    throw "TODO: reconstruct 0x270b6d0";
}
// XP2 pending 0x270b6e0
void GameCore::Cache::City::BuildQueue::GetProjectsProgress(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b6e0";
}
// XP2 pending 0x270b740
void GameCore::Cache::City::BuildQueue::GetProjectsCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x270b740";
}
// XP2 pending 0x270ab90
int GameCore::Cache::City::BuildQueue::NumEntries(GameCore::UnitTypes eUnit) const {
    throw "TODO: reconstruct 0x270ab90";
}
// XP2 pending 0x270ac10
int GameCore::Cache::City::BuildQueue::NumEntries(GameCore::BuildingTypes eBuilding) const {
    throw "TODO: reconstruct 0x270ac10";
}
// XP2 pending 0x270ac90
int GameCore::Cache::City::BuildQueue::NumEntries(GameCore::DistrictTypes eDistrict) const {
    throw "TODO: reconstruct 0x270ac90";
}
// XP2 pending 0x270ad10
int GameCore::Cache::City::BuildQueue::NumEntries(GameCore::ProjectTypes eProject) const {
    throw "TODO: reconstruct 0x270ad10";
}
// XP2 pending 0x270ad90
int GameCore::Cache::City::BuildQueue::NumEntries(GameCore::HashID eProductionHash) const {
    throw "TODO: reconstruct 0x270ad90";
}
// XP2 pending 0x2709730
void GameCore::Cache::City::BuildQueue::Check(const GameCore::City::BuildQueue * pkCityBuildQueue, const GameCore::Cache::City::BuildQueue::Values & kValues) {
    throw "TODO: reconstruct 0x2709730";
}
// XP2 pending 0x2709a90
void GameCore::Cache::City::BuildQueue::Fill(const GameCore::City::BuildQueue * pkCityBuildQueue, GameCore::Cache::City::BuildQueue::Values & kValues) {
    throw "TODO: reconstruct 0x2709a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::BuildQueue::Values
// XP2 pending 0x270b7a0
GameCore::Cache::City::BuildQueue::Values::Values() {
    throw "TODO: reconstruct 0x270b7a0";
}
// XP2 pending 0x270b9a0
GameCore::Cache::City::BuildQueue::Values & GameCore::Cache::City::BuildQueue::Values::operator=(const GameCore::Cache::City::BuildQueue::Values &) {
    throw "TODO: reconstruct 0x270b9a0";
}
// XP2 pending 0x270d4e0
GameCore::Cache::City::BuildQueue::Values::~Values() {
    throw "TODO: reconstruct 0x270d4e0";
}
#endif // XP2 scaffold
