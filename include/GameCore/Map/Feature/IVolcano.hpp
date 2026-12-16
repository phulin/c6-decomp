#pragma once

namespace GameCore::Map::Feature {

class IVolcano {
public:
    IVolcano();
    IVolcano(const IVolcano&);
    IVolcano& operator=(const IVolcano&);
    virtual ~IVolcano();

    [[nodiscard]] virtual bool IsNaturalWonder() const = 0;
    [[nodiscard]] virtual bool IsActive() const = 0;
    [[nodiscard]] virtual bool IsErupting(int turn, int* severity, int* remaining) const = 0;
    [[nodiscard]] virtual int GetEruptions(int severity) const = 0;
};

} // namespace GameCore::Map::Feature
