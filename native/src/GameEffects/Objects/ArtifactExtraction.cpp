#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "GameCore/TPlotCoord2.inl"
#include <functional>
#include <sstream>
#include "Types/guid_t.hpp"
#include "GameEffects/Objects/ArtifactExtraction.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

// Linux XP2 RVA 0x23729d0
bool GameEffects::Objects::ArtifactExtraction::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23728f0
GameCore::Game::Instance * ArtifactExtraction::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x2372910
const GameCore::Game::Instance * ArtifactExtraction::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23728e0
bool GameEffects::Objects::ArtifactExtraction::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23729f0
int ArtifactExtraction::GetRandomValue(int index) const {
    return static_cast<unsigned>(index) < 1 ? m_RandNumbers[index] : 100;
}

// Linux XP2 RVA 0x23724c0
GameEffects::ModifierObjectTypeId ArtifactExtraction::GetTypeId() const {
    return {0x3cdd3a5c, 0x1ded, 0x4be9, {0xbf, 0xb5, 0x3e, 0x5c, 0x99, 0x1a, 0x22, 0xbb}};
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
