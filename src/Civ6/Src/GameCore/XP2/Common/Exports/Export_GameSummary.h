#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::GameSummary { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameSummary.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class GameSummary : public GameCore::Interfaces::IGameSummary1 {
protected:
    GameCore::GameSummary::Instance * m_pkGameSummary;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c88e60
    GameSummary(GameCore::GameSummary::Instance * pkGameSummary);
    // XP2 declaration 0x2c88e90
    ~GameSummary();
    // XP2 declaration 0x2c88ea0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c88f10
    virtual GameCore::FixedPoint SumTurnDataForPlayer(GameCore::PlayerTypes player, uint turn, GameCore::GameSummary::DataSetType dataSet) const;
    // XP2 declaration 0x2c88f40
    virtual GameCore::GameSummary::DataSetType GetDataSetCulture() const;
    // XP2 declaration 0x2c88f60
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalGold() const;
    // XP2 declaration 0x2c88f80
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesBuilt() const;
    // XP2 declaration 0x2c88fa0
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalDistrictsBuilt() const;
    // XP2 declaration 0x2c88fc0
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWondersBuilt() const;
    // XP2 declaration 0x2c88fe0
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalBuildingsBuilt() const;
    // XP2 declaration 0x2c89000
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesCaptured() const;
    // XP2 declaration 0x2c89020
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesLost() const;
    // XP2 declaration 0x2c89040
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCitiesDestroyed() const;
    // XP2 declaration 0x2c89060
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWarsDeclared() const;
    // XP2 declaration 0x2c89080
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWarsAgainstPlayer() const;
    // XP2 declaration 0x2c890a0
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalWarsWon() const;
    // XP2 declaration 0x2c890c0
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalCombats() const;
    // XP2 declaration 0x2c890e0
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalUnitsDestroyed() const;
    // XP2 declaration 0x2c89100
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalPlayerUnitsDestroyed() const;
    // XP2 declaration 0x2c89120
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalReligionsFounded() const;
    // XP2 declaration 0x2c89140
    virtual GameCore::GameSummary::DataSetType GetDataSetTotalPantheonsFounded() const;
    // XP2 declaration 0x2c89160
    virtual GameCore::GameSummary::DataSetType GetDataSetGreatPeopleEarned() const;
protected:
    // XP2 declaration 0x2c88f00
    virtual void Destroy();
    // XP2 declaration 0x2c891c0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c891d0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c88e40
    static void operator delete(void * p);
    // XP2 declaration 0x2c88e50
    static void * operator new(size_t bytes);
};

inline unsigned int GameSummary::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameSummary::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameSummary::~GameSummary() = default;
}
