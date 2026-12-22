#include "Serialization/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/ImprovementReference.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/ArtifactExtraction.hpp"
#include "GameEffects/Objects/Belief.hpp"
#include "GameEffects/Objects/Congress.hpp"
#include "GameEffects/Objects/District.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "GameEffects/Objects/Improvement.hpp"
#include "GameEffects/Objects/Player.hpp"
#include "GameEffects/Objects/PotentialTradeRoute.hpp"
#include "GameEffects/Objects/Team.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/Objects/Unit.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"

#include <cstdint>
#include <memory>
#include <tuple>

static unsigned int GameEffects_ArtifactExtraction_CurrentVersion = 1;
static unsigned int GameEffects_UnitDeath_CurrentVersion = 1;
static unsigned int Serialization_Alliance_CurrentVersion = 1;
static unsigned int Serialization_CurrentVersion = 1;
static unsigned int Serialization_Congress_CurrentVersion = 1;
static unsigned int GameEffects_District_CurrentVersion = 2;
static unsigned int Serialization_Emergency_CurrentVersion = 1;
static unsigned int GameEffects_Game_CurrentVersion = 2;
static unsigned int GameEffects_Improvement_CurrentVersion = 3;
static unsigned int GameEffects_Player_CurrentVersion = 2;
static unsigned int Serialization_TradeRoutes_CurrentVersion = 1;
static unsigned int Serialization_PotentialTradeRoutes_CurrentVersion = 1;
static unsigned int GameEffects_Team_CurrentVersion = 1;
static unsigned int GameEffects_Unit_CurrentVersion = 2;

namespace Serialization {

// Linux XP2 RVA 0x2372a20
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::ArtifactExtraction>& readFrom) {
    saveTo << GameEffects_ArtifactExtraction_CurrentVersion;
    saveTo << readFrom->m_PlotID;
    saveTo << readFrom->m_Turn;
    return saveTo;
}

// Linux XP2 RVA 0x2372a70
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::ArtifactExtraction>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    int turn = -1;
    GameCore::PlotCoord location;
    loadFrom >> turn;
    loadFrom >> location;
    writeTo = std::static_pointer_cast<GameEffects::Objects::ArtifactExtraction>(
        GameEffects::MakeObject(location, turn));
    return loadFrom;
}

// Linux XP2 RVA 0x23739b0
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::UnitDeath>& readFrom) {
    saveTo << GameEffects_UnitDeath_CurrentVersion;
    saveTo << readFrom->m_UniqueID;
    saveTo << readFrom->m_VictimUnit;
    saveTo << readFrom->m_VictimPlayer;
    saveTo << readFrom->m_KillingPlayer;
    saveTo << readFrom->m_KillingUnit;
    saveTo << readFrom->m_KillingDistrict;
    saveTo << readFrom->m_PlotID;
    saveTo << readFrom->m_Turn;
    return saveTo;
}

// Linux XP2 RVA 0x2373a60
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::UnitDeath>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    int uniqueId = -1;
    loadFrom >> uniqueId;
    writeTo = std::static_pointer_cast<GameEffects::Objects::UnitDeath>(
        GameEffects::MakeObject(static_cast<const GameCore::Combat::Results*>(nullptr), uniqueId));
    loadFrom >> writeTo->m_VictimUnit;
    loadFrom >> writeTo->m_VictimPlayer;
    loadFrom >> writeTo->m_KillingPlayer;
    loadFrom >> writeTo->m_KillingUnit;
    loadFrom >> writeTo->m_KillingDistrict;
    loadFrom >> writeTo->m_PlotID;
    loadFrom >> writeTo->m_Turn;
    return loadFrom;
}

// Linux XP2 RVA 0x23e84c0
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Alliance>& readFrom) {
    saveTo << Serialization_Alliance_CurrentVersion;
    const auto alliance = readFrom->GameEffects::Objects::Alliance::GetAlliance();
    saveTo << std::get<0>(alliance);
    saveTo << std::get<1>(alliance);
    saveTo << std::get<2>(alliance);
    return saveTo;
}

// Linux XP2 RVA 0x23e8520
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Alliance>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    GameCore::PlayerTypes first = static_cast<GameCore::PlayerTypes>(-1);
    GameCore::PlayerTypes second = static_cast<GameCore::PlayerTypes>(-1);
    GameCore::AllianceTypes type = static_cast<GameCore::AllianceTypes>(-1);
    loadFrom >> first;
    loadFrom >> second;
    loadFrom >> type;
    const GameEffects::AllianceReference reference{first, second, type};
    writeTo = std::static_pointer_cast<GameEffects::Objects::Alliance>(
        GameEffects::MakeObject(reference));
    return loadFrom;
}

// Linux XP2 RVA 0x23e8c00
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Belief>& readFrom) {
    saveTo << Serialization_CurrentVersion;
    const auto* object = readFrom.get();
    const auto belief = object->GameEffects::Objects::Belief::GetBelief();
    const auto religion = object->GameEffects::Objects::Belief::GetReligion();
    saveTo << std::get<0>(belief);
    saveTo << std::get<0>(religion);
    saveTo << std::get<1>(religion);
    return saveTo;
}

// Linux XP2 RVA 0x23e8c70
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Belief>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    GameCore::BeliefTypes eBelief = static_cast<GameCore::BeliefTypes>(-1);
    GameCore::PlayerTypes ePlayer = static_cast<GameCore::PlayerTypes>(-1);
    GameCore::ReligionTypes eReligion = static_cast<GameCore::ReligionTypes>(-1);
    loadFrom >> eBelief;
    loadFrom >> ePlayer;
    loadFrom >> eReligion;
    const GameEffects::ReligionReference religion{ePlayer, eReligion};
    const GameEffects::BeliefReference belief{eBelief, religion};
    writeTo = std::static_pointer_cast<GameEffects::Objects::Belief>(
        GameEffects::MakeObject(belief));
    return loadFrom;
}

// Linux XP2 RVA 0x23e9d80
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Congress>&) {
    saveTo << Serialization_Congress_CurrentVersion;
    return saveTo;
}

// Linux XP2 RVA 0x23e9da0
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Congress>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;
    writeTo = std::static_pointer_cast<GameEffects::Objects::Congress>(
        GameEffects::MakeCongressObject());
    return loadFrom;
}

// Linux XP2 RVA 0x23ea980
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::District>& readFrom) {
    const auto componentId = readFrom->GameEffects::Objects::District::GetDistrictComponentId();
    (void)readFrom->GameEffects::Objects::District::GetDistrict();
    saveTo << GameEffects_District_CurrentVersion;
    saveTo << componentId.GetOwner();
    saveTo << componentId.GetID();
    saveTo << static_cast<int>(readFrom->GameEffects::Objects::District::GetDistrictSubType());
    saveTo << readFrom->GameEffects::Objects::District::GetDistrictSubValue();
    return saveTo;
}

// Linux XP2 RVA 0x23eaa30
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::District>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;

    GameCore::PlayerTypes owner = static_cast<GameCore::PlayerTypes>(-1);
    unsigned int id = 0;
    int subType = 0;
    int subValue = 0;
    loadFrom >> owner;
    loadFrom >> id;
    if (version >= 2) {
        loadFrom >> subType;
        loadFrom >> subValue;
    }

    const auto* player = GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(owner);
    if (player) {
        const auto* district = player->GetDistricts().Find(id);
        if (district) {
            writeTo = std::static_pointer_cast<GameEffects::Objects::District>(
                GameEffects::MakeObject(district,
                    static_cast<GameEffects::DistrictSubType>(subType), subValue));
            return loadFrom;
        }
    }
    writeTo.reset();
    return loadFrom;
}

// Linux XP2 RVA 0x23eb4b0
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Emergency>& readFrom) {
    saveTo << Serialization_Emergency_CurrentVersion;
    const auto emergency = readFrom->GameEffects::Objects::Emergency::GetEmergency();
    saveTo << std::get<0>(emergency);
    saveTo << std::get<1>(emergency);
    saveTo << std::get<2>(emergency);
    return saveTo;
}

// Linux XP2 RVA 0x23eb510
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Emergency>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    GameCore::PlayerTypes player = static_cast<GameCore::PlayerTypes>(-1);
    GameCore::EmergencyTypes type = static_cast<GameCore::EmergencyTypes>(-1);
    int start = -1;
    loadFrom >> player;
    loadFrom >> type;
    loadFrom >> start;
    const GameEffects::EmergencyReference reference{player, type, start};
    writeTo = std::static_pointer_cast<GameEffects::Objects::Emergency>(
        GameEffects::MakeObject(reference));
    return loadFrom;
}

// Linux XP2 RVA 0x23eb990
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Game>& readFrom) {
    saveTo << GameEffects_Game_CurrentVersion;
    saveTo << static_cast<int>(readFrom->GetGameSubType());
    saveTo << readFrom->GetGameSubValue();
    return saveTo;
}

// Linux XP2 RVA 0x23eb9e0
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Game>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;

    int subType = 0;
    int subValue = 0;
    if (version >= 2) {
        loadFrom >> subType;
        loadFrom >> subValue;
    }
    writeTo = std::static_pointer_cast<GameEffects::Objects::Game>(
        GameEffects::MakeGameObject(static_cast<GameEffects::GameSubType>(subType), subValue));
    return loadFrom;
}

// Linux XP2 RVA 0x23ed1f0
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Improvement>& readFrom) {
    const auto* plot = readFrom->GameEffects::Objects::Improvement::GetPlot();
    const auto improvement = readFrom->GameEffects::Objects::Improvement::GetImprovement();
    saveTo << GameEffects_Improvement_CurrentVersion;
    saveTo << (plot ? plot->GetIndex() : -1);
    saveTo << improvement;
    saveTo << readFrom->GameEffects::Objects::Improvement::GetCityComponentId();
    saveTo << readFrom->GameEffects::Objects::Improvement::GetPlayerId();
    return saveTo;
}

// Linux XP2 RVA 0x23ed290
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Improvement>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;

    if (version >= 2) {
        int index = -1;
        GameCore::ImprovementTypes improvement = static_cast<GameCore::ImprovementTypes>(-1);
        GameCore::Player::CityID city;
        loadFrom >> index;
        loadFrom >> improvement;
        loadFrom >> city;
        GameCore::PlayerTypes owner = static_cast<GameCore::PlayerTypes>(-1);
        const GameCore::Map::Plot::Instance* plot = GameCore::Context::Globals::GetMap()->GetPlot(index);
        if (version > 2) loadFrom >> owner;
        else if (plot) owner = plot->GetImprovementOwner();
        if (plot) {
            const GameEffects::ImprovementReference reference(city, plot, improvement, owner);
            writeTo = std::static_pointer_cast<GameEffects::Objects::Improvement>(
                GameEffects::MakeObject(reference));
        } else {
            writeTo.reset();
        }
        return loadFrom;
    }

    int x = 0;
    int y = 0;
    GameCore::ImprovementTypes improvement = static_cast<GameCore::ImprovementTypes>(-1);
    loadFrom >> x;
    loadFrom >> y;
    loadFrom >> improvement;
    const GameCore::Map::Plot::Instance* plot = GameCore::Context::Globals::GetMap()->GetPlot(x, y);
    if (plot) {
        const GameEffects::ImprovementReference reference(plot, improvement);
        writeTo = std::static_pointer_cast<GameEffects::Objects::Improvement>(
            GameEffects::MakeObject(reference));
    } else {
        writeTo.reset();
    }
    return loadFrom;
}

// Linux XP2 RVA 0x23edb70
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Player>& readFrom) {
    saveTo << GameEffects_Player_CurrentVersion;
    saveTo << readFrom->GetPlayerId();
    saveTo << static_cast<int>(readFrom->GetPlayerSubType());
    saveTo << readFrom->GetPlayerSubValue();
    return saveTo;
}

// Linux XP2 RVA 0x23edbf0
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Player>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;

    GameCore::PlayerTypes playerId = static_cast<GameCore::PlayerTypes>(-1);
    int subType = 0;
    int subValue = 0;
    loadFrom >> playerId;
    if (version >= 2) {
        loadFrom >> subType;
        loadFrom >> subValue;
    }

    if (GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(playerId)) {
        writeTo = std::static_pointer_cast<GameEffects::Objects::Player>(
            GameEffects::MakeObject(&GameCore::Context::Globals::GetPlayer(playerId),
                static_cast<GameEffects::PlayerSubType>(subType), subValue));
    } else {
        writeTo.reset();
    }
    return loadFrom;
}

// Linux XP2 RVA 0x23eefb0
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::PotentialTradeRoute>& readFrom) {
    saveTo << Serialization_TradeRoutes_CurrentVersion;
    saveTo << readFrom->GameEffects::Objects::PotentialTradeRoute::GetOriginCity();
    saveTo << readFrom->GameEffects::Objects::PotentialTradeRoute::GetDestinationCity();
    return saveTo;
}

// Linux XP2 RVA 0x23ef010
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::PotentialTradeRoute>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    GameCore::Player::CityID origin;
    GameCore::Player::CityID destination;
    loadFrom >> origin;
    loadFrom >> destination;
    const auto* route = GameCore::Trade::Manager::Get().GetTempRoute(origin, destination);
    if (route) {
        writeTo = std::static_pointer_cast<GameEffects::Objects::PotentialTradeRoute>(
            GameEffects::MakeObject(route));
    } else {
        writeTo.reset();
    }
    return loadFrom;
}

// Linux XP2 RVA 0x23efe00
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Team>& readFrom) {
    saveTo << GameEffects_Team_CurrentVersion;
    const int team = static_cast<int>(readFrom->GetTeam());
    saveTo << team;
    return saveTo;
}

// Linux XP2 RVA 0x23efe40
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Team>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    int team = -1;
    loadFrom >> team;
    bool valid = false;
    auto& pManager = GameCore::Context::Globals::GetPlayerManager();
    for (const auto* pPlayer : pManager.GetWasEverAlive()) {
        if (pPlayer->GetTeam() == static_cast<GameCore::TeamTypes>(team)) {
            valid = true;
            break;
        }
    }
    if (team != -1 && valid) {
        writeTo = std::static_pointer_cast<GameEffects::Objects::Team>(
            GameEffects::MakeObject(static_cast<GameCore::TeamTypes>(team)));
    } else {
        writeTo.reset();
    }
    return loadFrom;
}

// Linux XP2 RVA 0x23f09e0
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::TradeRoute>& readFrom) {
    saveTo << Serialization_PotentialTradeRoutes_CurrentVersion;
    saveTo << readFrom->GameEffects::Objects::TradeRoute::GetOriginCity();
    saveTo << readFrom->GameEffects::Objects::TradeRoute::GetDestinationCity();
    return saveTo;
}

// Linux XP2 RVA 0x23f0a40
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::TradeRoute>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    GameCore::Player::CityID origin;
    GameCore::Player::CityID destination;
    loadFrom >> origin;
    loadFrom >> destination;
    const auto* route = GameCore::Trade::Manager::Get().GetRoute(origin, destination);
    if (route) {
        writeTo = std::static_pointer_cast<GameEffects::Objects::TradeRoute>(
            GameEffects::MakeObject(route));
    } else {
        writeTo.reset();
    }
    return loadFrom;
}

// Linux XP2 RVA 0x23f1570
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Unit>& readFrom) {
    const auto* const unit = readFrom->GameEffects::Objects::Unit::GetUnit();
    saveTo << GameEffects_Unit_CurrentVersion;

    int id = -1;
    GameCore::PlayerTypes owner = static_cast<GameCore::PlayerTypes>(-1);
    if (unit) owner = unit->GetOwner();
    saveTo << owner;

    if (unit) id = unit->GetID();
    saveTo << static_cast<unsigned int>(id);
    saveTo << static_cast<int>(readFrom->GetUnitSubType());
    saveTo << readFrom->GetUnitSubValue();
    return saveTo;
}

// Linux XP2 RVA 0x23f1620
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Unit>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;

    GameCore::PlayerTypes owner = static_cast<GameCore::PlayerTypes>(-1);
    std::uint32_t id = 0;
    loadFrom >> owner;
    loadFrom >> id;
    int subType = 0;
    int subValue = 0;
    if (version >= 2) {
        loadFrom >> subType;
        loadFrom >> subValue;
    }

    const auto* player = GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(owner);
    if (player) {
        auto* unit = player->GetUnits().Find(id);
        if (unit) {
            writeTo = std::static_pointer_cast<GameEffects::Objects::Unit>(
                GameEffects::MakeObject(unit,
                    static_cast<GameEffects::UnitSubType>(subType), subValue));
            return loadFrom;
        }
    }
    writeTo.reset();
    return loadFrom;
}

} // namespace Serialization
