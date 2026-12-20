#pragma once

#include "GameCore/Congress/Manager.hpp"
#include <algorithm>

namespace Simulation::Congress {

std::span<const TargetDefinition> catalog(const GameCore::Congress::Manager&, TargetKind);
std::optional<Int> target_index(std::span<const TargetDefinition>, Hash);

// DWARF gives the same layout and method family for every concrete class.
// Keep the enum throughout, including unsigned promotion classes. Only the
// resolution factory value-initializes the scalar members.
template<class T, TargetKind Kind>
class TypedResolutionTarget : public GameCore::Congress::ResolutionTarget {
    using Manager = GameCore::Congress::Manager;
    using PlayerTypes = GameCore::PlayerTypes;

    T m_finalTarget;
    std::array<T, 64> m_chosenTargets;
    std::array<Options<T>, 64> m_possibleTargets;

    // Religion lookups go through the current game list even for the final
    // target. Only ordinary definition-backed final targets use Find.
    static const char* display_name(const Manager& manager, std::span<const TargetDefinition> rows, T value) {
        if constexpr (Kind == TargetKind::religion) {
            if (std::ranges::find(manager.religions, static_cast<Int>(value)) == manager.religions.end())
                return nullptr;
            const auto it = manager.religion_names.find(value);
            if (it != manager.religion_names.end()) return it->second.c_str();
        }
        const auto index = static_cast<Hash>(value);
        if (index >= rows.size()) return nullptr;
        if constexpr (Kind == TargetKind::unit_operation) return rows[index].description.c_str();
        return rows[index].name.c_str();
    }

    template<bool ForUI>
    void write_options(const Manager& manager, PlayerTypes player, Options<String::Basic>& output) const {
        output.clear();
        std::span<const TargetDefinition> rows;
        if constexpr (Kind != TargetKind::player) rows = catalog(manager, Kind);
        for (T value : m_possibleTargets.at(static_cast<Int>(player))) {
            const auto index = static_cast<Hash>(value);
            if constexpr (Kind == TargetKind::player) {
                if constexpr (ForUI) {
                    output.emplace_back(std::to_string(index).c_str());
                } else {
                    const auto it = manager.civilization_names.find(value);
                    output.emplace_back(it == manager.civilization_names.end() ? "Unknown Civ" : it->second.c_str());
                }
            } else if constexpr (ForUI || Kind == TargetKind::resource || Kind == TargetKind::religion) {
                if (const char* name = display_name(manager, rows, value)) output.emplace_back(name);
            } else if (index < rows.size()) {
                output.emplace_back(rows[index].type.c_str());
            }
        }
    }

protected:
    Serialization::OStream& WriteTarget(Serialization::OStream&) const;
    Serialization::IStream& ReadTarget(Serialization::IStream&);

public:
    using Value = T;
    using ResolutionTarget::GetPossibleResolutionTargetsFor;
    using ResolutionTarget::SubmitTarget;

    // Linux XP2 RVA 0x2c58550
    // Linux XP2 RVA 0x2c58bc0
    // Linux XP2 RVA 0x2c592a0
    // Linux XP2 RVA 0x2c59970
    // Linux XP2 RVA 0x2c5a060
    // Linux XP2 RVA 0x2c5a750
    // Linux XP2 RVA 0x2c5ae40
    // Linux XP2 RVA 0x2c5b530
    // Linux XP2 RVA 0x2c5bc20
    // Linux XP2 RVA 0x2c5c310
    // Linux XP2 RVA 0x2c5ca00
    // Linux XP2 RVA 0x2c5d0f0
    // Linux XP2 RVA 0x2c5d7e0
    // Linux XP2 RVA 0x2c5ded0
    // Linux XP2 RVA 0x2c5e5c0
    // Linux XP2 RVA 0x2c5ecb0
    void FindResolutionOptions(const Manager& manager) override {
        for (Int id : manager.alive_majors) {
            auto& options = m_possibleTargets.at(id);
            options.clear();
            if constexpr (Kind == TargetKind::player) {
                for (Int player : manager.alive_majors) options.emplace_back(static_cast<T>(player));
            } else if constexpr (Kind == TargetKind::religion) {
                for (Int religion : manager.religions) options.emplace_back(static_cast<T>(religion));
            } else {
                const auto rows = catalog(manager, Kind);
                for (std::size_t i = 0; i < rows.size(); ++i) options.emplace_back(static_cast<T>(i));
            }
            m_chosenTargets[id] = static_cast<T>(-1);
        }
    }

    // Linux XP2 RVA 0x2c61370
    // Linux XP2 RVA 0x2c614c0
    // Linux XP2 RVA 0x2c61500
    // Linux XP2 RVA 0x2c61540
    // Linux XP2 RVA 0x2c61580
    // Linux XP2 RVA 0x2c615c0
    // Linux XP2 RVA 0x2c61600
    // Linux XP2 RVA 0x2c61640
    // Linux XP2 RVA 0x2c61680
    // Linux XP2 RVA 0x2c616c0
    // Linux XP2 RVA 0x2c61700
    // Linux XP2 RVA 0x2c61740
    // Linux XP2 RVA 0x2c61780
    // Linux XP2 RVA 0x2c617c0
    // Linux XP2 RVA 0x2c61800
    // Linux XP2 RVA 0x2c61840
    const Options<T>& GetPossibleResolutionTargetsFor(PlayerTypes player, T) override {
        return m_possibleTargets.at(static_cast<Int>(player));
    }

    // Linux XP2 RVA 0x2c587f0
    // Linux XP2 RVA 0x2c58e70
    // Linux XP2 RVA 0x2c59580
    // Linux XP2 RVA 0x2c59c50
    // Linux XP2 RVA 0x2c5a340
    // Linux XP2 RVA 0x2c5aa30
    // Linux XP2 RVA 0x2c5b120
    // Linux XP2 RVA 0x2c5b810
    // Linux XP2 RVA 0x2c5bf00
    // Linux XP2 RVA 0x2c5c5f0
    // Linux XP2 RVA 0x2c5cce0
    // Linux XP2 RVA 0x2c5d3d0
    // Linux XP2 RVA 0x2c5dac0
    // Linux XP2 RVA 0x2c5e1b0
    // Linux XP2 RVA 0x2c5e8a0
    // Linux XP2 RVA 0x2c5ef90
    void GetPossibleResolutionTargetHashesFor(
            const Manager& manager, PlayerTypes player, std::vector<Hash>& result) override {
        result.clear();
        const auto rows = catalog(manager, Kind);
        for (T value : m_possibleTargets.at(static_cast<Int>(player))) {
            const auto index = static_cast<Hash>(value);
            if constexpr (Kind == TargetKind::player) result.push_back(index);
            else if (index < rows.size()) result.push_back(rows[index].hash);
        }
    }

    // Linux XP2 RVA 0x2c58880
    // Linux XP2 RVA 0x2c58f10
    // Linux XP2 RVA 0x2c59620
    // Linux XP2 RVA 0x2c59cf0
    // Linux XP2 RVA 0x2c5a3e0
    // Linux XP2 RVA 0x2c5aad0
    // Linux XP2 RVA 0x2c5b1c0
    // Linux XP2 RVA 0x2c5b8b0
    // Linux XP2 RVA 0x2c5bfa0
    // Linux XP2 RVA 0x2c5c690
    // Linux XP2 RVA 0x2c5cd80
    // Linux XP2 RVA 0x2c5d470
    // Linux XP2 RVA 0x2c5db60
    // Linux XP2 RVA 0x2c5e250
    // Linux XP2 RVA 0x2c5e940
    // Linux XP2 RVA 0x2c5f030
    void SetPossibleResolutionTargetsByHashFor(
            const Manager& manager, PlayerTypes player, std::span<const Hash> hashes) override {
        auto& options = m_possibleTargets.at(static_cast<Int>(player));
        options.clear();
        const auto rows = catalog(manager, Kind);
        for (Hash hash : hashes) {
            if constexpr (Kind == TargetKind::player) options.emplace_back(static_cast<T>(hash));
            else if (auto index = target_index(rows, hash)) options.emplace_back(static_cast<T>(*index));
        }
    }

    // Linux XP2 RVA 0x2c61080
    // Linux XP2 RVA 0x2c61490
    // Linux XP2 RVA 0x2c614e0
    // Linux XP2 RVA 0x2c61520
    // Linux XP2 RVA 0x2c61560
    // Linux XP2 RVA 0x2c615a0
    // Linux XP2 RVA 0x2c615e0
    // Linux XP2 RVA 0x2c61620
    // Linux XP2 RVA 0x2c61660
    // Linux XP2 RVA 0x2c616a0
    // Linux XP2 RVA 0x2c616e0
    // Linux XP2 RVA 0x2c61720
    // Linux XP2 RVA 0x2c61760
    // Linux XP2 RVA 0x2c617a0
    // Linux XP2 RVA 0x2c617e0
    // Linux XP2 RVA 0x2c61820
    void SubmitTarget(const Manager&, PlayerTypes player, const T& value) override {
        m_chosenTargets.at(static_cast<Int>(player)) = value;
    }

    // Linux XP2 RVA 0x2c587b0
    // Linux XP2 RVA 0x2c58e30
    // Linux XP2 RVA 0x2c59540
    // Linux XP2 RVA 0x2c59c10
    // Linux XP2 RVA 0x2c5a300
    // Linux XP2 RVA 0x2c5a9f0
    // Linux XP2 RVA 0x2c5b0e0
    // Linux XP2 RVA 0x2c5b7d0
    // Linux XP2 RVA 0x2c5bec0
    // Linux XP2 RVA 0x2c5c5b0
    // Linux XP2 RVA 0x2c5cca0
    // Linux XP2 RVA 0x2c5d390
    // Linux XP2 RVA 0x2c5da80
    // Linux XP2 RVA 0x2c5e170
    // Linux XP2 RVA 0x2c5e860
    // Linux XP2 RVA 0x2c5ef50
    void SetPlayerChoiceToDefault(PlayerTypes player) override {
        const auto id = static_cast<Int>(player);
        m_chosenTargets.at(id) = m_possibleTargets.at(id).at(0);
    }

    // Linux XP2 RVA 0x2c587a0
    // Linux XP2 RVA 0x2c58e20
    // Linux XP2 RVA 0x2c59530
    // Linux XP2 RVA 0x2c59c00
    // Linux XP2 RVA 0x2c5a2f0
    // Linux XP2 RVA 0x2c5a9e0
    // Linux XP2 RVA 0x2c5b0d0
    // Linux XP2 RVA 0x2c5b7c0
    // Linux XP2 RVA 0x2c5beb0
    // Linux XP2 RVA 0x2c5c5a0
    // Linux XP2 RVA 0x2c5cc90
    // Linux XP2 RVA 0x2c5d380
    // Linux XP2 RVA 0x2c5da70
    // Linux XP2 RVA 0x2c5e160
    // Linux XP2 RVA 0x2c5e850
    // Linux XP2 RVA 0x2c5ef40
    void SetFinalTarget(Hash index) override {
        m_finalTarget = static_cast<T>(index);
    }

    // Linux XP2 RVA 0x2c61470
    // Linux XP2 RVA 0x2c614d0
    // Linux XP2 RVA 0x2c61510
    // Linux XP2 RVA 0x2c61550
    // Linux XP2 RVA 0x2c61590
    // Linux XP2 RVA 0x2c615d0
    // Linux XP2 RVA 0x2c61610
    // Linux XP2 RVA 0x2c61650
    // Linux XP2 RVA 0x2c61690
    // Linux XP2 RVA 0x2c616d0
    // Linux XP2 RVA 0x2c61710
    // Linux XP2 RVA 0x2c61750
    // Linux XP2 RVA 0x2c61790
    // Linux XP2 RVA 0x2c617d0
    // Linux XP2 RVA 0x2c61810
    // Linux XP2 RVA 0x2c61850
    Hash GetFinalTargetIndex() const override {
        return static_cast<Hash>(m_finalTarget);
    }

    // Linux XP2 RVA 0x2c58a00
    // Linux XP2 RVA 0x2c590c0
    // Linux XP2 RVA 0x2c59790
    // Linux XP2 RVA 0x2c59e60
    // Linux XP2 RVA 0x2c5a550
    // Linux XP2 RVA 0x2c5ac40
    // Linux XP2 RVA 0x2c5b330
    // Linux XP2 RVA 0x2c5ba20
    // Linux XP2 RVA 0x2c5c110
    // Linux XP2 RVA 0x2c5c800
    // Linux XP2 RVA 0x2c5cef0
    // Linux XP2 RVA 0x2c5d5e0
    // Linux XP2 RVA 0x2c5dcd0
    // Linux XP2 RVA 0x2c5e3c0
    // Linux XP2 RVA 0x2c5eab0
    // Linux XP2 RVA 0x2c5f1a0
    int GetChosenTargetIndices(Indices& result, const Manager* manager = nullptr) const override {
        for (std::size_t i = 0; i < result.size(); ++i)
            result[i] = static_cast<Hash>(m_chosenTargets[i]);
        if constexpr (Kind == TargetKind::player) return 64;
        // DidPlayerChooseWinningTarget discards the definition count.
        return manager ? static_cast<int>(catalog(*manager, Kind).size()) : 0;
    }

    // Linux XP2 RVA 0x2c58490
    // Linux XP2 RVA 0x2c58b30
    // Linux XP2 RVA 0x2c59200
    // Linux XP2 RVA 0x2c598d0
    // Linux XP2 RVA 0x2c59fc0
    // Linux XP2 RVA 0x2c5a6b0
    // Linux XP2 RVA 0x2c5ada0
    // Linux XP2 RVA 0x2c5b490
    // Linux XP2 RVA 0x2c5bb80
    // Linux XP2 RVA 0x2c5c270
    // Linux XP2 RVA 0x2c5c960
    // Linux XP2 RVA 0x2c5d050
    // Linux XP2 RVA 0x2c5d740
    // Linux XP2 RVA 0x2c5de30
    // Linux XP2 RVA 0x2c5e520
    // Linux XP2 RVA 0x2c5ec10
    std::string GetTargetTypeString(const Manager& manager) const override {
        if constexpr (Kind == TargetKind::player) return std::to_string(static_cast<Int>(m_finalTarget));
        const auto rows = catalog(manager, Kind);
        if (auto index = target_index(rows, static_cast<Hash>(m_finalTarget))) return rows[*index].type;
        return {};
    }

    // Linux XP2 RVA 0x2c584f0
    // Linux XP2 RVA 0x2c58b80
    // Linux XP2 RVA 0x2c59250
    // Linux XP2 RVA 0x2c59920
    // Linux XP2 RVA 0x2c5a010
    // Linux XP2 RVA 0x2c5a700
    // Linux XP2 RVA 0x2c5adf0
    // Linux XP2 RVA 0x2c5b4e0
    // Linux XP2 RVA 0x2c5bbd0
    // Linux XP2 RVA 0x2c5c2c0
    // Linux XP2 RVA 0x2c5c9b0
    // Linux XP2 RVA 0x2c5d0a0
    // Linux XP2 RVA 0x2c5d790
    // Linux XP2 RVA 0x2c5de80
    // Linux XP2 RVA 0x2c5e570
    // Linux XP2 RVA 0x2c5ec60
    String::Basic GetTargetStringForUI(const Manager& manager) const override {
        if constexpr (Kind == TargetKind::player) {
            return String::Basic(std::to_string(static_cast<Int>(m_finalTarget)).c_str());
        } else {
            const auto rows = catalog(manager, Kind);
            T value = m_finalTarget;
            if constexpr (Kind != TargetKind::religion) {
                const auto index = target_index(rows, static_cast<Hash>(value));
                if (!index) return {};
                value = static_cast<T>(*index);
            }
            const char* name = display_name(manager, rows, value);
            return name ? String::Basic(name) : String::Basic{};
        }
    }

    // Linux XP2 RVA 0x2c58620
    // Linux XP2 RVA 0x2c58ca0
    // Linux XP2 RVA 0x2c593b0
    // Linux XP2 RVA 0x2c59a80
    // Linux XP2 RVA 0x2c5a170
    // Linux XP2 RVA 0x2c5a860
    // Linux XP2 RVA 0x2c5af50
    // Linux XP2 RVA 0x2c5b640
    // Linux XP2 RVA 0x2c5bd30
    // Linux XP2 RVA 0x2c5c420
    // Linux XP2 RVA 0x2c5cb10
    // Linux XP2 RVA 0x2c5d200
    // Linux XP2 RVA 0x2c5d8f0
    // Linux XP2 RVA 0x2c5dfe0
    // Linux XP2 RVA 0x2c5e6d0
    // Linux XP2 RVA 0x2c5edc0
    void GetPossibleResolutionTargetStrings(
            const Manager& manager, PlayerTypes player, Options<String::Basic>& output) const override {
        write_options<false>(manager, player, output);
    }

    // Linux XP2 RVA 0x2c586e0
    // Linux XP2 RVA 0x2c58d60
    // Linux XP2 RVA 0x2c59470
    // Linux XP2 RVA 0x2c59b40
    // Linux XP2 RVA 0x2c5a230
    // Linux XP2 RVA 0x2c5a920
    // Linux XP2 RVA 0x2c5b010
    // Linux XP2 RVA 0x2c5b700
    // Linux XP2 RVA 0x2c5bdf0
    // Linux XP2 RVA 0x2c5c4e0
    // Linux XP2 RVA 0x2c5cbd0
    // Linux XP2 RVA 0x2c5d2c0
    // Linux XP2 RVA 0x2c5d9b0
    // Linux XP2 RVA 0x2c5e0a0
    // Linux XP2 RVA 0x2c5e790
    // Linux XP2 RVA 0x2c5ee80
    void GetPossibleResolutionTargetStringsForUI(
            const Manager& manager, PlayerTypes player, Options<String::Basic>& output) const override {
        write_options<true>(manager, player, output);
    }

    // Linux XP2 RVA 0x2c58910
    // Linux XP2 RVA 0x2c58fd0
    // Linux XP2 RVA 0x2c596e0
    // Linux XP2 RVA 0x2c59db0
    // Linux XP2 RVA 0x2c5a4a0
    // Linux XP2 RVA 0x2c5ab90
    // Linux XP2 RVA 0x2c5b280
    // Linux XP2 RVA 0x2c5b970
    // Linux XP2 RVA 0x2c5c060
    // Linux XP2 RVA 0x2c5c750
    // Linux XP2 RVA 0x2c5ce40
    // Linux XP2 RVA 0x2c5d530
    // Linux XP2 RVA 0x2c5dc20
    // Linux XP2 RVA 0x2c5e310
    // Linux XP2 RVA 0x2c5ea00
    // Linux XP2 RVA 0x2c5f0f0
    void GetChosenTargetNames(const Manager& manager, Names& output) const override {
        std::span<const TargetDefinition> rows;
        if constexpr (Kind != TargetKind::player) rows = catalog(manager, Kind);
        for (std::size_t i = 0; i < m_chosenTargets.size(); ++i) {
            const T value = m_chosenTargets[i];
            if (value == static_cast<T>(-1)) {
                output[i].Empty();
            } else if constexpr (Kind == TargetKind::player) {
                output[i] = std::to_string(static_cast<Hash>(value)).c_str();
            } else if (const char* name = display_name(manager, rows, value)) {
                output[i] = name;
            } else {
                output[i].Empty();
            }
        }
    }
};

} // namespace Simulation::Congress
