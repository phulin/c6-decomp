#pragma once
#include "GameCore/City/Trade.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "AutoVariable/ToString.inl"
#include "GameCore/ParentPtr.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Trade/Route.hpp"
namespace GameCore::City {
inline const GameCore::City::Instance & Trade::GetCity() const { return *m_pCity; }
}
inline int GameCore::City::Trade::GetNumForeignRoutesPassingThrough() const {
    return m_iNumForeignRoutesPassingThrough;
}
namespace GameCore::City {
inline AutoVariableString Trade::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_iNumForeignRoutesPassingThrough = %d, m_vbTradingPosts = ",
        m_iNumForeignRoutesPassingThrough);
    AutoVariable::toStringVec(text, m_vbConstructedTradingPosts);
    return text;
}
}
