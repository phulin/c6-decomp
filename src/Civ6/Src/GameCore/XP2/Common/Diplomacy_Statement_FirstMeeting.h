#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Diplomacy::Session { class Instance; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Statement {

class FirstMeeting : public GameCore::Diplomacy::Statement::Instance {
protected:
    GameCore::PlotCoord m_HospitalityCityCoord;
public:
    // XP2 declaration 0x2919c60
    virtual void Process(GameCore::Diplomacy::Session::Instance * pkSession);
    // XP2 declaration 0x2919e40
    virtual void ProcessResultAction();
    // XP2 declaration 0x291a150
    virtual GameCore::Diplomacy::Action::Types::Type GetActionType() const;
    // XP2 declaration 0x291a160
    virtual bool ActionRequiresResponse() const;
    // XP2 declaration 0x291a170
    virtual bool IsValid() const;
    // XP2 declaration 0x291a0a0
    virtual void ToVariants(GameCore::Diplomacy::Statement::ParameterMap & kMap, const GameCore::Diplomacy::Session::Instance * pkSession) const;
    // XP2 declaration 0x291a0e0
    virtual void FromVariants(const GameCore::Diplomacy::Statement::ParameterMap & kMap);
    // XP2 declaration 0x291a130
    virtual GameCore::Diplomacy::Statement::Instance * MakeResponse(GameCore::Diplomacy::Statement::ResponseTypes::Type eResponseType, GameCore::Diplomacy::Statement::SubTypes::Type eSubType, GameCore::Diplomacy::Statement::Instance * pkDestination) const;
    // XP2 declaration 0x291a180
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x291a350
    GameCore::PlotCoord GetHospitalityCityLocation() const;
    // XP2 declaration 0x291a340
    void SetHospitalityCityLocation(GameCore::PlotCoord coord);
    // XP2 declaration 0x291a240
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x2919e10
    static GameCore::Diplomacy::Statement::FirstMeeting * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x291a2b0
    static GameCore::Diplomacy::Statement::FirstMeeting * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    static GameCore::Diplomacy::Statement::FirstMeeting * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x291a2f0
    static void Register();
protected:
    // XP2 declaration 0x2919c20
    FirstMeeting(GameCore::Diplomacy::Statement::Types::Type eType);
};

inline void FirstMeeting::SetHospitalityCityLocation(PlotCoord coord) { m_HospitalityCityCoord = coord; }
}

namespace GameCore::Diplomacy::Statement {
inline PlotCoord FirstMeeting::GetHospitalityCityLocation() const { return m_HospitalityCityCoord; }
}
namespace GameCore::Diplomacy::Statement {
inline FirstMeeting* FirstMeeting::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<FirstMeeting*>(Create(Types::Type::GREETING));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}
}
