
#if 0 // XP2 scaffold
// GameCore::Exports::Map
// XP2 pending 0x2c89920
GameCore::Exports::Map::Map(GameCore::Map::Instance * pkMap) {
    throw "TODO: reconstruct 0x2c89920";
}
// XP2 pending 0x2c89960
GameCore::Exports::Map::Map(const GameCore::Cache::Map::Instance * pkMap) {
    throw "TODO: reconstruct 0x2c89960";
}
// XP2 pending 0x2c899a0
GameCore::Exports::Map::~Map() {
    throw "TODO: reconstruct 0x2c899a0";
}
// XP2 pending 0x2c899b0
void * GameCore::Exports::Map::QueryInterface(Types::GUID guidInterface) {
    throw "TODO: reconstruct 0x2c899b0";
}
// XP2 pending 0x2c89a20
GameCore::Interfaces::ICvUnknown * GameCore::Exports::Map::EditComponent(Types::GUID guidInterface) {
    throw "TODO: reconstruct 0x2c89a20";
}
// XP2 pending 0x2c89ae0
const GameCore::Interfaces::ICvUnknown * GameCore::Exports::Map::GetComponent(Types::GUID guidInterface) const {
    throw "TODO: reconstruct 0x2c89ae0";
}
// XP2 pending 0x2c89d60
GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::EditPlot(uint uiPlotIndex) {
    throw "TODO: reconstruct 0x2c89d60";
}
// XP2 pending 0x2c89dc0
const GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::GetPlot(uint uiPlotIndex) const {
    throw "TODO: reconstruct 0x2c89dc0";
}
// XP2 pending 0x2c89e50
GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::EditPlot(int iX, int iY) {
    throw "TODO: reconstruct 0x2c89e50";
}
// XP2 pending 0x2c89eb0
const GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::GetPlot(int iX, int iY) const {
    throw "TODO: reconstruct 0x2c89eb0";
}
// XP2 pending 0x2c89f40
GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::EditPlot(const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2c89f40";
}
// XP2 pending 0x2c89fa0
const GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::GetPlot(const GameCore::PlotCoord & kLocation) const {
    throw "TODO: reconstruct 0x2c89fa0";
}
// XP2 pending 0x2c8a030
GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::EditAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) {
    throw "TODO: reconstruct 0x2c8a030";
}
// XP2 pending 0x2c8a0a0
const GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    throw "TODO: reconstruct 0x2c8a0a0";
}
// XP2 pending 0x2c8a100
int GameCore::Exports::Map::GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    throw "TODO: reconstruct 0x2c8a100";
}
// XP2 pending 0x2c8a170
GameCore::PlotCoord GameCore::Exports::Map::GetPlotCoord(int iPlotX, int iPlotY) const {
    throw "TODO: reconstruct 0x2c8a170";
}
// XP2 pending 0x2c8a280
GameCore::PlotCoord GameCore::Exports::Map::GetPlotCoord(const GameCore::PlotCoord & kLocation) const {
    throw "TODO: reconstruct 0x2c8a280";
}
// XP2 pending 0x2c8a3a0
GameCore::PlotCoord GameCore::Exports::Map::GetPlotCoord(int iIndex) const {
    throw "TODO: reconstruct 0x2c8a3a0";
}
// XP2 pending 0x2c8a150
GameCore::DirectionTypes GameCore::Exports::Map::GetDirectionToPlot(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    throw "TODO: reconstruct 0x2c8a150";
}
// XP2 pending 0x2c8a120
GameCore::PlotCoord GameCore::Exports::Map::GetAdjacentPlotLocation(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    throw "TODO: reconstruct 0x2c8a120";
}
// XP2 pending 0x2c8a440
uint32 GameCore::Exports::Map::GetPlotIndex(GameCore::PlotCoord kCoord) const {
    throw "TODO: reconstruct 0x2c8a440";
}
// XP2 pending 0x2c8a4d0
int GameCore::Exports::Map::GetPlotCount() const {
    throw "TODO: reconstruct 0x2c8a4d0";
}
// XP2 pending 0x2c8a4f0
GameCore::Interfaces::IMapUnits1 * GameCore::Exports::Map::EditUnits() {
    throw "TODO: reconstruct 0x2c8a4f0";
}
// XP2 pending 0x2c8a540
const GameCore::Interfaces::IMapUnits1 * GameCore::Exports::Map::GetUnits() const {
    throw "TODO: reconstruct 0x2c8a540";
}
// XP2 pending 0x2c8a5b0
GameCore::Interfaces::IMapCities1 * GameCore::Exports::Map::EditCities() {
    throw "TODO: reconstruct 0x2c8a5b0";
}
// XP2 pending 0x2c8a600
const GameCore::Interfaces::IMapCities1 * GameCore::Exports::Map::GetCities() const {
    throw "TODO: reconstruct 0x2c8a600";
}
// XP2 pending 0x2c8a670
const GameCore::Player::ComponentID GameCore::Exports::Map::GetCity(int iX, int iY) const {
    throw "TODO: reconstruct 0x2c8a670";
}
// XP2 pending 0x2c8a6b0
const GameCore::Player::ComponentID GameCore::Exports::Map::GetDistrict(int iX, int iY) const {
    throw "TODO: reconstruct 0x2c8a6b0";
}
// XP2 pending 0x2c8a6f0
const GameCore::Map::ComponentIDFixedVector & GameCore::Exports::Map::GetUnits(int iX, int iY, uint uiLayerID) const {
    throw "TODO: reconstruct 0x2c8a6f0";
}
// XP2 pending 0x2c8a720
void GameCore::Exports::Map::FillCache(GameCore::Map::Reflection::Constants1 * pkData) const {
    throw "TODO: reconstruct 0x2c8a720";
}
// XP2 pending 0x2c8a740
void GameCore::Exports::Map::FillCache(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const {
    throw "TODO: reconstruct 0x2c8a740";
}
// XP2 pending 0x2c8a760
void GameCore::Exports::Map::FillCache(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const {
    throw "TODO: reconstruct 0x2c8a760";
}
// XP2 pending 0x2c89a10
void GameCore::Exports::Map::Destroy() {
    throw "TODO: reconstruct 0x2c89a10";
}
// XP2 pending 0x2c8a7c0
unsigned int GameCore::Exports::Map::IncrementReference() {
    throw "TODO: reconstruct 0x2c8a7c0";
}
// XP2 pending 0x2c8a7d0
unsigned int GameCore::Exports::Map::DecrementReference() {
    throw "TODO: reconstruct 0x2c8a7d0";
}
// XP2 pending 0x2c89900
void GameCore::Exports::Map::operator delete(void * p) {
    throw "TODO: reconstruct 0x2c89900";
}
// XP2 pending 0x2c89910
void * GameCore::Exports::Map::operator new(size_t bytes) {
    throw "TODO: reconstruct 0x2c89910";
}
#endif // XP2 scaffold
