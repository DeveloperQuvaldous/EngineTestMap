#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VehicleEngineComponent.generated.h"
class UFuelTankComponent;
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEngineChanged);
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ENGINETESTMAP_API UVehicleEngineComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UVehicleEngineComponent();
    UFUNCTION(BlueprintCallable, Category = "Engine")
    void StartEngine();

    UFUNCTION(BlueprintCallable, Category = "Engine")
    void StopEngine();
    UFUNCTION(BlueprintCallable, Category = "Engine")
    void SetLoadPercent(float NewLoadPercent);
    UFUNCTION(BlueprintPure, Category = "Temperature")
    float GetTemperature() const { return Temperature; }


    UFUNCTION(BlueprintPure, Category = "Engine")
    bool IsEngineRunning() const { return bIsRunning; }
    UPROPERTY(BlueprintAssignable, Category = "Engine")
    FOnEngineChanged OnEngineChanged;
    UFUNCTION(BlueprintPure, Category = "Temperature")
    bool IsOverheated() const { return bOverheated; }

protected:
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
FActorComponentTickFunction* ThisTickFunction) override;
    void BeginPlay();
private:
    bool bIsRunning = false;
    bool bOverheated = false;
    UPROPERTY(Transient)
    TObjectPtr<UFuelTankComponent> Tank;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Engine",  meta = (AllowPrivateAccess = "true", ClampMin = "0", ClampMax = "100"))
    float LoadPercent = 0;


    UPROPERTY(EditAnywhere, Category = "Fuel", meta = (ClampMin = "0"))
    float FuelRateAtZeroLoad = 0.2;

    UPROPERTY(EditAnywhere, Category = "Fuel", meta = (ClampMin = "0"))
    float FuelRateAtFullLoad = 1;

    UPROPERTY(EditAnywhere, Category = "Temperature", meta = (ClampMin = "0"))
    float MaxHeatingRate = 10;

    UPROPERTY(EditAnywhere, Category = "Temperature", meta = (ClampMin = "0"))
    float CoolingRate = 5;

    UPROPERTY(EditAnywhere, Category = "Temperature")
    float MinTemperature = 20;

    float Temperature = 20;

    UPROPERTY(EditAnywhere, Category = "Temperature")
    float OverheatTemperature = 100;

    UPROPERTY(EditAnywhere, Category = "Temperature")
    float RestartTemperature = 80;

};