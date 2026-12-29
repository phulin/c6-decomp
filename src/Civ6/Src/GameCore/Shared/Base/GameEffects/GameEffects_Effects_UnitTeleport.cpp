#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitTeleport.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371ca0
const char * UnitTeleport::GetTypeName() { return "EFFECT_UNIT_TELEPORT"; }

// Linux XP2 RVA 0x2371cb0
void UnitTeleport::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2371cc0
bool UnitTeleport::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iMinRange = args.GetNumericValue("MinRange", 0).AsInt();
    m_iMaxRange = args.GetNumericValue("MaxRange", 9999).AsInt();
    if (m_iMinRange < 0) m_iMinRange = 0;
    if (m_iMaxRange < 0) m_iMaxRange = 0;
    if (m_iMaxRange < m_iMinRange) m_iMaxRange = m_iMinRange;
    return true;
}

// Linux XP2 RVA 0x2371dc0
bool UnitTeleport::Apply(GameEffects::UnitReference object) {
    if (!GameCore::Unit::Operations::TeleportTo::CanUnitEverTeleport(object)) return false;

    if (GameCore::ObjectPairing::Manager::GetInstance().GetParent(object->GetComponentID()).IsValid()) {
        return true;
    }

    const GameCore::Formation::Instance * pkFormation = object->GetFormation();
    if (pkFormation && pkFormation->GetUnitCount() >= 2 &&
        pkFormation->GetUnitID(0) != object->GetID()) {
        return true;
    }

    GameCore::Unit::Operations::Manager & kUnitOperationsManager =
        GameCore::Unit::Operations::Manager::Edit();
    GameCore::PlotCoord kLocation = object->GetLocation();
    const GameCore::Map::Instance & kMap = GameCore::Map::Get();
    if (!kLocation.IsValid()) return false;

    int iAreaCenterX = (kLocation.x + kMap.GetGridWidth() / 2) % kMap.GetGridWidth();
    int iAreaCenterY = (kLocation.y + kMap.GetGridHeight() / 2) % kMap.GetGridHeight();
    const GameCore::Map::Plot::Instance *const pkAreaCenter =
        kMap.GetPlot(iAreaCenterX, iAreaCenterY);
    if (!pkAreaCenter) return false;

    size_t uiBufferSize = 74;
    uint16 * pCandidatesBuffer = static_cast<uint16 *>(__builtin_alloca(uiBufferSize));
    Types::BufferVector<uint16> aCandidates(pCandidatesBuffer, uiBufferSize);
    int iLargestEffectiveAreaRadius = kMap.GetGridWidth() / 2 > kMap.GetGridHeight() / 2
        ? kMap.GetGridWidth() / 2 : kMap.GetGridHeight() / 2;
    int iMaxRange = std::min(iLargestEffectiveAreaRadius, m_iMaxRange);
    int iMinRange = std::min(m_iMinRange, iMaxRange);
    // Linux XP2 RVA 0x23fcec0
    auto checkCandidateFn = [&aCandidates, object](const GameCore::Map::Plot::Instance * plot) {
        const unsigned int size = aCandidates.size();
        if (!plot) return;
        if (size > 36) return;
        if (!GameCore::Unit::Operations::TeleportTo::IsValidTeleportDestination(object, plot)) return;
        aCandidates.push_back(static_cast<unsigned short>(plot->GetIndex()));
    };
    for (int iRange = iMinRange; iRange <= iMaxRange; ++iRange) {
        kMap.IterateRing(pkAreaCenter, static_cast<unsigned int>(iRange), checkCandidateFn);
        if (aCandidates.size() > 36) break;
    }

    if (aCandidates.size()) {
        int iIndex = GameCore::Game::GetInstance().GetRandNum(
            static_cast<GameCore::IntRange>(aCandidates.size()),
            "Unit Teleport to other side of world roll");
        GameCore::PlotCoord kBestPlot = kMap.GetPlotXY(aCandidates[iIndex]);
        if (kBestPlot.IsValid()) {
            GameCore::Unit::Operations::Request kRequest;
            GameCore::Unit::Operations::TeleportTo::MakeRequest(kBestPlot, &kRequest);
            kUnitOperationsManager.Add(object, kRequest, GameCore::Unit::Operations::APPEND);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23720f0
bool UnitTeleport::Remove(GameEffects::UnitReference object) { return true; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>> autoregUnitTeleport;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371c70
UnitTeleport::UnitTeleport()
    : m_iMinRange(0), m_iMaxRange(9999), m_bKeepDomain(true) {}

} // namespace GameEffects::Effects
