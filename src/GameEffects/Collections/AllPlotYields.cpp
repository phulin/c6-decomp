#include "Simulation/FoundCity/PlotYieldEffect.hpp"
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
    m_OnPlotYieldsCollectionItemAddedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233ec60
bool AllPlotYields::GetItems(Simulation::Modifiers::Objects& items) {
    if (m_PlotYields) {
        const auto& collection = m_PlotYields->GetCollection();
        items.clear();
        items.reserve(collection.size());
        for (const auto& effect : collection) items.push_back(effect.object);
    }
    return true;
}

// Linux XP2 RVA 0x233eca0
bool AllPlotYields::OnInitialize() {
    auto& registry = world_.PlotModifiers();
    auto handle = registry.GetCollectionItemAddedEvent().SubscribeHandle(
        // Linux XP2 RVA 0x23fa460
        [this](const Simulation::Modifiers::Object& item) { AddItem(item); });
    m_OnPlotYieldsCollectionItemAddedEventHandle.Unsubscribe();
    m_OnPlotYieldsCollectionItemAddedEventHandle = std::move(handle);
    m_PlotYields = world_.plot_modifiers;
    return true;
}

} // namespace GameEffects::Collections
