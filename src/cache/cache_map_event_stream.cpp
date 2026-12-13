
#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::Manager
// XP2 pending 0x27bd630
GameCore::Cache::Map::EventStream::Manager::Manager() {
    throw "TODO: reconstruct 0x27bd630";
}
// XP2 pending 0x27bc6c0
uint GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::Map::Plot::Instance * pkPlot, bool bChildObjects) {
    throw "TODO: reconstruct 0x27bc6c0";
}
// XP2 pending 0x27bc800
uint GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, GameCore::PlayerTypes ePlayer, const GameCore::Map::Player::Visibility::Instance * pkVisibility, uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayerType, bool bChildObjects) {
    throw "TODO: reconstruct 0x27bc800";
}
// XP2 pending 0x27bc750
uint GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, uint uiPlotIndex, uint hKey, Data::VariantContainer * pkProperties) {
    throw "TODO: reconstruct 0x27bc750";
}
// XP2 pending 0x27bc890
uint GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::PlotAppealEntry && kEntry) {
    throw "TODO: reconstruct 0x27bc890";
}
// XP2 pending 0x27bc8d0
void GameCore::Cache::Map::EventStream::Manager::Process(GameCore::Cache::Map::EventStream::Type eType, uint uiID) {
    throw "TODO: reconstruct 0x27bc8d0";
}
// XP2 pending 0x27bca90
void GameCore::Cache::Map::EventStream::Manager::Destroy(GameCore::Cache::Map::EventStream::Type eType, uint uiID) {
    throw "TODO: reconstruct 0x27bca90";
}
// XP2 pending 0x27bcaf0
void GameCore::Cache::Map::EventStream::Manager::Clear() {
    throw "TODO: reconstruct 0x27bcaf0";
}
// XP2 pending 0x27bbdd0
void GameCore::Cache::Map::EventStream::Manager::Initialize() {
    throw "TODO: reconstruct 0x27bbdd0";
}
// XP2 pending 0x27bc440
void GameCore::Cache::Map::EventStream::Manager::Uninitialize() {
    throw "TODO: reconstruct 0x27bc440";
}
// XP2 pending 0x27bcee0
void GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(uint hEvent, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x27bcee0";
}
// XP2 pending 0x27bd370
void GameCore::Cache::Map::EventStream::Manager::PublishVisibilityCacheUpdate(uint hEvent, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes ePlayer, GameCore::VisibilityLayerTypes eLayer) {
    throw "TODO: reconstruct 0x27bd370";
}
// XP2 pending 0x27bd050
void GameCore::Cache::Map::EventStream::Manager::PublishMapPlotImprovementYieldCacheUpdate(uint hEvent, const GameCore::PlotCoord & kLocation, bool bForceRemove) {
    throw "TODO: reconstruct 0x27bd050";
}
// XP2 pending 0x27bd2c0
void GameCore::Cache::Map::EventStream::Manager::PublishAdjacentMapPlotImprovementYieldCacheUpdate(uint hEvent, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x27bd2c0";
}
// XP2 pending 0x27bcf60
void GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheDynamicPropertyUpdate(uint hEvent, const GameCore::PlotCoord & kLocation, uint uiKey) {
    throw "TODO: reconstruct 0x27bcf60";
}
// XP2 pending 0x27bc490
const char * GameCore::Cache::Map::EventStream::Manager::GetName() const {
    throw "TODO: reconstruct 0x27bc490";
}
// XP2 pending 0x27bc4a0
void GameCore::Cache::Map::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    throw "TODO: reconstruct 0x27bc4a0";
}
// XP2 pending 0x27bbe40
void GameCore::Cache::Map::EventStream::Manager::RegisterEvents() {
    throw "TODO: reconstruct 0x27bbe40";
}
// XP2 pending 0x27bc480
void GameCore::Cache::Map::EventStream::Manager::UnregisterEvents() {
    throw "TODO: reconstruct 0x27bc480";
}
// XP2 pending 0x27bcb20
void GameCore::Cache::Map::EventStream::Manager::OnResourceAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcb20";
}
// XP2 pending 0x27bcb40
void GameCore::Cache::Map::EventStream::Manager::OnResourceRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcb40";
}
// XP2 pending 0x27bcb80
void GameCore::Cache::Map::EventStream::Manager::OnResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcb80";
}
// XP2 pending 0x27bcb90
void GameCore::Cache::Map::EventStream::Manager::OnResourceVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcb90";
}
// XP2 pending 0x27bcbe0
void GameCore::Cache::Map::EventStream::Manager::OnImprovementAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcbe0";
}
// XP2 pending 0x27bcc20
void GameCore::Cache::Map::EventStream::Manager::OnImprovementRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcc20";
}
// XP2 pending 0x27bcc60
void GameCore::Cache::Map::EventStream::Manager::OnImprovementChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcc60";
}
// XP2 pending 0x27bcca0
void GameCore::Cache::Map::EventStream::Manager::OnImprovementVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcca0";
}
// XP2 pending 0x27bccf0
void GameCore::Cache::Map::EventStream::Manager::OnPlotVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bccf0";
}
// XP2 pending 0x27bcd50
void GameCore::Cache::Map::EventStream::Manager::OnPlotTerrainChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcd50";
}
// XP2 pending 0x27bcd60
void GameCore::Cache::Map::EventStream::Manager::OnPlotMarkerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcd60";
}
// XP2 pending 0x27bcd70
void GameCore::Cache::Map::EventStream::Manager::OnPlotOwnershipChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcd70";
}
// XP2 pending 0x27bcd80
void GameCore::Cache::Map::EventStream::Manager::OnPlotWorkersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcd80";
}
// XP2 pending 0x27bcd40
void GameCore::Cache::Map::EventStream::Manager::OnPlotStateChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcd40";
}
// XP2 pending 0x27bcd90
void GameCore::Cache::Map::EventStream::Manager::OnPlotRiversChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcd90";
}
// XP2 pending 0x27bcda0
void GameCore::Cache::Map::EventStream::Manager::OnPlotCliffsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcda0";
}
// XP2 pending 0x27bcdb0
void GameCore::Cache::Map::EventStream::Manager::OnPlotFeatureChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcdb0";
}
// XP2 pending 0x27bcdc0
void GameCore::Cache::Map::EventStream::Manager::OnPlotPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcdc0";
}
// XP2 pending 0x27bcdd0
void GameCore::Cache::Map::EventStream::Manager::OnPlotPassabilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcdd0";
}
// XP2 pending 0x27bcde0
void GameCore::Cache::Map::EventStream::Manager::OnPlotAppealChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcde0";
}
// XP2 pending 0x27bcea0
void GameCore::Cache::Map::EventStream::Manager::OnRouteAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcea0";
}
// XP2 pending 0x27bceb0
void GameCore::Cache::Map::EventStream::Manager::OnRouteRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bceb0";
}
// XP2 pending 0x27bcec0
void GameCore::Cache::Map::EventStream::Manager::OnRouteChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    throw "TODO: reconstruct 0x27bcec0";
}
// XP2 pending 0x27bcb30
void GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    throw "TODO: reconstruct 0x27bcb30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::PlotAppealEntry
// XP2 pending 0x27bde60
GameCore::Cache::Map::EventStream::PlotAppealEntry::PlotAppealEntry() {
    throw "TODO: reconstruct 0x27bde60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::PlotAppealEntryValue
// XP2 pending 0x27be1d0
GameCore::Cache::Map::EventStream::PlotAppealEntryValue::PlotAppealEntryValue() {
    throw "TODO: reconstruct 0x27be1d0";
}
// XP2 pending 0x27bde70
void GameCore::Cache::Map::EventStream::PlotAppealEntryValue::Set(int iAppeal) {
    throw "TODO: reconstruct 0x27bde70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::PlotPropertiesEntry
// XP2 pending 0x27bbd40
GameCore::Cache::Map::EventStream::PlotPropertiesEntry::PlotPropertiesEntry() {
    throw "TODO: reconstruct 0x27bbd40";
}
// XP2 pending 0x27bbd50
GameCore::Cache::Map::EventStream::PlotPropertiesEntry::PlotPropertiesEntry(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & rhs) {
    throw "TODO: reconstruct 0x27bbd50";
}
// XP2 pending 0x27bbd70
GameCore::Cache::Map::EventStream::PlotPropertiesEntry::PlotPropertiesEntry(GameCore::Cache::Map::EventStream::PlotPropertiesEntry && rhs) {
    throw "TODO: reconstruct 0x27bbd70";
}
// XP2 pending 0x27bbda0
GameCore::Cache::Map::EventStream::PlotPropertiesEntry::~PlotPropertiesEntry() {
    throw "TODO: reconstruct 0x27bbda0";
}
// XP2 pending 0x27bbdb0
void GameCore::Cache::Map::EventStream::PlotPropertiesEntry::Clear() {
    throw "TODO: reconstruct 0x27bbdb0";
}
#endif // XP2 scaffold
