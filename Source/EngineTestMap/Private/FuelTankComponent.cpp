#include "FuelTankComponent.h"

UFuelTankComponent::UFuelTankComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}
float UFuelTankComponent::GetFuelLiters() const
{
    return FuelLiters;
} 

void UFuelTankComponent::ConsumeFuel(float Liters)
{
    if (Liters <= 0) { 
        return;
    }
    FuelLiters = FuelLiters - Liters;
    if (FuelLiters < 0) {
        FuelLiters = 0;
    }

}