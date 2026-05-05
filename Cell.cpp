#include "Cell.h"

bool EmptyBehavior::CanSpread() const
{
    return false;
}

std::string EmptyBehavior::GetName() const
{
    return "Empty";
}

bool SeedBehavior::CanSpread() const
{
    return false;
}

std::string SeedBehavior::GetName() const
{
    return "Seed";
}

bool DandelionBehavior::CanSpread() const
{
    return true;
}

std::string DandelionBehavior::GetName() const
{
    return "Dandelion";
}

const CellBehavior& GetCellBehavior(CellType type)
{
    static EmptyBehavior empty;
    static SeedBehavior seed;
    static DandelionBehavior dandelion;

    if (type == CellType::Dandelion)
        return dandelion;

    if (type == CellType::Seed)
        return seed;

    return empty;
}