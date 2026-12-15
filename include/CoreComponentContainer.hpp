#pragma once

#include "GameCore/Utilities/MakeHash.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string_view>
#include <utility>
#include <vector>

template<class Component>
struct CoreComponentContainer {
    struct ComponentEntry {
        std::unique_ptr<Component> instance;
        std::uint32_t hash;
        std::array<char, 256> name{};

        // Linux XP2 RVA 0x26947c0, 0x2a468a0
        ComponentEntry() = default;
        // Linux XP2 RVA 0x26949b0, 0x2a469c0
        ComponentEntry(ComponentEntry&&) noexcept = default;
        // Linux XP2 RVA 0x2694810, 0x2a463b0
        ~ComponentEntry() = default;
    };

    std::vector<ComponentEntry> live;

    // Linux XP2 RVA 0x29f5300, 0x2a45b00
    CoreComponentContainer() = default;
    // Linux XP2 RVA 0x29f5310, 0x2a45b80
    ~CoreComponentContainer() {
        // The XP2 libc++ vector destroys from the end.
        while (!live.empty()) live.pop_back();
    }

    void AddComponent(std::unique_ptr<Component> instance, const char* name) {
        AddComponent(instance.release(), name);
    }

    // Linux XP2 RVA 0x2662330, 0x2a45c70
    void AddComponent(Component* instance, const char* name) {
        ComponentEntry entry;
        entry.instance.reset(instance);
        const std::string_view text{name ? name : "Unknown"};
        std::ranges::copy(text.substr(0, entry.name.size() - 1), entry.name.begin());
        entry.hash = name ? GameCore::Utilities::MakeHash(name) : 0;
        live.push_back(std::move(entry));
    }

    // Linux XP2 RVA 0x2667810, 0x27c4170
    [[nodiscard]] std::uint32_t GetComponentCount() const {
        return static_cast<std::uint32_t>(live.size());
    }

    // Linux XP2 RVA 0x264c060, 0x2815000
    [[nodiscard]] const Component* GetComponentByIndex(std::uint32_t index) const {
        return index < GetComponentCount() ? live[index].instance.get() : nullptr;
    }

    // Linux XP2 RVA 0x264c090, 0x27c4190
    [[nodiscard]] Component* EditComponentByIndex(std::uint32_t index) {
        return index < GetComponentCount() ? live[index].instance.get() : nullptr;
    }

    // Linux XP2 RVA 0x2a46be0
    [[nodiscard]] Component* EditComponentByName(const char* name) {
        if (name)
            for (auto& entry : live)
                if (std::string_view(entry.name.data()) == name) return entry.instance.get();
        return nullptr;
    }

    // Linux XP2 RVA 0x2a46c70
    [[nodiscard]] const char* GetComponentNameByIndex(unsigned index) const {
        return index < GetComponentCount() ? live[index].name.data() : nullptr;
    }

    // Linux XP2 RVA 0x26a8de0
    [[nodiscard]] const Component* GetComponentByName(const char* name) const {
        if (name)
            for (const auto& entry : live)
                if (std::string_view(entry.name.data()) == name) return entry.instance.get();
        return nullptr;
    }
};
