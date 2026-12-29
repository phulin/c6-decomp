#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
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
