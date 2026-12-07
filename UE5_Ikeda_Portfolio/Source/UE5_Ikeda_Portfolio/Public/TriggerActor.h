// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TriggerActor.generated.h"

class UBoxComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTriggerStateChanged, bool, bIsTriggered);

UCLASS()
class UE5_IKEDA_PORTFOLIO_API ATriggerActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATriggerActor();

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnTriggerStateChanged OnTriggerStateChanged;

	void SetTriggerEnabled(bool bEnable);

	bool GetTriggerEnabled() const { return bIsEnabled; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBoxComponent* TriggerBox;

	UPROPERTY(EditAnywhere, Category = "Events")
	bool bIsEnabled = true;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	bool bCurrentState = false;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherAcotr,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void UpdateTriggerState();
};
