#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/EnumerateNeighborhood.inl"
#include "au/GameCore/AI/NearCultureBorderRequirement.cpp.h"

namespace Platform {
long strtol(const char*, char**, int);
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef590
GameRequirementAnalysis::DataPtr NearCultureBorderRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    CultureBorderData* data = nullptr;
    const auto distanceIt = arguments.find("AllowedDistance");
    const auto numberIt = arguments.find("NumUnits");
    if (distanceIt != arguments.end() && numberIt != arguments.end()) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            905, 0x33, 0) CultureBorderData;
        data->m_rangeToBorder = static_cast<int>(
            Platform::strtol(distanceIt->second.c_str(), nullptr, 10));
        data->m_numberNeeded = static_cast<int>(
            Platform::strtol(numberIt->second.c_str(), nullptr, 10));
    }
    return data;
}

// Linux XP2 RVA 0x20ef700
bool NearCultureBorderRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Player != nullptr && analysis.Opponent != PlayerTypes::NO_PLAYER && data != nullptr) {
        int numUnitsInRange = 0;
        const auto* borderData = static_cast<const CultureBorderData*>(data);
        const auto* const map = Context::Globals::GetMap();
        const auto ownerId = analysis.Player->GetID();
        const auto& knownArmy = analysis.Player->GetTargets().GetKnowledgeBase().GetArmyKnowledge(
            analysis.Opponent);
        for (const auto& unitTypeKnowledge : knownArmy) {
            for (const auto& unitKnowledge : unitTypeKnowledge) {
                if (unitKnowledge.TurnsSinceObservation <= 2) {
                    const GameCore::PlotCoord& location = unitKnowledge.Location;
                    HEXVec_i hexLoc(location.x, location.y);
                    bool inRange = false;
                    // Linux XP2 RVA 0x20f2e30
                    auto enumerateNeighborhood = [&inRange, map, ownerId](const HEXVec_i& point) {
                        inRange |= map->GetPlot(point.i, point.j) &&
                            map->GetPlot(point.i, point.j)->GetOwner() == ownerId;
                    };
                    Hex::EnumerateNeighborhood(hexLoc, static_cast<unsigned>(borderData->m_rangeToBorder),
                                               enumerateNeighborhood);
                    if (inRange) ++numUnitsInRange;
                }
            }
        }
        if (numUnitsInRange >= borderData->m_numberNeeded) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20ef9e0
GameRequirementAnalysis::DataPtr NearCultureBorderRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        954, 0x33, 0) CultureBorderData;
    copy->m_rangeToBorder = static_cast<const CultureBorderData*>(data)->m_rangeToBorder;
    copy->m_numberNeeded = static_cast<const CultureBorderData*>(data)->m_numberNeeded;
    return copy;
}

} // namespace GameCore::AI
