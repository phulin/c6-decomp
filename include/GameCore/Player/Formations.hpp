#pragma once

#include "GameCore/Formation/State.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::Player {

class Formations {
public:
    using FormationList = RecycledIDContainer<GameCore::Formation::Instance, 8, 16>;

    Formations(std::int32_t player = -1);
    explicit Formations(Simulation::Initialization::GrantPlayer&);
    Formations(const Formations&);
    Formations& operator=(const Formations&) = delete;
    ~Formations();
    void Initialize(std::int32_t player);
    void Reset();
    void Uninitialize();
    GameCore::Formation::Instance* Create(unsigned unit);
    GameCore::Formation::Instance* CreateAt(unsigned id);
    void Destroy(GameCore::Formation::Instance*);
    [[nodiscard]] GameCore::Formation::Instance* Find(unsigned id) const;
    [[nodiscard]] FormationList::iterator Begin();
    [[nodiscard]] FormationList::iterator End();
    [[nodiscard]] const FormationList& GetList() const;
    [[nodiscard]] FormationList& EditList();

    // Movement queries use the full ID, including the generation.
    [[nodiscard]] unsigned size() const;
    [[nodiscard]] bool empty() const;
    [[nodiscard]] bool contains(unsigned id) const;
    GameCore::Formation::Instance& at(unsigned id);
    const GameCore::Formation::Instance& at(unsigned id) const;
    GameCore::Formation::Instance& operator[](unsigned id);

    std::int32_t owner;
private:
    Simulation::Initialization::GrantPlayer* roster = nullptr;
    FormationList m_kFormations;
};

} // namespace GameCore::Player
