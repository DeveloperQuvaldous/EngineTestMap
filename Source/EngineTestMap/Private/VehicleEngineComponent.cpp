#include "VehicleEngineComponent.h"
#include "FuelTankComponent.h"
#include "GameFramework/Actor.h"

UVehicleEngineComponent::UVehicleEngineComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UVehicleEngineComponent::BeginPlay()
{
    Super::BeginPlay();

    if (OverheatTemperature < MinTemperature)
    {
        OverheatTemperature = MinTemperature;
    }

    if (RestartTemperature < MinTemperature)
    {
        RestartTemperature = MinTemperature;
    }
    else if (RestartTemperature > OverheatTemperature)
    {
        RestartTemperature = OverheatTemperature;
    }

    Temperature = MinTemperature;
}

void UVehicleEngineComponent::StartEngine()
{
    if (bIsRunning || bOverheated) { return; }

    AActor* Owner = GetOwner();
    if (!IsValid(Owner)) { return; }

    Tank = Owner->FindComponentByClass<UFuelTankComponent>();
    if (!IsValid(Tank)) { return; }
    if (Tank->GetFuelLiters() <= 0) { return; }

    bIsRunning = true;
    OnEngineChanged.Broadcast();
}

void UVehicleEngineComponent::StopEngine()
{
    if (!bIsRunning) { return; }

    bIsRunning = false;
    OnEngineChanged.Broadcast();
}

void UVehicleEngineComponent::SetLoadPercent(float NewLoadPercent)
{
    if (NewLoadPercent < 0)
    {
        NewLoadPercent = 0;
    }
    else if (NewLoadPercent > 100)
    {
        NewLoadPercent = 100;
    }

    if (LoadPercent == NewLoadPercent) { return; }

    LoadPercent = NewLoadPercent;
    OnEngineChanged.Broadcast();
}

void UVehicleEngineComponent::TickComponent(
    float DeltaTime,
    ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!bIsRunning)
    {
        float PreviousTemperature = Temperature;
        bool bWasOverheated = bOverheated;

        Temperature = Temperature - CoolingRate * DeltaTime;
        if (Temperature < MinTemperature)
        {
            Temperature = MinTemperature;
        }

        if (Temperature <= RestartTemperature)
        {
            bOverheated = false;
        }

        if (Temperature != PreviousTemperature || bOverheated != bWasOverheated)
        {
            OnEngineChanged.Broadcast();
        }
        return;
    }

    if (!IsValid(Tank))
    {
        StopEngine();
        return;
    }
    float LoadFraction = LoadPercent / 100;
    float FuelRate = FuelRateAtZeroLoad+ (FuelRateAtFullLoad - FuelRateAtZeroLoad) * LoadFraction;

    Temperature += MaxHeatingRate * LoadFraction * DeltaTime;
    Tank->ConsumeFuel(FuelRate * DeltaTime);

    if (Temperature >= OverheatTemperature)
    {
        Temperature = OverheatTemperature;
        bOverheated = true;
    }

    if (bOverheated || Tank->GetFuelLiters() <= 0)
    {
        StopEngine();
    }
    else
    {
        OnEngineChanged.Broadcast();
    }
}