#pragma once

#include "c6/geometry.hpp"

namespace c6::district_placement { struct World; }

namespace c6::rules::cities {

struct Instance {
    const district_placement::World& sites;
    [[nodiscard]] std::int32_t GetCanalWonderDirection(const Map::Plot& site) const;
};

} // namespace c6::rules::cities

#if 0 // XP2 scaffold
// GameCore::Rules::Cities::Instance
namespace GameCore::Rules::Cities {
class Instance : public GameCore::Rules::Cities::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bd7be0
    // XP2 declaration 0x2bd7c10
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2bd4110
    Instance();
    // XP2 declaration 0x2bd40e0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bd4100
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bd7c30
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2bd41a0  stock wiring
    virtual void Initialize();  // virtual slot 5
    // XP2 declaration 0x2bd4320
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2bd4330
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bd68e0  stock other-body
    virtual void OnPlotSubmergedStateChanged(const GameCore::PlotCoord & kLocation, bool bState);  // virtual slot 25
    // XP2 declaration 0x2bd4180
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bd4190
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
private:
    // XP2 declaration 0x2bd41b0  stock wiring
    void SubscribeToSignals();
    // XP2 declaration 0x2bd4360
    void UnsubscribeFromSignals();
    uint m_uiLastReadVersion;  // offset 0x8
    GameCore::Message::Handle m_plotCityOwnershipChanged;  // offset 0x10
    GameCore::Message::Handle m_plotSubmergedStateChanged;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Cities::Shared::Instance
namespace GameCore::Rules::Cities::Shared {
class Instance {
public:
    // XP2 declaration 0x26ac210
    Instance();
    // XP2 declaration 0x26ac590
    static const GameCore::City::Instance * GetNearestPlayerCity(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation, int iMaxDistance);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Free functions and template instantiations
    // XP2 declaration 0x2bd40d0  stock game-access
    // DWARF Rules_Cities.cpp:64
    GameCore::Rules::Cities::Instance & GameCore::Rules::Cities::Get();
#endif // XP2 scaffold
