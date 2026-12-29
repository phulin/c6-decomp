#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player::Operations { struct Request; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player::Operations {

class BaseHandler {
protected:
    GameCore::Player::Operations::Types::TypeHash m_eOperationType;
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Player::Operations::ParameterMap m_kParameters;
public:
    // XP2 declaration 0x2b55fc0
    BaseHandler();
    // XP2 declaration 0x26a4d70
    // XP2 declaration 0x2b56080
    virtual ~BaseHandler() = default;
    // XP2 declaration 0x2b55fe0
    void Initialize(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters);
    // XP2 declaration 0x2b55ff0
    void Initialize(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::Request & kRequest);
    // XP2 declaration 0x2b56070
    GameCore::Player::Operations::Types::TypeHash GetType() const;
    virtual bool CanStart(bool, GameCore::Player::Operations::ResultsType *) const = 0;
    // XP2 declaration 0x26a4db0
    virtual bool CanBeInterrupted() const;
    // XP2 declaration 0x2b56090
    virtual void Start();
    // XP2 declaration 0x2b56010
    virtual bool Deactivate();
    // XP2 declaration 0x2b56020
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;
    // XP2 declaration 0x2b56040
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2b56050
    virtual bool Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Player::Operations

inline void GameCore::Player::Operations::BaseHandler::Start() {
}
namespace GameCore::Player::Operations {
inline Types::TypeHash BaseHandler::GetType() const {
    return m_eOperationType;
}
}

// Linux XP2 RVA 0x26a4db0
inline bool GameCore::Player::Operations::BaseHandler::CanBeInterrupted() const {
    return false;
}
