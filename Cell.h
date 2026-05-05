#pragma once
#include <string>

enum class CellType
{
    Empty,
    Seed,
    Dandelion
};

class CellBehavior
{
public:
    virtual ~CellBehavior() = default;
    virtual bool CanSpread() const = 0;
    virtual std::string GetName() const = 0;
};

class EmptyBehavior : public CellBehavior
{
public:
    bool CanSpread() const override;
    std::string GetName() const override;
};

class SeedBehavior : public CellBehavior
{
public:
    bool CanSpread() const override;
    std::string GetName() const override;
};

class DandelionBehavior : public CellBehavior
{
public:
    bool CanSpread() const override;
    std::string GetName() const override;
};

const CellBehavior& GetCellBehavior(CellType type);