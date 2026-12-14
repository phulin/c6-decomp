#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/Component/IInstance.hpp"

namespace xp2::GameCore::Map::River {

class Manager : public GameCore::Map::Component::IInstance {
public:
    // XP2 declaration 0x21d5730
    bool IsPlotFloodable(int plotIndex) const;
    // XP2 declaration 0x21d5750
    GameCore::FixedPoint GetFloodPeriod(int plotIndex, int minSeverity) const;
    // XP2 declaration 0x29efc10
    bool CanBeFlooded(int iPlotIndex) const;
    // XP2 declaration 0x2d61440
    GameCore::Map::River::Instance * EditRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection);
    // XP2 declaration 0x2de61f0
    static const GameCore::Map::River::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2de6210
    static const GameCore::Map::River::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2de6250
    static GameCore::Map::River::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2de6270
    static GameCore::Map::River::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2de6300
    static GameCore::Map::River::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2de6450
    virtual bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    // XP2 declaration 0x2de66e0
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2de8600
    void SendNotification(GameCore::NamedRiverTypes eRiver, GameCore::RandomEventTypes eEvent, bool bMitigated, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x2dea460
    // XP2 declaration 0x2dea490
    virtual ~Manager();
private:
    unsigned int ms_uiComponentIndex;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Map::River::Manager>"> m_syncArchive;  // 0x18
    xp2::Type<"GameCore::Map::River::RiverDataModel"> m_kValues;  // 0xb0
};

} // namespace xp2::GameCore::Map::River
