
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::BaseCommand
// XP2 pending 0x2d5a970
GameCore::WorldBuilder::City::BaseCommand::~BaseCommand() {
    throw "TODO: reconstruct 0x2d5a970";
}
// XP2 pending 0x2d58520
GameCore::WorldBuilder::City::BaseCommand::BaseCommand() {
    throw "TODO: reconstruct 0x2d58520";
}
// XP2 pending 0x2d58560
GameCore::WorldBuilder::City::BaseCommand::BaseCommand(GameCore::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x2d58560";
}
// XP2 pending 0x2d585d0
GameCore::WorldBuilder::City::BaseCommand::BaseCommand(GameCore::Player::CityID kCityID) {
    throw "TODO: reconstruct 0x2d585d0";
}
// XP2 pending 0x2d58620
bool GameCore::WorldBuilder::City::BaseCommand::IsValidID() const {
    throw "TODO: reconstruct 0x2d58620";
}
// XP2 pending 0x2d58680
bool GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const {
    throw "TODO: reconstruct 0x2d58680";
}
// XP2 pending 0x2d586b0
GameCore::Player::Instance * GameCore::WorldBuilder::City::BaseCommand::GetPlayer() {
    throw "TODO: reconstruct 0x2d586b0";
}
// XP2 pending 0x2d58700
GameCore::Player::Cities * GameCore::WorldBuilder::City::BaseCommand::GetPlayerCities() {
    throw "TODO: reconstruct 0x2d58700";
}
// XP2 pending 0x2d58720
GameCore::City::Instance * GameCore::WorldBuilder::City::BaseCommand::GetCity() {
    throw "TODO: reconstruct 0x2d58720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandCreate
// XP2 pending 0x2d5a7b0
GameCore::WorldBuilder::City::CommandCreate::~CommandCreate() {
    throw "TODO: reconstruct 0x2d5a7b0";
}
// XP2 pending 0x2d5a7e0
GameCore::WorldBuilder::City::CommandCreate::~CommandCreate() {
    throw "TODO: reconstruct 0x2d5a7e0";
}
// XP2 pending 0x2d5a800
uint GameCore::WorldBuilder::City::CommandCreate::GetType() const {
    throw "TODO: reconstruct 0x2d5a800";
}
// XP2 pending 0x2d58760
GameCore::WorldBuilder::City::CommandCreate::CommandCreate(GameCore::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x2d58760";
}
// XP2 pending 0x2d587f0
const char * GameCore::WorldBuilder::City::CommandCreate::GetName() const {
    throw "TODO: reconstruct 0x2d587f0";
}
// XP2 pending 0x2d588f0
bool GameCore::WorldBuilder::City::CommandCreate::CanUndo() const {
    throw "TODO: reconstruct 0x2d588f0";
}
// XP2 pending 0x2d58900
bool GameCore::WorldBuilder::City::CommandCreate::Undo() {
    throw "TODO: reconstruct 0x2d58900";
}
// XP2 pending 0x2d58800
bool GameCore::WorldBuilder::City::CommandCreate::CanRedo() const {
    throw "TODO: reconstruct 0x2d58800";
}
// XP2 pending 0x2d58810
bool GameCore::WorldBuilder::City::CommandCreate::Redo() {
    throw "TODO: reconstruct 0x2d58810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandCreateBuilding
// XP2 pending 0x2d5a8b0
GameCore::WorldBuilder::City::CommandCreateBuilding::~CommandCreateBuilding() {
    throw "TODO: reconstruct 0x2d5a8b0";
}
// XP2 pending 0x2d5a8d0
uint GameCore::WorldBuilder::City::CommandCreateBuilding::GetType() const {
    throw "TODO: reconstruct 0x2d5a8d0";
}
// XP2 pending 0x2d58cf0
GameCore::WorldBuilder::City::CommandCreateBuilding::CommandCreateBuilding() {
    throw "TODO: reconstruct 0x2d58cf0";
}
// XP2 pending 0x2d58d30
bool GameCore::WorldBuilder::City::CommandCreateBuilding::Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d58d30";
}
// XP2 pending 0x2d58d90
const char * GameCore::WorldBuilder::City::CommandCreateBuilding::GetName() const {
    throw "TODO: reconstruct 0x2d58d90";
}
// XP2 pending 0x2d58eb0
bool GameCore::WorldBuilder::City::CommandCreateBuilding::CanUndo() const {
    throw "TODO: reconstruct 0x2d58eb0";
}
// XP2 pending 0x2d58ec0
bool GameCore::WorldBuilder::City::CommandCreateBuilding::Undo() {
    throw "TODO: reconstruct 0x2d58ec0";
}
// XP2 pending 0x2d58da0
bool GameCore::WorldBuilder::City::CommandCreateBuilding::CanRedo() const {
    throw "TODO: reconstruct 0x2d58da0";
}
// XP2 pending 0x2d58db0
bool GameCore::WorldBuilder::City::CommandCreateBuilding::Redo() {
    throw "TODO: reconstruct 0x2d58db0";
}
// XP2 pending 0x2d58de0
bool GameCore::WorldBuilder::City::CommandCreateBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults) {
    throw "TODO: reconstruct 0x2d58de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandCreateDistrict
// XP2 pending 0x2d5a910
GameCore::WorldBuilder::City::CommandCreateDistrict::~CommandCreateDistrict() {
    throw "TODO: reconstruct 0x2d5a910";
}
// XP2 pending 0x2d5a930
uint GameCore::WorldBuilder::City::CommandCreateDistrict::GetType() const {
    throw "TODO: reconstruct 0x2d5a930";
}
// XP2 pending 0x2d59150
GameCore::WorldBuilder::City::CommandCreateDistrict::CommandCreateDistrict() {
    throw "TODO: reconstruct 0x2d59150";
}
// XP2 pending 0x2d59190
bool GameCore::WorldBuilder::City::CommandCreateDistrict::Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d59190";
}
// XP2 pending 0x2d591f0
const char * GameCore::WorldBuilder::City::CommandCreateDistrict::GetName() const {
    throw "TODO: reconstruct 0x2d591f0";
}
// XP2 pending 0x2d59310
bool GameCore::WorldBuilder::City::CommandCreateDistrict::CanUndo() const {
    throw "TODO: reconstruct 0x2d59310";
}
// XP2 pending 0x2d59320
bool GameCore::WorldBuilder::City::CommandCreateDistrict::Undo() {
    throw "TODO: reconstruct 0x2d59320";
}
// XP2 pending 0x2d59200
bool GameCore::WorldBuilder::City::CommandCreateDistrict::CanRedo() const {
    throw "TODO: reconstruct 0x2d59200";
}
// XP2 pending 0x2d59210
bool GameCore::WorldBuilder::City::CommandCreateDistrict::Redo() {
    throw "TODO: reconstruct 0x2d59210";
}
// XP2 pending 0x2d59240
bool GameCore::WorldBuilder::City::CommandCreateDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults) {
    throw "TODO: reconstruct 0x2d59240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandRemove
// XP2 pending 0x2d5a820
GameCore::WorldBuilder::City::CommandRemove::~CommandRemove() {
    throw "TODO: reconstruct 0x2d5a820";
}
// XP2 pending 0x2d5a850
GameCore::WorldBuilder::City::CommandRemove::~CommandRemove() {
    throw "TODO: reconstruct 0x2d5a850";
}
// XP2 pending 0x2d5a870
uint GameCore::WorldBuilder::City::CommandRemove::GetType() const {
    throw "TODO: reconstruct 0x2d5a870";
}
// XP2 pending 0x2d58920
GameCore::WorldBuilder::City::CommandRemove::CommandRemove(GameCore::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x2d58920";
}
// XP2 pending 0x2d58a10
const char * GameCore::WorldBuilder::City::CommandRemove::GetName() const {
    throw "TODO: reconstruct 0x2d58a10";
}
// XP2 pending 0x2d58a50
bool GameCore::WorldBuilder::City::CommandRemove::CanUndo() const {
    throw "TODO: reconstruct 0x2d58a50";
}
// XP2 pending 0x2d58a60
bool GameCore::WorldBuilder::City::CommandRemove::Undo() {
    throw "TODO: reconstruct 0x2d58a60";
}
// XP2 pending 0x2d58a20
bool GameCore::WorldBuilder::City::CommandRemove::CanRedo() const {
    throw "TODO: reconstruct 0x2d58a20";
}
// XP2 pending 0x2d58a30
bool GameCore::WorldBuilder::City::CommandRemove::Redo() {
    throw "TODO: reconstruct 0x2d58a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandRemoveBuilding
// XP2 pending 0x2d5a8e0
GameCore::WorldBuilder::City::CommandRemoveBuilding::~CommandRemoveBuilding() {
    throw "TODO: reconstruct 0x2d5a8e0";
}
// XP2 pending 0x2d5a900
uint GameCore::WorldBuilder::City::CommandRemoveBuilding::GetType() const {
    throw "TODO: reconstruct 0x2d5a900";
}
// XP2 pending 0x2d58ef0
GameCore::WorldBuilder::City::CommandRemoveBuilding::CommandRemoveBuilding() {
    throw "TODO: reconstruct 0x2d58ef0";
}
// XP2 pending 0x2d58f30
bool GameCore::WorldBuilder::City::CommandRemoveBuilding::Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding) {
    throw "TODO: reconstruct 0x2d58f30";
}
// XP2 pending 0x2d59020
const char * GameCore::WorldBuilder::City::CommandRemoveBuilding::GetName() const {
    throw "TODO: reconstruct 0x2d59020";
}
// XP2 pending 0x2d59130
bool GameCore::WorldBuilder::City::CommandRemoveBuilding::CanUndo() const {
    throw "TODO: reconstruct 0x2d59130";
}
// XP2 pending 0x2d59140
bool GameCore::WorldBuilder::City::CommandRemoveBuilding::Undo() {
    throw "TODO: reconstruct 0x2d59140";
}
// XP2 pending 0x2d59030
bool GameCore::WorldBuilder::City::CommandRemoveBuilding::CanRedo() const {
    throw "TODO: reconstruct 0x2d59030";
}
// XP2 pending 0x2d59040
bool GameCore::WorldBuilder::City::CommandRemoveBuilding::Redo() {
    throw "TODO: reconstruct 0x2d59040";
}
// XP2 pending 0x2d59050
bool GameCore::WorldBuilder::City::CommandRemoveBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    throw "TODO: reconstruct 0x2d59050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandRemoveDistrict
// XP2 pending 0x2d5a940
GameCore::WorldBuilder::City::CommandRemoveDistrict::~CommandRemoveDistrict() {
    throw "TODO: reconstruct 0x2d5a940";
}
// XP2 pending 0x2d5a960
uint GameCore::WorldBuilder::City::CommandRemoveDistrict::GetType() const {
    throw "TODO: reconstruct 0x2d5a960";
}
// XP2 pending 0x2d59350
GameCore::WorldBuilder::City::CommandRemoveDistrict::CommandRemoveDistrict() {
    throw "TODO: reconstruct 0x2d59350";
}
// XP2 pending 0x2d59390
bool GameCore::WorldBuilder::City::CommandRemoveDistrict::Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict) {
    throw "TODO: reconstruct 0x2d59390";
}
// XP2 pending 0x2d59470
const char * GameCore::WorldBuilder::City::CommandRemoveDistrict::GetName() const {
    throw "TODO: reconstruct 0x2d59470";
}
// XP2 pending 0x2d59570
bool GameCore::WorldBuilder::City::CommandRemoveDistrict::CanUndo() const {
    throw "TODO: reconstruct 0x2d59570";
}
// XP2 pending 0x2d59580
bool GameCore::WorldBuilder::City::CommandRemoveDistrict::Undo() {
    throw "TODO: reconstruct 0x2d59580";
}
// XP2 pending 0x2d59480
bool GameCore::WorldBuilder::City::CommandRemoveDistrict::CanRedo() const {
    throw "TODO: reconstruct 0x2d59480";
}
// XP2 pending 0x2d59490
bool GameCore::WorldBuilder::City::CommandRemoveDistrict::Redo() {
    throw "TODO: reconstruct 0x2d59490";
}
// XP2 pending 0x2d594a0
bool GameCore::WorldBuilder::City::CommandRemoveDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    throw "TODO: reconstruct 0x2d594a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandSetPlotOwner
// XP2 pending 0x2d5a880
GameCore::WorldBuilder::City::CommandSetPlotOwner::~CommandSetPlotOwner() {
    throw "TODO: reconstruct 0x2d5a880";
}
// XP2 pending 0x2d5a8a0
uint GameCore::WorldBuilder::City::CommandSetPlotOwner::GetType() const {
    throw "TODO: reconstruct 0x2d5a8a0";
}
// XP2 pending 0x2d58af0
GameCore::WorldBuilder::City::CommandSetPlotOwner::CommandSetPlotOwner(GameCore::Player::CityID ePrevOwner, GameCore::Player::CityID eNewOwner, GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2d58af0";
}
// XP2 pending 0x2d58b90
const char * GameCore::WorldBuilder::City::CommandSetPlotOwner::GetName() const {
    throw "TODO: reconstruct 0x2d58b90";
}
// XP2 pending 0x2d58cd0
bool GameCore::WorldBuilder::City::CommandSetPlotOwner::CanUndo() const {
    throw "TODO: reconstruct 0x2d58cd0";
}
// XP2 pending 0x2d58ce0
bool GameCore::WorldBuilder::City::CommandSetPlotOwner::Undo() {
    throw "TODO: reconstruct 0x2d58ce0";
}
// XP2 pending 0x2d58ba0
bool GameCore::WorldBuilder::City::CommandSetPlotOwner::CanRedo() const {
    throw "TODO: reconstruct 0x2d58ba0";
}
// XP2 pending 0x2d58bb0
bool GameCore::WorldBuilder::City::CommandSetPlotOwner::Redo() {
    throw "TODO: reconstruct 0x2d58bb0";
}
// XP2 pending 0x2d58bc0
bool GameCore::WorldBuilder::City::CommandSetPlotOwner::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    throw "TODO: reconstruct 0x2d58bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::Manager
// XP2 pending 0x2d59590
GameCore::WorldBuilder::City::Manager::Manager() {
    throw "TODO: reconstruct 0x2d59590";
}
// XP2 pending 0x2d595e0
GameCore::WorldBuilder::City::Manager::~Manager() {
    throw "TODO: reconstruct 0x2d595e0";
}
// XP2 pending 0x2d59660
void GameCore::WorldBuilder::City::Manager::Initialize() {
    throw "TODO: reconstruct 0x2d59660";
}
// XP2 pending 0x2d59640
void GameCore::WorldBuilder::City::Manager::Uninitialize() {
    throw "TODO: reconstruct 0x2d59640";
}
// XP2 pending 0x2d59870
GameCore::Player::CityID GameCore::WorldBuilder::City::Manager::Create(GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d59870";
}
// XP2 pending 0x2d599c0
void GameCore::WorldBuilder::City::Manager::Remove(const GameCore::Player::CityID & kCity) {
    throw "TODO: reconstruct 0x2d599c0";
}
// XP2 pending 0x2d59a70
void GameCore::WorldBuilder::City::Manager::RemoveAll(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2d59a70";
}
// XP2 pending 0x2d59ba0
void GameCore::WorldBuilder::City::Manager::SetCityValue(const GameCore::Player::CityID & kCity, uint uiType, const char * pszName, Data::TypedVariant && kValue) {
    throw "TODO: reconstruct 0x2d59ba0";
}
// XP2 pending 0x2d59c20
void GameCore::WorldBuilder::City::Manager::SetCityValue(const GameCore::Player::CityID & kCity, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue) {
    throw "TODO: reconstruct 0x2d59c20";
}
// XP2 pending 0x2d59cd0
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::City::Manager::GetCityValue(const GameCore::Player::CityID & kCity, uint uiType) {
    throw "TODO: reconstruct 0x2d59cd0";
}
// XP2 pending 0x2d59d10
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::City::Manager::GetCityValue(const GameCore::Player::CityID & kCity, uint uiType, const char * pszName) {
    throw "TODO: reconstruct 0x2d59d10";
}
// XP2 pending 0x2d59ed0
void GameCore::WorldBuilder::City::Manager::SetPlotOwner(const GameCore::PlotCoord & kLocation, const GameCore::Player::CityID & kCity) {
    throw "TODO: reconstruct 0x2d59ed0";
}
// XP2 pending 0x2d5a010
bool GameCore::WorldBuilder::City::Manager::CreateBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation, GameCore::Requirements::Results * pkResult) {
    throw "TODO: reconstruct 0x2d5a010";
}
// XP2 pending 0x2d5a130
bool GameCore::WorldBuilder::City::Manager::RemoveBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding) {
    throw "TODO: reconstruct 0x2d5a130";
}
// XP2 pending 0x2d5a220
bool GameCore::WorldBuilder::City::Manager::RemoveAllBuildings(const GameCore::Player::CityID & kOwningCity) {
    throw "TODO: reconstruct 0x2d5a220";
}
// XP2 pending 0x2d5a230
bool GameCore::WorldBuilder::City::Manager::CreateDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation, GameCore::Requirements::Results * pkResult) {
    throw "TODO: reconstruct 0x2d5a230";
}
// XP2 pending 0x2d5a350
bool GameCore::WorldBuilder::City::Manager::RemoveDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict) {
    throw "TODO: reconstruct 0x2d5a350";
}
// XP2 pending 0x2d5a440
bool GameCore::WorldBuilder::City::Manager::RemoveAllDistricts(const GameCore::Player::CityID & kOwningCity) {
    throw "TODO: reconstruct 0x2d5a440";
}
// XP2 pending 0x2d59d60
void GameCore::WorldBuilder::City::Manager::SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, const char * pszName, Data::TypedVariant && kValue) {
    throw "TODO: reconstruct 0x2d59d60";
}
// XP2 pending 0x2d59de0
void GameCore::WorldBuilder::City::Manager::SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue) {
    throw "TODO: reconstruct 0x2d59de0";
}
// XP2 pending 0x2d59e40
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::City::Manager::GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType) {
    throw "TODO: reconstruct 0x2d59e40";
}
// XP2 pending 0x2d59e80
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::City::Manager::GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, const char * pszName) {
    throw "TODO: reconstruct 0x2d59e80";
}
// XP2 pending 0x2d5cbe0
const GameCore::WorldBuilder::ChangedObjects & GameCore::WorldBuilder::City::Manager::GetChangedObjects() const {
    throw "TODO: reconstruct 0x2d5cbe0";
}
// XP2 pending 0x2d5a470
GameCore::WorldBuilder::City::Manager & GameCore::WorldBuilder::City::Manager::GetInstance() {
    throw "TODO: reconstruct 0x2d5a470";
}
// XP2 pending 0x2d59c80
GameCore::WorldBuilder::ValueChangeHandler * GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType) {
    throw "TODO: reconstruct 0x2d59c80";
}
// XP2 pending 0x2d597f0
void GameCore::WorldBuilder::City::Manager::RegisterValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType, GameCore::WorldBuilder::ValueChangeHandler * pkHandler) {
    throw "TODO: reconstruct 0x2d597f0";
}
// XP2 pending 0x2d59750
void GameCore::WorldBuilder::City::Manager::ClearValueHandlers() {
    throw "TODO: reconstruct 0x2d59750";
}
// XP2 pending 0x2d5a450
GameCore::WorldBuilder::City::Manager::ValueHandlerMap * GameCore::WorldBuilder::City::Manager::GetValueHandlerMap(GameCore::Player::ComponentID::Type eComponentType) {
    throw "TODO: reconstruct 0x2d5a450";
}
#endif // XP2 scaffold
