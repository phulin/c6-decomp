#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotWonderEra
namespace GameEffects::Requirements {
class PlotWonderEra : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x254de30
    PlotWonderEra();
    // XP2 declaration 0x2390b10
    // XP2 declaration 0x2390bc0
    virtual ~PlotWonderEra();  // virtual slot 0
    // XP2 declaration 0x2390830
    static const char * GetTypeName();
    // XP2 declaration 0x2390840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2390850
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 24
    // XP2 declaration 0x2390be0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);  // virtual slot 25
protected:
    // XP2 declaration 0x2390d00
    void OnBuildingConstructed(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2390d80
    void OnBuildingDestroyed(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2390e00
    void OnBuildingPillageChanged(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
    GameCore::Message::Handle m_OnBuildingConstructedHandle;  // offset 0xa0
    GameCore::Message::Handle m_OnBuildingDestroyedHandle;  // offset 0xb0
    GameCore::Message::Handle m_OnBuildingPillagedHandle;  // offset 0xc0
    GameCore::EraTypes m_EraAtLeastIndex;  // offset 0xd0
    GameCore::EraTypes m_EraAtMostIndex;  // offset 0xd4
};
}
#endif // XP2 scaffold
