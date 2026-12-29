#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include <functional>
#include <sstream>
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_ArtifactExtraction.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Objects/ArtifactExtraction.cpp.h"

// Linux XP2 RVA 0x23729d0
bool GameEffects::Objects::ArtifactExtraction::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23728f0
GameCore::Game::Instance * ArtifactExtraction::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x2372910
const GameCore::Game::Instance * ArtifactExtraction::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x23724e0
std::string ArtifactExtraction::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_ARTIFACT_EXTRACTION";
}

// Linux XP2 RVA 0x2372930
const GameEffects::PlotReference ArtifactExtraction::GetPlot() const {
    return GameCore::Context::Globals::EditMap()->EditPlot(m_PlotID);
}

// Linux XP2 RVA 0x2372960
const GameEffects::PlotIndex ArtifactExtraction::GetPlotIndex() const {
    const auto plot = ArtifactExtraction::GetPlot();
    return plot ? plot->GetIndex() : -1;
}

// Linux XP2 RVA 0x2372990
const GameCore::PlotCoord ArtifactExtraction::GetPlotLocation() const {
    return m_PlotID;
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23728e0
bool GameEffects::Objects::ArtifactExtraction::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23729f0
int ArtifactExtraction::GetRandomValue(int index) const {
    return static_cast<unsigned>(index) < 1 ? m_RandNumbers[index] : 100;
}

// Linux XP2 RVA 0x23724c0
static const GameEffects::ModifierObjectTypeId ArtifactExtraction_TypeId = {0x3cdd3a5c, 0x1ded, 0x4be9, {0xbf, 0xb5, 0x3e, 0x5c, 0x99, 0x1a, 0x22, 0xbb}};
GameEffects::ModifierObjectTypeId ArtifactExtraction::GetTypeId() const {
    return ArtifactExtraction_TypeId;
}

// Linux XP2 RVA 0x2372520
std::string ArtifactExtraction::GetName() const {
    return "Artifact Extraction";
}

// Linux XP2 RVA 0x2372650
std::string ArtifactExtraction::ToString() const {
    std::stringstream stream;
    stream << ArtifactExtraction::GetName();
    return stream.str();
}

// Linux XP2 RVA 0x2372560
IModifierObjectInterface* ArtifactExtraction::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (type == IRandomInterface::GetInterfaceTypeId())
        return static_cast<IRandomInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(ArtifactExtraction::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23727b0
bool ArtifactExtraction::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == ArtifactExtraction::GetTypeId()))
        return rhs.GetTypeId() < ArtifactExtraction::GetTypeId();
    const auto& other = static_cast<const ArtifactExtraction&>(rhs);
    if (m_Turn != other.m_Turn) return m_Turn < other.m_Turn;
    // XP2 orders the converted coordinate pointers, not the coordinate values.
    return std::less<const int*>{}(m_PlotID, other.m_PlotID);
}

// Linux XP2 RVA 0x2372860
bool ArtifactExtraction::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == ArtifactExtraction::GetTypeId()))
        return false;
    const auto& other = static_cast<const ArtifactExtraction&>(rhs);
    return m_Turn == other.m_Turn && m_PlotID == other.m_PlotID;
}

} // namespace GameEffects::Objects
