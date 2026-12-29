#pragma once

#include <EASTL/utility.h>
#include <EASTL/vector.h>

class AutoVariableString;
namespace GameCore::Cache::Game::History { class Manager; }
namespace GameCore::Game { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/GameCore_InternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Game::History { class Moment; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::History::Moment &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::History::Moment &);
}

namespace GameCore::Game::History {

class Moment {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::History::Moment &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::History::Moment &);
    friend class GameCore::Cache::Game::History::Manager;
    using MomentDataVector = eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>;
    GameCore::MomentTypes m_eTypeHash;
    GameCore::PlayerTypes m_eActingPlayerID;
    GameCore::PlotCoord m_kActionPlot;
    int m_iTurn;
    GameCore::EraTypes m_eGameEra;
    int m_iID;
    int m_iEraScore;
    bool m_bHasEverBeenCommemorated;
    GameCore::Game::History::Moment::MomentDataVector m_vExtraData;
    GameCore::LocalizationString m_kCityName;
    GameCore::LocalizationString m_kOtherCityName;
    GameCore::Unit::Experience::NameString m_kUnitCitizenName;
public:
    // XP2 declaration 0x29dfa60
    Moment();
    // XP2 declaration 0x29dfb00
    Moment(GameCore::MomentTypes eTypeHash, GameCore::PlayerTypes eActingPlayerID, GameCore::PlotCoord kActionPlot);
    // XP2 declaration 0x29dfba0
    AutoVariableString toString() const;
    // XP2 declaration 0x2961170
    GameCore::MomentTypes GetType() const;
    // XP2 declaration 0x29613e0
    GameCore::PlayerTypes GetActingPlayerID() const;
    // XP2 declaration 0x2961180
    GameCore::PlotCoord GetActionPlot() const;
    // XP2 declaration 0x299e4c0
    int GetTurn() const;
    // XP2 declaration 0x29dddd0
    GameCore::EraTypes GetGameEra() const;
    // XP2 declaration 0x29dfd30
    void SetGameData(const GameCore::Game::Instance * pkGame);
    // XP2 declaration 0x29db620
    int GetID() const;
    // XP2 declaration 0x29dfd60
    void SetID(int iID);
    int GetEraScore() const;
    // XP2 declaration 0x29dfd70
    void SetEraScore(int iEraScore);
    bool HasEverBeenCommemorated() const;
    // XP2 declaration 0x29dfd80
    void SetHasEverBeenCommemorated(bool bEverCommemorated);
    // XP2 declaration 0x29dfd90
    int GetExtraData(GameCore::MomentDataTypes eDataType) const;
    // XP2 declaration 0x29dfa10
    void SetExtraData(GameCore::MomentDataTypes eDataType, int iData);
    // XP2 declaration 0x29db750
    GameCore::LocalizationString GetCityName() const;
    // XP2 declaration 0x29dfe40
    void SetCityName(const GameCore::LocalizationString & kData);
    GameCore::LocalizationString GetOtherCityName() const;
    // XP2 declaration 0x29dfe50
    void SetOtherCityName(const GameCore::LocalizationString & kData);
    GameCore::Unit::Experience::NameString GetUnitCitizenName() const;
    // XP2 declaration 0x29dfe60
    void SetUnitCitizenName(const GameCore::Unit::Experience::NameString & kData);
    // XP2 declaration 0x29dfe70
    Localization::String GenerateInstanceDescription() const;
};

// Linux XP2 RVA 0x2961170
inline GameCore::MomentTypes Moment::GetType() const {
    return m_eTypeHash;
}

// Linux XP2 RVA 0x29613e0
inline GameCore::PlayerTypes Moment::GetActingPlayerID() const {
    return m_eActingPlayerID;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
namespace GameCore::Game::History {
inline GameCore::PlotCoord Moment::GetActionPlot() const {
    return m_kActionPlot;
}
}
namespace GameCore::Game::History {
inline int Moment::GetTurn() const {
    return m_iTurn;
}
}
namespace GameCore::Game::History {
inline GameCore::EraTypes Moment::GetGameEra() const {
    return m_eGameEra;
}
}
namespace GameCore::Game::History {
inline int Moment::GetID() const {
    return m_iID;
}
}
namespace GameCore::Game::History {
inline GameCore::LocalizationString Moment::GetCityName() const {
    return m_kCityName;
}
}
