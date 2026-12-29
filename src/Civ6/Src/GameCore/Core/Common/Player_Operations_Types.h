#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariant; }

namespace GameCore::Player::Operations {

using ParameterValue = ::Data::TypedVariant;

} // namespace GameCore::Player::Operations

namespace Data { class TypedVariantVectorMap; }

namespace GameCore::Player::Operations {

using ParameterMap = ::Data::TypedVariantVectorMap;

} // namespace GameCore::Player::Operations

namespace Data { class TypedVariantMap; }

namespace GameCore::Player::Operations {

using ResultsType = ::Data::TypedVariantMap;

} // namespace GameCore::Player::Operations

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"

namespace GameCore::Player::Operations {

struct Request {
    enum InsertMode { EXCLUSIVE = 0, PREPEND = 1, APPEND = 2, };
    GameCore::Player::Operations::Types::TypeHash m_eType;
    GameCore::Player::Operations::Request::InsertMode m_eInsertMode;
    GameCore::Player::Operations::ParameterMap m_kParameters;
    // XP2 declaration 0x203b5d0
    Request();
    // XP2 declaration 0x2b56060
    const GameCore::Player::Operations::ParameterMap & GetParameters() const;
    // XP2 declaration 0x26a4d60
    GameCore::Player::Operations::ParameterMap & EditParameters();
};

inline Request::Request() : m_eType(Types::INVALID), m_eInsertMode(APPEND) {}
}
namespace GameCore::Player::Operations {
inline ParameterMap & Request::EditParameters() {
    return m_kParameters;
}
}
namespace GameCore::Player::Operations {
inline const ParameterMap & Request::GetParameters() const {
    return m_kParameters;
}
}
