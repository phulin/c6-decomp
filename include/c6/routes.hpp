#pragma once

#include "c6/geometry.hpp"
#include <span>
#include <string_view>

namespace c6::movement { struct PathQueries; }

namespace c6::routes {

using Id = std::int32_t;

class Connections {
public:
    Connections();
    [[nodiscard]] Id GetHighBits() const;
    [[nodiscard]] Id GetLowBits() const;
    void SetConnection(Id from, Id to);
    void SetBits(std::uint64_t bits);

private:
    std::uint64_t bits_;

#if 0 // XP2 scaffold
// GameCore::Map::Route::Connections
public:
    // XP2 declaration 0x2bd0d10
    Connections(c6::routes::Connections::Bits kSource);
    // No separate body
    Connections(uint32, uint32);
    // No separate body
    Connections(const GameCore::Map::Route::Connections &);
    // No separate body
    bool IsTermination() const;
    // No separate body
    GameCore::DirectionTypes GetIsTerminationEdge() const;
    // No separate body
    c6::routes::Connections::RouteBits GetConnection(GameCore::DirectionTypes, GameCore::DirectionTypes) const;
    // No separate body
    c6::routes::Connections::Bits GetBits() const;
    // No separate body
    void SetBits(uint32, uint32);
#endif // XP2 scaffold
};

// Area pointer identity must be stable across additions and removals.
struct Area {
    bool mountains;
};

struct Layers {
    std::function<const Area*(const Map::Plot&)> area;
    // Used only by record version 1.
    std::function<Id(std::uint32_t)> improvement_index{};
    std::function<Id(const Map::Plot&)> improvement_type{};
};

class Portal {
public:
    explicit Portal(const Map&);
    virtual ~Portal() = default;
    void Initialize(Id entrance);
    [[nodiscard]] Id GetEntrancePlotIndex() const;
    [[nodiscard]] PlotCoord GetEntrancePlotLocation() const;
    [[nodiscard]] const Map::Plot* GetEntrancePlot() const;
    [[nodiscard]] std::uint32_t GetExitCount() const;
    [[nodiscard]] PlotCoord GetExitPlotLocation(std::uint32_t) const;
    [[nodiscard]] const Map::Plot* GetExitPlot(std::uint32_t) const;
    [[nodiscard]] bool HasExitAt(Id) const;
    [[nodiscard]] bool HasExitAt(Id x, Id y) const;
    [[nodiscard]] bool HasExitAt(PlotCoord) const;
    void AddExitAt(Id);
    void AddExitAt(Id x, Id y);
    void AddExitAt(PlotCoord);
    void RemoveExitAt(Id);
    void RemoveExitAt(Id x, Id y);
    void RemoveExitAt(PlotCoord);
    [[nodiscard]] const std::vector<Id>& GetSourcePlots() const;
    [[nodiscard]] bool HasSourceAt(Id) const;
    [[nodiscard]] bool HasSourceAt(Id x, Id y) const;
    [[nodiscard]] bool HasSourceAt(PlotCoord) const;
    virtual bool AddSourceAt(Id);
    bool AddSourceAt(Id x, Id y);
    bool AddSourceAt(PlotCoord);
    virtual bool RemoveSourceAt(Id);
    bool RemoveSourceAt(Id x, Id y);
    bool RemoveSourceAt(PlotCoord);

protected:
    const Map* map_;
    Id entrance_;
    std::vector<Id> sources_, exits_;

#if 0 // XP2 scaffold
// GameCore::Map::Route::Portal::Instance
public:
    // XP2 declaration 0x2bd14f0
    GameCore::Map::Route::Portal::Instance & operator=(const GameCore::Map::Route::Portal::Instance &);
    // XP2 declaration 0x2bd2ba0  stock constructor
    Portal(const GameCore::Map::Route::Portal::Instance &);
    // XP2 declaration 0x2bd1110
    // XP2 declaration 0x2bd1140
    virtual ~Portal();  // virtual slot 0
    // XP2 declaration 0x2ccab90
    int GetExitPlotIndex(uint uiExitIndex) const;
    // No separate body
    const c6::routes::Portal::ExitPlotVector & GetExitPlots() const;
#endif // XP2 scaffold
};

class AreaPortal final : public Portal {
public:
    AreaPortal(const Map&, const Layers&);
    using Portal::AddSourceAt;
    using Portal::RemoveSourceAt;
    bool AddSourceAt(Id) override;
    bool RemoveSourceAt(Id) override;
    void AttachAreas();
    void AddArea(const Area*);
    [[nodiscard]] bool LinksArea(const Area*) const;
    [[nodiscard]] bool LinksAnyArea(const std::vector<const Area*>&) const;
    [[nodiscard]] const std::vector<const Area*>& GetAreas() const;
    bool Read(std::istream&, std::uint32_t version);
    bool Write(std::ostream&) const;
    void VisitLegacySource(const Map::Plot&, Id improvement);

private:
    Layers layers_;
    std::vector<const Area*> areas_;

#if 0 // XP2 scaffold
// GameCore::Map::Route::Portal::AreaInstance
public:
    // XP2 declaration 0x2bd0ff0
    GameCore::Map::Route::Portal::AreaInstance & operator=(GameCore::Map::Route::Portal::AreaInstance &&);
    // XP2 declaration 0x2bd1020
    // XP2 declaration 0x2bd1160
    virtual ~AreaPortal();  // virtual slot 0
    // XP2 declaration 0x2bd2b40  stock constructor
    AreaPortal(GameCore::Map::Route::Portal::AreaInstance &&);
#endif // XP2 scaffold
};

struct PortalTable {
    std::uint32_t width = 0, height = 0;
    std::vector<std::uint16_t> slots{};
    std::vector<AreaPortal> portals{};

    void Initialize(std::uint32_t width, std::uint32_t height);
    const AreaPortal* GetAt(Id) const;
    const AreaPortal* GetAt(Id x, Id y) const;
    const AreaPortal* GetAtInstanceIndex(std::uint32_t) const;
    AreaPortal* EditAt(Id);
    AreaPortal* EditAt(PlotCoord);
    AreaPortal* AddAt(Id, const Map&, const Layers&);
    AreaPortal* AddAt(PlotCoord, const Map&, const Layers&);
    void RemoveAt(Id);
    void RemoveAt(PlotCoord);
};

class Manager {
public:
    Manager(const Map&, const Layers&);
    void Initialize(const Map&, const std::function<void(std::string_view)>& register_key);
    void Reset();
    void Uninitialize();
    const AreaPortal* GetPortalAtPlot(Id) const;
    const AreaPortal* GetPortalAtPlot(Id x, Id y) const;
    const AreaPortal* GetPortalAtPlot(PlotCoord) const;
    const AreaPortal* GetPortalAtPlot(const Map::Plot*) const;
    const AreaPortal* GetIndexedPortal(std::uint32_t) const;
    AreaPortal* AddPortalAtPlot(PlotCoord entrance, PlotCoord source);
    void AddPortalLinks(PlotCoord, AreaPortal*);
    void RemovePortalAtPlot(PlotCoord entrance, PlotCoord source);
    void RemovePortalLinks(const AreaPortal*);
    void RemoveAllPortalsAtPlot(PlotCoord entrance);
    const Area* GetSharedArea(PlotCoord, PlotCoord) const;
    Id GetSourcePlotInArea(const Area*, const std::vector<Id>& sources) const;
    bool Write(std::ostream&) const;
    bool WritePortals(std::ostream&) const;
    bool Read(std::istream&, std::uint32_t version);
    bool ReadPortals(std::istream&);
    void BindExits(movement::PathQueries&) const;

private:
    const Map* map_;
    Layers layers_;
    PortalTable table_;

#if 0 // XP2 scaffold
// GameCore::Map::Route::Manager
public:
    // XP2 declaration 0x2bd1180
    // XP2 declaration 0x2bd11b0
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2bcfde0  stock game-access
    static const GameCore::Map::Route::Manager & Get();
    // XP2 declaration 0x2bcfe00
    static const GameCore::Map::Route::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2bcfe20
    static const GameCore::Map::Route::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2bcfe40  stock game-access
    static GameCore::Map::Route::Manager & Edit();
    // XP2 declaration 0x2bcfe60
    static GameCore::Map::Route::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2bcfe80
    static GameCore::Map::Route::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2bcfea0
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2bcff10
    static GameCore::Map::Route::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // No separate body
    const GameCore::Map::Instance & GetParent() const;
    // No separate body
    GameCore::Map::Instance & EditParent();
    // XP2 declaration 0x2bd0070  stock game-access
    Data::TypedVariantManager * GetPropertyValueManager();
    // XP2 declaration 0x2ccc7e0
    uint GetPortalCount() const;
#endif // XP2 scaffold
};

} // namespace c6::routes

#if 0 // XP2 scaffold
// GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>
// Shared template bodies are recorded once here; the Route_Instance.cpp label
// names the same AreaInstance specialization.
namespace GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0) {
class SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance> {
private:
    /* template argument T = GameCore::Map::Route::Portal::AreaInstance */
    using TypeInstanceContainer = eastl::vector<GameCore::Map::Route::Portal::AreaInstance, eastl::allocator>;
    using iterator = eastl::vector<GameCore::Map::Route::Portal::AreaInstance, eastl::allocator>::iterator;
    using const_iterator = eastl::vector<GameCore::Map::Route::Portal::AreaInstance, eastl::allocator>::const_iterator;
public:
    // No separate body
    SparseAttributeTable();
    // XP2 declaration 0x2bd03d0
    uint GetWidth() const;
    // XP2 declaration 0x2bd03e0
    uint GetHeight() const;
    // No separate body
    uint GetMaxIndex() const;
    // XP2 declaration 0x2bd03f0
    // XP2 declaration 0x2ccc790
    uint GetInstanceCount() const;
    // XP2 declaration 0x2bd0340
    void Reserve(uint);
    // No separate body
    const GameCore::Map::Route::Portal::AreaInstance * GetAt(const GameCore::PlotCoord &);
    // No separate body
    GameCore::Map::Route::Portal::AreaInstance * EditAt(int, int);
    // No separate body
    GameCore::Map::Route::Portal::AreaInstance * EditAtInstanceIndex(uint);
    // No separate body
    GameCore::Map::Route::Portal::AreaInstance * AddAt(int, int);
    // No separate body
    void RemoveAt(int, int);
    // XP2 declaration 0x2bd08b0  stock other-body
    GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::iterator begin();
    // XP2 declaration 0x2bd08c0  stock other-body
    GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::iterator end();
    // XP2 declaration 0x2bd0400
    GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::const_iterator begin() const;
    // XP2 declaration 0x2bd0410
    GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::const_iterator end() const;
protected:
    uint m_iWidth;  // offset 0x0
    uint m_iHeight;  // offset 0x4
    IndexContainer m_aIndices;  // offset 0x8
    GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::TypeInstanceContainer m_kAttributes;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::(anonymous namespace in Route_Instance.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>
// Shared body addresses are declared and tested in the Lua_IMapRoutes block above.
namespace GameCore::Map::(anonymous namespace in Route_Instance.cpp:0) {
class SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance> {
private:
    /* template argument T = GameCore::Map::Route::Portal::AreaInstance */
public:
    // XP2 declaration 0x2bd0a30  stock other-body
    ~SparseAttributeTable();
private:
    using TypeInstanceContainer = eastl::vector<GameCore::Map::Route::Portal::AreaInstance, eastl::allocator>;
    using iterator = eastl::vector<GameCore::Map::Route::Portal::AreaInstance, eastl::allocator>::iterator;
    using const_iterator = eastl::vector<GameCore::Map::Route::Portal::AreaInstance, eastl::allocator>::const_iterator;
    enum class Ranges : int { EmptyAttributeIndex = 0, };
public:
    // XP2 declaration 0x2bcffd0
    SparseAttributeTable();
    // No separate body
    uint GetMaxIndex() const;
    // No separate body
    const GameCore::Map::Route::Portal::AreaInstance * GetAt(const GameCore::PlotCoord &);
    // No separate body
    GameCore::Map::Route::Portal::AreaInstance * EditAt(int, int);
    // No separate body
    GameCore::Map::Route::Portal::AreaInstance * EditAtInstanceIndex(uint);
    // No separate body
    GameCore::Map::Route::Portal::AreaInstance * AddAt(int, int);
    // No separate body
    void RemoveAt(int, int);
protected:
    uint m_iWidth;  // offset 0x0
    uint m_iHeight;  // offset 0x4
    IndexContainer m_aIndices;  // offset 0x8
    GameCore::Map::(anonymous namespace in Route_Instance.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::TypeInstanceContainer m_kAttributes;  // offset 0x28
};
}
#endif // XP2 scaffold
