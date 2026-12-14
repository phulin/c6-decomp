#include "GameEffects/Collections/AllPlotYields.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233ec20
const char* AllPlotYields::GetTypeName() { return "COLLECTION_ALL_PLOT_YIELDS"; }

// Linux XP2 RVA 0x233ec30
void AllPlotYields::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AllPlotYields");
    info.Description("A collection of all plot yield objects.");
    info.ContextInterface<GameEffects::IGameInterface>();
    info.SubjectInterface<GameEffects::IPlotYieldsInterface>();
}

// Linux XP2 RVA 0x2459b80
AllPlotYields::AllPlotYields(GameCore::City::Placement& world) : world_(world) {}

// Linux XP2 RVA 0x233eba0
// Linux XP2 RVA 0x233ec00
AllPlotYields::~AllPlotYields() {
    if (m_OnPlotYieldsCollectionItemAddedEventHandle) m_OnPlotYieldsCollectionItemAddedEventHandle();
}

// Linux XP2 RVA 0x233ec60
bool AllPlotYields::GetItems(Simulation::Modifiers::Objects& items) {
    if (m_PlotYields) {
        const auto& collection = m_PlotYields->GetCollection(world_);
        items.clear();
        items.reserve(collection.size());
        for (const auto& effect : collection) items.push_back(effect.object);
    }
    return true;
}

// Linux XP2 RVA 0x233eca0
bool AllPlotYields::OnInitialize() {
    m_PlotYields = &world_.PlotModifiers();
    auto handle = m_PlotYields->GetCollectionItemAddedEvent().Subscribe(
        // Linux XP2 RVA 0x23fa460
        [this](const Simulation::Modifiers::Object& item) { AddItem(item); });
    if (m_OnPlotYieldsCollectionItemAddedEventHandle) m_OnPlotYieldsCollectionItemAddedEventHandle();
    m_OnPlotYieldsCollectionItemAddedEventHandle = std::move(handle);
    return true;
}

} // namespace GameEffects::Collections
