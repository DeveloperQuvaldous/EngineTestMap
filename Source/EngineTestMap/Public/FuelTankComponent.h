#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"// класс компонент
#include "FuelTankComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ENGINETESTMAP_API UFuelTankComponent : public UActorComponent // наследование
{
    GENERATED_BODY()

public:
    UFuelTankComponent();
    UFUNCTION(BlueprintPure, Category = "Fuel")
    float GetFuelLiters()const;
    void ConsumeFuel(float Liters);
private:
    UPROPERTY(EditAnywhere, Category = "Fuel", meta = (ClampMin = "0.0"))
    float FuelLiters = 10;
};